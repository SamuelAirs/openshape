// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "app/StoreScenes.h"

#include "core/Log.h"
#include "core/Math.h"
#include "document/Document.h"
#include "geometry/Modeling.h"
#include "interaction/InteractionController.h"
#include "interaction/SketchSession.h"
#include "measure/Homography.h"
#include "measure/ScanPose.h"
#include "measure/ScreenScale.h"
#include "ui/AppController.h"
#include "ui/MeasureController.h"
#include "ui/MeasureDevices.h"
#include "ui/Store.h"

#include <QtCore/QCoreApplication>
#include <QtCore/QDir>
#include <QtCore/QElapsedTimer>
#include <QtCore/QThread>
#include <QtCore/QUrl>
#include <QtCore/QVariant>
#include <QtGui/QGuiApplication>
#include <QtGui/QImage>
#include <QtGui/QPainter>
#include <QtGui/QPainterPath>
#include <QtQuick/QQuickItem>
#include <QtQuick/QQuickWindow>

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <initializer_list>
#include <memory>
#include <string>
#include <vector>

namespace os::app {
namespace {

using interact::Key;
using interact::PointerButton;
using interact::PointerDevice;
using interact::PointerEvent;
using interact::SketchTool;

// Drives the interaction core as a user would: clicks at model points (placed
// from the camera, so they land at any window size), typed values, tools.
class Builder {
public:
    explicit Builder(ui::AppController& app)
        : app_(app)
        , ix_(app.interaction())
    {
    }

    interact::InteractionController& ix() { return ix_; }
    ui::AppController& app() { return app_; }

    Vec2 screenOf(const Vec3& world) const { return ix_.camera().project(world); }

    void move(const Vec3& world)
    {
        ix_.pointerMove({PointerDevice::Mouse, PointerButton::None, screenOf(world), {}});
    }

    // A click at a model point (with Shift: adds to the selection).
    void click(const Vec3& world, bool add = false)
    {
        PointerEvent e;
        e.position = screenOf(world);
        e.modifiers.shift = add;
        ix_.pointerMove({PointerDevice::Mouse, PointerButton::None, e.position, {}});
        ix_.pointerPress(e);
        ix_.pointerRelease(e);
    }

    void escape()
    {
        ix_.keyPress(Key::Escape);
        ix_.keyPress(Key::Escape);
    }

    // The iso view, the parts large on the screen (clicks at every step land
    // on a comfortable size, on a phone too).
    void iso()
    {
        ix_.setStandardView(StandardView::Isometric, false);
        ix_.fitAll(false);
        frameForScreen();
    }

    // Wheel notches at a model point (positive zooms in).
    void zoom(const Vec3& at, double notches) { ix_.wheel(screenOf(at), notches); }

    // Looks from yaw / pitch (degrees; yaw -45, pitch 35.3 is the iso view),
    // everything in view.
    void look(double yawDegrees, double pitchDegrees)
    {
        ix_.setViewAngles(yawDegrees * kPi / 180, pitchDegrees * kPi / 180, false);
        ix_.fitAll(false);
    }

    // The box [lo, hi] moved (two-finger pan) to `at` (a share of the view's
    // width and height) and zoomed there until it takes `widthShare` of the
    // view's width or `heightShare` of its height, whichever comes first:
    // fitAll leaves a small part small on a tall phone screen, and centered
    // under the panels.
    void frameBox(const Vec3& lo, const Vec3& hi, double widthShare, double heightShare, Vec2 at)
    {
        const Vec2 view = ix_.camera().viewportSize;
        const Vec2 target{view.x * at.x, view.y * at.y};
        auto extent = [&](Vec2& middle) {
            double x0 = 1e9, x1 = -1e9, y0 = 1e9, y1 = -1e9;
            for (int i = 0; i < 8; ++i) {
                const Vec2 p = screenOf({i & 1 ? hi.x : lo.x, i & 2 ? hi.y : lo.y, i & 4 ? hi.z : lo.z});
                x0 = std::min(x0, p.x);
                x1 = std::max(x1, p.x);
                y0 = std::min(y0, p.y);
                y1 = std::max(y1, p.y);
            }
            middle = {(x0 + x1) / 2, (y0 + y1) / 2};
            return std::max((x1 - x0) / (view.x * widthShare), (y1 - y0) / (view.y * heightShare));
        };
        // Pan and zoom in turns: perspective moves the middle as it zooms.
        for (int round = 0; round < 4; ++round) {
            Vec2 middle;
            (void)extent(middle);
            ix_.twoFingerPan(middle, target);
            for (int i = 0; i < 80 && extent(middle) < 0.97; ++i)
                ix_.wheel(target, 0.25);
            for (int i = 0; i < 80 && extent(middle) > 1.03; ++i)
                ix_.wheel(target, -0.25);
        }
    }

    // The bodies' bounding box.
    bool bodiesBox(Vec3& lo, Vec3& hi) const
    {
        const auto& bodies = app_.document().bodies();
        lo = {1e9, 1e9, 1e9};
        hi = {-1e9, -1e9, -1e9};
        for (const auto& body : bodies) {
            const auto bb = geom::boundingBox(body->shape());
            lo = {std::min(lo.x, bb.min.x), std::min(lo.y, bb.min.y), std::min(lo.z, bb.min.z)};
            hi = {std::max(hi.x, bb.max.x), std::max(hi.y, bb.max.y), std::max(hi.z, bb.max.z)};
        }
        return !bodies.empty();
    }

    // frameBox for the screen: a phone held upright has the width to fill
    // between the top bar and the tool strip; an iPad (landscape) has the
    // tools on the left and the Model panel on the right. `scale` < 1 leaves
    // room (for a plane above the part); `down` moves it lower on a phone
    // (below an open Model panel).
    void frameForScreen(const Vec3& lo, const Vec3& hi, double scale = 1.0, double down = 0.0)
    {
        const Vec2 view = ix_.camera().viewportSize;
        if (view.y > view.x)
            frameBox(lo, hi, 0.84 * scale, 0.4 * scale, {0.5, 0.52 + down});
        else
            frameBox(lo, hi, 0.5 * scale, 0.58 * scale, {0.46, 0.52});
    }
    bool portrait() const { return ix_.camera().viewportSize.y > ix_.camera().viewportSize.x; }
    void frameForScreen(double scale = 1.0, double down = 0.0)
    {
        Vec3 lo, hi;
        if (bodiesBox(lo, hi))
            frameForScreen(lo, hi, scale, down);
    }

