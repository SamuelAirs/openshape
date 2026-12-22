# Building OpenShape

Only instructions that have actually been run are listed. Verified on
2026-09-25: Windows 11 Pro (26200), no administrator rights.

## Windows (MSYS2 UCRT64) — verified

### 1. Install MSYS2

Either run the official installer from <https://www.msys2.org> (installs to
`C:\msys64`), or — without admin rights, as verified here — extract the base
archive into your profile:

```bash
curl -L -o msys2-base.tar.xz https://github.com/msys2/msys2-installer/releases/download/nightly-x86_64/msys2-base-x86_64-latest.tar.xz
tar -xf msys2-base.tar.xz -C "$USERPROFILE"
```

Start the **MSYS2 UCRT64** shell (`msys64\ucrt64.exe`) once; it initializes
its keyring on first launch.

### 2. Install the toolchain and libraries (UCRT64 shell)

```bash
pacman -Syu --noconfirm
pacman -S --needed --noconfirm \
  mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb \
  mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja \
  mingw-w64-ucrt-x86_64-opencascade \
  mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-qt6-declarative \
  mingw-w64-ucrt-x86_64-qt6-shadertools mingw-w64-ucrt-x86_64-qt6-svg \
  mingw-w64-ucrt-x86_64-gtest mingw-w64-ucrt-x86_64-nlohmann-json \
  mingw-w64-ucrt-x86_64-libzip mingw-w64-ucrt-x86_64-eigen3
```

Verified versions: GCC 16.2.0, CMake 4.4.3, Ninja 1.13.2, OCCT 7.9.3,
Qt 6.11.2 (6.9 or newer is required: `SafeArea`), GTest 1.18.0, nlohmann-json 3.12.0, libzip 1.11.4, Eigen 5.0.1.
The PlaneGCS sketch solver is vendored in `third_party/planegcs` and built
from source (as a C++23 shared library) automatically.

### 3. Configure, build, test (UCRT64 shell, in the repository root)

```bash
cmake --preset msys2-ucrt64
cmake --build build/msys2-ucrt64
ctest --test-dir build/msys2-ucrt64 --output-on-failure
```

`ctest` includes `acceptance_gui`, which opens the application window and
drives it with synthetic input for about 26 minutes (2026-12-19; it was
~20 s in 2026-09; it moves the mouse cursor, so don't use the machine
meanwhile). On a machine without a desktop session,
skip it:

```bash
ctest --test-dir build/msys2-ucrt64 -LE gui
```

Options: `-DOPENSHAPE_BUILD_APP=OFF` builds only the Qt-free core and its
tests; `-DOPENSHAPE_WARNINGS_AS_ERRORS=ON` makes warnings fatal (CI uses it,
so use it locally too — a new enum value without its `switch` cases fails
there); `-DOPENSHAPE_BUILD_TOOLS=ON` adds the developer tools (see below).

### 4. Run

From the UCRT64 shell (so Qt and OCCT DLLs are on `PATH`):

```bash
./build/msys2-ucrt64/bin/OpenShape.exe
./build/msys2-ucrt64/bin/OpenShape.exe path/to/model.openshape
```

Developer switches:

```bash
./build/msys2-ucrt64/bin/OpenShape.exe --demo bracket --screenshot shot.png
./build/msys2-ucrt64/bin/OpenShape.exe --demo enclosure --view 150,25 --screenshot back.png   # from any angle, framed (see below)
./build/msys2-ucrt64/bin/OpenShape.exe --demo bracket --projection orthographic --screenshot ortho.png   # start in this projection (not remembered)
./build/msys2-ucrt64/bin/OpenShape.exe --demo scan --screenshot scan.png   # Scan (parked since 0.4.0, docs/SCAN.md: the engine without its tab) on synthetic photos of an L-block, added as a body
./build/msys2-ucrt64/bin/OpenShape.exe --demo rounded --view=-135,35 --face-contrast --screenshot s.png   # log how different adjacent faces look
./build/msys2-ucrt64/bin/OpenShape.exe "resources/samples/Lamp shade.openshape" --demo empty --hide-ui --view 330,25 --size 1000x1000 --dpr 2 --screenshot s.png   # the model alone, no panels (marketing); a project named first opens in the background, the scene and picture wait for it
python scripts/dev/marketing_samples.py   # the five samples turning (MP4), stills, a showcase picture and a vertical reel in docs/marketing/samples/ (a window opens for about a minute per sample)
python scripts/dev/marketing_blender.py   # studio renders of the samples in Blender (OPENSHAPE_BLENDER or ~/Tools/blender-*): docs/marketing/blender/; --preview for small fast ones, --only "<sample>"
./build/msys2-ucrt64/bin/export_bodies.exe "resources/samples/Lamp shade.openshape" out/   # each visible body as its own STL (OPENSHAPE_BUILD_TOOLS=ON), for other renderers
./build/msys2-ucrt64/bin/OpenShape.exe --touch   # the tablet layout (bigger controls, Pen switch)
./build/msys2-ucrt64/bin/OpenShape.exe --touch --size 820x1180 --demo combine --screenshot ipad.png   # iPad portrait layout
./build/msys2-ucrt64/bin/OpenShape.exe --touch --size 402x874 --safe-area 62,0,34,0 --demo bracket --screenshot phone.png   # iPhone 16 Pro, portrait
./build/msys2-ucrt64/bin/OpenShape.exe --touch --size 874x402 --safe-area 0,62,21,62 --demo sketch --screenshot phone-landscape.png
./build/msys2-ucrt64/bin/OpenShape.exe --touch --size 402x874 --safe-area 62,0,34,0 --demo fillet --screenshot phone-fillet.png   # the value chip docked away from the edge
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario chipplacement   # the chip vs. the tapped edge / face at phone, iPad, desktop and iPhone Duo sizes; on the phone its buttons and the dock while typing
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario duo   # the iPhone Duo folded / unfolded live (466x678, 678x466, 951x669 with the side bar right and left, 669x951, a 440x669 Split View half) (the measured insets, TD-150) mid-sketch, mid-push/pull, keypad open, Model panel open, the honeycomb's long Model panel beside a wall's value box and the palette's scroll arrows, on Home; no control of a regular window covers another: pictures duo_<task>_<screen>.png
./build/msys2-ucrt64/bin/OpenShape.exe --touch --size 951x669 --safe-area 0,84,20,0 --demo bracket --screenshot duo-inner.png   # iPhone Duo inner display, side bar on the right (466x678 --safe-area 59,0,34,0: outer display)
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario licenses,release   # About → Licenses (every library's text, the LGPL notice, at iPhone size too) and the About card
./build/msys2-ucrt64/bin/OpenShape.exe --touch --size 402x874 --safe-area 62,0,34,0 --demo licenses --screenshot licenses.png   # the Licenses list on an iPhone
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario extrudetouch   # a pocket cut on the phone layout with one finger (framed face sketch, arrow and profile drags, Cut / Join / Flip), then with the mouse
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario loft   # a rectangle on the ground lofted to a circle on a plane 30 mm up (Smooth / Straight, Apply, the plane moved in the Model panel), then with taps; then New body / Join / Cut through a block and Join in the Model panel
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario sketchdrag   # sketch editing by dragging: mouse on the desktop, then one finger at 402x874 (touchPress/Move/Release)
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario sketchphone   # sketching on a face by finger at 402x874 and 1180x820: face snaps, the loupe, one-finger pan, Face on, a size typed (demo scene facesketch)
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario pencil   # Apple Pencil at 1180x820 and 402x874 (Qt tablet events as iOS sends them): hover highlight and sketch hover point, a rectangle drawn while a palm rests and slides, the grace period, the finger-tap hint, Pen off
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario multiselect   # two bodies selected by finger double-taps at iPad and iPhone sizes, Union
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario multifaces   # several small faces collected by finger taps at iPhone and Duo outer sizes (a tap beside an edge, two quick taps, a tap just off the part, a second tap under the arrow), then one finger drags the view over the top
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario measuredesign   # Measure's design hooks (docs/MEASURE.md): 1:1 clicked and tapped (desktop, iPad, the phone's View menu) at the scale set, a zoom leaves it; Trace with the mouse, one finger and the pen (four lines that extrude, a circle; a finger in pen mode moves the view); outline / circle sketches and a sized box from measurements (one undo each); the value chip's and a dimension editor's ruler, a measured value handed back: measuredesign_*.png
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario projectmeasurements   # measurements kept in the project, typed by name (docs/MEASURE.md) on the desktop, at 402x874 and 1180x820: added through the API and with the Model panel's "+" (click, tap), "shelf_depth - 2" in a push/pull (keyboard; the keypad's name keys), names in a rectangle's live values and its width dimension, an angle's name in a rotation, rename (the old name refused), a new value by name, delete, undo/redo, save and reopen: projectmeasurements_*.png
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario scan   # File → Import STL… (two pieces, a damaged file), then a scan of synthetic photos as a selected body
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario numpad   # the numeric keypad by touch at iPhone, iPad and iPhone Duo (outer) sizes: value box, Model panel, sketch values
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario views   # one scenario (comma-separated list)
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario viewcube   # the view cube: Top face and a corner clicked, a drag orbits with the Line tool armed; then by finger at 402x874 and 874x402
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario construct,alignorigin   # construction axes and planes, Align onto the origin
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario referencephoto   # reference photos: a generated grid picture with a 100 mm square added at a known scale and by File → Add Reference Photo…, its colours read back from the frame in Top view and hidden by a box, from below, Model panel values by click (desktop) and by tap (402x874, 1180x820), Set scale by two points (mouse; a finger with the loupe), hide / show / delete / undo / redo, saved and reopened, a line sketched over it: referencephoto_*.png
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario appfolder,share,openin   # iPhone / iPad files: saving by name, the share sheet (stub), Open in OpenShape
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario purchase   # the free version's one project and the purchase sheet with a stand-in App Store: every gated action, buy / restore / fail / Ask to Buy / offline, phone, iPad, Split View and iPhone Duo sizes, the desktop without a store
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario samples   # Home's five samples: their cards and previews, each opened by a tap (an unsaved copy, every step rebuilt; one made slow to check the loading card and that the window keeps drawing: samples_loading.png), a changed one asked about, Save offering its name; the purchase scenario checks they never count toward the free project
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario measure   # the Measure workspace with stand-in hardware (hinge, gravity, photo picker, rectangle finder, ARKit) and a fake clock: the Ruler's jaws by finger against the true scale, the card check (kept per screen), the Circle gauge, the Fold held when still and its caliper, the Level, a generated photo straightened and measured by taps (a 100 mm bar within 1 %, an outline, a circle), AR box and outline, Keep / the tray / rename / delete / Use from openFor, a restart reading it all back; every instrument at phone, iPhone Duo outer / inner / turned, iPad and desktop sizes: measure_<instrument>_<size>.png
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --scenario measurescan   # Scan is parked (docs/SCAN.md): first that the app shows no Scan tab (desktop, phone), then, with the tab turned on for the run, Measure's Scan with synthetic photos of a 50 x 40 x 25 box on A4 (stand-in Vision rectangles and subject masks): the photos opened (desktop) or taken and chosen (phone), a corner reviewed with the magnifier, Build with progress, the size within 2 / 3 mm, Add to design (the body's size), undo, Cancel, photos from one side warned about; phone, iPhone Duo outer / inner, desktop: measurescan_<stage>_<size>.png
./build/msys2-ucrt64/bin/OpenShape.exe --acceptance out-dir --size 1024x653     # at the CI Mac's window size
./build/msys2-ucrt64/bin/OpenShape.exe --write-samples resources/samples   # rebuild the sample projects the app ships (src/samples/Samples.cpp), thumbnails included; then build again to embed them
OPENSHAPE_LOG=debug ./build/msys2-ucrt64/bin/OpenShape.exe
./build/msys2-ucrt64/bin/OpenShape.exe --data-dir some-dir   # settings, recovery copies and log in some-dir
./build/msys2-ucrt64/bin/OpenShape.exe --data-dir some-dir --simulate-crash   # then start with --data-dir some-dir: it offers the box
./build/msys2-ucrt64/bin/OpenShape.exe --data-dir some-dir --simulate-quit    # ended with unsaved work: offered too
```

