// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

// The measuring tools' math (src/measure, docs/MEASURE.md): the screen's
// true scale, a photo straightened onto a known rectangle, a traced stroke
// fitted to lines, arcs and circles, the fold's angle and caliper, the level,
// outlines, and the list of measurements.

#include "measure/Fold.h"
#include "measure/Homography.h"
#include "measure/Level.h"
#include "measure/Measurement.h"
#include "measure/ObjectOutline.h"
#include "measure/Outline.h"
#include "measure/OutlineProfile.h"
#include "measure/OutlineSynthetic.h"
#include "measure/ScreenScale.h"
#include "measure/StrokeFit.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <optional>
#include <string>
#include <random>

using namespace os;
using namespace os::measure;

namespace {

constexpr double kDeg = kPi / 180.0;

// A pinhole camera looking at the ground plane (z = 0, mm) from `eye`
// toward `target`: the image of a ground point in pixels.
struct TestCamera {
    Vec3 eye{0, -300, 400};
    Vec3 target{40, 30, 0};
    double focalPx = 3000;
    Vec2 principal{2016, 1512};

    Vec2 project(Vec2 ground) const
    {
        const Vec3 f = (target - eye).normalized();
        const Vec3 r = f.cross(Vec3{0, 0, 1}).normalized();
        const Vec3 u = r.cross(f);
        const Vec3 d = Vec3{ground.x, ground.y, 0} - eye;
        const double z = d.dot(f);
        return {principal.x + focalPx * d.dot(r) / z, principal.y - focalPx * d.dot(u) / z};
    }
};

} // namespace

// ---------------------------------------------------------------- screen scale

TEST(ScreenScale, KnownDevices)
{
    const ScaleEstimate phone = estimateScale({402, 874, 3.0, DeviceKind::Phone});
    EXPECT_EQ(phone.source, ScaleEstimate::Source::DeviceTable);
    EXPECT_NEAR(phone.pointsPerMm * 25.4, 460.0 / 3.0, 1e-9); // iPhone 16 Pro

    const ScaleEstimate inner = estimateScale({951, 669, 3.0, DeviceKind::Phone});
    EXPECT_NE(inner.note.find("inner"), std::string::npos);
    EXPECT_NEAR(inner.pointsPerMm, 458.0 / 3.0 / 25.4, 1e-9);
    const ScaleEstimate outer = estimateScale({678, 466, 3.0, DeviceKind::Phone}); // turned
    EXPECT_NE(outer.note.find("outer"), std::string::npos);

    EXPECT_NEAR(estimateScale({820, 1180, 2.0, DeviceKind::Tablet}).pointsPerMm * 25.4, 132.0, 1e-9); // iPad Air
    EXPECT_NEAR(estimateScale({744, 1133, 2.0, DeviceKind::Tablet}).pointsPerMm * 25.4, 163.0, 1e-9); // iPad mini
}

TEST(ScreenScale, DesktopUsesTheMonitorsSizeWhenBelievable)
{
    // A 27-inch 2560 x 1440 monitor at 150 %: 1707 x 960 logical px, 597 x 336 mm.
    const ScaleEstimate s = estimateScale({1707, 960, 1.5, DeviceKind::Desktop, 597, 336});
    EXPECT_EQ(s.source, ScaleEstimate::Source::System);
    EXPECT_NEAR(s.pointsPerMm, 1707.0 / 597.0, 1e-9);
    // A projector reporting 0 x 0, or nonsense: the 96 dpi guess.
    EXPECT_EQ(estimateScale({1920, 1080, 1.0, DeviceKind::Desktop, 0, 0}).source, ScaleEstimate::Source::Fallback);
    EXPECT_EQ(estimateScale({1920, 1080, 1.0, DeviceKind::Desktop, 16, 9}).source, ScaleEstimate::Source::Fallback);
}

TEST(ScreenScale, KeysAndCalibration)
{
    EXPECT_EQ(screenKey({951, 669, 3.0, DeviceKind::Phone}), "951x669@3");
    EXPECT_EQ(screenKey({669, 951, 3.0, DeviceKind::Phone}), "951x669@3"); // turned: same screen
    EXPECT_EQ(screenKey({1707.4, 960, 1.5, DeviceKind::Desktop}), "1707x960@1.5");
    // A playing card's long side matched 534 points.
    const double ppm = pointsPerMmFromSpan(534.0, kPlayingCard.longMm);
    EXPECT_NEAR(ppm, 534.0 / 88.9, 1e-12);
    EXPECT_TRUE(plausiblePointsPerMm(ppm));
    EXPECT_FALSE(plausiblePointsPerMm(pointsPerMmFromSpan(30, kPlayingCard.longMm))); // a card 30 points wide
    EXPECT_EQ(pointsPerMmFromSpan(-1, 85.6), 0.0);
    EXPECT_FALSE(plausiblePointsPerMm(0));
}

// ---------------------------------------------------------------- homography

TEST(Homography, MapsTheFourPointsAndInverts)
{
    const std::array<Vec2, 4> from{Vec2{100, 120}, Vec2{900, 80}, Vec2{1000, 700}, Vec2{60, 650}};
    const std::array<Vec2, 4> to{Vec2{0, 0}, Vec2{85.6, 0}, Vec2{85.6, 53.98}, Vec2{0, 53.98}};
    const auto h = Homography::fromQuads(from, to);
    ASSERT_TRUE(h);
    for (int i = 0; i < 4; ++i) {
        EXPECT_NEAR(h->map(from[i]).x, to[i].x, 1e-9);
        EXPECT_NEAR(h->map(from[i]).y, to[i].y, 1e-9);
    }
    const auto inv = h->inverse();
    ASSERT_TRUE(inv);
    const Vec2 back = inv->map(h->map({432, 321}));
    EXPECT_NEAR(back.x, 432, 1e-7);
    EXPECT_NEAR(back.y, 321, 1e-7);
    // Three in a line: no map.
    EXPECT_FALSE(Homography::fromQuads({Vec2{0, 0}, Vec2{1, 1}, Vec2{2, 2}, Vec2{0, 5}}, to));
}

TEST(Homography, CardInATiltedPhotoMeasuresThingsBesideIt)
{
    const TestCamera cam;
    // A card lying on the table at (0,0)..(85.6, 53.98), photographed at a slant.
    const std::array<Vec2, 4> card{cam.project({0, 0}), cam.project({85.6, 0}), cam.project({85.6, 53.98}),
                                   cam.project({0, 53.98})};
    const auto r = PlaneRectifier::create(card, *rectangleReference(85.6, 53.98));
    ASSERT_TRUE(r);
    // A 120 mm pencil lying beside it, diagonally.
    const Vec2 a = cam.project({100, 10}), b = cam.project({100 + 120 * std::cos(0.5), 10 + 120 * std::sin(0.5)});
    EXPECT_NEAR(r->distanceMm(a, b), 120.0, 1e-6);
    // A 50 x 30 mm label's area.
    const std::vector<Vec2> label{cam.project({-70, 0}), cam.project({-20, 0}), cam.project({-20, 30}), cam.project({-70, 30})};
    EXPECT_NEAR(r->areaMm2(label), 1500.0, 1e-5);
    EXPECT_NEAR(r->referenceWidthMm(), 85.6, 1e-12);
    EXPECT_TRUE(r->onPlane(cam.project({500, 500})));
    EXPECT_GT(r->mmPerImagePixelAtReference(), 0.0);
}