    // Types a value into the active tool and applies it, then looks from the
    // front corner again with everything in view.
    bool apply(const char* value)
    {
        ix_.setValueText(value);
        return commit(value);
    }

    // Applies the active tool as it is.
    bool commit(const char* what = "the tool")
    {
        (void)ix_.waitForPreview();
        const Status status = ix_.commitOperation();
        if (!status)
            OS_LOG(Warning, App) << "store scene: applying " << what << " failed: " << status.userMessage();
        iso();
        return status.ok();
    }

    // A sketch on the ground: a rectangle from the origin, w x h, finished.
    void groundRectangle(double w, double h)
    {
        (void)ix_.startSketch();
        ix_.skipAnimation();
        ix_.setSketchTool(SketchTool::Rectangle);
        click({0, 0, 0});
        move({w * 0.6, h * 0.6, 0});
        typeSketch(std::to_string(int(w)));
        ix_.sketchSession()->focusNextInput();
        typeSketch(std::to_string(int(h)));
        ix_.keyPress(Key::Enter);
        ix_.finishSketch();
        ix_.setStandardView(StandardView::Isometric, false);
        ix_.fitAll(false);
        frameForScreen({0, 0, 0}, {w, h, 0});
    }

    // Circles of diameter `d` drawn on the selected face's sketch at model
    // points `centers` (on the face), the sketch finished.
    void circlesOnFace(const Vec3& face, double d, std::initializer_list<Vec3> centers, const Vec3& radial)
    {
        click(face);
        (void)ix_.startSketch();
        ix_.skipAnimation();
        for (const Vec3& c : centers) {
            ix_.setSketchTool(SketchTool::Circle);
            click(c);
            move(c + radial * (d * 0.4));
            typeSketch(number(d));
            ix_.keyPress(Key::Enter);
        }
        ix_.finishSketch();
        iso();
    }

    void typeSketch(const std::string& text)
    {
        if (auto* session = ix_.sketchSession())
            session->typeIntoInput(text);
    }

    // Clicks the first of `points` whose click selects a face described as
    // `kind` (e.g. "Cylindrical face"): thin walls are easy to miss at some
    // window sizes and angles.
    bool clickFace(const std::vector<Vec3>& points, const std::string& kind)
    {
        for (const Vec3& p : points) {
            escape();
            click(p);
            if (ix_.selectionSummary().rfind(kind, 0) == 0)
                return true;
        }
        OS_LOG(Warning, App) << "store scene: no click selected a " << kind;
        return false;
    }

