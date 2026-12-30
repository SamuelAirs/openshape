# FoldForm

**CAD for 3D printing on iPhone, iPad and Windows.** Sketch an enclosure,
type the exact hole spacing and export STL or 3MF for your slicer. Change
a dimension later without rebuilding the part.

**[Get FoldForm on the App Store](https://apps.apple.com/app/id6816439422)** ·
[Download for Windows](https://github.com/SamuelAirs/openshape/releases)

On iPhone and iPad, use every tool and export with one project for free.
A one-time Unlimited Projects purchase lets you keep more. No subscription
or account. FoldForm is open source (MPL-2.0) and uses the OpenCASCADE
solid-modeling kernel.

![FoldForm with a small project box: rounded corners, 2 mm walls and a cable hole whose diameter is being typed](docs/images/hero.png)

*A 60 × 40 × 25 mm project box made from a box: three sizes typed, the
corners rounded, the body shelled, a cable hole cut, and now the hole's
diameter set to 10.4 mm for print clearance. Every step in the Model panel
(right) can still be changed.*

[User guide](docs/USER_GUIDE.md) · [Build from source](BUILDING.md) ·
[Report a bug](https://github.com/SamuelAirs/openshape/issues)

FoldForm was called OpenShape: its source code, this repository
(`openshape`), the Windows program (`OpenShape.exe`) and the project file
format (`.openshape`) keep that name.

> **Early release (0.4).** FoldForm is young: it does the things below,
> but expect rough edges. It keeps recovery copies of unsaved work, and bug
> reports are very welcome.

## What it does

**Modeling**
- Click a flat face: it shows the part's size to the opposite side (height,
  width, depth). Drag the arrow or type the new size; `+5` / `-5` change it
  by that much. Fillets and chamfers around the face move with it (on
  straight walls).
- Fillet and chamfer edges, shell a body to a wall thickness, offset a face.
- Click a hole's wall and type its new diameter; select a hole, fillet or
  chamfer and press Delete to remove it (the faces around it close the gap).
- Extrude sketch profiles (a distance, both sides, or up to a face; as a new
  body, joined, or cut, also through everything) or revolve them.
- Lengths accept units and arithmetic: `25`, `1in`, `2,5cm`, `20+5`,
  `(10+2)*3`.

**Sketching**
- Sketch on the ground, an origin plane, a construction plane or any flat
  face.
- Line, rectangle, center rectangle, polygon, circle, arc, tangent arc and
  slot; trim, round a corner, offset, mirror and pattern curves.
- Type sizes while drawing; click a dimension later to change it.
- Constraints (horizontal, vertical, parallel, perpendicular, equal,
  tangent, concentric, midpoint, symmetric, distances, angles …) shown as
  small glyphs, and a "Fully defined" status.

**Bodies**
- Move, rotate (also about an edge or a hole), align one body to another,
  onto the X, Y or Z axis or an origin plane, or lay a face on the build
  plate.
- Mirror and pattern (in a row or around an axis), joined or as separate,
  independent bodies; duplicate; split a body that fell apart into pieces.
- Construction axes (through a hole, along an edge, through two points) and
  planes (offset, at an angle, midway) to rotate about, pattern around,
  mirror across, align onto or sketch on; they follow the faces they were
  made from.
- Union, subtract and intersect.
- The Model panel lists every body, sketch and step: change a step's
  values later, suppress or delete it, and hide bodies, sketches and
  construction geometry. Everything can be undone.

**Print helpers**
- A Hole tool with ISO clearance and tap sizes, counterbores and
  countersinks (M2 to M6), with a 3D-printing allowance (+0.2 mm to start
  with, adjustable) so screws fit.
- Heat-set insert holes (M2 to M5 presets, depth adjustable).
- Text raised or cut into a face, for labels and version marks.
- Hole diameters typed directly, e.g. for a tolerance.
- Measure: a clicked face shows its size to the opposite face; two faces or
  edges show their distance, gap or angle.
- Export STL or 3MF for your slicer (millimeters; 3MF keeps each body a
  separate object).

**Measuring real things** (0.4 development version, outside the current iOS 0.3.3 release; [user guide](docs/USER_GUIDE.md#measuring-real-things-measure))
- On iPhone and iPad, Measure makes the device a measuring tool: a ruler
  at true size on the screen, a level, sizes from a photo of a part beside
  a playing card or a sheet of paper (distances, circles, outlines and the
  part's height) and distances with ARKit; on iPhone Duo also the angle of
  its fold. On Windows, the ruler, and Photo on an image you open. The
  level, the ARKit camera and the fold are marked Beta in 0.4: new, and
  less tested on real devices.
- A measurement goes into the size being typed, into the project as a
  named value any size accepts (`shelf_depth - 2`), into a sketch at real
  size, or under the model as the straightened photo.
- Actual size shows the model 1:1 on the screen, Trace turns a freehand
  stroke into lines, arcs or a circle, and STL meshes import as bodies.

**Files**
- `.openshape` project files keep the full history: sketches and steps stay
  editable after reopening.
- STEP import and export for other CAD programs; a Home screen with your
  recent projects and their previews; preferences (units, sketch grid
  snapping, recovery copies, the print allowance).

**Reliability**
- Unsaved work is copied in the background and offered again after a crash.
- When a step cannot be done, FoldForm says why in plain words, often with
  a size that works, and the model stays as it was.
- The tools are exercised through the real window by an automated test
  run, and random modeling sessions check undo, redo and save/open.

## Platforms

| Platform | Status |
|---|---|
| Windows (64-bit; tested on Windows 11) | Installer and portable zip on the [Releases page](https://github.com/SamuelAirs/openshape/releases) |
| iPhone and iPad | On the App Store as **FoldForm** since 2026-11-06: https://apps.apple.com/app/id6816439422 (one app for iPhone, iPad and iPhone Duo; free for one project, a one-time purchase for unlimited projects; [docs/APP_STORE.md](docs/APP_STORE.md)). New builds are tried through TestFlight first |
| macOS | Compiles in CI (Apple Clang; the tests last ran there in October 2026); no download yet |
| Linux | Not tried yet (see [BUILDING.md](BUILDING.md)) |

FoldForm has a touch layout (larger controls, one finger orbits, two
fingers pan and zoom, two- and three-finger taps undo and redo) and a pen
mode; on Windows the touch layout appears once you touch the screen. On a
phone the tools sit in a strip along the bottom and the value box docks
where it covers nothing you selected.

## Download and install (Windows)

1. Open the [Releases page](https://github.com/SamuelAirs/openshape/releases)
   and download `OpenShape-<version>-windows-x64-setup.exe` (or the `.zip`
   to run it without installing).
2. Run the installer. It installs for your user only (no administrator
   rights needed) and adds it to the Start menu (as OpenShape, the Windows program's name).
3. Each release's notes say whether it is code-signed
   ([Code signing policy](#code-signing-policy)). If it is not, Windows
   SmartScreen may say "Windows protected your PC": click **More info**,
   then **Run anyway**. `SHA256SUMS.txt` on the release lets you check the
   download.

## Code signing policy

Signed Windows releases: free code signing provided by
[SignPath.io](https://about.signpath.io/), certificate by
[SignPath Foundation](https://signpath.org/). What is signed, how releases
are built and approved, the team roles and the privacy policy (FoldForm
does not transfer any information to other networked systems unless you
ask it to) are in [docs/CODE_SIGNING.md](docs/CODE_SIGNING.md).

## Quick start: your first printed part

A 60 × 30 × 5 mm mounting plate with two 6 mm holes:

1. **Sketch.** Start FoldForm and click **New project** on the Home screen.
   Press `K` (or click **Sketch**, then **Top (XY) — ground**): you are
   drawing on the ground with the Rectangle tool. Click where the red and
   green axes cross, type `60`, press `Tab`, type `30`, press `Enter`. Click
   **Finish sketch**.
2. **Extrude.** Click inside the rectangle, type `5`, press `Enter`: a
   5 mm thick plate.
3. **Holes.** Click the plate's top face and press `K` to sketch on it.
   Press `C` (Circle), click where a hole goes, type `6`, `Enter`; again for
   the second hole. Click **Finish sketch**.
4. **Cut.** Click inside one circle, `Shift`-click the other, type `-5`,
   press `Enter`: two holes through the plate. (Once the value is negative
   the extrude is a cut, and a **Through all** button appears for cutting
   through any thickness.)
5. **Print.** **File → Export 3MF…** (or **Export STL…**), open the file in
   your slicer (it is in millimeters) and print. **File → Save** keeps the
   editable project.

The [user guide](docs/USER_GUIDE.md) explains every tool, gesture and
shortcut; in the app, press `F1` or the **?** button for the same on one
card.

## Documentation

- [docs/USER_GUIDE.md](docs/USER_GUIDE.md): using FoldForm
- [BUILDING.md](BUILDING.md): building, testing and packaging from source
- [CONTRIBUTING.md](CONTRIBUTING.md): how to contribute
- [ARCHITECTURE.md](ARCHITECTURE.md): how the code is organized
- [ROADMAP.md](ROADMAP.md) and [PROJECT_STATUS.md](PROJECT_STATUS.md):
  where the project stands
- [docs/CODE_SIGNING.md](docs/CODE_SIGNING.md): code signing policy
- [docs/PRIVACY.md](docs/PRIVACY.md): privacy policy (FoldForm collects no
  data); [docs/SUPPORT.md](docs/SUPPORT.md): getting help
- [docs/APP_STORE.md](docs/APP_STORE.md): the App Store listing, pricing,
  public beta and screenshots
- [docs/](docs/): file format, licensing, technical debt, development log

## License

FoldForm is free software under the [Mozilla Public License 2.0](LICENSE).
Third-party components keep their own licenses: see
[THIRD_PARTY.md](THIRD_PARTY.md), and [docs/LICENSING.md](docs/LICENSING.md)
for what that means for distribution.