TEST(Homography, CornersFromAnyStartAndDirectionGiveTheSameMeasure)
{
    const TestCamera cam;
    std::array<Vec2, 4> card{cam.project({0, 0}), cam.project({85.6, 0}), cam.project({85.6, 53.98}), cam.project({0, 53.98})};
    const Vec2 a = cam.project({10, 70}), b = cam.project({70, 75});
    const double truth = (Vec2{10, 70} - Vec2{70, 75}).length();
    for (int start = 0; start < 4; ++start) {
        for (int dir : {1, -1}) {
            std::array<Vec2, 4> q{};
            for (int i = 0; i < 4; ++i)
                q[i] = card[(start + dir * i + 8) % 4];
            const auto r = PlaneRectifier::create(q, *rectangleReference(85.6, 53.98));
            ASSERT_TRUE(r) << start << " " << dir;
            EXPECT_NEAR(r->distanceMm(a, b), truth, 1e-6) << start << " " << dir;
            // Never mirrored: the plane's corners go round as the photo's do (y down).
            const auto& c = r->orderedCorners();
            double s = 0;
            for (int i = 0; i < 4; ++i)
                s += c[i].x * c[(i + 1) % 4].y - c[(i + 1) % 4].x * c[i].y;
            EXPECT_GT(s, 0) << start << " " << dir;
        }
    }
    // A bow tie (corners out of order) is refused.
    std::swap(card[1], card[2]);
    EXPECT_FALSE(PlaneRectifier::create(card, *rectangleReference(85.6, 53.98)));
}

TEST(Homography, ReferencesAndTheStraightenedView)
{
    // The card is a poker-size playing card.
    EXPECT_NEAR(cardReference().widthMm, 88.9, 1e-12);
    EXPECT_NEAR(cardReference().heightMm, 63.5, 1e-12);
    EXPECT_EQ(cardReference().name, "Playing card");
    EXPECT_NEAR(a4Reference().widthMm, 297.0, 1e-12);
    EXPECT_NEAR(letterReference().heightMm, 215.9, 1e-12);
    const auto rect = rectangleReference(40, 100);
    ASSERT_TRUE(rect);
    EXPECT_EQ(rect->widthMm, 100);
    EXPECT_EQ(rect->heightMm, 40);
    EXPECT_FALSE(rectangleReference(0, 10));

    const TestCamera cam;
    const std::array<Vec2, 4> card{cam.project({0, 0}), cam.project({85.6, 0}), cam.project({85.6, 53.98}),
                                   cam.project({0, 53.98})};
    const auto r = PlaneRectifier::create(card, *rectangleReference(85.6, 53.98));
    ASSERT_TRUE(r);
    const RectifiedView view = planRectifiedView(*r, 4032, 3024, 2000);
    EXPECT_LE(std::max(view.width, view.height), 2001);
    EXPECT_GE(view.mmPerPixel, r->mmPerImagePixelAtReference() - 1e-12);
    // The card is inside the view.
    EXPECT_LE(view.originMm.x, 0.0);
    EXPECT_LE(view.originMm.y, 0.0);
    EXPECT_GE(view.originMm.x + view.width * view.mmPerPixel, 85.6);
    // The view stops at 1.5 card sizes around the card even where the photo reaches further.
    EXPECT_GE(view.originMm.x, -1.5 * 85.6 - 1e-9);

    // Warping: a photo whose pixels encode their own coordinates; a view
    // pixel samples the photo where its surface point is.
    const int w = 4032, h = 3024;
    std::vector<std::uint8_t> photo(std::size_t(w) * h * 4);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            std::uint8_t* p = &photo[(std::size_t(y) * w + x) * 4];
            p[0] = std::uint8_t(x % 256);
            p[1] = std::uint8_t(y % 256);
            p[2] = 0;
            p[3] = 255;
        }
    RectifiedView small = view;
    small.width = 64;
    small.height = 48;
    std::vector<std::uint8_t> out(std::size_t(small.width) * small.height * 4);
    warpToView({w, h, w * 4, photo.data()}, *r, small, out.data(), small.width * 4);
    int opaque = 0;
    for (int y = 0; y < small.height; ++y)
        for (int x = 0; x < small.width; ++x) {
            const std::uint8_t* px = &out[(std::size_t(y) * small.width + x) * 4];
            if (px[3] == 0)
                continue;
            ++opaque;
            const Vec2 img = r->toImage(small.toPlane({x + 0.5, y + 0.5}));
            const int ix = int(std::floor(img.x));
            if (ix % 256 > 2 && ix % 256 < 253) { // away from the wrap of x % 256
                EXPECT_NEAR(px[0], img.x - 0.5 - 256 * std::floor((img.x - 0.5) / 256), 1.01) << x << "," << y;
            }
        }
    EXPECT_GT(opaque, 100);
}

// ---------------------------------------------------------------- stroke fitting

namespace {

std::vector<Vec2> wobble(std::vector<Vec2> pts, double amplitude, unsigned seed = 7)
{
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> d(-amplitude, amplitude);
    for (Vec2& p : pts)
        p = p + Vec2{d(rng), d(rng)};
    return pts;
}

std::vector<Vec2> along(Vec2 a, Vec2 b, int n)
{
    std::vector<Vec2> out;
    for (int i = 0; i < n; ++i)
        out.push_back(a + (b - a) * (double(i) / n));
    return out;
}

} // namespace

TEST(StrokeFit, CircleHelpers)
{
    const auto c = circleThrough({10, 0}, {0, 10}, {-10, 0});
    ASSERT_TRUE(c);
    EXPECT_NEAR(c->center.x, 0, 1e-12);
    EXPECT_NEAR(c->radius, 10, 1e-12);
    EXPECT_FALSE(circleThrough({0, 0}, {1, 1}, {2, 2}));
    std::vector<Vec2> arc;
    for (int i = 0; i <= 40; ++i)
        arc.push_back(Vec2{5, -3} + Vec2{std::cos(i * 2.0 * kDeg), std::sin(i * 2.0 * kDeg)} * 25.0); // an 80 degree arc
    const auto fit = fitCircle(arc);
    ASSERT_TRUE(fit);
    EXPECT_NEAR(fit->center.x, 5, 1e-6);
    EXPECT_NEAR(fit->center.y, -3, 1e-6);
    EXPECT_NEAR(fit->radius, 25, 1e-6);
    EXPECT_EQ(simplifyPolyline(along({0, 0}, {50, 0}, 30), 0.1).size(), 2u);
}