Demo scenes: `empty`, `hover`, `pushpull` (the cube's top face set to a
35 mm height), `committed`, `fillet`, `rounded` (the fillet applied),
`move`,
`sketch`, `sketchdone`, `extrude`, `bracket`, `revolve`, `combine` (two bodies
selected), `history` (a fillet step highlighted from the Model panel),
`rotate` (a 30° preview about Z), `mirror`, `pattern` (their previews),
`holes` (the Hole tool with two countersunk holes, the second one's Y being
typed), `text` (the Text tool: "Hello" raised 1 mm on a 20 x 20 x 5 plate,
4 mm capitals, being previewed; needs the built-in font, see below),
`arc` (a sketch with arcs), `polygon` (a center rectangle and a hexagon
being drawn: size and side-count labels, the -/+ counter) and
`constraints` (the same finished, plus a tangent arc, in the Select tool:
the constraint glyphs) and `home` (the start screen with four saved
projects and their previews; try `--touch --size 402x874`, `874x402` and
`1180x820` for phones and the iPad) and `enclosure` (a 60 x 40 x 25 mm
project box built from a box: sizes typed, corners rounded, shelled, a
cable hole cut, and the hole's diameter being set to 10.4 mm; the
README's picture); the App Store scenes `store-*` (below). Panels to look at (layout checks at phone
sizes): `help`, `about`, `licenses` (About → Licenses), `preferences`, `savename` (the overlay open),
`modelpanel` (the compact layout's Model panel open on the `history` scene)
and `viewmenu` (the compact View menu open on `combine`). Without
`--screenshot` the window stays open. A normal start without a file opens on Home; automated runs
(`--acceptance`, `--demo`, `--screenshot`) start in an empty document.

**Sample projects.** The five samples on Home are built step by step in
`src/samples/Samples.cpp` and shipped as `resources/samples/*.openshape`
(a Qt resource of the app, copied out to the app's data folder at start).
After changing a sample's steps, or anything that changes how a step
rebuilds or how a project is saved, run `--write-samples resources/samples`
and build again: `test_samples` fails while the shipped files and a fresh
build differ (bodies, steps, volumes) or a file has no thumbnail.

**Camera for screenshots.** `--view` looks at a demo scene from a standard
view (`iso`, `front`, `back`, `left`, `right`, `top`, `bottom`) or from
`yaw,pitch` in degrees (yaw -90 is the front view, 0 looks from +X; pitch 90
from above, negative from below; write `--view=-60,12` when yaw is
negative), with everything framed; several views separated by `;`
(`--view "iso;front;30,20"`) save one screenshot each, `<file>-<view>.png`,
from one run. `--projection perspective|orthographic`
starts in that projection without remembering it (automated runs start in
perspective, the default, as their settings file is new). `--face-contrast`
(with `--screenshot`) first clears the value, selection and hover, then logs
one line measured on the saved image (`app/FaceContrast`): the faces
measured, the pairs meeting at a sharp edge, their smallest and median
difference in shade (luma, 0-255), how many differ by less than 8 levels,
and the darkest and lightest face.

**Phone and Split View layouts.** Below 600 logical px wide or 500 tall the
window gets the compact layout (tools in a strip along the bottom, Model and
View buttons); `--size WxH` sets any size (also below the desktop minimum),
e.g. 402x874 / 874x402 (iPhone 16 Pro), 375x667 (a small iPhone), 500x800
(half an iPad in Split View), 1180x820 / 820x1180 (iPad Air 11"). A window
resized while it runs switches layouts live. `--safe-area top,right,bottom,left`
(logical px) simulates a phone's safe-area insets and shades them, with the
Dynamic Island and the home indicator drawn in: iPhone 16 Pro portrait
`62,0,34,0`, landscape `0,62,21,62` (an iPad: `24,0,20,0`).
`--app-folder <dir>` saves and exports as on an iPhone or iPad: Save asks for
a name only and writes `<dir>/<name>.openshape`, exports go to
`<dir>/Exports` (docs/IPAD.md, "Files on iPhone and iPad"); the `savename`
demo scene shows that prompt. The share sheet exists only on iOS (on the
desktop there is no File → Share Project…); the `share` scenario puts a
stub in, and `openin` hands files over the way Qt's iOS delegate does.

**App Store screenshots.** `bash scripts/dev/appstore_screenshots.sh
[names...]` (docs/APP_STORE.md, section 3) renders the nine App Store scenes
(`store-enclosure`, `store-text`, `store-sketch`, `store-planes`,
`store-history`, `store-home`, and Measure's `store-measure-ruler`,
`store-measure-photo`, `store-measure-height`; `src/app/StoreScenes.cpp`,
built with the same tools a user taps; the Measure scenes' photos are
drawn by the scene, a table seen through a pinhole camera, and every
number on them is the app's own reading of that photo) for the iPhone 6.9" (`--size 440x956 --dpr 3
--safe-area 62,0,34,0`, 1320 x 2868 pixels) and the iPad 13" (`--size
1376x1032 --dpr 2 --safe-area 24,0,20,0`, 2752 x 2064) into
`docs/appstore/screenshots/`, plus the in-app purchase's review screenshot
(scene `store-iap`: the sheet "Unlimited projects" over Home, a sample
price $9.99) at the iPhone size into `docs/appstore/iap-review.png`
(`... iap-review` for it alone; checked with `--review`), then checks them with
`scripts/dev/check_appstore_screenshots.py` (exact size, no alpha channel,
not blank); about four minutes. `python scripts/dev/appstore_captions.py`
then makes the captioned set the listing uses (`docs/appstore/captioned/`,
nine per size in the listing's order). The pictures are rendered into
`build/appstore-screenshots/` and copied into `docs/` only when the whole
set passes the check; interrupting the script (Ctrl+C, closing the terminal,
killing it) closes the window in progress and starts no further one, and
only one copy runs at a time. `--dpr <factor>` draws at that device pixel
ratio whatever the monitor's scaling (it turns off Qt's use of the screen's
scale). `--store-screenshot` (with `--screenshot` and `--size`) makes the
window frameless and exactly `--size`, also taller than the desktop (Windows
keeps framed windows within its height), stops the view reacting to the mouse
pointer and moves the pointer off the window, keeps the `--safe-area` insets
free without shading them, hides a message left by building the scene, and
saves the picture without an alpha channel (App Store Connect refuses those);
a scene that has not produced its picture 3 minutes after it started exits
with status 4 (a watchdog thread: also when the scene hangs).
`python scripts/dev/check_appstore_texts.py` checks the listing texts in
docs/APP_STORE.md against Apple's length limits.

`OPENSHAPE_LOG=debug` adds per-operation timings (PERFORMANCE category:
tessellation, recompute, kernel operations) to the log; those computed on
the preview worker thread start with `[worker]`, and GUI-thread blocks
start with `gui:` (a pointer move of 16 ms or more, the longest move of
each drag, a wait for the kernel while the worker held it).
`OPENSHAPE_SYNC_PREVIEWS=1` computes previews on the GUI thread again, as
before 2026-09-26 (to compare).


**The Text tool's font.** Noto Sans Regular and Bold (`resources/fonts/`,
in the repository since 2026-09-26; see its README and `THIRD_PARTY.md` for
the release and hashes) are built into the executable at CMake's configure
time (after replacing the files, re-run the configure step; a checkout
without them builds with a CMake warning, and the tool says text is not
available). For development only, `OPENSHAPE_TEXT_FONT=<file.ttf>` makes a
build without them use another font in its place. The text tests
(`test_text*.cpp`, and the Text test in `test_async_preview.cpp`) read the
bundled Noto Sans from the source tree (`tests/TestFonts.h`; they fail when
it cannot be read); `OPENSHAPE_TEST_FONT=<file.ttf>` tries another typeface
for the regular font (the checks are areas, volumes and extents, which hold
for any outline font).

Where the app keeps things (Windows):

- **Log:** stderr and `%LOCALAPPDATA%\OpenShape\OpenShape\logs\openshape.log`
  (4 MB, then it starts over). An unexpected termination adds one line
  ("OpenShape closed unexpectedly: exception 0xC0000005 (access violation)
  at Module.dll+0x…"); map the offset with `addr2line -e <module>`.
- **Settings** (preferences, recent files, window place): the registry,
  `HKEY_CURRENT_USER\Software\OpenShape\OpenShape`.
- **Recovery copies** of unsaved work: `%LOCALAPPDATA%\OpenShape\OpenShape\recovery\`
  (`<session>.openshape` + `.json` + `.lock` per running app; see
  docs/FILE_FORMAT.md). They are removed on Save, New, Open and when the
  user chooses Don't Save. If the app ends while there is unsaved work the
  user did not discard (a crash, iPadOS ending the app, logging off), the
  next start offers it.
- `--data-dir <dir>` puts all three into `<dir>` (`logs/`, `settings/` as an
  INI file, `recovery/`). `--acceptance`, `--demo` and `--screenshot` use a
  temporary folder for settings and recovery copies (removed at exit; the log
  still goes to the usual file), never the user's, and show no restore prompt
  and do not remember the window.
- `--simulate-crash` (no window): adds a box, writes its recovery copy and
  crashes with an access violation (without the Windows crash dialog);
  `--simulate-quit` adds a box and quits at once without asking (as when
  iPadOS ends the app), which must keep the box as a recovery copy. The
  `recovery` acceptance scenario uses both.

Building from another shell (e.g. Git Bash) also works if
`<msys64>/ucrt64/bin` is first on `PATH`.

### 5. Package a self-contained folder (verified)

```bash
pacman -S --needed --noconfirm mingw-w64-ucrt-x86_64-ntldd
bash scripts/package-windows.sh
```

From Git Bash instead of the UCRT64 shell, put both MSYS2 bin folders first:

```bash
export PATH=$HOME/msys64/ucrt64/bin:$HOME/msys64/usr/bin:$PATH
bash scripts/package-windows.sh
```

Don't build while the script runs: it copies from the build folder.

This produces `dist/OpenShape/` (≈290 MB, 361 files, ~80 s): the
stripped executable, Qt (via `windeployqt6`), OCCT, PlaneGCS and runtime
DLLs, Qt plugins, QML modules, a `qt.conf`, and license files, including
THIRD_PARTY_LICENSES.txt with the license texts of all bundled MSYS2
packages (generated with `pacman`). Verified 2026-09-25 by
running the packaged `OpenShape.exe` with `PATH` reduced to
`C:\Windows\System32`, including the full `--acceptance` run (103/103).
This package of the development build links MSYS2's OCCT and therefore GPL
FFmpeg: the script says `License gate: FAIL - not distributable` (details in
`build/msys2-ucrt64/license-gate.txt`). For something to distribute, see
step 6.

### 6. Release: GPL-free build, installer and zip (verified)

The package from step 5 links MSYS2's OpenCASCADE, which pulls in GPL
FFmpeg: it is for local use only. A distributable release uses OpenShape's
own OCCT build (docs/LICENSING.md). All commands from Git Bash with both
MSYS2 bin folders first (`export PATH=$HOME/msys64/ucrt64/bin:$HOME/msys64/usr/bin:$PATH`),
in the repository root.

1. **OpenCASCADE without FFmpeg/FreeImage** (once; ~26 minutes with 6 jobs on
   this PC, probably over an hour on a 4-core CI runner). Needs `patch` (Git Bash has
   it; in MSYS2: `pacman -S patch`) and MSYS2's FreeType:

   ```bash
   scripts/windows/build-occt.sh $HOME/opt/occt-7.9.3-openshape 6
   ```

   It downloads the OCCT 7.9.3 tag and MSYS2's patches (SHA-256 checked),
   builds only the toolkits OpenShape links (28 DLLs, no TKOpenGl), installs
   them into the prefix and checks that `libTKDESTEP.dll`'s dependencies
   contain no GPL library. Sources and build tree stay in
   `$HOME/opt/occt-7.9.3-openshape-work` (635 MB; the prefix is 169 MB):
   delete it, or keep it for a quick rerun (unchanged sources and options
   are not rebuilt; the rerun still reinstalls the headers, ~10 minutes).

2. **Release build and tests** — the preset `msys2-ucrt64-release` finds OCCT
   in `$OPENSHAPE_OCCT_PREFIX`, default `%USERPROFILE%\opt\occt-7.9.3-openshape`
   (only there: the system's OCCT is never picked up). `ctest` runs the
   tests with the own OCCT first on `PATH` (a `TEST_LAUNCHER`; needs CMake
   3.29), and `OcctBuild.TestsLoadOpenShapesOwnOcct` fails if any OCCT
   toolkit is loaded from elsewhere (MSYS2's has the same version and would
   otherwise load silently). Running a test program or `OpenShape.exe` from
   the build folder by hand needs `PATH=$HOME/opt/occt-7.9.3-openshape/bin:$PATH`.

   ```bash
   cmake --preset msys2-ucrt64-release -DOPENSHAPE_WARNINGS_AS_ERRORS=ON -DOPENSHAPE_BUILD_TOOLS=ON
   cmake --build build/msys2-ucrt64-release -j 3
   ctest --test-dir build/msys2-ucrt64-release -LE gui -j 3
   ```

3. **Package** (with the license gate; fails for a release build that would
   ship anything GPL):

   ```bash
   bash scripts/package-windows.sh build/msys2-ucrt64-release dist/OpenShape
   ```

   → `dist/OpenShape/` (272 files, 195 MB on 2026-12-21, two to three
   minutes; the dev package of step 5 had 361 files, 291 MB in September).
   It ends with `License gate: PASS`; the report lists the 25 bundled MSYS2
   packages with their licenses.

4. **Installer, zip, checksums** (`pacman -S mingw-w64-ucrt-x86_64-nsis`; the
   zip uses MSYS2's Python):

   ```bash
   bash scripts/windows/make-installer.sh dist/OpenShape dist
   ```

   → `dist/OpenShape-<version>-windows-x64-setup.exe` (41 MB),
   `dist/OpenShape-<version>-windows-x64.zip` (61 MB), `dist/SHA256SUMS.txt`.
   The installer is per user (no administrator rights):
   `%LOCALAPPDATA%\Programs\OpenShape`, Start-menu entry, optional desktop
   shortcut (last page; `/DESKTOP` when silent), Apps & features entry,
   `.openshape` association; installing over an existing version replaces
   it; uninstalling keeps projects, settings and `%LOCALAPPDATA%\OpenShape`.
   Silent: `setup.exe /S [/DESKTOP] /D=C:\path` (`/D` last, unquoted);
   `Uninstall.exe /S`.

5. **Installer test** (installs into a test folder, checks files, registry,
   association and shortcuts, starts the installed app with `PATH` reduced
   to `C:\Windows\System32`, upgrades over it — also while it runs —,
   uninstalls and checks that everything is gone; refuses to run where
   OpenShape is installed):

   ```bash
   env OPENSHAPE_TEST_DESKTOP_DIR=build/installer-test/desktop bash scripts/windows/make-installer.sh dist/OpenShape build/installer-test
   ```

   It must print `TEST BUILD: desktop shortcut goes to ...` (the setup's
   Comments field then names that folder). Both installer tests refuse a
   setup that is not such a test build for their `-TestDesktopDir`: a
   release build puts its shortcut on the real desktop, replacing the
   owner's own `OpenShape.lnk` when the box is ticked and deleting it when
   it is unticked or uninstalled. (On 2026-09-26 a run of the dialog test
   with a setup built without the variable did exactly that, before this
   check existed.)

   ```powershell
   powershell -NoProfile -ExecutionPolicy Bypass -File scripts\windows\test-installer.ps1 -Setup build\installer-test\OpenShape-0.2.0-windows-x64-setup.exe -InstallDir build\installer-test\Programs\OpenShape -PackageDir dist\OpenShape -TestDesktopDir build\installer-test\desktop -Screenshot build\installer-test\installed.png -TestRunningApp
   ```

   Verified 2026-12-21: 42/42 checks. The test installer puts its desktop
   shortcut into the given folder, not on the real desktop (where the
   owner's own `OpenShape.lnk` must stay untouched — the test checks that);
   `release.yml` does not run it (GitHub only compiles; checked
   2026-12-21). The uninstaller's temporary copy (`%TEMP%\~nsu*.tmp`) and
   the settings folder of the app that `-TestRunningApp` stops by force
   (`%TEMP%\openshape-run-*`, under 1 MB) stay until Windows cleans up.

   **If it stops half way** it cleans nothing up, and the next run refuses
   ("... exists already"). What it leaves: the installed folder, the Apps &
   features entry and the `.openshape` file type (this user's registry
   keys) and a Start-menu `OpenShape.lnk`. To clear it, from PowerShell
   (Git Bash would turn `/S` into a path): `& <InstallDir>\Uninstall.exe
   /S`, wait a few seconds, then `Remove-Item -Recurse <InstallDir>` if the
   folder is still there (the test leaves a `user-file.txt` in it).

   The dialogs (license page, folder page, finish page checkboxes, "Run
   OpenShape", the "OpenShape is running" Retry box, the uninstaller's
   pages) are clicked through by UI Automation, without moving the mouse;
   it holds OpenShape's automation lock meanwhile and needs a desktop
   session:

   ```powershell
   powershell -NoProfile -ExecutionPolicy Bypass -File scripts\windows\test-installer-dialogs.ps1 -Setup build\installer-test\OpenShape-0.2.0-windows-x64-setup.exe -InstallDir build\installer-test\Programs\OpenShape -TestDesktopDir build\installer-test\desktop
   ```

   Run on 2026-09-26: 53 of 56 checks passed (license text, folder page,
   finish-page defaults, "Run OpenShape" starting the app, upgrade offering
   the installed folder and showing the shortcut ticked, unticking removing
   it, Retry after closing the running app, the uninstaller's dialog
   removing files, registry entries and shortcuts). The 3 failures: the
   setup was not a test build (see above), so the shortcut went to the
   real desktop, replacing and then deleting the owner's `OpenShape.lnk`.
   Only the test-build check was added after that run (checked against a
   test and a release setup, not in a full run).

6. **The packaged app's own acceptance run**, with nothing but Windows on
   `PATH`. No other check sees a file that is missing from the package: the
   headless tests and the on-screen run of step 3 use the build folder, with
   MSYS2's libraries and every Qt plugin at hand, and the installer test
   opens no photo. (On 2026-12-21 the package still left out Qt's JPEG
   plugin, as before Measure: it passed everything else, and Photo could
   open no picture.) Run it whole before a tag; it takes the pointer for
   about 26 minutes. `--scenario measure,measurephotoviews,referencephoto`
   is the part that works with photos, four minutes. From PowerShell:

   ```powershell
   $env:PATH = 'C:\Windows\System32'; dist\OpenShape\OpenShape.exe --acceptance build\acceptance-dist
   ```

   Verified 2026-12-21: 6437/6437 checks in 63 scenarios, 25 minutes
   (before the plugin was kept, 67 checks of `measure` failed).

The version is `project(OpenShape VERSION ...)` in `CMakeLists.txt`. A tag
`v<version>` pushed to GitHub runs `.github/workflows/release.yml`, which
does items 1, 3 and 4 above and the build of item 2 (the own OpenCASCADE,
the release build, the package with its license gate, the installer, the
zip and the checksums) and publishes a GitHub Release (pre-release for
0.x). It runs no tests, no installer test and not the packaged app: those
are done here, before the tag. Manual runs and packaging changes on `main`
only upload the files as a workflow artifact. (The setup file's name
carries the version: adjust the installer-test commands above after a
version change.)

Before tagging a release:
1. Set the version in `CMakeLists.txt` and date the release's section in
   `CHANGELOG.md` (`## <version> (YYYY-MM-DD)`): the release notes are that
   section (`scripts/ci/changelog-section.sh`); `release.yml` refuses a tag
   whose section is missing, and a `v<version>` tag (not a `-rc` one) whose
   section still says "(unreleased)".
2. Do TD-55's documentation steps: retake the screenshots
   (`scripts/dev/doc_screenshots.sh`), walk through the README's Quick
   start, grep the guide for renamed buttons, and update the README's
   "Early pre-release" line.
3. If an iOS library or Qt version changed: its pin in
   `scripts/ios/sources.txt` and the Licenses view's texts are current
   (`python scripts/licenses/licenses.py check`, also run by ctest as
   `licenses_check`; see "The iOS app's licenses" below).
4. GitHub only compiles (the owner's decision, 2026-10-31), so test the
   release here first, configured as `release.yml` does it. Without
   `-DOPENSHAPE_WARNINGS_AS_ERRORS=ON` (off by default; no preset sets it)
   a warning that stops the tag's Release run passes here:

   ```bash
   cmake --preset msys2-ucrt64-release -DOPENSHAPE_WARNINGS_AS_ERRORS=ON -DOPENSHAPE_BUILD_TOOLS=ON
   cmake --build build/msys2-ucrt64-release -j 10
   ctest --test-dir build/msys2-ucrt64-release -LE gui -j 8
   bash scripts/package-windows.sh build/msys2-ucrt64-release build/relcheck/OpenShape
   env OPENSHAPE_TEST_DESKTOP_DIR=build/relcheck/desktop bash scripts/windows/make-installer.sh build/relcheck/OpenShape build/relcheck
   ```

   The last line makes a **test build** of the installer ("TEST BUILD: ..."):
   the installer test refuses any other. Then run
   `scripts\windows\test-installer.ps1` on it (item 5 above, with
   `build\relcheck` in place of `build\installer-test` and
   `build\relcheck\OpenShape` as `-PackageDir`). Last, the packaged app's
   own acceptance run (item 6 above, on `build\relcheck\OpenShape`): it is
   the only check that sees a file missing from the package.

   Then push the branch the release is on, wait for CI to compile (the
   iPad workflow's run of that push should say `License gate: PASS`), and
   push the tag `v<version>` alone (`git push origin v<version>`; never
   `git push --tags`). The tagged commit's message must contain neither
   `[skip ci]` (GitHub starts no run for a tag whose commit says so) nor
   `[testflight]`. Keep that commit off `main` until step 6: a push of
   `main` uploads a TestFlight build, and the tag uploads another, so the
   version would have two.
5. The tag also builds the iOS app for the App Store (`ipad.yml`, docs/
   LICENSING.md "Releasing an App Store (or public beta) version"): submit
   only the build that run uploads (its notice names the build number)
   for App Store review, and only once the tag's GitHub release lists
   `OpenShape-<version>-ios-sources.tar` (the file its Licenses view
   names). If the Release run failed, re-run it or run Actions → Attach
   sources → Run workflow for the tag (it makes a pre-release with the
   source files). Builds of `main` go to TestFlight testers (the public
   beta) but not to review.
6. When the tag's two runs have passed (until then a fix can still go
   under the tag's version), raise the version in `CMakeLists.txt` and add
   a `## <next version> (unreleased)` section to `CHANGELOG.md`, in one
   commit whose message contains `[skip ci]`. Push the release's branch,
   and only then move `main` to that commit (`git push origin
   <branch>:main`, a fast-forward). In this order no push of `main` ever
   carries the released version. One that did would upload a second
   TestFlight build of it; and App Store Connect takes no more builds of
   a version that is in review or released, so every later TestFlight
   upload from `main` would fail (docs/IPAD.md, "Reading CI results").
   With `[skip ci]` on the newest commit neither push starts a run: a
   minute after each, `gh run list --commit "$(git rev-parse HEAD)"` names
   none. If the branch's push did start one, leave `main` where it is
   until that is understood.

Every Release run also downloads the source code of the LGPL libraries the
package ships (`scripts/ci/mirror-sources.sh`: the MSYS2 source archives
`THIRD_PARTY_LICENSES.txt` names, and OpenCASCADE's source with the
patches `build-occt.sh` applies); a release attaches it (TD-46). It also
downloads the source of every library in the iOS app
(`scripts/ios/mirror-sources.sh <dir> [tag]`: the archives pinned in
`scripts/ios/sources.txt`, SHA-256 checked, with `SOURCES-SHA256SUMS.txt`
and a README), early in the run; a release attaches it as one file,
`OpenShape-<tag without v>-ios-sources.tar`, which the app's Licenses view
names. By hand (Git Bash with curl works; 9 archives, 151 MB, verified
2026-09-27):

```bash
bash scripts/ios/mirror-sources.sh build/ios-sources v0.3.0
```

The Windows icon is made from the SVG with
`python scripts/windows/make-icon.py` (needs MSYS2's `rsvg-convert`,
`pacman -S mingw-w64-ucrt-x86_64-librsvg`).

**Code signing** happens only in `release.yml`, through SignPath Foundation
(docs/CODE_SIGNING.md: policy, and the owner's setup steps). It switches on
when the repository has the secret `SIGNPATH_API_TOKEN` and the variable
`SIGNPATH_ORGANIZATION_ID` (optional: `SIGNPATH_PROJECT_SLUG`, default
`openshape`); without them the workflow runs exactly as above, unsigned, and
says so in a notice. With them, `OpenShape.exe` is signed between steps 3
and 4 (so the installer and the zip contain it signed) and the installer
after step 4; tags use SignPath's `release-signing` policy (OpenCASCADE is
then built in the run instead of restored from the cache; the owner approves
each request, the workflow waits up to an hour each), other runs
`test-signing`. `scripts/windows/use-signed.sh` accepts a returned file only
if it is the sent file plus a signature (`scripts/windows/pe-signature.py`)
and Windows accepts the signature, then updates `SHA256SUMS.txt`. No
installer test runs on the signed installer (GitHub runs none): after a
signed release, install its setup once by hand.

Every Release run (signed or not) also checks the release notes template in
both variants, before the build, and runs the signature check's self-test
on the packaged `OpenShape.exe`. On Windows, ctest runs both too
(`release_notes_template`, needs bash; `release_pe_signature_selftest`,
needs Python 3 and the app), so the suite run here shows a broken template
or check before a tag. A push does not: GitHub runs no ctest. By hand:

```bash
bash scripts/ci/test-install-notes.sh                                           # the template, both variants (25 checks)
python scripts/windows/pe-signature.py self-test dist/OpenShape/OpenShape.exe  # 14 checks on made-up signatures
python scripts/windows/pe-signature.py info <signed.exe>                        # where its signature is
bash scripts/ci/install-notes.sh 0.2.0 0.2.0 v0.2.0 signed                       # release notes, signed variant
```

### What a push starts on GitHub

GitHub only compiles and packages (`.github/workflows/`): no workflow runs
the test suite, which is run here before a push (step 3, and step 4 of
"Before tagging a release").

- A branch push that changes only `**.md`, `docs/**`, `LICENSE` or
  `scripts/dev/**` starts nothing.
- Any other branch push starts `ci.yml` (Windows and macOS compile) and
  `ipad.yml` (the iOS archive, unsigned).
- `ipad.yml` also signs its build and uploads it to TestFlight on a push
  to `main`, on a tag `v*`, and when the newest commit's message contains
  `[testflight]`. Run by hand (Actions → iPad → Run workflow) it uploads
  when given `main` or a tag.
- A tag `v<version>` starts `ipad.yml` (the App Store build) and
  `release.yml`, which publishes a GitHub release with the Windows
  installer at once: public, a pre-release for 0.x. The filters by path
  do not apply to a tag. `release.yml` refuses a tag that differs from
  the version in `CMakeLists.txt`, or whose `CHANGELOG.md` section is
  missing or still says "(unreleased)".
- `release.yml` without publishing (its files as an artifact): a push to
  `main` that changes the packaging files (its `paths`), and a run by
  hand on a branch (`gh workflow run release.yml --ref <branch>`). Run by
  hand on a tag it publishes.
- `attach-sources.yml` run by hand for a tag attaches the source archives
  to that tag's release, and makes the release (public, a pre-release)
  when there is none. A push to `main` that changes that file starts it
  too, for v0.1.0.
- So these upload or publish, and wait for the owner's word: a push of
  `main`, a `[testflight]` commit, a tag, `ipad.yml` by hand on `main` or a
  tag, `release.yml` by hand on a tag, `attach-sources.yml`.
- `[skip ci]` in the newest commit's message stops every run of that push
  (GitHub's rule; it holds for a tag's commit as well, so keep the words
  off one). Only the newest commit of a push is read: code commits pushed
  under a newest commit that carries it are not compiled, and commits that
  carry it are compiled when the newest one does not (seen here with
  `94eecb8` on 2026-11-02 and `ab57b4b` on 2026-11-03: each was pushed over
  a `[skip ci]` commit and started both workflows).
- Results without a login: `python scripts/dev/ci_status.py status` (the
  runs and jobs of a commit or tag, with each run's number and id),
  `report <run id>` (its notices: the TestFlight build, the license gate)
  or `watch` (step 7).

Two traps, each of which has cost a release check or a build:
- The release preset compiles at `-O3` and can stop where CI's preset
  (`-O2`) passes: `src/measure/ScanStereo.cpp` did on 2026-12-21
  (`-Warray-bounds`, since switched off for that one file on GCC). Build
  the release preset here before a tag.
- A push of `main` uploads a TestFlight build of whatever version it
  carries. For one build per version, push the tag alone and move `main`
  only after the version is raised ("Before tagging a release", steps 4
  and 6).

### 7. Developer tools

- **Benchmark** — times a push/pull drag preview, tessellation, recompute,
  bounding boxes and recovery copies / full saves on a 21-face filleted part
  (and saves and the project thumbnail on a 21-body, 1528-face model),
  then the same plus a fillet drag and hover picking (1200 pointer
  positions over the part) on a 249-face enclosure (shelled, rounded, 95
  vent holes with chamfers, screw bosses; 25k triangles). Last, the GUI
  thread during a 20-step push/pull drag on the enclosure's rim (pointer
  moves 16 ms apart: per move the controller plus what the UI reads back,
  and delivering finished previews between moves), once with previews on
  the GUI thread and once on the preview worker, and the same for the Hole
  tool on the enclosure's front wall (two clicks, each followed by 15 hover
  moves while its preview computes). Numbers in PROJECT_STATUS.md:

  ```bash
  cmake --preset msys2-ucrt64 -DOPENSHAPE_BUILD_TOOLS=ON
  cmake --build build/msys2-ucrt64 --target bench_session
  ./build/msys2-ucrt64/bin/bench_session.exe
  ```

- **Longer stress hunts** — the robustness suite runs a few fixed seeds;
  `OPENSHAPE_STRESS_SEEDS=N` runs N other seeds of each random session
  instead (undo/redo, interleaved, save/open; ~3 s each), and as many random
  UI sessions with previews on the worker against synchronous ones
  (`test_interaction.exe`, `AsyncPreview.RandomSessionsMatchSynchronousOnes`). A seed replays the
  same session on Windows and macOS (`tests/PortableRandom.h`: no standard
  distributions, whose output differs between libstdc++ and libc++).
  Failures print the action log and every body's steps with status:

  ```bash
  OPENSHAPE_STRESS_SEEDS=20 GTEST_FILTER='Seeds/*' ./build/msys2-ucrt64/bin/test_robustness.exe
  ```

- **`scripts/dev/drive.py`** — drives a running OpenShape window with real
  mouse and keyboard input and captures screenshots, for exploring the UI
  like a user (it takes over the mouse). Needs a Windows-native Python; the
  MSYS2 one works:

  ```bash
  $HOME/msys64/ucrt64/bin/python.exe scripts/dev/drive.py "focus; info; shot view.png 0.5"
  ```

  Paths inside the command string must be Windows paths (`C:/...`): the
  shell does not convert them. Coordinates are window client pixels, as in
  the screenshots.

- **`scripts/dev/ci_status.py`** — GitHub Actions results without a login:
  runs, steps, and the annotations where failed steps put their errors
  (`python scripts/dev/ci_status.py status`, or `watch` in the background
  after a push). See docs/IPAD.md, "Reading CI results".

- **`scripts/dev/watch_log.py`** — while someone uses the app started with
  `OPENSHAPE_LOG=debug`, prints slow operations, warnings, messages shown to
  the user, failed previews and GUI-thread stalls, one line per event
  (run it in the background). `GUI` lines are what froze the window
  (pointer moves, drags, waits for the kernel), `SLOW` kernel work on the
  GUI thread (commits, undo), `WORKER` slow previews on the worker thread
  (the window stays responsive meanwhile).

- **`scripts/dev/doc_screenshots.sh`** — retakes the screenshots in
  `docs/images/` (README.md, docs/USER_GUIDE.md) from the demo scenes
  (1400x900; `tablet.png` with `--touch --size 1180x820`) and passes each
  through `scripts/dev/shrink_png.py`, which drops the opaque alpha channel
  and recompresses (13-22 % smaller, the same pixels; standard-library
  Python). Run it from the repository root with the toolchain on `PATH`
  after a UI change, keep the mouse pointer away from where the window
  opens (a tooltip under it would be in the picture), and look at every
  image; `bash scripts/dev/doc_screenshots.sh hero tablet` retakes only
  those.

## macOS and iPad — built on GitHub's Macs

A `macos` preset (Homebrew packages) exists; CI compiles it with Apple
Clang on a GitHub Mac and runs no tests (`.github/workflows/ci.yml`). The universal iPhone/iPad app is built on
GitHub's Macs and delivered through TestFlight (`.github/workflows/ipad.yml`,
[docs/IPAD.md](docs/IPAD.md)). A build on a local Mac has not been tried.

### The iOS app's licenses

The iOS app links Qt, OpenCASCADE, PlaneGCS, FreeType and libzip
statically, so it shows every license text itself (About → Licenses;
docs/LICENSING.md, "The iOS app and the App Store"). The pieces:

- `scripts/ios/sources.txt`: the exact source archive of each library
  (name, version, SHA-256, URL). `scripts/ios/fetch-source.sh` downloads
  one and checks it; `build-deps.sh` builds only those.
- `resources/licenses/` (built into the app on every platform): generated
  by `scripts/licenses/licenses.py` from those archives,
  `scripts/licenses/components.json` and Qt's `qt_attribution.json` files;
  `source-offer.txt` there is the hand-written LGPL notice and written
  offer (placeholders filled in by the app).
- The checks: `python scripts/licenses/licenses.py check` (ctest
  `licenses_check`, 69 checks; also the first step of `ipad.yml`),
  `python scripts/licenses/licenses.py self-test` (ctest
  `licenses_selftest`, 20 checks) and `bash scripts/ios/test-sources.sh`
  (ctest `ios_sources_scripts`, 16 checks, no downloads; it also covers
  `scripts/ios/released-pins.sh`, which `ipad.yml` uses to warn while no
  release tag has the current pins).

After changing a version in `sources.txt` (or `components.json`, or one of
the repository's license files the app shows: `LICENSE`,
`third_party/planegcs/COPYING.LIB`, `resources/fonts/OFL.txt`,
`third_party/openshape3d/LICENSE`), regenerate and commit the texts
(verified 2026-09-27 on Windows, Git Bash: 51 entries, 52 texts, 278 KiB;
the generation takes about 45 s):

```bash
bash scripts/ios/mirror-sources.sh build/ios-sources      # the pinned archives (151 MB)
python scripts/licenses/licenses.py generate --archives build/ios-sources
python scripts/licenses/licenses.py check
```

A Qt update whose sources contain a new third-party part makes `generate`
fail until `components.json` includes or excludes it (with the reason). Re-run
CMake's configure step when texts were added or removed.

Every iOS build ends with the **license gate** (`scripts/ios/build-app.sh`,
`licenses.py gate`): the linker writes a map of every file linked into the
app (`build/ios/OpenShape-LinkMap.txt`), and each must come from Qt (its
module's source pinned), the iOS libraries, the build itself or Apple's
SDK, and be in the Licenses view. Report: `build/ios/license-gate.txt`
(also a CI notice). It warns on ordinary builds and fails release tags
(`OPENSHAPE_LICENSE_GATE=required`).

### Rebuilding the iOS app with modified libraries

For anyone who got OpenShape for iPhone or iPad and wants to use it with a
modified Qt, Open CASCADE or PlaneGCS, as the LGPL allows (docs/LICENSING.md).
These are the scripts CI runs for every build (`.github/workflows/ipad.yml`);
the variations for modified libraries and your own signing (marked below)
have not been run on a Mac yet. You need a Mac with Xcode 26 or newer,
CMake, Ninja and Python 3 (`brew install cmake ninja`), and an Apple
Account (a free one installs on your own devices for 7 days at a time; the
Apple Developer Program for a year).

1. **The source of your version.** About → Licenses → "Your rights to the
   LGPL libraries" names the release tag (or commit) of your copy:

   ```bash
   git clone --branch v0.3.0 https://github.com/SamuelAirs/openshape
   cd openshape
   # the libraries' exact sources, from the same release page:
   curl -LO https://github.com/SamuelAirs/openshape/releases/download/v0.3.0/OpenShape-0.3.0-ios-sources.tar
   tar -xf OpenShape-0.3.0-ios-sources.tar     # -> ios-sources/
   export OPENSHAPE_SOURCES_DIR=$PWD/ios-sources   # build from these instead of downloading
   ```

   A TestFlight build between releases names a commit instead: `git clone
   https://github.com/SamuelAirs/openshape && git -C openshape checkout
   <commit>`, then `scripts/ios/mirror-sources.sh ios-sources` downloads
   and checks the archives that commit's `scripts/ios/sources.txt` pins
   (the release whose `sources.txt` is the same has copies of them).

2. **Open CASCADE, FreeType, libzip** (and the header-only json, Eigen):

   ```bash
   scripts/ios/build-deps.sh ~/openshape-ios-deps ~/openshape-ios-work
   ```

   Each library is unpacked once into `~/openshape-ios-work/<name>`
   (`occt`, `freetype`, `libzip`, `json`, `eigen`) and built into
   `~/openshape-ios-deps`. *To modify one* (not run yet): change its
   source in that folder and run the same command again; a folder that is
   already there is built as it is.

3. **Qt.** The Qt Company's build, as CI uses it:
   `scripts/ios/install-qt.sh 6.11.2 ~/Qt`. *A modified Qt* (not run
   yet): unpack `qtbase-6.11.2.tar.xz` (and `qtdeclarative`, `qtsvg`,
   `qtshadertools`) from `ios-sources/`, change it, build Qt for macOS
   (the host tools) and then Qt for iOS from it, as Qt documents
   (<https://doc.qt.io/qt-6/ios-building-from-source.html>:
   `configure -platform macx-ios-clang -release -qt-host-path <host Qt>`),
   and install both.

4. **PlaneGCS** is in the source: change `third_party/planegcs`.

5. **The app**, with your own bundle identifier (Apple ties OpenShape's to
   its developer's team; *not run yet*):

   ```bash
   OPENSHAPE_BUNDLE_ID=com.example.openshape \
       scripts/ios/build-app.sh ~/Qt/6.11.2/ios ~/openshape-ios-deps
   # a self-built Qt: QT_HOST_PATH=<your Qt for macOS> scripts/ios/build-app.sh <your Qt for iOS> ~/openshape-ios-deps
   open build/ios/OpenShape.xcodeproj
   ```

   In Xcode: the `openshape` scheme, your iPhone or iPad as the
   destination, Signing & Capabilities → your team → Run. On the device,
   the first time: Settings → Privacy & Security → Developer Mode.

## Other platforms — not yet verified

The CMake project uses only `find_package` for OCCT (≥ 7.8 recommended),
Qt ≥ 6.8 (Core, Gui, GuiPrivate, Qml, Quick, QuickControls2, ShaderTools),
nlohmann_json, libzip, Eigen3 and GTest, and needs a C++23 compiler for the
vendored solver, so Linux distribution packages and Homebrew
should work with the `linux` preset. This has **not** been run yet.