    static std::string number(double v)
    {
        std::string s = std::to_string(v);
        s.erase(s.find_last_not_of('0') + 1);
        if (!s.empty() && s.back() == '.')
            s.pop_back();
        return s;
    }

private:
    ui::AppController& app_;
    interact::InteractionController& ix_;
};

// ---- The parts ---------------------------------------------------------------------------

// Rounds the four upright edges of the box [0, w] x [0, d] (at height z)
// with radius r; the back edge is picked from behind, as a user turns the
// view to reach it.
void roundUprightEdges(Builder& b, double w, double d, double z, const char* r)
{
    b.click({w, 0, z});
    b.click({0, 0, z}, true);
    b.click({w, d, z}, true);
    b.ix().twoFingerRotate(kPi / 0.008, 0); // half a turn (the camera orbits 0.008 rad per pixel)
    b.click({0, d, z}, true);
    b.apply(r);
}

// A 60 x 40 x 22 mm project box: rounded corners, 2 mm walls, four
// countersunk M3 holes in the floor and a 10 mm cable hole in one end.
void buildEnclosure(Builder& b)
{
    b.groundRectangle(60, 40);
    b.click({30, 20, 0});
    b.apply("22");
    roundUprightEdges(b, 60, 40, 11, "6");
    b.click({30, 20, 22});
    (void)b.ix().triggerAction("shell");
    b.apply("2");
    // Screw holes through the floor (its top is at z = 2), placed looking
    // down into the box (the walls hide its corners from the side).
    b.ix().setStandardView(StandardView::Top, false);
    b.ix().fitAll(false);
    b.frameForScreen();
    b.click({30, 20, 2});
    (void)b.ix().triggerAction("hole");
    for (const Vec3& p : {Vec3{14, 12, 2}, Vec3{46, 12, 2}, Vec3{46, 28, 2}, Vec3{14, 28, 2}})
        b.click(p);
    (void)b.ix().triggerAction("head:countersink");
    b.commit("the screw holes");
    // The cable hole in the right end (x = 60), cut through its wall.
    b.circlesOnFace({60, 20, 16}, 10, {{60, 20, 11}}, {0, 1, 0});
    b.click({60, 20, 11});
    b.apply("-4");
}

// The hole's wall selected and a diameter with print clearance typed (not
// applied): the value box and its arrow on the part.
void typeHoleDiameter(Builder& b)
{
    // Zoomed in to reach the 2 mm wall, as a user would, then out again.
    const Vec3 middle{60, 20, 11};
    int steps = 0;
    for (; steps < 40 && b.ix().camera().pixelSize({59, 23, 7.5}) > 1.0 / 25; ++steps)
        b.zoom(middle, 1);
    // The part of the hole's wall that faces the viewer (seen from the
    // front right, above): from its bottom round to the back.
    std::vector<Vec3> wall;
    for (double degrees : {45.0, 30.0, 60.0, 15.0, 75.0})
        for (double x : {59.0, 59.4, 58.6}) {
            const double a = degrees * kPi / 180;
            wall.push_back({x, 20 + 5 * std::sin(a), 11 - 5 * std::cos(a)});
        }
    b.clickFace(wall, "Cylindrical face");
    b.zoom(middle, -steps);
    b.look(-40, 46);
    b.frameForScreen();
    b.ix().setValueText("10.4");
}

// A 70 x 24 x 3 mm key tag with rounded corners and a key-ring hole.
void buildTag(Builder& b)
{
    b.groundRectangle(70, 24);
    b.click({35, 12, 0});
    b.apply("20");
    roundUprightEdges(b, 70, 24, 10, "6");
    b.click({40, 12, 20});
    b.apply("3");
    b.circlesOnFace({40, 12, 3}, 5, {{7.5, 12, 3}}, {0, 1, 0});
    b.click({7.5, 12, 3});
    b.apply("-3");
}

// Raised bold text on the tag, being edited: size and depth in the value box.
void editTagText(Builder& b, bool keepOpen)
{
    b.click({40, 12, 3});
    (void)b.ix().triggerAction("text");
    (void)b.ix().setOperationText("GARAGE");
    (void)b.ix().triggerAction("bold");
    (void)b.ix().triggerAction("field:size");
    b.ix().setValueText("7");
    (void)b.ix().triggerAction("field:depth");
    b.ix().setValueText("1");
    (void)b.ix().waitForPreview();
    if (!keepOpen) {
        (void)b.ix().commitOperation();
        b.escape();
        b.iso();
    }
}

// A 50 x 50 x 6 mm flange plate with rounded corners and a 12 mm bore.
void buildPlate(Builder& b)
{
    b.groundRectangle(50, 50);
    b.click({25, 25, 0});
    b.apply("20");
    roundUprightEdges(b, 50, 50, 10, "5");
    b.click({25, 25, 20});
    b.apply("6");
    b.circlesOnFace({40, 10, 6}, 12, {{25, 25, 6}}, {1, 0, 0});
    b.click({25, 25, 6});
    b.apply("-6");
}

// An axis through the bore (from its rim), then the Plane tool placing a
// plane 25 mm above the plate.
void placePlanes(Builder& b, bool keepOpen)
{
    b.escape();
    b.click({25, 19, 6}); // the bore's rim, nearest the viewer
    (void)b.ix().runTool("axis");
    b.commit("the axis");
    b.escape();
    (void)b.ix().runTool("plane");
    b.click({42, 8, 6});
    b.ix().setValueText("25");
    (void)b.ix().waitForPreview();
    if (!keepOpen) {
        b.commit("the plane");
        b.escape();
    }
}

// A mounting plate's sketch: an 80 x 50 outline, four 5 mm screw holes and
// a 20 mm opening, sizes typed; the Select tool, ready to change a size.
void drawPlateSketch(Builder& b)
{
    (void)b.ix().startSketch();
    b.ix().skipAnimation();
    b.frameForScreen({0, 0, 0}, {80, 50, 0}, 0.9);
    b.ix().setSketchTool(SketchTool::Rectangle);
    b.click({0, 0, 0});
    b.move({50, 30, 0});
    b.typeSketch("80");
    b.ix().sketchSession()->focusNextInput();
    b.typeSketch("50");
    b.ix().keyPress(Key::Enter);
    for (const Vec3& c : {Vec3{8, 8, 0}, Vec3{72, 8, 0}, Vec3{72, 42, 0}, Vec3{8, 42, 0}}) {
        b.ix().setSketchTool(SketchTool::Circle);
        b.click(c);
        b.move(c + Vec3{2, 0, 0});
        b.typeSketch("5");
        b.ix().keyPress(Key::Enter);
    }
    b.ix().setSketchTool(SketchTool::Circle);
    b.click({40, 25, 0});
    b.move({48, 25, 0});
    b.typeSketch("20");
    b.ix().keyPress(Key::Enter);
    b.ix().setSketchTool(SketchTool::Select);
    b.move({100, -30, 0}); // the pointer off the drawing: nothing under it lights up
}

// A round spacer, 20 mm across and 10 mm high, with an 8.4 mm hole.
void buildSpacer(Builder& b)
{
    (void)b.ix().startSketch();
    b.ix().skipAnimation();
    b.frameForScreen({-10, -10, 0}, {10, 10, 0});
    for (const char* d : {"20", "8.4"}) {
        b.ix().setSketchTool(SketchTool::Circle);
        b.click({0, 0, 0});
        b.move({3, 0, 0});
        b.typeSketch(d);
        b.ix().keyPress(Key::Enter);
    }
    b.ix().finishSketch();
    b.ix().setStandardView(StandardView::Isometric, false);
    b.ix().fitAll(false);
    b.frameForScreen({-10, -10, 0}, {10, 10, 0});
    b.click({7, 0, 0}); // the ring between the circles
    b.apply("10");
}

// A pen cup: 60 mm across, 90 mm high, 2 mm walls.
void buildCup(Builder& b)
{
    (void)b.ix().startSketch();
    b.ix().skipAnimation();
    b.frameForScreen({-30, -30, 0}, {30, 30, 0});
    b.ix().setSketchTool(SketchTool::Circle);
    b.click({0, 0, 0});
    b.move({10, 0, 0});
    b.typeSketch("60");
    b.ix().keyPress(Key::Enter);
    b.ix().finishSketch();
    b.ix().setStandardView(StandardView::Isometric, false);
    b.ix().fitAll(false);
    b.frameForScreen({-30, -30, 0}, {30, 30, 0});
    b.click({0, 0, 0});
    b.apply("90");
    b.click({0, 0, 90});
    (void)b.ix().triggerAction("shell");
    b.apply("2");
}

// The App Store as App Review sees it in the review screenshot: the
// product with a sample price (App Store Connect sets the real one, and the
// app shows whatever the store returns). It answers at once.
class SampleStore final : public ui::Store {
public:
    void setListener(ui::StoreListener listener) override { listener_ = std::move(listener); }
    void requestProduct() override
    {
        if (!listener_)
            return;
        ui::StoreEvent event;
        event.kind = ui::StoreEvent::Kind::ProductLoaded;
        event.productId = ui::unlockProductId();
        event.price = QStringLiteral("$9.99");
        listener_(event);
    }
    void buy() override {}
    void restore() override {}

private:
    ui::StoreListener listener_;
};

// Saves the document as a project named `name` (into the app folder when
// there is one, as on an iPhone) and starts a new one.
void saveAs(ui::AppController& app, const QString& name, const QString& dataDir)
{
    bool ok = false;
    if (app.savesToAppFolder()) {
        ok = app.saveInAppFolder(name);
    } else {
        const QString dir = (dataDir.isEmpty() ? QDir::tempPath() : dataDir) + QStringLiteral("/projects");
        QDir().mkpath(dir);
        ok = app.saveProjectAs(QUrl::fromLocalFile(dir + QLatin1Char('/') + name + QStringLiteral(".openshape")));
    }
    if (!ok)
        OS_LOG(Warning, App) << "store scene: could not save " << name.toStdString();
    app.newDocument();
}

// ---- Measure (docs/MEASURE.md) -------------------------------------------------------------
//
// The workspace over the design, as it stands after measuring: the Ruler
// with its jaws on a length, and Photo on a photo of a part beside a
// playing card or standing on a sheet of paper. No camera here, so the
// photo is drawn: the table, the paper and the part seen through a pinhole
// camera whose place and lens are known, which is all Photo works from
// (the reference's four corners and the focal length). What the picture
// shows is then what the app made of it: the straightened view, the
// camera's height, the part's height, the distances.

constexpr double kStorePi = 3.14159265358979323846;

// The camera over the table: x to the right and y towards the viewer on
// the table (as the straightened view has them), z up, in millimeters.
struct TableCamera {
    Vec3 at;
    Vec3 right, down, ahead; // unit vectors: the image's x, its y, the view
    double focalPx = 0;
    double cx = 0, cy = 0;