TEST(StrokeFit, ACoinTracedRoundIsOneCircle)
{
    std::vector<Vec2> pts;
    for (int i = 0; i <= 200; ++i) // a bit past full: hands overshoot
        pts.push_back(Vec2{12, 7} + Vec2{std::cos(i * 1.85 * kDeg), std::sin(i * 1.85 * kDeg)} * 11.6);
    const FittedStroke f = fitStroke(wobble(pts, 0.15), {});
    ASSERT_EQ(f.kind, FittedStroke::Kind::Circle);
    EXPECT_TRUE(f.closed);
    EXPECT_NEAR(f.circle.radius, 11.6, 0.1);
    EXPECT_NEAR(f.circle.center.x, 12, 0.1);
    EXPECT_LE(f.maxError, 0.5);
}

TEST(StrokeFit, ARectangleTracedIsFourLinesClosed)
{
    std::vector<Vec2> pts;
    for (auto [a, b] : {std::pair{Vec2{0, 0}, Vec2{60, 0}}, {Vec2{60, 0}, Vec2{60, 30}}, {Vec2{60, 30}, Vec2{0, 30}}, {Vec2{0, 30}, Vec2{0, 0}}}) {
        const auto side = along(a, b, 60);
        pts.insert(pts.end(), side.begin(), side.end());
    }
    pts.push_back({0.6, 0.4}); // ends near the start
    const FittedStroke f = fitStroke(wobble(pts, 0.12), {});
    ASSERT_EQ(f.kind, FittedStroke::Kind::Path);
    EXPECT_TRUE(f.closed);
    ASSERT_EQ(f.segments.size(), 4u);
    for (const FittedSegment& s : f.segments)
        EXPECT_FALSE(s.arc);
    EXPECT_NEAR(f.segments.back().end.x, f.segments.front().start.x, 1e-12);
    EXPECT_LE(f.maxError, 0.5 + 1e-9);
    double perimeter = 0;
    for (const FittedSegment& s : f.segments)
        perimeter += (s.end - s.start).length();
    EXPECT_NEAR(perimeter, 180.0, 2.0);
}

TEST(StrokeFit, ASlotTracedIsLinesAndArcs)
{
    // A 40 x 16 slot: two straight sides and two half-circle ends.
    std::vector<Vec2> pts = along({0, -8}, {40, -8}, 50);
    for (int i = 0; i <= 45; ++i)
        pts.push_back(Vec2{40, 0} + Vec2{std::sin(i * 4.0 * kDeg), -std::cos(i * 4.0 * kDeg)} * 8.0);
    const auto top = along({40, 8}, {0, 8}, 50);
    pts.insert(pts.end(), top.begin(), top.end());
    for (int i = 0; i <= 45; ++i)
        pts.push_back(Vec2{0, 0} + Vec2{-std::sin(i * 4.0 * kDeg), std::cos(i * 4.0 * kDeg)} * 8.0);
    const FittedStroke f = fitStroke(wobble(pts, 0.08), {0.4, 2.0});
    ASSERT_EQ(f.kind, FittedStroke::Kind::Path);
    EXPECT_TRUE(f.closed);
    int arcs = 0, lines = 0;
    for (const FittedSegment& s : f.segments) {
        if (s.arc) {
            ++arcs;
            EXPECT_NEAR(s.radius, 8.0, 0.4);
        } else {
            ++lines;
        }
    }
    EXPECT_EQ(arcs, 2);
    EXPECT_EQ(lines, 2);
    EXPECT_LE(f.maxError, 0.4 + 1e-9);
}

TEST(StrokeFit, AnOpenWiggleAndNothing)
{
    const FittedStroke line = fitStroke(wobble(along({0, 0}, {80, 20}, 100), 0.1), {});
    ASSERT_EQ(line.kind, FittedStroke::Kind::Path);
    EXPECT_FALSE(line.closed);
    ASSERT_EQ(line.segments.size(), 1u);
    EXPECT_FALSE(line.segments[0].arc);
    EXPECT_EQ(fitStroke({}, {}).kind, FittedStroke::Kind::Empty);
    EXPECT_EQ(fitStroke({{1, 1}, {1.1, 1}}, {}).kind, FittedStroke::Kind::Empty); // a dot
}

// ---------------------------------------------------------------- the fold

TEST(Fold, AnglesAndCaliper)
{
    const FoldAngles a = foldAngles(2.0 * kPi / 3.0);
    EXPECT_NEAR(a.angleDeg, 120.0, 1e-9);
    EXPECT_NEAR(a.bendDeg, 60.0, 1e-9);
    EXPECT_EQ(hingeDegrees(-0.1), 0.0);
    EXPECT_NEAR(caliperGapMm(kPi, 79.0), 158.0, 1e-9); // flat: both halves end to end
    EXPECT_NEAR(caliperGapMm(kPi / 3.0, 79.0), 79.0, 1e-9); // 60 degrees: an equilateral triangle
    // Calibrating with a card's long side pinched at 65.6 degrees.
    const auto arm = armFromKnownGap(65.6 * kDeg, kPlayingCard.longMm);
    ASSERT_TRUE(arm);
    EXPECT_NEAR(caliperGapMm(65.6 * kDeg, *arm), kPlayingCard.longMm, 1e-9);
    EXPECT_FALSE(armFromKnownGap(1.0 * kDeg, 10.0));
    EXPECT_NEAR(caliperMmPerDegree(0, 79.0), 79.0 * kDeg, 1e-12);
}

TEST(Fold, SteadyReadingHoldsOnceAndRearmsAfterAMove)
{
    SteadyReading s(0.4, 0.8, 0.1);
    double t = 0;
    SteadyReading::State st;
    // Moving: no hold.
    for (int i = 0; i < 20; ++i, t += 0.05)
        st = s.feed(90.0 + i * 2.0, t);
    EXPECT_FALSE(st.steady);
    EXPECT_FALSE(st.held);
    // Resting at 131.2 with tremor: held once.
    int holds = 0;
    for (int i = 0; i < 40; ++i, t += 0.05) {
        st = s.feed(131.2 + ((i % 2) ? 0.05 : -0.05), t);
        holds += st.newHold ? 1 : 0;
    }
    EXPECT_TRUE(st.steady);
    EXPECT_EQ(holds, 1);
    ASSERT_TRUE(st.held);
    EXPECT_NEAR(*st.held, 131.2, 0.2);
    // Lifted (a move) and set down at 45: a new hold.
    for (int i = 0; i < 10; ++i, t += 0.05)
        st = s.feed(131.2 - i * 9.0, t);
    holds = 0;
    for (int i = 0; i < 40; ++i, t += 0.05) {
        st = s.feed(45.0, t);
        holds += st.newHold ? 1 : 0;
    }
    EXPECT_EQ(holds, 1);
    EXPECT_NEAR(*st.held, 45.0, 0.05);
}

TEST(Fold, SteadyReadingSaysHowFarAHoldHasCome)
{
    SteadyReading s(0.4, 0.8, 0.1);
    double t = 0;
    SteadyReading::State st;
    for (int i = 0; i < 20; ++i, t += 0.05)
        st = s.feed(90.0 + i * 2.0, t);
    EXPECT_LT(st.progress, 0.15);
    EXPECT_TRUE(st.armed);
    // Still at 120: the bar fills (while the smoothed value still settles it
    // may step back by a sample, no more) and is full with the hold.
    double last = st.progress;
    bool rose = false;
    for (int i = 0; i < 40 && !st.held; ++i, t += 0.05) {
        st = s.feed(120.0, t);
        EXPECT_GE(st.progress, last - 0.07) << i;
        rose = rose || (st.progress > 0.3 && st.progress < 1.0);
        last = st.progress;
    }
    EXPECT_TRUE(rose);
    ASSERT_TRUE(st.held);
    EXPECT_EQ(st.progress, 1.0);
    EXPECT_FALSE(st.armed);
    // Measure again while it lies still: no hold at once, the whole wait again.
    s.clearHold();
    st = s.feed(120.0, t);
    t += 0.05;
    EXPECT_FALSE(st.held);
    EXPECT_LT(st.progress, 0.2);
    int feeds = 0;
    while (!st.held && feeds < 40) {
        st = s.feed(120.0, t);
        t += 0.05;
        ++feeds;
    }
    ASSERT_TRUE(st.held);
    EXPECT_GE(feeds * 0.05, 0.75);
    // A move away arms the next hold; the held value stays until then.
    for (int i = 0; i < 6; ++i, t += 0.05)
        st = s.feed(120.0 + i * 3.0, t);
    EXPECT_TRUE(st.armed);
    EXPECT_NEAR(*st.held, 120.0, 0.05);
}

// ---------------------------------------------------------------- the level

TEST(Level, LyingAndStanding)
{
    const Tilt flat = tiltFrom({0, 0, -1});
    EXPECT_TRUE(flat.lying);
    EXPECT_NEAR(flat.slopeDeg, 0, 1e-9);
    EXPECT_NEAR(flat.bubble.x, 0, 1e-9);
    // On a 5 degree slope falling to the right: the bubble drifts left.
    const Tilt slope = tiltFrom({std::sin(5 * kDeg), 0, -std::cos(5 * kDeg)});
    EXPECT_NEAR(slope.slopeDeg, 5, 1e-9);
    EXPECT_NEAR(slope.bubble.x, -0.5, 1e-9);
    // Standing on its bottom edge with the right end 12 degrees up.
    const Tilt edge = tiltFrom({-std::sin(12 * kDeg), std::cos(12 * kDeg), 0});
    EXPECT_FALSE(edge.lying);
    EXPECT_NEAR(edge.edgeDeg, 12, 1e-9);
    EXPECT_NEAR(relativeEdgeAngle(10, 350), 20, 1e-9);
    EXPECT_NEAR(relativeEdgeAngle(-170, 170), 20, 1e-9);
}

TEST(Level, AngleBetweenTwoRestingPositions)
{
    EXPECT_NEAR(angleBetween({0, 0, -1}, {0, std::sin(30 * kDeg), -std::cos(30 * kDeg)}), 30.0, 1e-9);
    EXPECT_NEAR(angleBetween({0, 0, -1}, {0, 0, -1}), 0.0, 1e-9);
    EXPECT_NEAR(angleBetween({0, 1, 0}, {0, 0, -1}), 90.0, 1e-9);
}

namespace {
// A sensor that reads `offset` (degrees, about each axis) off the truth:
// true gravity turned by a small rotation, as a mounting error would.
Gravity misread(const Gravity& truth, Vec2 offsetDeg)
{
    const double ax = offsetDeg.x * kDeg, ay = offsetDeg.y * kDeg;
    // About the y axis (moves x), then about the x axis (moves y).
    const double x1 = truth.x * std::cos(ax) - truth.z * std::sin(ax);
    const double z1 = truth.x * std::sin(ax) + truth.z * std::cos(ax);
    const double y2 = truth.y * std::cos(ay) - z1 * std::sin(ay);
    const double z2 = truth.y * std::sin(ay) + z1 * std::cos(ay);
    return {x1, y2, z2};
}
// Lying on a surface whose slope has the components `slopeDeg` under the
// phone; turned half a turn on it, the components turn over.
Gravity onSurface(Vec2 slopeDeg, bool turned)
{
    return fromLyingAngles(turned ? slopeDeg * -1.0 : slopeDeg);
}
} // namespace

TEST(Level, FlipCalibrationTheClassicProof)
{
    // A 2° slope and a 0.5° offset: the readings are 2.5° and -1.5°.
    const FlipResult r = lyingFlip(fromLyingAngles({2.5, 0}), fromLyingAngles({-1.5, 0}));
    EXPECT_NEAR(r.offsetDeg.x, 0.5, 1e-9);
    EXPECT_NEAR(r.offsetDeg.y, 0.0, 1e-9);
    EXPECT_NEAR(r.slopeDeg.x, 2.0, 1e-9);
    const FlipResult e = edgeFlip(2.5, -1.5);
    EXPECT_NEAR(e.offsetDeg.x, 0.5, 1e-9);
    EXPECT_NEAR(e.slopeDeg.x, 2.0, 1e-9);
    // Applied later: the 2.5° reading is the 2° slope.
    EXPECT_NEAR(tiltFrom(correctedLying(fromLyingAngles({2.5, 0}), r.offsetDeg)).slopeDeg, 2.0, 1e-9);
}

TEST(Level, FlipCalibrationOnATiltedSurfaceBothWays)
{
    // A sensor 0.6° off about one axis and 0.25° about the other, on a
    // surface sloping 1.2° and 0.9° under the phone (1.5° in all).
    const Vec2 offset{0.6, -0.25}, slope{1.2, 0.9};
    const Gravity first = misread(onSurface(slope, false), offset);
    const Gravity second = misread(onSurface(slope, true), offset);
    EXPECT_GT(std::abs(tiltFrom(first).slopeDeg - tiltFrom(second).slopeDeg), 0.3); // they disagree
    const FlipResult r = lyingFlip(first, second);
    EXPECT_NEAR(r.offsetDeg.x, offset.x, 0.01);
    EXPECT_NEAR(r.offsetDeg.y, offset.y, 0.01);
    EXPECT_NEAR(r.slopeSize(), 1.5, 0.01);
    // A level table read by the same sensor reads level once corrected,
    // and the slope reads the same both ways round.
    EXPECT_GT(tiltFrom(misread({0, 0, -1}, offset)).slopeDeg, 0.6);
    EXPECT_LT(tiltFrom(correctedLying(misread({0, 0, -1}, offset), r.offsetDeg)).slopeDeg, 0.01);
    EXPECT_NEAR(tiltFrom(correctedLying(first, r.offsetDeg)).slopeDeg, 1.5, 0.01);
    EXPECT_NEAR(tiltFrom(correctedLying(second, r.offsetDeg)).slopeDeg, 1.5, 0.01);
    // A perfect sensor on a level surface: nothing to correct.
    const FlipResult none = lyingFlip({0, 0, -1}, {0, 0, -1});
    EXPECT_NEAR(none.offsetSize(), 0, 1e-12);
    // Face down, the correction keeps the gravity out of the glass.
    EXPECT_GT(correctedLying({0.01, 0, 1}, {0.5, 0}).z, 0.99);
}