    static TableCamera looking(Vec3 from, Vec3 target, double focalPx, int width, int height)
    {
        TableCamera c;
        c.at = from;
        c.ahead = (target - from).normalized();
        const Vec3 x{1, 0, 0}, y{0, 1, 0};
        c.right = (x - c.ahead * x.dot(c.ahead)).normalized();
        c.down = (y - c.ahead * y.dot(c.ahead) - c.right * y.dot(c.right)).normalized();
        c.focalPx = focalPx;
        c.cx = width / 2.0;
        c.cy = height / 2.0;
        return c;
    }
    QPointF project(Vec3 p) const
    {
        const Vec3 d = p - at;
        const double z = d.dot(ahead);
        return {cx + focalPx * d.dot(right) / z, cy + focalPx * d.dot(down) / z};
    }
    // Where a point above the table shows on the table: further out from
    // under the camera (what Part height and Height undo).
    Vec2 seenOnTable(Vec3 p) const
    {
        const double k = at.z / (at.z - p.z);
        return {at.x + (p.x - at.x) * k, at.y + (p.y - at.y) * k};
    }
};

// A photo of a table, painted back to front.
class TablePhoto {
public:
    TablePhoto(int width, int height, const TableCamera& camera)
        : image_(width, height, QImage::Format_RGB32)
        , camera_(camera)
    {
        painter_.begin(&image_);
        painter_.setRenderHint(QPainter::Antialiasing);
        painter_.setPen(Qt::NoPen);
    }

    const TableCamera& camera() const { return camera_; }

    QPolygonF outline(const std::vector<Vec2>& points, double z = 0) const
    {
        QPolygonF poly;
        for (const Vec2& p : points)
            poly << camera_.project({p.x, p.y, z});
        return poly;
    }
    void fill(const std::vector<Vec2>& points, double z, const QBrush& brush)
    {
        painter_.setBrush(brush);
        painter_.drawPolygon(outline(points, z));
    }

    // A wooden table top as far as the photo sees.
    void table()
    {
        QLinearGradient wood(0, 0, image_.width(), image_.height());
        wood.setColorAt(0, QColor(0xCF, 0xAE, 0x86));
        wood.setColorAt(1, QColor(0xB9, 0x92, 0x68));
        painter_.fillRect(image_.rect(), wood);
        // The grain along x, a board every 140 mm.
        unsigned seed = 7;
        const auto noise = [&seed] {
            seed = seed * 1664525u + 1013904223u;
            return double(seed >> 8) / double(1u << 24);
        };
        // Only what lies well in front of the camera (a line behind it
        // would be projected across the picture).
        const auto inFront = [this](double y) {
            for (const double x : {-900.0, 1200.0})
                if ((Vec3{x, y, 0} - camera_.at).dot(camera_.ahead) < 120)
                    return false;
            return true;
        };
        painter_.setBrush(Qt::NoBrush);
        for (double y = -700; y < 1100; y += 4.5) {
            const double shade = noise(), width = 1.2 + 2.4 * noise();
            const double wobble = 2.5 * (noise() - 0.5), phase = noise() * 6.28;
            if (!inFront(y - 3) || !inFront(y + 3))
                continue;
            painter_.setPen(QPen(QColor(0x7E, 0x58, 0x34, int(14 + 44 * shade)), width));
            QPolygonF line;
            for (double x = -900; x <= 1200; x += 60)
                line << camera_.project({x, y + wobble * std::sin(x / 170.0 + phase), 0});
            painter_.drawPolyline(line);
        }
        painter_.setPen(QPen(QColor(0x5E, 0x40, 0x24, 110), 3.0));
        for (double y = -610; y < 1100; y += 140)
            if (inFront(y))
                painter_.drawLine(camera_.project({-900, y, 0}), camera_.project({1200, y, 0}));
        painter_.setPen(Qt::NoPen);
    }

    // A soft shadow of something `height` tall standing on `foot` (convex),
    // thrown away from a lamp up to the left behind the camera; `darkness`
    // (0 to 1) where it is deepest.
    void shadow(const std::vector<Vec2>& foot, double height, double darkness = 0.36)
    {
        const Vec2 thrown{0.42 * height + 1.5, -0.30 * height - 1.0};
        std::vector<Vec2> points = foot;
        for (const Vec2& p : foot)
            points.push_back(p + thrown);
        const std::vector<Vec2> hull = convexHull(points);
        const double soft = 1.2 + 0.10 * height;
        const int layers = 24;
        const QColor layer(30, 20, 10, std::max(1, int(std::lround(255 * (1 - std::pow(1 - darkness, 1.0 / layers))))));
        for (int i = 0; i < layers; ++i) {
            const double a = 2 * kStorePi * i / 8, r = soft * (i / 8 + 0.5) / 3;
            std::vector<Vec2> moved;
            for (const Vec2& p : hull)
                moved.push_back({p.x + r * std::cos(a), p.y + r * std::sin(a)});
            fill(moved, 0, layer);
        }
    }

    // A sheet lying flat (paper, a card).
    void sheet(const std::vector<Vec2>& corners, const QColor& color)
    {
        shadow(corners, 0.4, 0.22);
        fill(corners, 0, color);
    }

    // Something with upright sides standing on `foot` (convex, going round
    // clockwise as seen from above with y towards the viewer): the sides
    // the camera sees, then the top.
    void solid(const std::vector<Vec2>& foot, double height, const QColor& color)
    {
        shadow(foot, height);
        const std::size_t n = foot.size();
        for (std::size_t i = 0; i < n; ++i) {
            const Vec2 a = foot[i], b = foot[(i + 1) % n];
            const Vec2 along = b - a;
            const Vec2 outward{along.y, -along.x}; // clockwise with y down: to the left of the way round
            const Vec2 middle = (a + b) * 0.5;
            if (outward.dot(Vec2{camera_.at.x, camera_.at.y} - middle) <= 0)
                continue;
            // Lit from the upper left; the side towards the viewer is the darkest.
            const double length = std::max(1e-9, outward.length());
            const double lit = 0.5 + 0.5 * ((-0.55 * outward.x - 0.83 * outward.y) / length);
            const QColor side = color.darker(int(150 - 34 * lit));
            QPolygonF face;
            face << camera_.project({a.x, a.y, 0}) << camera_.project({b.x, b.y, 0}) << camera_.project({b.x, b.y, height})
                 << camera_.project({a.x, a.y, height});
            painter_.setBrush(side);
            painter_.setPen(QPen(side, 1.0)); // no hairline gaps between faces
            painter_.drawPolygon(face);
        }
        const QPolygonF top = outline(foot, height);
        QLinearGradient sheen(top.boundingRect().topLeft(), top.boundingRect().bottomRight());
        sheen.setColorAt(0, color.lighter(108));
        sheen.setColorAt(1, color.darker(104));
        painter_.setPen(QPen(color.darker(112), 1.5));
        painter_.setBrush(sheen);
        painter_.drawPolygon(top);
        painter_.setPen(Qt::NoPen);
    }

    // A round hole in a top `top` above the table: its wall, and its
    // floor (or what lies under it) at `floor`.
    void hole(Vec2 center, double radius, double top, double floor, const QColor& wall, const QColor& under)
    {
        QPainterPath rim;
        rim.addPolygon(outline(circle(center, radius), top));
        rim.closeSubpath();
        painter_.save();
        painter_.setClipPath(rim);
        painter_.fillPath(rim, wall);
        painter_.setBrush(under);
        painter_.drawPolygon(outline(circle(center, radius), floor));
        painter_.restore();
    }

    // A ring lying flat (a washer).
    void ring(Vec2 center, double outer, double inner, const QColor& color)
    {
        shadow(circle(center, outer, 24), 1.5, 0.3);
        QPainterPath path;
        path.addPolygon(outline(circle(center, outer), 1.5));
        path.closeSubpath();
        path.addPolygon(outline(circle(center, inner), 1.5));
        path.closeSubpath();
        path.setFillRule(Qt::OddEvenFill);
        QRadialGradient metal(camera_.project({center.x - outer * 0.4, center.y - outer * 0.4, 1.5}), outer * 9);
        metal.setColorAt(0, color.lighter(125));
        metal.setColorAt(1, color.darker(115));
        painter_.fillPath(path, metal);
    }

    // The pips of a playing card whose corner (x, y) is at `at`, lying long
    // side across (as the acceptance run's photo has it).
    void pips(Vec2 at, double width, double height)
    {
        const QColor red(0xC8, 0x2A, 0x2A);
        const auto diamond = [&](Vec2 c, double size) {
            fill({{c.x, c.y - size}, {c.x + size * 0.7, c.y}, {c.x, c.y + size}, {c.x - size * 0.7, c.y}}, 0, red);
        };
        diamond({at.x + 8, at.y + 9}, 4.0);
        diamond({at.x + width / 2, at.y + height / 2}, 9.0);
        diamond({at.x + width - 8, at.y + height - 9}, 4.0);
    }

    bool save(const QString& file)
    {
        // Darker towards the corners, as a phone's lens leaves it.
        QRadialGradient vignette(image_.width() / 2.0, image_.height() / 2.0, std::hypot(image_.width(), image_.height()) / 2.0);
        vignette.setColorAt(0.55, QColor(0, 0, 0, 0));
        vignette.setColorAt(1.0, QColor(0, 0, 0, 46));
        painter_.fillRect(image_.rect(), vignette);
        painter_.end();
        return image_.save(file, "JPG", 93);
    }

    static std::vector<Vec2> rectangle(double x0, double y0, double x1, double y1)
    {
        return {{x0, y0}, {x1, y0}, {x1, y1}, {x0, y1}};
    }
    static std::vector<Vec2> circle(Vec2 center, double radius, int n = 72)
    {
        std::vector<Vec2> points;
        for (int i = 0; i < n; ++i) {
            const double a = 2 * kStorePi * i / n;
            points.push_back({center.x + radius * std::cos(a), center.y + radius * std::sin(a)});
        }
        return points;
    }
    // A rectangle with rounded corners, going round clockwise (y down).
    static std::vector<Vec2> rounded(double x0, double y0, double x1, double y1, double r, int steps = 8)
    {
        std::vector<Vec2> points;
        const Vec2 centers[4] = {{x1 - r, y0 + r}, {x1 - r, y1 - r}, {x0 + r, y1 - r}, {x0 + r, y0 + r}};
        for (int corner = 0; corner < 4; ++corner)
            for (int i = 0; i <= steps; ++i) {
                const double a = -kStorePi / 2 + (corner + double(i) / steps) * kStorePi / 2;
                points.push_back({centers[corner].x + r * std::cos(a), centers[corner].y + r * std::sin(a)});
            }
        return points;
    }

private:
    static std::vector<Vec2> convexHull(std::vector<Vec2> points)
    {
        std::sort(points.begin(), points.end(), [](Vec2 a, Vec2 b) { return a.x < b.x || (a.x == b.x && a.y < b.y); });
        const auto turn = [](Vec2 o, Vec2 a, Vec2 b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); };
        std::vector<Vec2> hull(2 * points.size());
        std::size_t k = 0;
        for (std::size_t i = 0; i < points.size(); ++i) {
            while (k >= 2 && turn(hull[k - 2], hull[k - 1], points[i]) <= 0)
                --k;
            hull[k++] = points[i];
        }
        for (std::size_t i = points.size() - 1, lower = k + 1; i-- > 0;) {
            while (k >= lower && turn(hull[k - 2], hull[k - 1], points[i]) <= 0)
                --k;
            hull[k++] = points[i];
        }
        hull.resize(k > 1 ? k - 1 : k);
        return hull;
    }