TEST(Level, EdgeFlipOnASlopingShelf)
{
    // Standing on a shelf sloping 1.5° (right end up), a sensor 0.4° off:
    // 1.9°, then turned end for end -1.1°.
    const FlipResult e = edgeFlip(1.9, -1.1);
    EXPECT_NEAR(e.offsetDeg.x, 0.4, 1e-9);
    EXPECT_NEAR(e.slopeDeg.x, 1.5, 1e-9);
    // Readings across the wrap stay sensible.
    EXPECT_NEAR(edgeFlip(179.0, -179.0).slopeDeg.x, -1.0, 1e-9);
}

TEST(Level, OffsetsTurnWithTheWindow)
{
    const Gravity g{0.1, -0.2, -0.97};
    for (int turn = 0; turn < 4; ++turn) {
        const Gravity back = uprightToWindow(windowToUpright(g, turn), turn);
        EXPECT_NEAR(back.x, g.x, 1e-12);
        EXPECT_NEAR(back.y, g.y, 1e-12);
    }
    // Landscape right, held upright: the device's right side is up, so in
    // its upright frame gravity points along -x (MeasureDevicesIos.mm); the
    // window sees it straight down the screen.
    const Gravity window{0, 1, 0};
    const Gravity upright = windowToUpright(window, 1);
    EXPECT_NEAR(upright.x, -1, 1e-12);
    EXPECT_NEAR(upright.y, 0, 1e-12);
    EXPECT_NEAR(windowToUpright(window, 3).x, 1, 1e-12);
    EXPECT_NEAR(windowToUpright(window, 2).y, -1, 1e-12);
}

namespace {
// Standing on the window's edge `quarter` (0 its bottom, 1 its left, 2 its
// top, 3 its right) on a shelf whose right end is `deg` higher, the window
// not turned with the phone: gravity in the window's frame.
Gravity onEdge(int quarter, double deg)
{
    const double a = (deg + 90.0 * quarter) * kDeg;
    return {-std::sin(a), std::cos(a), 0};
}
} // namespace

TEST(Level, StandingOnAnyEdgeWithoutTheWindowTurning)
{
    // Rotation locked, the phone on its right edge: gravity along +x. It
    // read 90 before the angle was folded to the nearest quarter turn.
    const Tilt right = tiltFrom({1, 0, 0});
    EXPECT_FALSE(right.lying);
    EXPECT_NEAR(right.edgeDeg, 0, 1e-9);
    EXPECT_EQ(right.edgeQuarter, 3);
    const Tilt left = tiltFrom({-1, 0, 0});
    EXPECT_NEAR(left.edgeDeg, 0, 1e-9);
    EXPECT_EQ(left.edgeQuarter, 1);
    // A shelf with its right end 1.5° up, then 1.5° down, on each edge.
    for (int quarter = 0; quarter < 4; ++quarter) {
        const Tilt up = tiltFrom(onEdge(quarter, 1.5));
        EXPECT_FALSE(up.lying) << quarter;
        EXPECT_NEAR(up.edgeDeg, 1.5, 1e-9) << quarter;
        EXPECT_EQ(up.edgeQuarter, quarter);
        const Tilt down = tiltFrom(onEdge(quarter, -1.5));
        EXPECT_NEAR(down.edgeDeg, -1.5, 1e-9) << quarter;
        EXPECT_EQ(down.edgeQuarter, quarter);
    }
    // The top edge: the angle from the bottom edge wraps at ±180 there, and
    // both sides of the wrap read small, on the same edge.
    const Tilt before = tiltFrom(onEdge(0, 179.5)), after = tiltFrom(onEdge(0, -179.5));
    EXPECT_NEAR(before.edgeDeg, -0.5, 1e-9);
    EXPECT_NEAR(after.edgeDeg, 0.5, 1e-9);
    EXPECT_EQ(before.edgeQuarter, 2);
    EXPECT_EQ(after.edgeQuarter, 2);
    const Tilt top = tiltFrom({0, -1, 0});
    EXPECT_NEAR(top.edgeDeg, 0, 1e-9);
    EXPECT_EQ(top.edgeQuarter, 2);
    // Never further than 45° from an edge.
    for (int deg = -180; deg <= 180; deg += 7)
        EXPECT_LE(std::abs(tiltFrom(onEdge(0, deg)).edgeDeg), 45.0 + 1e-9) << deg;
    // Lying flat is as it was.
    const Tilt flat = tiltFrom({0, 0, -1});
    EXPECT_TRUE(flat.lying);
    EXPECT_NEAR(flat.slopeDeg, 0, 1e-9);
}

TEST(Level, TheStandingEdgeIsTheDevicesWhicheverWayTheWindowIsTurned)
{
    // The device on each of its edges (0 bottom, 1 left, 2 top, 3 right) on
    // a shelf 1.5° up at the right, seen through a window turned 0 to 3
    // quarter turns: the reading and the device's edge are the same in all
    // four, so a calibration kept with the window turned serves with
    // rotation locked, and the other way round.
    for (int deviceEdge = 0; deviceEdge < 4; ++deviceEdge) {
        const Gravity upright = onEdge(deviceEdge, 1.5); // turn 0: the window's frame is the device's
        for (int turn = 0; turn < 4; ++turn) {
            const Tilt t = tiltFrom(uprightToWindow(upright, turn));
            EXPECT_NEAR(t.edgeDeg, 1.5, 1e-9) << deviceEdge << " " << turn;
            EXPECT_EQ(standingEdge(t.edgeQuarter, turn), deviceEdge) << turn;
            // The window turned with the phone: its bottom edge, as before the fold.
            if (turn == deviceEdge) {
                EXPECT_EQ(t.edgeQuarter, 0);
            }
        }
    }
    EXPECT_EQ(standingEdge(3, 0), 3);
    EXPECT_EQ(standingEdge(0, 3), 3);
    EXPECT_EQ(standingEdge(2, 3), 1);
    EXPECT_EQ(standingEdge(-1, 0), 3);
}

// ---------------------------------------------------------------- outlines

TEST(Outline, SidesCornersAreaAndCentering)
{
    const std::vector<Vec2> l{{0, 0}, {40, 0}, {40, 10}, {10, 10}, {10, 30}, {0, 30}};
    const OutlineReport r = describeOutline(l, true);
    ASSERT_EQ(r.sideLengths.size(), 6u);
    EXPECT_NEAR(r.perimeter, 140, 1e-9);
    EXPECT_NEAR(r.area, 40 * 10 + 10 * 20, 1e-9);
    ASSERT_EQ(r.cornerAngles.size(), 6u);
    EXPECT_NEAR(r.cornerAngles[0], 90, 1e-9);
    EXPECT_NEAR(r.cornerAngles[3], 270, 1e-9); // the inside corner
    // The same outline in a photo's y-down coordinates: the same angles.
    const std::vector<Vec2> flipped = centeredOnOrigin(l, true);
    const OutlineReport rf = describeOutline(flipped, true);
    EXPECT_NEAR(rf.cornerAngles[3], 270, 1e-9);
    EXPECT_NEAR(rf.boundsMin.x, -20, 1e-9);
    EXPECT_NEAR(rf.boundsMax.y, 15, 1e-9);
    EXPECT_NEAR(flipped[0].y, 15, 1e-9); // y mirrored
    const OutlineReport path = describeOutline({{0, 0}, {3, 4}}, false);
    EXPECT_NEAR(path.perimeter, 5, 1e-12);
    EXPECT_TRUE(path.cornerAngles.empty());
    EXPECT_EQ(path.area, 0);
}

// ---------------------------------------------------------------- find outline

namespace {

// A synthetic photo of a scene (parts beside a playing card on paper, on a
// table) through a perspective map, straightened on the card as Photo does,
// ready for findObjectOutline.
struct OutlinePhoto {
    Homography surfaceToImage;
    PlaneRectifier rect;
    RectifiedView view;
    RgbImage image;
    std::vector<std::uint8_t> valid;
    std::array<Vec2, 4> cardPx{};
    // A surface point (mm) in the straightened photo (pixels).
    Vec2 toView(Vec2 mm) const { return view.toPixel(rect.toPlane(surfaceToImage.map(mm))); }
    double mm(double px) const { return px * view.mmPerPixel; }
};

std::optional<OutlinePhoto> photograph(const SyntheticScene& scene)
{
    constexpr int kW = 1600, kH = 1200;
    const std::array<Vec2, 4> surface{Vec2{-60, -80}, Vec2{250, -80}, Vec2{250, 150}, Vec2{-60, 150}};
    const std::array<Vec2, 4> image{Vec2{170, 120}, Vec2{1470, 70}, Vec2{1580, 1150}, Vec2{40, 1080}};
    const auto h = Homography::fromQuads(surface, image);
    if (!h)
        return std::nullopt;
    const std::vector<std::uint8_t> photo = renderSyntheticPhoto(scene, *h, kW, kH);
    std::array<Vec2, 4> corners;
    for (std::size_t i = 0; i < 4; ++i) // placed by hand or by Vision: a little off
        corners[i] = h->map(scene.card[i]) + Vec2{0.3 * std::cos(2.0 * double(i)), 0.3 * std::sin(3.0 * double(i))};
    const auto rect = PlaneRectifier::create(corners, cardReference());
    if (!rect)
        return std::nullopt;
    OutlinePhoto out{*h, *rect, planRectifiedView(*rect, kW, kH), {}, {}, {}};
    std::vector<std::uint8_t> straight(std::size_t(out.view.width) * std::size_t(out.view.height) * 4);
    warpToView(ImageBuffer{kW, kH, kW * 4, photo.data()}, *rect, out.view, straight.data(), out.view.width * 4);
    out.image = rgbFromRgba(straight.data(), out.view.width, out.view.height, out.view.width * 4, false, &out.valid);
    const double w = rect->referenceWidthMm(), hh = rect->referenceHeightMm();
    const std::array<Vec2, 4> plane{Vec2{0, 0}, Vec2{w, 0}, Vec2{w, hh}, Vec2{0, hh}};
    for (std::size_t i = 0; i < 4; ++i)
        out.cardPx[i] = out.view.toPixel(plane[i]);
    return out;
}

ObjectOutline findIn(const OutlinePhoto& photo, std::optional<Vec2> seed = std::nullopt)
{
    ObjectOutlineOptions options;
    options.mmPerPixel = photo.view.mmPerPixel;
    options.exclude = {photo.cardPx};
    options.seed = seed;
    return findObjectOutline(photo.image, photo.valid, options);
}

double segmentLength(const FittedSegment& s) { return (s.end - s.start).length(); }

// The pieces, for a failure's message (mm).
std::string describe(const OutlineLoop& loop, double mmPerPixel)
{
    std::string out;
    char buf[160];
    for (const auto& s : loop.segments) {
        std::snprintf(buf, sizeof buf, "\n  %s (%.2f, %.2f) to (%.2f, %.2f), %.2f mm, r %.2f", s.arc ? "arc " : "line",
                      s.start.x * mmPerPixel, s.start.y * mmPerPixel, s.end.x * mmPerPixel, s.end.y * mmPerPixel,
                      segmentLength(s) * mmPerPixel, s.arc ? s.radius * mmPerPixel : 0.0);
        out += buf;
    }
    return out;
}

double turnDegrees(const FittedSegment& a, const FittedSegment& b)
{
    const Vec2 u = a.end - a.start, v = b.end - b.start;
    return std::abs(std::atan2(u.x * v.y - u.y * v.x, u.dot(v))) / kDeg;
}

// The nearest corner (a segment's start) to p, in pixels.
double nearestCorner(const OutlineLoop& loop, Vec2 p)
{
    double best = 1e18;
    for (const auto& s : loop.segments)
        best = std::min(best, (s.start - p).length());
    return best;
}

// An L bracket (80 x 60 mm, arms 20 mm wide) with a 10 mm hole, dark on white paper.
const Vec2 kHole{160, 10};
double bracket(Vec2 p)
{
    return subtract(unite(boxDistance(p, {150, 10}, {40, 10}), boxDistance(p, {120, 30}, {10, 30})), circleDistance(p, kHole, 5));
}

} // namespace

TEST(FindOutline, AnLBracketWithAHoleBesideACard)
{
    SyntheticScene scene;
    scene.parts.push_back({bracket, {55, 58, 64}});
    const auto photo = photograph(scene);
    ASSERT_TRUE(photo.has_value());
    EXPECT_LT(photo->view.mmPerPixel, 0.25);
    const ObjectOutline found = findIn(*photo);
    ASSERT_TRUE(found.found) << found.message;
    ASSERT_EQ(found.loops.size(), 2u) << "the outer edge and the hole";
    const OutlineLoop& outer = found.loops[0];
    EXPECT_FALSE(outer.hole);
    ASSERT_EQ(outer.segments.size(), 6u) << "six straight sides" << describe(outer, photo->view.mmPerPixel);
    std::vector<double> sides;
    for (std::size_t i = 0; i < 6; ++i) {
        EXPECT_FALSE(outer.segments[i].arc);
        sides.push_back(photo->mm(segmentLength(outer.segments[i])));
        EXPECT_NEAR(turnDegrees(outer.segments[i], outer.segments[(i + 1) % 6]), 90, 1.0) << "square corners";
    }
    std::sort(sides.begin(), sides.end());
    const double expected[6] = {20, 20, 40, 60, 60, 80};
    for (std::size_t i = 0; i < 6; ++i)
        EXPECT_NEAR(sides[i], expected[i], 0.3) << "side " << i;
    // Each corner where it is on the surface.
    // (Through the same straightening: the card's corners placed 0.3 px off
    // scale everything by about 0.3 %, which the sides above include.)
    double cornerOff = 0;
    for (const Vec2 corner : {Vec2{110, 0}, Vec2{190, 0}, Vec2{190, 20}, Vec2{130, 20}, Vec2{130, 60}, Vec2{110, 60}}) {
        cornerOff = std::max(cornerOff, photo->mm(nearestCorner(outer, photo->toView(corner))));
        EXPECT_LT(photo->mm(nearestCorner(outer, photo->toView(corner))), 0.15) << corner.x << ", " << corner.y;
    }
    const OutlineLoop& hole = found.loops[1];
    EXPECT_TRUE(hole.hole);
    ASSERT_TRUE(hole.circle) << "the hole is one circle";
    EXPECT_NEAR(photo->mm(2 * hole.circleShape.radius), 10, 0.3);
    EXPECT_LT(photo->mm((hole.circleShape.center - photo->toView(kHole)).length()), 0.3);
    EXPECT_LT(outer.maxErrorMm, 0.3);
    EXPECT_NEAR(found.areaMm2, 1600 + 800 - kPi * 25, 0.01 * 2321.5);

    // As points to drag, and the report.
    const double mmpp = photo->view.mmPerPixel;
    const ProfileReport report = describeProfile(profileLoopOf(outer), {profileLoopOf(hole)}, mmpp, 0.1 / mmpp);
    EXPECT_NEAR(report.width, 80, 0.3);
    EXPECT_NEAR(report.height, 60, 0.3);
    ASSERT_EQ(report.holes.size(), 1u);
    EXPECT_TRUE(report.holes[0].circle);
    EXPECT_NEAR(report.holes[0].diameter, 10, 0.3);
    EXPECT_NEAR(report.area, 1600 + 800 - kPi * 25, 0.01 * 2321.5);
    std::printf("[ L bracket ] %.3f mm/px; sides %.2f %.2f %.2f %.2f %.2f %.2f; hole %.3f; %.2f x %.2f; corners %.3f mm from the truth "
                "seen through the same straightening; fit error %.3f mm\n",
                mmpp, sides[0], sides[1], sides[2], sides[3], sides[4], sides[5], report.holes[0].diameter, report.width, report.height,
                cornerOff, outer.maxErrorMm);
}