    QImage image_;
    QPainter painter_;
    TableCamera camera_;
};

// An item of the window by its objectName (through the visual tree, which
// also reaches what a Loader or a Repeater made).
QQuickItem* findIn(QQuickItem* item, const QString& name)
{
    if (!item)
        return nullptr;
    if (item->objectName() == name)
        return item;
    for (QQuickItem* child : item->childItems())
        if (QQuickItem* found = findIn(child, name))
            return found;
    return nullptr;
}

QQuickWindow* appWindow()
{
    for (QWindow* w : QGuiApplication::topLevelWindows())
        if (auto* quick = qobject_cast<QQuickWindow*>(w))
            return quick;
    return nullptr;
}

QQuickItem* windowItem(const QString& name)
{
    QQuickWindow* window = appWindow();
    QQuickItem* item = window ? findIn(window->contentItem(), name) : nullptr;
    if (!item)
        OS_LOG(Warning, App) << "store scene: no item " << name.toStdString();
    return item;
}

// Measure open on `instrument`, the screen's scale that of the device the
// window stands for (the table of iPhones and iPads, as on the device once
// it was checked with a card), with a few measurements kept.
QQuickItem* openMeasure(ui::AppController& app, const QString& instrument, std::initializer_list<const char*> kept)
{
    ui::MeasureController& m = *app.measure();
    QQuickItem* screen = windowItem(QStringLiteral("measureScreen"));
    QQuickWindow* window = appWindow();
    if (!screen || !window)
        return nullptr;
    // The instruments an iPhone or an iPad offers (both have ARKit, a
    // computer has not): Ruler, Level, Photo, Camera.
    ui::MeasureDevices devices = ui::platformMeasureDevices();
    devices.arCapabilities = [] { return ui::ArCapabilities{true, false}; };
    devices.startAr = [](QWindow*, ui::ArMode, const QString&, std::function<void(const ui::ArResult&)>) {};
    m.setDevices(std::move(devices));
    QMetaObject::invokeMethod(screen, "open");
    QMetaObject::invokeMethod(screen, "select", Q_ARG(QVariant, instrument));
    measure::ScreenDescription device;
    device.widthPt = window->width();
    device.heightPt = window->height();
    device.devicePixelRatio = window->effectiveDevicePixelRatio();
    device.kind = std::min(device.widthPt, device.heightPt) < 600 ? measure::DeviceKind::Phone : measure::DeviceKind::Tablet;
    const measure::ScaleEstimate scale = measure::estimateScale(device);
    if (scale.source != measure::ScaleEstimate::Source::DeviceTable || !m.calibrate(scale.pointsPerMm * 100.0, 100.0))
        OS_LOG(Warning, App) << "store scene: no scale for a screen of " << device.widthPt << " x " << device.heightPt << " points";
    for (const QVariant& entry : m.measurements())
        m.removeMeasurement(entry.toMap().value(QStringLiteral("id")).toString());
    struct Kept {
        const char* name;
        const char* quantity;
        double value;
        const char* source;
    };
    static const Kept all[] = {
        {"Shelf depth", "length", 182.5, "Camera"}, {"Bracket", "length", 42.5, "Ruler"}, {"Corner", "angle", 92.5, "Level"},
        {"Plate", "length", 120.0, "Photo"},        {"Washer", "length", 30.0, "Photo"},  {"Block height", "length", 45.0, "Photo"},
        {"Block length", "length", 110.0, "Photo"},
    };
    for (const char* name : kept)
        for (const Kept& k : all)
            if (qstrcmp(name, k.name) == 0
                && m.addMeasurement(QString::fromLatin1(k.quantity), k.value, QString::fromLatin1(k.source), QString::fromLatin1(k.name))
                       .isEmpty())
                OS_LOG(Warning, App) << "store scene: could not keep " << k.name;
    return screen;
}

// Photo given the drawn photo `file`, its reference's corners in it
// (clockwise from the top left, the long side first) and its lens,
// straightened. Returns the Photo screen (null when something failed).
QQuickItem* straightenPhoto(ui::AppController& app, const QString& file, const QString& reference, const std::array<QPointF, 4>& corners,
                            double focal35mm)
{
    ui::MeasureController& m = *app.measure();
    QQuickItem* photo = windowItem(QStringLiteral("measurePhoto"));
    if (!photo)
        return nullptr;
    QMetaObject::invokeMethod(photo, "resetForTest");
    m.clearPhotoViews();
    m.clearPhoto();
    m.loadPhoto(QUrl::fromLocalFile(file), focal35mm);
    bool ok = m.waitForPhoto(30000) && !m.photoUrl().isEmpty() && m.setReference(reference);
    for (int i = 0; ok && i < 4; ++i)
        m.setCorner(i, corners[std::size_t(i)].x(), corners[std::size_t(i)].y());
    ok = ok && m.straighten() && m.waitForPhoto(30000) && !m.straightUrl().isEmpty() && m.straightMmPerPixel() > 0;
    if (!ok) {
        OS_LOG(Warning, App) << "store scene: the photo was not straightened (" << m.photoError().toStdString() << ")";
        return nullptr;
    }
    return photo;
}

// A tap on the straightened photo where the table's point `mm` shows.
void tapPhoto(ui::AppController& app, QQuickItem* photo, Vec2 mm)
{
    const ui::MeasureController& m = *app.measure();
    const QPointF pixel((mm.x - m.straightOriginMm().x()) / m.straightMmPerPixel(), (mm.y - m.straightOriginMm().y()) / m.straightMmPerPixel());
    QMetaObject::invokeMethod(photo, "addPoint", Q_ARG(QVariant, QVariant::fromValue(pixel)));
}

// The straightened photo zoomed (as with two fingers) so that the table
// from `from` to `to` (mm) fills the view.
void zoomPhoto(ui::AppController& app, Vec2 from, Vec2 to)
{
    const ui::MeasureController& m = *app.measure();
    QQuickItem* view = windowItem(QStringLiteral("photoStraightView"));
    if (!view)
        return;
    if (view->width() <= 0 || view->height() <= 0) {
        OS_LOG(Warning, App) << "store scene: the straightened photo's view has no size yet";
        return;
    }
    const double mmpp = m.straightMmPerPixel();
    const QPointF a((from.x - m.straightOriginMm().x()) / mmpp, (from.y - m.straightOriginMm().y()) / mmpp);
    const QPointF b((to.x - m.straightOriginMm().x()) / mmpp, (to.y - m.straightOriginMm().y()) / mmpp);
    const double baseFit = view->property("baseFit").toDouble();
    if (baseFit <= 0)
        return;
    const double zoom = std::min(view->width() / (std::abs(b.x() - a.x()) * baseFit), view->height() / (std::abs(b.y() - a.y()) * baseFit));
    QMetaObject::invokeMethod(view, "zoomAt", Q_ARG(QVariant, zoom), Q_ARG(QVariant, QVariant::fromValue(QPointF(view->width() / 2, view->height() / 2))),
                              Q_ARG(QVariant, QVariant::fromValue((a + b) / 2)));
}

// The layout settled (rows that came with the dimensions) and the photo
// drawn, then the view on the table from `from` to `to`; the message a
// measurement left ("Part height ...", gone after two seconds) is not part
// of the scene.
void showPhoto(ui::AppController& app, Vec2 from, Vec2 to)
{
    QElapsedTimer timer;
    timer.start();
    while (timer.elapsed() < 300) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
        QThread::msleep(5);
    }
    zoomPhoto(app, from, to);
    if (QQuickItem* toast = windowItem(QStringLiteral("measureToast")))
        toast->setVisible(false);
}