TEST(FindOutline, ARoundedRectangleAtAnAngleToTheCard)
{
    SyntheticScene scene;
    // The card turned 20 degrees on the paper: the part is at an angle in the straightened photo.
    const Vec2 c{44.45, 31.75};
    const double a = -20 * kDeg;
    const std::array<Vec2, 4> flat{Vec2{0, 0}, Vec2{88.9, 0}, Vec2{88.9, 63.5}, Vec2{0, 63.5}};
    for (std::size_t i = 0; i < 4; ++i) {
        const Vec2 d = flat[i] - c;
        scene.card[i] = c + Vec2{std::cos(a) * d.x - std::sin(a) * d.y, std::sin(a) * d.x + std::cos(a) * d.y};
    }
    scene.parts.push_back({[](Vec2 p) { return boxDistance(p, {155, 35}, {35, 20}, 0, 8); }, {70, 92, 128}});
    const auto photo = photograph(scene);
    ASSERT_TRUE(photo.has_value());
    const ObjectOutline found = findIn(*photo);
    ASSERT_TRUE(found.found) << found.message;
    ASSERT_EQ(found.loops.size(), 1u);
    const OutlineLoop& outer = found.loops[0];
    ASSERT_EQ(outer.segments.size(), 8u) << "four sides and four rounded corners" << describe(outer, photo->view.mmPerPixel);
    std::vector<double> lines;
    int arcs = 0;
    for (const auto& s : outer.segments) {
        if (s.arc) {
            ++arcs;
            EXPECT_NEAR(photo->mm(s.radius), 8, 0.4) << "the corner's radius";
        } else {
            lines.push_back(photo->mm(segmentLength(s)));
        }
    }
    EXPECT_EQ(arcs, 4);
    ASSERT_EQ(lines.size(), 4u);
    std::sort(lines.begin(), lines.end());
    // The truth seen through the same straightening (the card's corners
    // placed 0.3 px off make it about 0.3 % large), and the true sizes.
    const double mmpp = photo->view.mmPerPixel;
    auto seen = [&](Vec2 from, Vec2 to) { return photo->mm((photo->toView(from) - photo->toView(to)).length()); };
    const double shortSeen = seen({190, 23}, {190, 47}), longSeen = seen({128, 15}, {182, 15});
    const double widthSeen = seen({120, 35}, {190, 35}), heightSeen = seen({155, 15}, {155, 55});
    EXPECT_NEAR(lines[0], shortSeen, 0.35);
    EXPECT_NEAR(lines[1], shortSeen, 0.35);
    EXPECT_NEAR(lines[2], longSeen, 0.3);
    EXPECT_NEAR(lines[3], longSeen, 0.3);
    const ProfileReport report = describeProfile(profileLoopOf(outer), {}, mmpp, 0.1 / mmpp);
    EXPECT_NEAR(report.width, widthSeen, 0.2) << "along the part's own long side";
    EXPECT_NEAR(report.height, heightSeen, 0.2);
    EXPECT_NEAR(report.width, 70, 0.4);
    EXPECT_NEAR(report.height, 40, 0.4);
    EXPECT_NEAR(std::abs(report.angle), 20 * kDeg, 0.5 * kDeg);
    EXPECT_NEAR(report.area, 2800 - (4 - kPi) * 64, 0.01 * 2745);
    std::printf("[ rounded rectangle ] sides %.2f %.2f %.2f %.2f (seen %.2f, %.2f); %.2f x %.2f (seen %.2f x %.2f); fit error %.3f mm\n",
                lines[0], lines[1], lines[2], lines[3], shortSeen, longSeen, report.width, report.height, widthSeen, heightSeen,
                outer.maxErrorMm);
}

TEST(FindOutline, ALightWasherOnDarkPaper)
{
    SyntheticScene scene;
    scene.paper = {35, 45, 95};
    scene.parts.push_back({[](Vec2 p) { return subtract(circleDistance(p, {150, 30}, 25), circleDistance(p, {150, 30}, 10)); },
                           {226, 224, 216}});
    const auto photo = photograph(scene);
    ASSERT_TRUE(photo.has_value());
    const ObjectOutline found = findIn(*photo);
    ASSERT_TRUE(found.found) << found.message;
    ASSERT_EQ(found.loops.size(), 2u);
    ASSERT_TRUE(found.loops[0].circle && found.loops[1].circle && found.loops[1].hole);
    EXPECT_NEAR(photo->mm(2 * found.loops[0].circleShape.radius), 50, 0.3);
    EXPECT_NEAR(photo->mm(2 * found.loops[1].circleShape.radius), 20, 0.3);
    EXPECT_LT(photo->mm((found.loops[0].circleShape.center - found.loops[1].circleShape.center).length()), 0.3);
    EXPECT_LT(photo->mm((found.loops[0].circleShape.center - photo->toView({150, 30})).length()), 0.3);
    std::printf("[ washer ] %.3f / %.3f mm\n", photo->mm(2 * found.loops[0].circleShape.radius),
                photo->mm(2 * found.loops[1].circleShape.radius));
}

TEST(FindOutline, NothingOnThePaperAndATappedPart)
{
    SyntheticScene empty;
    const auto blank = photograph(empty);
    ASSERT_TRUE(blank.has_value());
    const ObjectOutline none = findIn(*blank);
    EXPECT_FALSE(none.found);
    EXPECT_FALSE(none.message.empty());

    SyntheticScene two;
    two.parts.push_back({bracket, {55, 58, 64}});
    two.parts.push_back({[](Vec2 p) { return boxDistance(p, {150, 100}, {10, 6}); }, {120, 40, 40}});
    const auto photo = photograph(two);
    ASSERT_TRUE(photo.has_value());
    const ObjectOutline biggest = findIn(*photo);
    ASSERT_TRUE(biggest.found) << biggest.message;
    EXPECT_NEAR(biggest.areaMm2, 2321.5, 25) << "the larger part without a tap";
    const ObjectOutline tapped = findIn(*photo, photo->toView({150, 100}));
    ASSERT_TRUE(tapped.found) << tapped.message;
    EXPECT_NEAR(tapped.areaMm2, 240, 5) << "the tapped one";
    ASSERT_EQ(tapped.loops.size(), 1u);
    EXPECT_EQ(tapped.loops[0].segments.size(), 4u) << describe(tapped.loops[0], photo->view.mmPerPixel);
}

TEST(FindOutline, ProfilesAsPointsToDrag)
{
    // A slot: two lines and two half circles, as points (a `through` point is an arc's middle).
    ProfileLoop slot;
    slot.points = {{0, 0}, {30, 0}, {35, 5}, {30, 10}, {0, 10}, {-5, 5}};
    slot.through = {false, false, true, false, false, true};
    const auto segments = profileSegments(slot);
    ASSERT_EQ(segments.size(), 4u);
    EXPECT_FALSE(segments[0].arc);
    EXPECT_TRUE(segments[1].arc);
    EXPECT_NEAR(segments[1].radius, 5, 1e-9);
    EXPECT_NEAR(std::abs(profileSignedArea(slot)), 300 + kPi * 25, 1e-9);
    const ProfileReport r = describeProfile(slot, {}, 1.0, 0.01);
    EXPECT_NEAR(r.width, 40, 1e-3);
    EXPECT_NEAR(r.height, 10, 1e-3);
    EXPECT_NEAR(r.perimeter, 60 + 10 * kPi, 1e-9);
    ASSERT_EQ(r.sides.size(), 4u);
    EXPECT_TRUE(r.sides[1].arc);
    EXPECT_NEAR(r.sides[1].length, 5 * kPi, 1e-9);
    EXPECT_FALSE(profileIsCircle(slot, 0.01));
    // A circle is two half arcs; with a hole the area is the ring's.
    OutlineLoop disc;
    disc.circle = true;
    disc.circleShape = {{3, 4}, 12};
    OutlineLoop hole = disc;
    hole.circleShape.radius = 5;
    const ProfileLoop dp = profileLoopOf(disc);
    EXPECT_EQ(dp.points.size(), 4u);
    Circle c;
    ASSERT_TRUE(profileIsCircle(dp, 1e-6, &c));
    EXPECT_NEAR(c.radius, 12, 1e-9);
    const ProfileReport ring = describeProfile(dp, {profileLoopOf(hole)}, 2.0, 1e-6);
    EXPECT_TRUE(ring.circle);
    EXPECT_NEAR(ring.diameter, 48, 1e-9);
    ASSERT_EQ(ring.holes.size(), 1u);
    EXPECT_NEAR(ring.holes[0].diameter, 20, 1e-9);
    EXPECT_NEAR(ring.area, kPi * (24 * 24 - 10 * 10), 1e-6);
    // A dragged arc middle in line with its ends: two lines.
    ProfileLoop flat = slot;
    flat.points[2] = {30, 5};
    EXPECT_EQ(profileSegments(flat).size(), 5u);
}

// ---------------------------------------------------------------- measurements

TEST(Measurements, NamesFormatsAndJson)
{
    MeasurementLog log;
    const std::string a = log.add(Quantity::Length, 42.34, "Ruler", 1000);
    log.add(Quantity::Length, 10, "Photo", 2000);
    const std::string c = log.add(Quantity::Angle, 37.52, "Fold", 3000);
    ASSERT_EQ(log.items().size(), 3u);
    EXPECT_EQ(log.items()[0].name, "Angle 1"); // newest first
    EXPECT_EQ(log.items()[1].name, "Length 2");
    EXPECT_TRUE(log.rename(a, "Shelf depth"));
    EXPECT_FALSE(log.rename(a, ""));
    EXPECT_EQ(log.add(Quantity::Length, 5, "Ruler", 4000).empty(), false);
    EXPECT_EQ(log.items()[0].name, "Length 3");

    EXPECT_EQ(formatMeasurement(Quantity::Length, 42.34, LengthUnit::Millimeter), "42.3 mm");
    EXPECT_EQ(formatMeasurement(Quantity::Length, 25.4, LengthUnit::Inch), "1.000 in");
    EXPECT_EQ(formatMeasurement(Quantity::Angle, 37.52, LengthUnit::Inch), "37.5\xC2\xB0");
    EXPECT_EQ(formatMeasurement(Quantity::Area, 1234.4, LengthUnit::Millimeter), "1234 mm\xC2\xB2");
    EXPECT_EQ(formatMeasurement(Quantity::Area, 25000, LengthUnit::Millimeter), "250.0 cm\xC2\xB2");
    EXPECT_EQ(valueText(Quantity::Length, 42.34, LengthUnit::Millimeter), "42.3mm");
    EXPECT_EQ(valueText(Quantity::Angle, 37.52, LengthUnit::Millimeter), "37.5\xC2\xB0");
    // What valueText writes, the value box's parsers read.
    EXPECT_NEAR(*parseLength(valueText(Quantity::Length, 42.34, LengthUnit::Inch), LengthUnit::Millimeter).millimeters,
                42.34, 0.02);
    EXPECT_NEAR(*parseAngle(valueText(Quantity::Angle, 37.52, LengthUnit::Millimeter)).millimeters, 37.5 * kDeg, 1e-12);

    MeasurementLog copy;
    ASSERT_TRUE(copy.fromJson(log.toJson()));
    ASSERT_EQ(copy.items().size(), 4u);
    EXPECT_EQ(copy.items()[3].name, "Shelf depth");
    EXPECT_NEAR(copy.items()[3].value, 42.34, 1e-12);
    EXPECT_EQ(copy.items()[1].quantity, Quantity::Angle);
    // New ids don't repeat old ones.
    const std::string fresh = copy.add(Quantity::Area, 1, "Photo", 5000);
    for (std::size_t i = 1; i < copy.items().size(); ++i)
        EXPECT_NE(copy.items()[i].id, fresh);
    EXPECT_TRUE(copy.remove(c));
    EXPECT_FALSE(copy.remove(c));
    EXPECT_FALSE(copy.fromJson("{\"not\": \"a list\"}"));
    EXPECT_FALSE(copy.fromJson("garbage"));
    ASSERT_TRUE(copy.fromJson(R"([{"name": "x"}, {"name": "ok", "quantity": "Angle", "value": 3}])"));
    ASSERT_EQ(copy.items().size(), 1u);
    EXPECT_EQ(copy.items()[0].name, "ok");

    for (int i = 0; i < 100; ++i)
        log.add(Quantity::Length, i, "Ruler", i);
    EXPECT_EQ(log.items().size(), MeasurementLog::kMaxItems);
}