QString photoFile(const QString& dataDir, const char* name)
{
    const QString dir = dataDir.isEmpty() ? QDir::tempPath() : dataDir;
    QDir().mkpath(dir);
    return dir + QLatin1Char('/') + QString::fromLatin1(name);
}

constexpr int kPhotoWidth = 3200, kPhotoHeight = 2400;
constexpr double kPhotoLens35mm = 24.0; // an iPhone's main camera

// The Ruler: a length between the jaws, read off the scale at true size
// (a bracket's 42.5 mm on a phone; an iPad's long side takes the shelf's
// 182.5 mm).
void measureWithRuler(ui::AppController& app)
{
    const QQuickWindow* window = appWindow();
    const bool tablet = window && std::min(window->width(), window->height()) >= 600;
    if (!(tablet ? openMeasure(app, QStringLiteral("ruler"), {"Corner", "Bracket", "Shelf depth"})
                 : openMeasure(app, QStringLiteral("ruler"), {"Shelf depth", "Corner", "Bracket"})))
        return;
    if (QQuickItem* ruler = windowItem(QStringLiteral("measureRuler"))) {
        ruler->setProperty("mode", QStringLiteral("length"));
        ruler->setProperty("jawA", 0.0);
        ruler->setProperty("jawB", tablet ? 182.5 : 42.5);
    }
}

// Photo: a printed plate and a washer beside a playing card; the plate's
// length along its near edge on the table, the washer's diameter.
void measurePlatePhoto(ui::AppController& app, const QString& dataDir)
{
    if (!openMeasure(app, QStringLiteral("photo"), {"Washer", "Plate"}))
        return;
    const measure::Reference card = measure::cardReference();
    const double cardW = card.widthMm, cardH = card.heightMm;
    const double focal = measure::focalPxFrom35mm(kPhotoLens35mm, kPhotoWidth, kPhotoHeight);
    // The card's top left corner is the table's origin.
    const TableCamera camera = TableCamera::looking({66, 238, 330}, {70, 64, 0}, focal, kPhotoWidth, kPhotoHeight);
    TablePhoto picture(kPhotoWidth, kPhotoHeight, camera);
    picture.table();
    picture.sheet(TablePhoto::rounded(0, 0, cardW, cardH, 3.2), QColor(0xFA, 0xFB, 0xFD));
    picture.pips({0, 0}, cardW, cardH);
    // The plate: 120 x 36 mm, 4 mm thick, two 8 mm holes.
    const double px0 = 24, py0 = 78, px1 = 144, py1 = 114, thick = 4;
    const QColor teal(0x2F, 0x9C, 0x8E);
    picture.solid(TablePhoto::rounded(px0, py0, px1, py1, 4), thick, teal);
    for (const double x : {px0 + 14, px1 - 14})
        picture.hole({x, (py0 + py1) / 2}, 4, thick, 0, teal.darker(165), QColor(0x8A, 0x68, 0x44));
    // The washer: 30 mm across.
    const Vec2 washer{134, 32};
    picture.ring(washer, 15, 7.5, QColor(0xA4, 0xAB, 0xB4));
    const QString file = photoFile(dataDir, "store-plate.jpg");
    if (!picture.save(file)) {
        OS_LOG(Warning, App) << "store scene: could not write " << file.toStdString();
        return;
    }
    const std::array<QPointF, 4> corners{camera.project({0, 0, 0}), camera.project({cardW, 0, 0}), camera.project({cardW, cardH, 0}),
                                         camera.project({0, cardH, 0})};
    QQuickItem* photo = straightenPhoto(app, file, QStringLiteral("card"), corners, kPhotoLens35mm);
    if (!photo)
        return;
    photo->setProperty("mode", QStringLiteral("distance"));
    tapPhoto(app, photo, {px0, py1}); // the near edge where it meets the table (its corners are rounded: the edge's line)
    tapPhoto(app, photo, {px1, py1});
    photo->setProperty("mode", QStringLiteral("circle"));
    for (const double degrees : {200.0, 320.0, 80.0})
        tapPhoto(app, photo, {washer.x + 15 * std::cos(degrees * kStorePi / 180), washer.y + 15 * std::sin(degrees * kStorePi / 180)});
    QMetaObject::invokeMethod(photo, "select", Q_ARG(QVariant, 0)); // the length is the one read out
    showPhoto(app, {-30, -22}, {172, 144});
}

// Photo: a block standing on a sheet of Letter paper. Height, from where an
// upright edge meets the paper to its top, becomes the Part height, and the
// length along the top then reads true.
void measureBlockPhoto(ui::AppController& app, const QString& dataDir)
{
    if (!openMeasure(app, QStringLiteral("photo"), {"Block length", "Block height"}))
        return;
    const measure::Reference paper = measure::letterReference();
    const double paperW = paper.widthMm, paperH = paper.heightMm;
    const double focal = measure::focalPxFrom35mm(kPhotoLens35mm, kPhotoWidth, kPhotoHeight);
    // The paper's top left corner is the table's origin; the phone held in
    // front of it, about 34 cm up.
    const TableCamera camera = TableCamera::looking({paperW / 2 + 6, paperH + 78, 340}, {paperW / 2, paperH / 2 - 6, 0}, focal, kPhotoWidth,
                                                    kPhotoHeight);
    TablePhoto picture(kPhotoWidth, kPhotoHeight, camera);
    picture.table();
    picture.sheet(TablePhoto::rectangle(0, 0, paperW, paperH), QColor(0xF7, 0xF8, 0xFA));
    // The block: 110 x 70 mm, 45 mm tall, two pockets in its top.
    const double bx0 = 85, by0 = 68, bx1 = 195, by1 = 138, tall = 45;
    const QColor orange(0xF2, 0x8C, 0x28);
    picture.solid(TablePhoto::rectangle(bx0, by0, bx1, by1), tall, orange);
    for (const double x : {bx0 + 28, bx1 - 28})
        picture.hole({x, (by0 + by1) / 2}, 10, tall, tall - 8, orange.darker(170), orange.darker(128));
    const QString file = photoFile(dataDir, "store-block.jpg");
    if (!picture.save(file)) {
        OS_LOG(Warning, App) << "store scene: could not write " << file.toStdString();
        return;
    }
    const std::array<QPointF, 4> corners{camera.project({0, 0, 0}), camera.project({paperW, 0, 0}), camera.project({paperW, paperH, 0}),
                                         camera.project({0, paperH, 0})};
    QQuickItem* photo = straightenPhoto(app, file, QStringLiteral("letter"), corners, kPhotoLens35mm);
    if (!photo)
        return;
    ui::MeasureController& m = *app.measure();
    if (std::abs(m.cameraHeightMm() - camera.at.z) > 1.0)
        OS_LOG(Warning, App) << "store scene: the camera's height came out as " << m.cameraHeightMm() << " mm, not " << camera.at.z;
    // The length along the top's far edge first, then the height at the
    // near left corner: Part height takes it, and the length reads true.
    photo->setProperty("mode", QStringLiteral("distance"));
    tapPhoto(app, photo, camera.seenOnTable({bx0, by0, tall}));
    tapPhoto(app, photo, camera.seenOnTable({bx1, by0, tall}));
    photo->setProperty("mode", QStringLiteral("height"));
    tapPhoto(app, photo, {bx0, by1});
    tapPhoto(app, photo, camera.seenOnTable({bx0, by1, tall}));
    if (std::abs(m.edgeHeightMm() - tall) > 0.2)
        OS_LOG(Warning, App) << "store scene: the block's height came out as " << m.edgeHeightMm() << " mm, not " << tall;
    showPhoto(app, {-8, -12}, {paperW + 8, paperH + 12});
}

} // namespace

QStringList storeSceneNames()
{
    return {QStringLiteral("store-enclosure"),     QStringLiteral("store-text"),          QStringLiteral("store-planes"),
            QStringLiteral("store-sketch"),        QStringLiteral("store-history"),       QStringLiteral("store-home"),
            QStringLiteral("store-iap"),           QStringLiteral("store-measure-ruler"), QStringLiteral("store-measure-photo"),
            QStringLiteral("store-measure-height")};
}

bool isStoreScene(const QString& name)
{
    return storeSceneNames().contains(name);
}

bool runStoreScene(ui::AppController& app, const QString& name, const QString& dataDir)
{
    if (!isStoreScene(name))
        return false;
    Builder b(app);
    b.ix().fitAll(false);
    if (name == QLatin1String("store-enclosure")) {
        buildEnclosure(b);
        typeHoleDiameter(b);
    } else if (name == QLatin1String("store-text")) {
        buildTag(b);
        editTagText(b, true);
        b.look(-35, 50);
        b.frameForScreen();
    } else if (name == QLatin1String("store-planes")) {
        buildPlate(b);
        placePlanes(b, true);
        b.look(-40, 28);
        b.frameForScreen({0, 0, 0}, {50, 50, 31}, 0.95);
    } else if (name == QLatin1String("store-sketch")) {
        drawPlateSketch(b);
    } else if (name == QLatin1String("store-history")) {
        buildEnclosure(b);
        b.escape();
        b.look(135, 40); // from the back left: another side than the first picture
        if (b.portrait())
            b.frameForScreen(0.72, 0.19); // on a phone: below the open Model panel
        else
            b.frameForScreen();
    } else if (name == QLatin1String("store-home")) {
        // Saved oldest first: Home lists the newest first.
        buildCup(b);
        saveAs(app, QStringLiteral("Pen cup"), dataDir);
        buildSpacer(b);
        saveAs(app, QStringLiteral("Spacer M8"), dataDir);
        buildPlate(b);
        placePlanes(b, false);
        saveAs(app, QStringLiteral("Flange plate"), dataDir);
        drawPlateSketch(b);
        b.ix().finishSketch();
        b.ix().setStandardView(StandardView::Isometric, false);
        b.ix().fitAll(false);
        b.frameForScreen({0, 0, 0}, {80, 50, 0});
        b.click({20, 25, 0}); // the plate around the holes, extruded 4 mm
        b.apply("4");
        b.escape();
        saveAs(app, QStringLiteral("Mounting plate"), dataDir);
        buildTag(b);
        editTagText(b, false);
        saveAs(app, QStringLiteral("Key tag"), dataDir);
        buildEnclosure(b);
        b.escape();
        saveAs(app, QStringLiteral("Project box"), dataDir);
        app.setHomeVisible(true);
    } else if (name == QLatin1String("store-iap")) {
        // The purchase sheet for App Review: the free version's one project
        // on Home, and New project tapped (as Home's button does).
        buildEnclosure(b);
        b.escape();
        saveAs(app, QStringLiteral("Project box"), dataDir);
        app.setStore(std::make_shared<SampleStore>());
        app.setHomeVisible(true);
        if (app.gateProject(QStringLiteral("new"))) // no app folder (--app-folder): nothing limits
            app.offerUnlock();
        if (!app.purchaseVisible() || app.purchasePrice().isEmpty())
            OS_LOG(Warning, App) << "store scene: the purchase sheet did not open with its price";
    } else if (name == QLatin1String("store-measure-ruler")) {
        measureWithRuler(app);
    } else if (name == QLatin1String("store-measure-photo")) {
        measurePlatePhoto(app, dataDir);
    } else if (name == QLatin1String("store-measure-height")) {
        measureBlockPhoto(app, dataDir);
    }
    (void)b.ix().waitForPreview();
    return true;
}

QString storeSceneOpenStep(ui::AppController& app, const QString& name)
{
    if (name != QLatin1String("store-history") || app.document().bodies().empty())
        return {};
    // The rounded corners: their radius can be changed right there.
    for (const auto& feature : app.document().bodies().front()->features())
        if (feature->kind() == doc::FeatureKind::Fillet)
            return QString::fromStdString(feature->id().toString());
    return {};
}

} // namespace os::app
