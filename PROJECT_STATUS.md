# Project status

_Last updated: 2026-12-21, night (FoldForm 0.3.3 is on the App Store;
this branch, `polish`, is 0.4.0 with Measure and without Scan, not tagged.
Its last round before the tag is **written, reviewed, built and tested
whole on this PC**: Fold, Level and Camera marked Beta on the owner's word,
the Level reading level on any edge with rotation locked, Measure laid out
for a phone held sideways, the fix for the release build's stop, and a
Windows package that opens photos. Still owed, each on the owner's word:
the push for GitHub's compile, the Windows release run by hand there, the
tag, and his check of the tag's build ("What is left before the tag" in
the newest session report)). New here?
Read the three newest session reports under "Handoff", then BUILDING.md
("Windows" steps 3, 5 and 6, "What a push starts on GitHub", "Before
tagging a release") and the first page of docs/LAUNCH_CHECKLIST.md;
"Blockers" below is the launch's history._

## Blockers: waiting on the owner

Decided on 2026-10-31: the product is **FoldForm** (code, repository,
executable and file format keep the name OpenShape, TD-154), version
**0.3.0**, contact **ayers177@gmail.com**, and the App Store app is **free
for one project** with a one-time in-app purchase **Unlimited Projects**
(product ID `io.github.samuelairs.openshape.unlimited`, USD 9.99).

**FoldForm's side is ready** (audited on 2026-10-31, read-only, nothing
rebuilt): **build 54** is the build to submit. GitHub's public record of
ipad.yml run 41224892140 (tag `v0.3.0`, commit 5ebed49) says "build 54
from v0.3.0 uploaded" (59 MB, iOS 17+, iPhone and iPad, Xcode 27.1,
license gate PASS 15/15); Apple's processing of it is visible only in App
Store Connect. The tagged code has the display name FoldForm, version
0.3.0, exactly that product ID, Restore purchase on the sheet and in About,
About → Licenses with the source offer, `ITSAppUsesNonExemptEncryption`
NO, and no network code or analytics. The GitHub release v0.3.0 is
published with `OpenShape-0.3.0-ios-sources.tar`; every link in the app
and the listing answers (privacy policy and support page with the email);
the texts fit Apple's limits; the screenshots (iPhone 1320 x 2868, iPad
2752 x 2064) and `docs/appstore/iap-review.png` are at sizes App Store
Connect accepts. The headless suite on `main` (the tag's code at 0.3.1):
844/844.

**Done by the owner (2026-10-31, about 23:05):** the Paid Apps Agreement
is **Active**, the Small Business Program enrollment is sent, and the DSA
status is **not a trader**. Build 54 shows as processed in App Store
Connect and no email from Apple reported a problem.

**Done by the owner (2026-11-01, 04:21 to 04:48 UTC):** the in-app
purchase, Free with the availability (all except China mainland and the
27 EU countries), and the tries on build 54 (the real price and the sandbox
purchase, the share sheet, opening from the Files app: passed, the owner's
word; Restore on the iPad still owed, not blocking).

**Submitted (the owner, 2026-11-04):** FoldForm 0.3.0, build 54, with the
in-app purchase, **waiting for App Review**. Next for the owner: Release
once approved, and the open items in
[docs/LAUNCH_CHECKLIST.md](docs/LAUNCH_CHECKLIST.md) (the Duo screenshots
for the next version, his word on the description's Duo line, Restore on
a second device, the Duo log; the featuring nomination's text is ready in
docs/APP_STORE.md, section 3b).

**The owner's answers (2026-10-31):** Apple's standard EULA (docs/EULA.md
is not used: a custom EULA would publish the address and phone); the EU
left out, not a trader; 6.3" iPhone screenshots only if App Store Connect
asks, taken by the owner on the iPhone 16 Pro (1206 x 2622; the six scenes
in docs/APP_STORE.md, section 3), not rendered; the written source offer
gives ayers177@gmail.com from 0.3.1 (TD-102, "0.3.1" below).

**0.3.1 on TestFlight:** `main` was pushed on 2026-11-04 after the
submission (e6576ff, 18 commits: the release commits, the audit's docs,
the Duo fixes). All three runs succeeded: CI #64 (Windows and macOS compile, Apple Clang included), iPad #55 (59 MB, iOS 17+, uploaded as build 55: "for internal and external testing, not for App Store review") and Release #12 (the Windows build). TestFlight build **55** (ipad.yml run
41390634324) is version 0.3.1 for the owner's Duo; its What to Test is the
marked block in docs/APP_STORE.md. The live privacy policy now has its
current date.

**The owner's Duo answers (2026-11-02, his notes on the Duo Apps Run
Sheet, and his Duo log):** the description's Duo line is right ("Yep");
Restore has no button on the Duo because it already bought (as designed;
Restore needs a device that never bought, the iPad); **File → Open closed
the app on the Duo** (builds 54 and 55; it works on his iPad; no crash
report found, cause unknown, TD-158), so on iOS File → Open is now Home,
which lists the projects in the app folder and its folders (on main, for
build 56). The log: Pen mode was on in build 55 (a Pencil touch turns it
on; then fingers only move the view), Shell failed five times with an
invalid shape, and FoldForm's window on both Duo displays is 84 x 34 pt
smaller than the screen with no safe areas (inner 867x635 of 951x669,
outer 382x644 of 466x678: black bars at the right and bottom). Cause:
Qt keeps a maximized window (every window on iOS) inside the safe areas
unless it has `Qt::ExpandedClientAreaHint`; main.cpp sets it on iOS since
build 57 (TD-150; the real insets come with the next log). Build 55's five
checks then passed (his Board ticks, 2026-11-02).

**Samples and the Duo's Open (2026-11-02, evening, for build 58):** Home's
Open... still found no files on the Duo, and the owner pointed to
Dualtop's workaround: on the Duo (told by its screens' sizes) Open... and
Import STEP... now explain sharing from the Files app, with Open Files
(TD-158). The owner asked for five complex, good-looking sample projects
with the app: Lamp shade, Twisted vase, Electronics box, Phone stand and
Honeycomb organizer, built step by step in `src/samples/Samples.cpp`
(sized sketches, construction planes, Revolve, Loft, Shell, fillets,
holes, text, Mirror, patterns, a subtracted window body), shipped as
`resources/samples/*.openshape` (written by `OpenShape --write-samples`,
checked by `test_samples` against a fresh build), listed on Home and
opened as unsaved copies; they never count toward the free project
(purchase scenario), and Save keeps one under its name. Verified: 858/858
headless, the `samples`, `purchase` and `homefolder` scenarios; the full
real-UI run below. Not tried on a device.

**Loading card and the first polish pass (2026-11-03, for build 59):**
build 58 passed on the owner's Duo ("Everything is working!"). He asked
for a loading screen ("Sometimes projects take a while to load ... it
looks like it freezes") and a polish pass ("especially the file menu ...
This should look premium"). Opening a project, a sample or a recovery copy
and reading a STEP file now run on a worker thread
(`AppController::runInBackground`, TD-164) while `LoadingOverlay.qml`
shows the project's preview, its name and a sweeping bar; the loader adds
bodies in the order they use each other and the display meshes are made
on the worker too. Measured on the PC (`OPENSHAPE_LOG=debug`): the lamp
shade took 17 s to open, 15 s of it one boolean (16 windows cut from a
shelled wall, whose inside is an offset surface); it is now its sized
wall revolved (two arcs about one center) with the windows as one wedge
patterned in a sketch on a construction plane, and opens in 2.3 s. A
restored sample keeps its name. The look: `AppMenu`/`AppMenuItem` (white
cards, soft shadow, an icon per row, shortcuts, Delete... in red) for the
File, Open Recent, plane and Home card menus; an original line-icon set
(`LineIcon.qml`, TD-9) on every palette tool, Undo, Redo, Help and Home's
buttons; panels and Home's cards on soft shadows (`Theme.qml` tokens).
`--hide-ui` renders the model alone for marketing
(`scripts/dev/marketing_samples.py`: the five samples turning, stills, a
showcase picture and a vertical reel in `docs/marketing/samples/`). On a
phone the sketch tools are icons alone (six and more in sight beside Select
and Trim). Verified: 859/859 headless, 4452 real-UI checks (the full run,
then the phone scenarios again after the sketch strip's icons). Pushed on
the owner's word (main `ab57b4b`): CI 68 compiled Windows and macOS, iPad
run 59 uploaded build 59 to TestFlight with QtQuick.Effects and
QtQuick.Shapes linked. Not tried on a device yet.

**Blender renders (2026-11-03, after build 59):** `tools/export_bodies`
writes each body of a project as STL; `scripts/dev/marketing_blender.py`
renders the five samples in Blender 4.5 (Cycles on the RX 7800 XT through
HIP): a still each, the five together, and 8 s turns of the lamp shade
and the vase, in
`docs/marketing/blender/` (docs/MARKETING_RENDERS.md, piece 8). Committed
locally; it goes up with the next app change.

**Build 60 (2026-11-03, afternoon), from the owner's round on build 59:**
his log (three runs on the Duo, about 14 folds and unfolds, no crash,
every sample open in under 0.7 s, the lamp shade in 0.65 s) and 22
screenshots (iCloud Drive/Foldform). He draws with his Apple Pencil on the
Duo ("It works great"). Fixed: turned tall (669 pt), the top bar ran into
the Model panel: the bar drops its title when it would not fit beside the
panel, and the panel goes below whatever still reaches it on the top row
(`modelPanelTop`, a sketch's tool bar included); with the panel open on
the inner display the value box and its actions were wider than the room
between the palette and the panel and took the top bar's corner: they wrap
to that column (`columnWidth`); a long Model panel ran under the view
cube, and a sketch's marks showed through it: it ends above the cube and
draws over the sketch overlay. His "perpendicular to the face going
outward, generally": a fillet or chamfer arrow now stands out of the edge
(`geom::edgeOutward`: the faces' normals taken at the edge, where before
the curved faces' own middles counted and the arrow pointed into the
part), Shell's arrow out of the opened face, and a curved face's arrows
start on it (`arrowBaseOnFace`; the centroid lay inside the part). His "a
small arrow to the left side toolbar. I forget sometimes I can scroll":
`ScrollHint.qml`, a chevron at the palette's edge that has more (both
palettes, the phone strips too; only a sign, so a tool half under it
still takes the tap: the construct scenario's Axis button at the
desktop palette's bottom edge caught that). The Duo scenario uses the
measured insets, checks that no control of a regular window covers
another (the keypad not yet, TD-165) and opens the honeycomb with its long
Model panel, taps a wall and the palette's arrows (340 checks).
docs/APP_STORE.md 3b lists the Duo screenshots for the new samples: all
six are in `docs/appstore/duo/` (two from 59, four from his eleven on 60,
the evening of 2026-11-03). Verified:
861/861 headless, 4525/4525 real-UI checks (the full run). Pushed on the
owner's word (main `1be3626`, with the listing's Apple Pencil on the Duo):
CI 69 compiled Windows and macOS, iPad run 60 uploaded build 60 (license
gate 15/15). Sam ticked all five of its checks on his Duo. App Review takes only a release
tag's build: 0.3.1 is submitted with the `v0.3.1` tag's, on his word.

**Device testing after submitting:** the Duo steps in docs/IPAD.md ("The
iPhone Duo", 7: selecting in a sketch; 8: send Logs/openshape.log), which
decide the first 0.3.1 fixes ("Next" below).

## Current milestone

**Milestones 0, 1 and 2 complete; Milestone 4 core (editable history) done;
Milestones 3 and 5 mostly done; v0.2.0 published (2026-09-27); v0.3.0 tagged
and released on GitHub (2026-10-31).** The
universal iPhone/iPad app runs on the owner's devices through TestFlight;
since 2026-10-30 it is built with the iOS 27.1 SDK for the iPhone Duo. A
free App Store release with an in-app purchase (FoldForm 0.3.0) went out
on 2026-11-06; **0.3.3 is the version on the App Store, and 0.4.0
(Measure) is on `polish`, its build stage done on this PC, waiting for the
owner's word to push and to tag** (the session reports of 2026-12-21,
night and morning, and of 2026-12-19).

## Handoff: where we left off

### Session report (2026-12-21, afternoon to night): the last round before the tag, built, tested whole and mended

**Where it stands.** The afternoon wrote this round without a build (the
PC was taken by other work). The evening compiled it for the first time:
nothing stopped either build, and the headless tests and the scenarios it
changed passed. Two reviews (one of the code, one of the documents and the
release order) and the first pictures then found more to mend, most of it
in how Measure lays itself out on a phone held sideways. That was mended,
built and run again the same evening. The night ran the whole build stage
on the result. **The on-screen run passed whole (6437 of 6437), and so did
the headless tests, the package's license gate, the installer and its
test. One thing had slipped past all of them: the packaged Windows app
could open no photo (item 20). That is mended, and the packaged app has
now passed the whole on-screen run itself (6437 of 6437).** Owed before the
tag, each on the owner's word: the push for GitHub's compile, and the
Windows release run by hand there ("What is left before the tag", below).
None of this round was on a device.

**Nothing is pushed, tagged, submitted, published or written to App
Store Connect.** The commits are on this PC's `polish`, ahead of
`origin/polish` (`2395827`), each with `[skip ci]`.

**The owner's words (2026-12-21).** "FoldForm's Fold, Level and Camera:
Label them as beta." "FoldForm's Measure screenshots: Fine as they are."
"FoldForm's parked outline branch: Keep it for after 0.4.0." The rest of
the round answers a review of `polish` made that morning and checked a
second time (findings B1 to B7), and the release build's stop.

**What the afternoon changed, commit by commit.**
1. `796725f` **The release build's stop.** `src/measure/CMakeLists.txt`
   turns `-Warray-bounds` off for `ScanStereo.cpp` alone, on GNU
   compilers: the lines the morning's report proposed. Read again first:
   a view gets one pair per neighbour and `selectNeighbours` keeps at most
   four, so `costs[4]` cannot be passed; the compiler cannot see that
   across the two functions. Everywhere else the warning stays an error.
2. `abe07f3` **The Level with the phone's rotation locked (B1).** Standing
   on a long edge it read 90.0 on a level shelf: the angle was taken from
   the window's bottom edge, and the window had not turned.
   `measure::tiltFrom` now folds the standing angle to the nearest quarter
   turn (`Tilt::edgeDeg`, -45 to 45) and keeps which of the window's edges
   is down (`edgeQuarter`); `measure::standingEdge` makes that the
   device's edge, and the standing calibration is kept by it
   (`src/ui/MeasureLevelCalibration.cpp`). Offsets already kept stay
   valid, and a window that turns with the phone reads as before. Two
   unit tests (`Level.StandingOnAnyEdgeWithoutTheWindowTurning`,
   `Level.TheStandingEdgeIsTheDevicesWhicheverWayTheWindowIsTurned`);
   `measurelevelcal` stands the phone on a long edge with the window not
   turned, calibrates there and reads 0.0 on a level shelf.
3. `c96d70c` **Make sketch, Make box and Place in design, from Measure
   opened over Home (B2),** land in the design
   (`MeasureScreen.closeToDesign()`, six call sites). Before, Measure
   closed back onto Home with the new shape out of sight behind it. It
   opens no way round the one free project: Home's own Back shows the same
   design, and saving still passes the purchase gate.
4. `adebafa` **Import STL on the iPhone Duo (B3).** Its file picker shows
   no files, and File, Import STL showed the card for sharing a project
   from the Files app, which cannot bring an STL in. The card now says so
   ("No STL Import on This iPhone Yet"), what to do instead, and has OK
   and no Open Files button. `homefolder` checks it.
5. `bfdd584`, `cb4c5ef` **Check with a card on a small phone held upright
   (B4).** On an iPhone SE and the Duo's outer display the card's outline
   is longer than the screen has room for, and its handle was below the
   screen. The card now says "Turn the phone sideways, with its rotation
   lock off: held upright, this screen is too short for the card's
   outline." (`CardCalibration.turnSideways`, from the window and the
   scale; an ordinary iPhone is not told). `measure` checks 375 x 667 both
   ways round. **The iPad mini 5 (B6):** no code; the documents say to do
   the card check first there.
6. `4912e1c` **Placed photos (B5).** Every photo placed in a design left a
   copy in the app's data folder (`measure/reference_*.png`) that nothing
   removed. Nothing can read such a copy again (the picture's bytes go
   into the document at once; undo and redo, the recovery copy, the
   project file and reopening all take them from there), so no copy is
   made any more, and a start removes the ones earlier builds left.
   `measure` and `measurephotoviews` check both.
7. `22fc85e` **Beta.** Fold, Level and Camera carry a small "Beta" under
   their names in the row of tools (`MeasureSegmented.qml`, for entries
   with `beta: true` in `MeasureScreen.instruments`); a screen reader is
   given "Level, beta" (`Accessible.name`). One line says what it means,
   "Beta: less tested on real devices. Check anything important another
   way.": under the readout's caption (`measureBetaNote`), and in the
   Camera itself while a narrow window has no readout (`cameraBetaNote`).
   Ruler and Photo are unmarked; every `objectName` is as it was.
   `measure` checks the row, the mark, the spoken name and the line for
   every tool at every size.
8. `0fd106a` **The order after the tag (B7).** As it was written, `main`
   moved to the tagged commit, and that push would have uploaded a second
   TestFlight build of 0.4.0. Now: the tag alone; when its two runs have
   passed, one `[skip ci]` commit raises the version, `polish` is pushed,
   and only then `main` (BUILDING.md, "Before tagging a release", steps 4
   and 6; docs/LICENSING.md; docs/LAUNCH_CHECKLIST.md, with a new look
   before Submit: `main` is at `polish`, and the linked privacy page shows
   the Measure section).
9. `fc136c1` **`AGENTS.md` and `CLAUDE.md` removed again.** What a
   maintainer needs from them is BUILDING.md's "What a push starts on
   GitHub".
10. `b7a9fcc` three older paths in the documents, written relative to the
    repository; then this page and docs/MANUAL_TESTS.md.

**What the evening mended, commit by commit.**
11. `eeee950` **The Level, calibrated while the window turns.** With
    rotation not locked the window turns a moment after the phone is stood
    on a long edge (how long was not measured). Since item 2 the angle no
    longer jumps then, so one hold can span the turn, and the calibration
    averaged gravity from two frames: an offset up to 5 degrees wrong could
    be kept. The readings are now averaged in the device's own frame.
    `measurelevelcal` turns the window in the middle of a hold.
12. `44009a8` **No photo file stays behind.** A picture that Windows
    would not delete at that moment (a view's small picture still loading)
    was never tried again: each acceptance run left one in
    `%TEMP%\measure`. Now it is, when the app quits, and a photo that is
    still being copied or straightened at that moment is removed too.
13. `491581a` **Measure on phones held sideways and on small
    displays** (docs/MEASURE.md, "Phones held sideways"). The Level was
    drawn over itself on every phone whose window had turned; a Camera
    outline's values pushed Keep below the screen, and a value box's Use
    was out of reach after a circle on a photo; on an iPhone SE and the
    Duo's outer display the readout covered the Ruler's scale; the
    caliper's Cancel and Calibrate lay under the hold on the Duo's outer
    display. The Beta line had made the second a little worse; the rest
    was there since Measure was written. Three drawings were cut and are
    whole: the Fold's upright half, the lengths at the sides of a Camera
    outline, the Level's edge near 45 degrees. `measure` and
    `measurelevelcal` now visit phones held sideways, the caliper's
    calibration on the Duo's outer display and the Level's tightest places.
14. `c92dc7a` **Check with a card:** no binding loop (it left the outline's
    room one line short after turning back), and sideways the card's size
    is written clear of the fine steps.
15. `db761d6` **Checks:** Make box and both ways of placing photos are
    tried from Home as well, not only the Ruler's circle.
16. `45ac7b2` **Words:** the STL card on the Duo says what does work (the
    project from another device, or the part shared as a STEP file); the
    help card says that an edge reads up to 45 degrees.
17. `7ea9665` **The store texts:** the App Store listing calls Level, Fold
    and Camera new and never beta (guideline 2.2); see "The store texts".
18. `ba5cd88` **The privacy policy and the user guide** say exactly what
    Measure keeps. The afternoon's text was wrong for Windows (an opened
    photo is copied too) and for what Clear does.
19. `a7be664` **BUILDING.md, docs/IPAD.md, the README and ci.yml's
    first lines** say what GitHub really runs, the release check as the
    tag's run does it, how to clear up after an installer test that
    stopped half way, and what waits for the owner's word. Then
    docs/MEASURE.md, the debt list, the manual tests, the development log
    and this page.
20. `dc53072` **The Windows package opens photos.**
    `scripts/package-windows.sh` removed every image plugin of Qt but
    SVG's, as it did before Measure, when no part of the app read a
    picture. Photo keeps each picture it opens as an upright JPEG copy, so
    the packaged app could open none, a PNG included ("The photo couldn't
    be copied for measuring."), and the tag's Release run would have
    published that package. The script now keeps the JPEG plugin and stops
    when it is missing; libjpeg-turbo comes into the package with it
    (BSD-like: the license gate passes, and THIRD_PARTY.md has the line its
    license asks for). It was found by reading the script after everything
    had passed. BUILDING.md's list before a tag now has the packaged app's
    own on-screen run, the one check that sees such a thing.

No existing check or test was removed, skipped or loosened in either
half. Known limits of this round: TD-184 (the Level's fold: a slope over
45 degrees reads from the next edge round, the drawn edge with rotation
locked, Keep as reference), TD-185 (no STL on the Duo), TD-186 (the card
check on small phones; the iPad mini 5), TD-187 (the Beta labels and how
they come off), TD-188 (two tight layouts: the Ruler's Circle on a phone
held sideways, the Camera on the Duo's outer display without LiDAR).

**What has run (this PC, the evening of 2026-12-21; GCC 16.2.0, `-j 10`).**
- **First, the afternoon's code** (`b9d10b5`): both presets built with
  warnings as errors and no extra flag, no warning (the first proof of
  item 1); 1008 of 1008 headless tests (the morning's 1006 and the two new
  ones); the four changed scenarios 979 of 979 (`homefolder` 48, `measure`
  545, `measurephotoviews` 245, `measurelevelcal` 141); their pictures
  looked at.
- **Then the mended code** (`45ac7b2`): both presets built again the same
  way, no warning; 1008 of 1008 headless tests on the release build;
  eleven scenarios, all that open Measure among them, 1832 of 1832 checks
  (`measure` 700, `measurelevelcal` 194, `homefolder` 48,
  `measurephotoviews` 245, `measuredesign` 113, `projectmeasurements` 238,
  `measurescan` 87, `measureautooutline` 58, `measurecamerascreen` 28,
  `referencephoto` 114, `userguide` 7), and the four changed ones once more
  on the commit itself (1187 of 1187). The new and the changed pictures
  looked at. A run no longer leaves a file in `%TEMP%\measure`.
- **The new checks, tried on the old code** (the afternoon's `src/ui` put
  back for one run): 37 checks of `measure` failed there, among them Keep
  and Use below the screen, the readout over the Ruler's scale, the
  caliper's buttons under the hold and the photo a quit left behind; and
  `measurelevelcal` stuck at the calibration over a turn of the window
  ("Stand it on the same edge as before.").
- `python scripts/dev/check_lambda_captures.py`: only the known line,
  `Duo.cpp:534` (and so exit code 1; Clang takes that line).
  `python scripts/dev/check_appstore_texts.py`: 13 of 13. Both once more
  at the start of the night.

**The build stage, whole (the same PC, 19:24 to 21:13).** First on
`38be478` (the app's code is that of `45ac7b2`; the commits between are
documents), then on `dc53072`, which changes only the packaging script and
documents.
- **Both presets**, warnings as errors, no extra flag: nothing left to
  compile (ninja's word). **Headless: 1008 of 1008** on the release build,
  1007 of 1007 on the development build (it has no test of the own
  OpenCASCADE); the release build's 1008 once more on `dc53072`.
- **The whole on-screen run: 6437 of 6437 checks in 63 scenarios**, exit 0,
  25.5 minutes (19:41 to 20:06; `build/acc-040b`, the log beside it). Qt's
  warnings are the five kinds of 2026-12-19 and no new one; no photo file
  was left behind.
- **Its pictures** (568): all 199 of Measure's opened and looked at, every
  tool at every size, and about a hundred of the rest (Home, the File menu,
  sketches, bodies, the samples, Preferences, About, the purchase sheet; at
  the sizes of an iPhone SE, an iPhone, the Duo's two displays, an iPad and
  the desktop). A program compared them with 2026-12-19's: outside Measure
  nothing differs but a fading message, a date, the commit in About,
  what lies under the pointer, and the keypad beside a photo's Set scale
  card, which in some runs lies over its buttons (TD-189, older). Three small things in them, none in the way
  of anything, are in TD-188.
- **The package**: `License gate: PASS`, 272 files, 195 MB, 25 MSYS2
  packages. **The installer** as a test build (45 MB), and **its test: 42
  of 42**, on the package before item 20 and again on the one after it.
  Nothing of the test is left: no installed program, no Start-menu
  shortcut, no file type; the owner's own desktop shortcut is untouched.
- **The packaged app itself**, with nothing but Windows on `PATH`. Before
  item 20: 742 of 809 in `measure` and `referencephoto`, 67 failed for want
  of a photo. After it: **the whole run, 6437 of 6437**, 25 minutes
  (`build/acc-040b-package`).

**What is left before the tag, each on the owner's word.** From Git Bash in
the repository root. If anything outside the documents changes after
`dc53072`, the build stage comes first again (BUILDING.md, "Before tagging
a release", step 4, and the whole on-screen run of the build folder).

1. **The push, for GitHub's compile.** Every commit of this round carries
   `[skip ci]`, and GitHub reads the newest commit of a push, so one more
   goes on top: empty, with neither `[skip ci]` nor `[testflight]` anywhere
   in its message.

   ```bash
   git switch polish && git fetch origin
   git status -sb                          # "## polish...origin/polish [ahead N]" and nothing under it
   git rev-parse origin/polish             # 2395827...: nobody pushed in between
   git commit --allow-empty -m "0.4.0: tested whole on the PC; GitHub compiles it" -m "Co-Authored-By: Claude Code <noreply@anthropic.com>"
   if git log -1 --format=%B | grep -q -i -E '\[(skip ci|ci skip|no ci|skip actions|actions skip|testflight)\]'; then echo "STOP: do not push this"; else git push origin polish; fi
   sleep 60; gh run list --commit "$(git rev-parse HEAD)"    # two runs, CI and iPad
   python scripts/dev/ci_status.py watch HEAD                # returns when the first of the two is done
   python scripts/dev/ci_status.py watch HEAD                # at once again, for the other
   python scripts/dev/ci_status.py status HEAD               # both "completed success"
   python scripts/dev/ci_status.py report "$(gh run list --workflow ipad.yml --branch polish --limit 1 --json databaseId --jq '.[0].databaseId')"   # "License gate: PASS"; "Upload to TestFlight" skipped
   ```

   The fifth line pushes only a clean message; if it says STOP, change the
   message first. The push starts CI
   (Windows and macOS, compile only: 20 and 8 minutes on 2026-12-19) and
   iPad (the iOS archive, about 40 minutes when its libraries' cache has
   expired; it takes a build number and uploads nothing). (`watch` waits
   for a run that finishes after it was started: once `status` shows both
   completed, it would never return.) (Seen here twice: `94eecb8`,
   2026-11-02, and `ab57b4b`, 2026-11-03, were each pushed over a `[skip
   ci]` commit and started both.) (Item 19 changed a comment in `ci.yml`.
   Changes to the workflow files have gone up from here before; should
   GitHub refuse this one, stop there and tell the owner.)
2. **The Windows release with GitHub's compiler**, before the tag (about
   three quarters of an hour; an artifact, nothing published). No Release
   run has compiled Measure yet (`v0.3.3` has no `src/measure`), and the
   tag's run is the one that publishes.

   ```bash
   gh workflow run release.yml --ref polish
   sleep 60; gh run list --workflow release.yml --branch polish --limit 1   # in progress, on the commit just pushed
   python scripts/dev/ci_status.py watch HEAD                               # returns when it is done
   ```

(Should the push start nothing all the same, `gh workflow run ipad.yml --ref
polish` compiles the iOS app by hand and uploads nothing. `ci.yml`, and with
it the macOS build, has no run by hand.)

**On the owner's words "tag FoldForm 0.4.0": the commands, in order.** Not
before both steps above are green. From Git Bash in the repository root.
(This replaces steps 2 to 4 of "The order from here" in the morning's
report, and steps 3 and 4 of the 2026-12-19 list.)

1. Where things are; nothing changes yet.

   ```bash
   git switch polish && git fetch origin
   git status -sb                          # exactly "## polish...origin/polish": nothing ahead, behind or changed
   git rev-parse HEAD origin/polish        # the same commit twice
   gh run list --branch polish --limit 4   # the newest CI and iPad runs: completed, success
   grep -n "VERSION 0.4.0" CMakeLists.txt  # one line
   git tag -l v0.4.0                       # prints nothing
   git ls-remote --tags origin v0.4.0      # prints nothing
   ```

   Only documents may have been committed after the commit those two runs
   compiled (`git diff --stat <that commit> HEAD` lists `.md` files and
   `docs/` alone). Without a login for `gh`: `python
   scripts/dev/ci_status.py status <that commit>`.

2. The changelog's date. This commit gets the tag, so its message must
   have neither `[skip ci]` (GitHub starts no run for a tag whose commit
   says so) nor `[testflight]`.

   ```bash
   day=$(date +%F)
   sed -i -E "s/^## 0\.4\.0 \([0-9-]+\)$/## 0.4.0 ($day)/" CHANGELOG.md
   git diff --stat                         # CHANGELOG.md alone, one line changed
   git commit -am "CHANGELOG: 0.4.0 dated $day, for its tag"
   if git log -1 --format=%B | grep -q -i -E '\[(skip ci|ci skip|no ci|skip actions|actions skip|testflight)\]'; then echo "STOP: do not tag this commit"; else git push origin polish; fi   # documents only: starts no run
   ```

   The fifth line pushes only a clean message; if it says STOP, go no
   further. (If the heading has
   today's date already there is nothing to commit: add `--allow-empty`,
   so that the tag never lands on a `[skip ci]` commit.)

3. The tag, alone. Never `git push --tags`.

   ```bash
   git tag -a v0.4.0 -m "FoldForm 0.4.0: Measure"
   git push origin v0.4.0
   sleep 60; gh run list --commit "$(git rev-parse HEAD)"   # two runs on v0.4.0: iPad and Release; no CI
   python scripts/dev/ci_status.py watch v0.4.0             # returns when the first of the two is done
   ```

   Start `watch` again at once for the other one. (It waits for a run that
   finishes after it was started: once `status v0.4.0` shows both
   completed, it would never return.)

   iPad makes the one new TestFlight build, 0.4.0 (N), N being the run's
   number (about 40 minutes: a tag cannot read `polish`'s caches, so its
   libraries are built again). Release makes the Windows files and
   publishes the GitHub pre-release with `OpenShape-0.4.0-ios-sources.tar`
   (about three quarters of an hour: v0.3.3's took 43 minutes, 31 of them
   OpenCASCADE built again).

4. When both have passed:

   ```bash
   python scripts/dev/ci_status.py status v0.4.0             # "RUN iPad #N [id]" and "RUN Release #M [id]", both "completed success"
   python scripts/dev/ci_status.py report "$(gh run list --workflow ipad.yml --branch v0.4.0 --limit 1 --json databaseId --jq '.[0].databaseId')"   # its notices: "build N from v0.4.0 uploaded", "License gate: PASS"
   gh release view v0.4.0 --json isDraft,isPrerelease,assets # not a draft, a pre-release, OpenShape-0.4.0-ios-sources.tar among the assets
   ```

5. Only then the version, on `polish` first:

   ```bash
   sed -i 's/^    VERSION 0\.4\.0$/    VERSION 0.4.1/' CMakeLists.txt
   sed -i '0,/^## 0\.4\.0 (/s//## 0.4.1 (unreleased)\n\nNothing yet.\n\n&/' CHANGELOG.md
   git diff --stat                         # CMakeLists.txt one line; CHANGELOG.md four lines added
   git commit -am "Version 0.4.1 after the v0.4.0 tag (BUILDING.md, Before tagging a release, step 6) [skip ci]"
   git push origin polish                  # [skip ci] on the newest commit: no run
   sleep 60; gh run list --commit "$(git rev-parse HEAD)"   # names no run
   ```

   If that last line names a run, stop: leave `main` where it is until that
   is understood. (A run on `polish` uploads nothing, one on `main` uploads
   to TestFlight; it would be a build of 0.4.1 by then, not a second one of
   0.4.0. Since `dc53072` a push of `main` without `[skip ci]` would start
   Release as well, which publishes nothing from a branch.)

6. And `main`, as a command of its own, only when the last line of step 5
   named no run:

   ```bash
   git push origin polish:main             # a fast-forward with the same newest commit: no run, no upload
   sleep 60; gh run list --commit "$(git rev-parse HEAD)"   # names no run
   git fetch origin && git rev-parse origin/main origin/polish   # the same commit twice
   ```

   Then open
   https://github.com/SamuelAirs/openshape/blob/main/docs/PRIVACY.md: the
   heading "Measure: the camera, photos and sensors" is there. About's
   link and the listing's Privacy Policy URL open that page.

Never: `main` pushed before the version is raised (it would upload a
second 0.4.0 build to TestFlight); `[skip ci]` or `[testflight]` in the
tagged commit's message; `git push --tags`; `gh workflow run release.yml
--ref v0.4.0` (a run on a tag publishes); the iPad workflow started by
hand on `main` or on a tag (it uploads). If one of the tag's two runs
fails, read it first (`python scripts/dev/ci_status.py report <run id>`;
BUILDING.md, "Before tagging a release", step 5, for Release); a moved or
a second tag is the owner's call.

**0.4.0: the owner's check of the tag's build (about ten minutes on an
iPhone, then five on the Duo).** It replaces the list in the 2026-12-19
report: every line is as the code now is, in an order that needs nothing
twice. At hand: a playing card, a sheet of Letter or A4 paper, a ruler or a
part whose size you know, a thick part, a tape measure.
1. TestFlight: install 0.4.0 (N), N being the number of the tag's iPad run
   (not 72, which still has the Scan tab).
2. Home, New project, Box. The ruler button in the top bar opens Measure:
   the tabs are Ruler, Level, Photo and Camera, with a small "Beta" under
   Level and Camera. No Scan.
3. Ruler: Check with a card, stretch the outline to a playing card, Done.
   Then the jaws on the ruler or the part: right to about half a
   millimeter. Keep.
4. Level: it shows the line "Beta: less tested on real devices. Check
   anything important another way." Standing on its bottom edge: near 0,
   and HELD when still. Flat on a table: the bubble near the middle (the
   camera bump alone tilts a phone a degree or two).
5. Level, with the phone's rotation lock on: stand it on a long edge. Near
   0 again, and HELD (the side buttons can lift one end a little; before
   this build it read 90). Lock off, and the same edge again: the screen
   turns with the phone, and the number and the drawn edge stand side by
   side, nothing over anything else.
6. Photo: the card beside a flat part, Take photo (iOS asks for the camera
   once), the four corners, Straighten, Distance on a size you know: right
   to about a millimeter. Then Place in design: Measure closes, and the
   photo lies in the design.
7. The ruler button, Photo: the + beside "Top" starts the next photo. The
   thick part on the sheet of paper, taken at a slant: tap Letter (or A4)
   above the photo, Straighten, Height, its foot, its top. The field "Part"
   fills in.
8. Camera: the same Beta line, under Start. Start, two points on the table,
   Done: against the tape measure.
9. Close Measure. Tap a face of the box, the ruler button in the value box,
   measure, Use: the value is typed.
10. File, Export STL: the share sheet. File, Import STL: the file picker
    opens (Cancel is enough).
11. File, Home; on Home, Measure: Ruler, Circle, Make sketch. You land in a
    sketch with the circle, not back on Home.

On the Duo:

12. Opened: the tabs are Ruler, Fold, Level, Photo and Camera, with "Beta"
    under Fold, Level and Camera. Fold reads the hinge's angle; the Ruler
    runs across the opened display.
13. Folded and held upright: Ruler, Check with a card says to turn the
    phone sideways, with its rotation lock off. Sideways, lay the card on
    the outline and stretch it by the handle at its far end (say if the
    handle is hard to reach). Done, then a look at each tab that way round:
    say if anything is cut off or covered (how much of that display is free
    when it is held sideways was never seen).
14. In any design: File, Import STL shows the card "No STL Import on This
    iPhone Yet", with OK alone.

About's privacy link shows the Measure section only once `main` has moved
(the last of the tag's commands); until then it is 0.3.3's page.

**The store texts.** Six marked blocks of docs/APP_STORE.md changed, each
inside Apple's limit: promotional-text (168 of 170), description (3988 of
4000), whats-new (1568), beta-description (635), what-to-test (2239),
review-notes (3943 of 4000 bytes). The first three do not say beta
(guideline 2.2); the review notes explain the app's marks; TestFlight's two
(beta-description, what-to-test) say beta. Each is marked "changed
2026-12-21 for 0.4.0 (...): re-apply this block". The App Store tool's
listing file was not touched and still holds 2026-12-19's texts: the six go
into it before `new-version` (then `asc.py check --app foldform`).

**The store pictures: unchanged** (the owner's "Fine as they are"). All
eighteen and the purchase review picture were made on 2026-12-19 by
`scripts/dev/appstore_screenshots.sh` from the real window at the
devices' sizes (commit `d5b666c`; drawn photos, TD-95). Six of the
eighteen show the row of tools (the scenes measure-photo, measure-height
and measure-ruler, on each size), with Ruler or Photo chosen and Level and
Camera without the mark; none shows the Level, the Camera or the Fold
itself. A re-run of the script would draw the marks: not done.

**Waits for a device (nothing of this round was on one).** The marks and
the line on real screens, and VoiceOver saying "Level, beta"; the Level on
the four edges with the lock on, and with it off, where the screen turns;
Measure held sideways on an iPhone and on the Duo folded; the card check's
hint on an iPhone SE and the Duo folded, and the check done sideways there;
the STL card on the Duo; a placed photo after the app was ended and started
again.

**For Sam (none of it holds up the tag).**
- **The mark's look.** "Beta" is small and grey under the name, and a
  marked name sits a few points higher than Ruler and Photo beside it. In
  the pictures it reads well at every size.
- **The listing's words.** The listing does not say beta: it calls Level,
  Fold and Camera new and says to check an important measurement another
  way. The review notes tell Apple that they are complete tools and why the
  app marks them. The app's own marks are as he asked.
- **The privacy policy** changed (docs/PRIVACY.md, dated 2026-12-21): what
  is kept of a photo measured on, that a placed photo is in its project and
  nowhere else, and what the log and the settings hold. It is his policy,
  and his to read.
- **A start removes the hidden copies** that earlier builds left of
  placed photos. Nothing reads them, and they do not come back.
- **The Level on steep slopes.** Over 45 degrees it now reads from the
  nearer edge (a 60 degree ramp reads 30): the price of reading level on
  any edge with the lock on (TD-184).
- **The STL card on the Duo** advises an iPad or another iPhone. No try of
  Import STL on any iPhone or iPad is recorded (TD-185).

### Session report (2026-12-21): the Windows release check without windows; one compile stop

**Nothing is tagged, submitted, published or written to App Store Connect.
No code changed.** Commits of this day are documents, with `[skip ci]`.

**Ran on the PC** (`polish` `67b5aae`, the release preset against the own
OpenCASCADE, GCC 16.2.0, `-j 10`, 12:59 to 13:14; logs in
`build/relcheck-040-logs/`):
- **The release build stops.** `cmake --preset msys2-ucrt64-release
  -DOPENSHAPE_WARNINGS_AS_ERRORS=ON -DOPENSHAPE_BUILD_TOOLS=ON`, then the
  build: `src/measure/ScanStereo.cpp:735` (`std::sort(costs, costs + nc)`
  on `float costs[4]`, in the parked Scan engine) gives five
  `-Warray-bounds` warnings at `-O3`, and warnings are errors. A view has
  at most four pairs (line 623 clamps the neighbours to 1..4), so it reads
  as a false alarm. `release.yml` builds the same way, and CI's compiler
  was GCC 16.2.0 on 2026-12-19 (CI #79's log), so **the tag's Release run
  would very likely fail at Build**: no Windows files, no GitHub release,
  no iOS sources file. ci.yml's preset (`-O2`) does not show it, and the
  release preset had never compiled Measure's code (0.3.x's checks ran on
  branches without it).
- **It is the only stop.** With `-DCMAKE_CXX_FLAGS=-Wno-error=array-bounds`
  (every other warning still an error) all targets built, 4.5 minutes.
- **On that build:** the headless suite 1006/1006 (`ctest -LE gui -j 8`,
  103 s); the package `build/relcheck/OpenShape` (270 files, 193 MB,
  `License gate: PASS`); a **test-build** installer
  `build/relcheck/OpenShape-0.4.0-windows-x64-setup.exe` (45 MB, made with
  `OPENSHAPE_TEST_DESKTOP_DIR=build/relcheck/desktop`; its Comments field
  names that folder) and the zip. The build tree's cache is back to no
  extra flags, so the next release build shows the stop again.
- **Not run: the installer test** (it starts the app twice; Sam was at the
  PC). From the repository root, when the PC is free (two minutes):

  ```powershell
  powershell -NoProfile -ExecutionPolicy Bypass -File scripts\windows\test-installer.ps1 -Setup build\relcheck\OpenShape-0.4.0-windows-x64-setup.exe -InstallDir build\relcheck\Programs\OpenShape -PackageDir build\relcheck\OpenShape -TestDesktopDir build\relcheck\desktop -Screenshot build\relcheck\installed.png -TestRunningApp
  ```

  Read beforehand, nothing started: OpenShape is not installed for this
  user (the test refuses otherwise), and the owner's own desktop
  `OpenShape.lnk` exists (the test checks it stays). `build/relcheck` also
  holds 0.3.0's setup of 2026-10-31, which is **not** a test build: never
  give that one to the test. 42 checks passed in earlier releases. (Run
  that night on the newer setup: 42 of 42, the report above.)

**The fix, not applied** (a build file: the next lead's change, on Sam's
word; applied that afternoon as commit `796725f` and built that evening:
the report above). In `src/measure/CMakeLists.txt`, after
`openshape_set_warnings(openshape_measure)`:

```cmake
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    # GCC 16 at -O3 reports std::sort on planeCost's four costs (-Warray-bounds).
    set_source_files_properties(ScanStereo.cpp PROPERTIES COMPILE_OPTIONS "-Wno-array-bounds")
endif()
```

Checked without touching the repository: the file compiled by hand with
the release build's flags plus `-Wno-array-bounds` exits 0, and its object
file is byte for byte the one today's tests ran on; in a scratch CMake
project the option lands after `-Werror`, on that file only. Not checked:
these lines in this repository's build. A bound in the loop (`if (nc == 4)
break;`) did not quiet GCC.

**App Store, reads only:** 0.3.3 live; newest build 0.4.0 (72); no written
customer review; `asc.py check --app foldform`: listing matches its docs,
limits OK; `new-version` dry run: one write (0.4.0, manual release); `plan
listing` and `plan screenshots` still stop at "no editable iOS version";
`ready`: three age-rating questions unanswered (Apple wants them for an
update from 2027-01-15).

**The order from here** (replaces steps 2 and 3 of the 2026-12-19 list
below; steps 4 to 6 there stand). Each on Sam's word. (Later that day:
step 1 became "The build stage" and "What is left before the tag" in the
report above, and steps 2 to 4 its "commands, in order". Where the two
differ, the report above is right.)
1. The fix above; the release build again with no extra flag; `ctest -LE
   gui`; package; installer; `test-installer.ps1`. Commit without `[skip
   ci]` and push `polish`: CI and iPad compile (the iPad run takes a
   number and uploads nothing). `gh workflow run release.yml --ref polish`
   then builds the Windows release on GitHub's compiler and publishes
   nothing (an artifact only).
2. The changelog's date to the tag's day (`## 0.4.0 (YYYY-MM-DD)`), one
   commit, pushed: documents only, no run. **This commit gets the tag, so
   its message must not contain `[skip ci]`** (GitHub starts no run for a
   tag whose commit says so) **or `[testflight]`**.
3. `git tag -a v0.4.0 -m "FoldForm 0.4.0: Measure"` and `git push origin
   v0.4.0`: the tag only. It starts iPad (the one new TestFlight build) and
   Release (the public GitHub pre-release with the Windows files and
   `OpenShape-0.4.0-ios-sources.tar`); not CI. Both rebuild their
   libraries (GitHub holds caches for `polish` only, and a tag cannot read
   those): allow 40 minutes for iPad, well over an hour for Release.
4. Before anything goes to App Review: `gh release view v0.4.0 --json
   isDraft,assets` lists `OpenShape-0.4.0-ios-sources.tar`.

**Also this day:** what a maintainer needs to know of what starts a CI
build is in BUILDING.md, "What a push starts on GitHub", and what to read
first in the note at the top of this page.

### Session report (2026-12-19): 0.4.0 ready to tag, with Measure and without Scan

**The ask.** Sam, through the chat that is wrapping up his projects (his
"Go" of 2026-12-19): Measure's tools are "really good"; the one "where you
take a bunch of pictures and then the app is supposed to build it" (Scan)
is "not really working" and is dropped; then clean up and get an update
out. This session did everything up to the release tag and stopped there.
**Nothing is tagged, submitted, published or written to App Store
Connect.**

**Where things are.**
- **App Store:** 0.3.3, live. **TestFlight:** build 72 (0.4.0 from
  `polish` `7fea2ac`, 2026-11-14), which still shows the Scan tab: for
  testing only, never for review.
- **`polish`** (pushed to GitHub): 0.4.0 as it will be tagged. `main` (`80509c3`,
  the `v0.3.3` commit) is merged in, so `main` can fast-forward to it.
- **`parked/unverified-outline-2026-11-17`** (this PC only, one commit,
  `c274748`): not in 0.4.0; see "Left out" below.

**What changed, commit by commit.**
1. `1c30835` **`main` (0.3.3) merged into `polish`**: documents only
   (CHANGELOG, this page, APP_STORE, DEVLOG, MANUAL_TESTS, TECHNICAL_DEBT;
   CMakeLists keeps 0.4.0); nothing under `src/` or `tests/` changed,
   because `polish` already had 0.3.3's fixes.
2. `d70af10` **Scan parked.** `MeasureController::scanOffered` (false;
   `src/ui/MeasureController.h`, `scanOffered_`) decides whether Measure
   shows the Scan tab, and nothing in the app turns it on. The engine
   (`src/measure/Scan*`, `src/ui/MeasureScan.cpp`, `ScanPreview.*`, `qml/MeasureScan.qml`), its tests and
   docs/SCAN.md stay, marked parked; the acceptance scenarios `measurescan`
   and `measurecamerascreen` first check that no tab shows (desktop and
   phone), then switch it on for the run (`setScanOffered`) so the parked
   code is still exercised. Scan is out of what users read (the
   changelog, the user guide, the help card); MEASURE.md, IPAD.md, the
   manual tests and SCAN.md say it is parked. Bringing it back is
   `scanOffered_ = true` and those texts. CHANGELOG: `## 0.4.0
   (2026-12-19)`.
3. `d5b666c` **Store screenshots.** Three Measure scenes in
   `src/app/StoreScenes.cpp` (`store-measure-ruler`, `-photo`, `-height`):
   their photos are drawn by the scene (a table through a pinhole camera),
   and the straightened view, the camera's height and every number are the
   app's own reading. All 18 screenshots and the purchase review picture
   were made again from this code; the captioned set
   (`docs/appstore/captioned/`) is nine per size in the listing's order.
4. `400b856` **The listing and the documents.** docs/APP_STORE.md: the
   description with a MEASURE section (3,977 of 4,000 characters; the other
   sections shortened, listed in its notes), the promotional text, the
   keywords (`ruler,level` for `knob,clip`), What's New, the beta
   description, What to Test and the review notes (what the camera is for,
   a one-minute Measure test), the screenshots' section, a 0.4.0 note in
   "Submitting". docs/LAUNCH_CHECKLIST.md opens with 0.4.0's steps; the
   README lists Measure; BUILDING.md names the nine scenes; this page.
5. **The App Store tool** (its `apps/foldform.toml`, in the tool's own
   repository, committed there by name): version 0.4.0, the texts
   word for word from APP_STORE.md, eighteen screenshots, no build number.
   `asc.py check --app foldform`: "listing matches its docs and the
   FoldForm markers; limits OK". Dry runs (reads only): `new-version`
   would make 0.4.0 with manual release (one write); `plan listing` and
   `plan screenshots` stop at "no editable iOS version: create version
   0.4.0", as they must until that version exists, so their before/after
   for the texts and pictures has not been seen yet.

**Verified on the PC (2026-12-19, the code of `d5b666c`; later commits are
documents).**
- Headless suite: 1005/1005 (`ctest -LE gui`, after a build of every
  target, warnings as errors).
- The whole real-UI run: 6103/6103 checks in 63 scenarios, exit 0, 26 minutes (`OpenShape.exe --acceptance`; Measure's scenarios: `measure` 444/444, `measurescan` 87/87, `measurecamerascreen` 28/28, `measurephotoviews` 243/243, `measureautooutline` 58/58, `measurelevelcal` 131/131, `measuredesign` 113/113, `projectmeasurements` 238/238).
- `check_lambda_captures.py`: only the known report in `Duo.cpp`.
- `appstore_screenshots.sh`: 18 screenshots and the review picture, "0
  problem(s) in 18 file(s)"; every picture looked at.
  `check_appstore_texts.py`: 13 of 13 within Apple's limits.
- `doc_screenshots.sh`: the README's and the guide's nine pictures retaken
  (the ruler button, 1:1 and Trace now show), each looked at (TD-55).
- **Not run: the Windows release check** (BUILDING.md, "Before tagging a
  release", step 4: the release build against the own OpenCASCADE, its
  headless suite, the package, the installer and `test-installer.ps1`).
  Sam was working at the PC and asked, through the coordinator, for
  FoldForm's runs on his desktop to stop ("it keeps stealing my mouse");
  from then on nothing that opens a window was started. It is owed
  before the tag. (2026-12-21: run except the installer test, and the
  build stops; the report above.)

**CI.** One push of `polish` on 2026-12-19 (`400b856`; no `[testflight]`,
not `main`) started two runs, both green: **CI #79** (Windows 19.7 min
and macOS 8.1 min, compile only) and **iPad #73** (40.6 min, the iOS
libraries built again because their cache had expired; the unsigned
archive, 66 MB, iOS 17+, iPhone and iPad, Xcode 27.2 with the iOS 27.2
SDK; **License gate: PASS (15/15)**; "Upload to TestFlight" skipped, so
nothing new is on TestFlight). The commit after it changes only this
page, which starts no run. The tag's build will get a number above 73.

**Not verified: any device.** Sam's own test list (read on 2026-12-19) has
no tick on any 0.4.0 Measure box, and every 0.4.0 build is "Not tried on a device" there; his
"really good" is his word to the coordinator. Fold, Level and Camera
(ARKit) in particular have no recorded verdict.

**Decided without Sam (each can be undone in a file).**
- **Fold, Level and Camera ship, unlabelled.** They are part of what he
  called really good, and nothing recorded says one fails. They can be
  checked on build 72 before the tag (same code); if one fails, hiding it
  is a switch like Scan's and costs no extra build then. The description
  gives the three one line, which can go without a new build.
  (2026-12-21, Sam: "Label them as beta". They ship marked Beta: the
  report at the top.)
- **The debt weighed, none fixed** (none is small and safe): TD-176 (a
  playing card's size is known to about 0.5 mm), TD-177 (a set of photo
  views lasts for the session), TD-183 (Height needs the photo's lens data
  and is as good as the taps) are in What to Test as known limits; TD-178
  (Find outline, measured on synthetic photos only) is not advertised in
  the listing; TD-165 (the keypad on the Duo's inner display turned tall)
  is as in 0.3.3.
- **The Measure screenshots show drawn photos**, not ones a phone took
  (TD-95, docs/APP_STORE.md "Screenshots" says how to replace them).
- **The keywords** gained `ruler,level` and lost `knob,clip`; the
  screenshots' order puts measure-photo second.

**Left out: `parked/unverified-outline-2026-11-17`** (`c274748`, 18 files,
+377/-15, made unasked by a chat on 2026-11-17, its full test run cut
short). It would add to Photo's Find outline: a part lying on a sheet
whose size is typed in (not only a card, A4 or Letter), ruled lines on the
paper ignored, and a hover fix. Sam decides: keep it (merge after 0.4.0,
with the suites run) or delete the branch. (2026-12-21, Sam: "Keep it for
after 0.4.0.")

**0.4.0: the owner's check of the tag's build (ten minutes; iPhone, the
last line on the Duo).** (Replaced on 2026-12-21 by the list in the
report at the top, which has the Beta marks, the Level with rotation
locked, Make sketch from Home and Import STL. Below as it was.)
1. Measure (the ruler button in the top bar): the tabs are Ruler, Level,
   Photo and Camera. No Scan.
2. Ruler: Check with a card (a playing card), then the jaws on a ruler or
   a part you know: right to about half a millimeter. Keep.
3. Level: flat on a table, then standing on its edge: near 0, and HELD
   when still.
4. Photo: a playing card beside a flat part, Take photo (iOS asks for the
   camera once), Straighten, Distance on a size you know: right to about a
   millimeter.
5. Photo, a thick part on a sheet of paper: Height, its foot, its top; the
   Part height fills in.
6. Camera: two points on the table against a tape measure.
7. In a design: tap a face, the ruler button in the value box, measure,
   Use: the value is typed.
8. An old thing: New project, Box, push a face, File, Export STL: the
   share sheet.
9. On the Duo: Fold reads the hinge's angle; the Ruler runs across the
   opened display.

**Next, each on Sam's word. One more iOS build: the tag's.** (Steps 2 to
4 are replaced by "The build stage" and "the commands, in order" in the
newest report, of 2026-12-21's afternoon, and step 5's list by the one
there.)
1. (Optional, no build) Level, Camera and Fold on build 72.
2. **The Windows release check, owed** (BUILDING.md, "Before tagging a
   release", step 4; about half an hour; it opens windows, so when Sam is
   not at the PC). It matters because the tag also publishes the Windows
   release, and that run's GitHub release carries the iOS sources file the
   App Store build needs.
3. **Tag.** If the day is not 2026-12-19, change the date in CHANGELOG's
   `## 0.4.0 (...)` first (a documents-only commit: its push starts no
   CI). Then `git tag v0.4.0` on `polish`'s head and `git push origin
   v0.4.0`: **push the tag only**. A push to `main` would upload a
   second TestFlight build. The tag starts `ipad.yml` (the App Store
   build, license gate required, uploaded to TestFlight; its notice names
   the build number) and `release.yml` (the Windows package and the
   GitHub release, a pre-release for 0.x, with
   `OpenShape-0.4.0-ios-sources.tar`). Watch with `python
   scripts/dev/ci_status.py watch v0.4.0`.
4. **After the tag, once its two runs have passed** (corrected
   2026-12-21: as first written, `main` moved to the tagged commit first,
   and that push would have uploaded a second 0.4.0 build to TestFlight):
   one commit on `polish` raises the version (CMakeLists.txt) and adds
   `## 0.4.1 (unreleased)` to the changelog, with `[skip ci]` in its
   message; `polish` is pushed, and only then `main` is moved to it (`git
   push origin polish:main`). So neither push builds anything, and `main`
   never carries 0.4.0 (BUILDING.md, "Before tagging a release", step 6;
   the commands are in the newest report above). Never put `[skip ci]` on
   the tagged commit.
5. Sam's ten minutes on the tag's build (above).
6. The App Store chat, on Sam's word: `new-version`, `apply listing`,
   `apply screenshots`, then "submit FoldForm 0.4.0 with build N", once
   the GitHub release lists the iOS sources file. Release is manual.

**Open questions for Sam.** The parked branch (keep or delete). Whether
drawn photos in the three Measure screenshots are fine, or he takes real
ones. A Measure capture for the iPhone Duo set (`docs/appstore/duo/` is
0.3.1's six), which only his Duo can make. Whether the old local branches
(`measure*`, `release-0.3.*`, `backup/main-0.4.0-bump`, ten
`worktree-agent-*`) can go: this session deleted none. (2026-12-21, Sam:
the parked branch is kept for after 0.4.0, and the Measure screenshots
are "Fine as they are". The Duo capture and the old local branches are
still open.)

### Session report (2026-11-14): FoldForm 0.3.3 in place of 0.3.2

**Why.** On build 68 (0.4.0) Sam recorded his basket: a slot's walls would
not move ("Making a hole bigger doesn't work") and the view zoomed back out
at every tap ("the view keeps zooming way out"). Both faults are in 0.3.2
(build 67, tagged, not yet submitted): its own "hole made larger" fails on
a hollow part. Sam: "Yes wait for 0.3.3". Build 67 does not go to Apple.

**What 0.3.3 is.** `v0.3.2` plus the fixes from `polish` `2456a95` that are
not Measure: walls that run along one axis move locally
(`geom::offsetFaces` -> `moveWallsLocally`; the general offset is the
fallback, never for a body with a closed void, TD-182); a hold on a wall
takes that hole's walls only (`geom::connectedFaces`); the reveal zooms out
at most 1.5x, else only slides the arrow in (`revealKeepClear`,
`arrowRect`); preview refusals log their reason. Photo's Part height stays
in 0.4.0. docs/DEVLOG.md (2026-11-14) and `polish`'s log (2026-11-13,
night) have the causes.

**Verified on the PC** (branch `release-0.3.3`): 892/892 headless; the whole
real-UI run 4623/4623 checks in 53 scenarios (18 minutes); the release build against the own OpenCASCADE
893/893, the package (270 files, license gate PASS) and the test installer (42 checks, none failed); the lambda-capture check (only the known one in `Duo.cpp`).
**Not tried on a device.**

**Next.** On Sam's "ship 0.3.3": `main` to this branch, push, CI, then the
tag `v0.3.3`; its iPad run names the App Review build (the owner's own
lists carry it). Then his
round (0.3.2's Gates and the basket's checks) and "submit FoldForm 0.3.3
with build N" to the App Store chat. Then `polish` takes `main` again.

### Session report (2026-11-13, night): Sam's basket and Flipper on build 68 (a slot, the zoom, Photo's height)

**The report.** Two screen recordings from build 68 on the Duo's inner
display with the Pencil: "Making a hole bigger doesn't work, and the view
keeps zooming way out." The part is a basket with a grid of slots in a
slanted front panel. docs/DEVLOG.md, 2026-11-13 (night), has each cause.

**Fixed on `polish` (local, not pushed):**
- A slot's walls in a hollow part refused every distance: the kernel's
  general offset returned nothing for the whole basket. Walls that run
  along one axis now move locally (`geom::offsetFaces` ->
  `moveWallsLocally`); the general offset is the fallback, never for a body
  with a closed void (TD-182).
- Holding a wall of a hole takes that hole's walls only
  (`geom::connectedFaces`), not every slot the same cut made.
- The view zoomed back out to the whole selected panel at each tap:
  `revealKeepClear` now brings in all of the selection only when it fits
  the room after zooming out by at most 1.5x, else only the arrow, panned
  (`InteractionController::arrowRect`, `kRevealZoomOutAtMost`); points
  nearer the eye than the near plane no longer project far off the screen.
  (A first try, the arrow only, broke four of the whole run's checks.)
- Preview refusals log their reason at Info once (`Operation::logFailure`).
- Sam, later: "Measurement is kind of off ... The flipper is 100mm" (Photo
  read 105.8 on Letter paper). Its top is 25 mm above the paper: an edge h
  up reads d / (d - h) large. Photo now keeps the photo's lens (EXIF, as
  Scan did), works out the camera's height from the paper's corners
  (`measure::cameraHeightAbovePaper`), and a **Part height** field
  scales every reading (`MeasureController::heightScale`; TD-183;
  docs/MEASURE.md corrected: it said thickness mattered only at an angle).

**Verified on the PC:** 1003/1003 headless (new: `OffsetFaces.TheWallsOfASlotInAHollowBasketMove`,
`OffsetFaces.ASlotThroughASlantedPanelAndAPocketMoveExactly`,
`CutFlow.HoldingAWallOfOneOfTwoHolesCutTogetherTakesThatHolesWalls`,
`KeypadReveal.AViewZoomedInOnALargeSelectedFaceStaysWhereTheUserPutIt`,
the last failing with the old reveal; `KeypadReveal.TheSelectionMovesIntoTheRoomTheKeypadLeaves`
now checks a pan, a small zoom-out and an arrow-only pan;
`ScanPose.APartsTopMeasuresTrueOnceItsHeightAboveThePaperIsSaid`: 105.9
read from 450 mm, 100.00 corrected). The `measurephotoviews` scenario types
a height and checks the readout (228/228). The whole real-UI run: 6081/6081
in 63 scenarios. **Not on a device.**

**2026-11-14.** "Height above paper" read as the phone's height to Sam: the
field is **Part height** now, the phone's worked-out height shown beside it
(`33eb579`; 1004/1004 headless, `measurephotoviews` 229/229, the whole
real-UI run 6082/6082 in 63 scenarios). On "Yes wait for 0.3.3" 0.3.2 was
not submitted: **0.3.3** (`v0.3.2` with these fixes, not Part height) is
tagged from `release-0.3.3` (`main` = `v0.3.3` = `80509c3`). On "Ship and
send" this branch went to TestFlight (`[testflight]`); its build number and
0.3.3's are in the owner's own test list. `main` (0.3.3) is
not merged into this branch yet: do that before 0.4.0 goes into `main`.

**Height** (2026-11-14, Sam: "I'd like to be able to measure the height
with my phone so I don't have to use caliper at all"): Photo's fourth mode,
an upright side's foot and top tapped, the height from the camera's place
over the paper (`measure::cameraOverPlane`, `heightAbove`), handed to Part
height; an undone newest dimension gives its letter back. Checked: 1005/1005
headless (`ScanPose.APointsHeightFromWhereItsFootAndTopShow`: exact from 45 to
88 degrees), `measurephotoviews` 243/243, the capture check. **The whole
real-UI run was not done for this push**: Sam asked to skip it ("Can we not
do the whole hour long automated test and instead compile and upload to
TestFlight?"); run it before the next push.

### Session report (2026-11-13, afternoon): 0.3.2 is tagged, and `polish` carries it

**Where things stand.** FoldForm **0.3.2** is tagged: `v0.3.2` = `main` =
`ea12fce`, which is `v0.3.1` plus the day's fixes and nothing of Measure
(the report below this one). GitHub compiled it on Windows and macOS and
built the iPhone and iPad app twice: **build 66** from `main` (TestFlight,
for the owner's round) and **build 67** from the tag, the one for App
Review (License gate: PASS; the GitHub release `v0.3.2` lists
`OpenShape-0.3.2-ios-sources.tar` and the Windows installer). 0.3.1 (build
65) stays on the App Store until the owner's round passes and he tells the
App Store chat "submit FoldForm 0.3.2 with build 67". **Nothing of 0.3.2
has been on a device yet.**

**This branch** (`polish`) is 0.4.0: `measure`, the same fixes (written
here first), and since this merge all of `main`, so that `main` can move
forward to it when 0.4.0 ships. The merge changed no code: `src/` and
`tests/` are what `7abd751` had, so its results stand (999/999 headless).
**`main` stays at the tag.** BUILDING's step 6 (raise the version on `main`
right after a tag) is this branch: push nothing more to `main` as 0.3.2
once that version is in review, because App Store Connect takes no further
builds of it and the upload would fail.

**The owner's lists** are his own notes, outside this repository: the 0.3.2 round first (its boxes marked Gate decide the
submission) and the 0.4.0 Measure round after it (on build 64 until a newer
0.4.0 build is sent). docs/MANUAL_TESTS.md has the same checks in the
repo's words: the section "FoldForm 0.3.2" (1 to 6) is what the reports
below call checks 21 to 26.

**The 0.4.0 build** (the owner, 16:05: "Let's push 0.4.0 and I'll try to
test the measure today"). On this branch after the merge: 999/999 headless;
the whole real-UI run 6071/6072 checks in 63 scenarios (25 minutes), its one
failure a check that could not see what it checked: `measuredesign` asked
whether a finger moves the view beside the Pencil by comparing the
direction looked along and the target, and since the Pencil's fix one
finger turns the view there, which, looking straight down at a sketch, is a
turn about the line of sight that changes neither. The check now compares
the view's axes too and says that the view turns; the scenario alone then
passed 113/113 (the app's code did not change, so the whole run was not
repeated). The lambda-capture check: only the known one in `Duo.cpp`.
Pushed with `[testflight]` as `8d4bd85`: CI 75 compiled it on Windows and
macOS, and iPad run 68 uploaded **build 68** at 16:53 (License gate: PASS).
It replaces build 64: Measure as it was, plus everything in 0.3.2. **Not
tried on a device.**

**Next.**
1. His round on 0.3.2 and his word to the App Store chat. What's New is the
   `appstore:whats-new` block in docs/APP_STORE.md.
2. His Measure round on the 0.4.0 build pushed today (his list,
   sections 10 to 18). It decides Measure's fixes; then `polish` into
   `main` as 0.4.0.
3. Still his to answer: which lock he meant (his list asks in its
   section 4).

**Learned.** `scripts/dev/ci_status.py watch` was given a short commit id
and waited two hours for runs that had long finished: GitHub's `head_sha`
filter takes the full id only, and an unknown id is an empty list, not an
error. The script now resolves what it is given (docs/DEVLOG.md).

### Session report (2026-11-13): FoldForm 0.3.2 (selecting, the view, a hole made larger)

**Where things stand.** FoldForm 0.3.1 (build 65) has been on the App Store
since 2026-11-06. This branch is **0.3.2**: `v0.3.1` plus one day's fixes
from the owner's first evening of real design work on his iPhone Duo with
the Apple Pencil, and nothing of Measure. Measure is 0.4.0 on the branches
`measure` and `polish` (`polish` = `measure` + the same fixes, written
there first); its build 64 has been on TestFlight since 2026-11-04 and
waits for the owner's device round. A new lead engineer took over on this
day ("take a look at the project and take over as lead").

**The owner's words and what they turned out to be** (docs/DEVLOG.md,
2026-11-13, has each cause):
- "It's hard to select multiple faces at once, it either locks on to an
  edge (and you can't tap it again to unselect it), or it deselects
  everything": five causes, all a finger's or the Pencil's on small faces
  (an edge's zone covering a small face whole; edges hidden under a face
  picked; an edge replacing the faces collected; the arrow swallowing the
  tap that unselects; two quick taps taken for a double-tap on the body).
  0.3.1's tests tapped the middles of large faces in a desktop-sized
  window. `tests/test_touch_faces.cpp` runs at phone and Duo sizes on small
  faces, with a finger and with the Pencil.
- "There are locks to where you can rotate your image": the view stopped
  at the top and bottom views (now it turns on over), and with the Pencil
  in use one finger could only pan inside a sketch (now it turns the view
  there too; Face on comes back).
- "if I have a square shape cut out of a plane, and I try to make the hole
  bigger by selecting all of the faces and expanding them all outward, I
  can't do that": faces facing different ways had no arrow. They now move
  together, each along its own normal (`geom::offsetFaces`; the same
  `PushPullFaces` step, no file format change). The kernel crashes when
  such a move closes a hole to nothing, so that is refused by geometry
  first, with the room named (TD-182).

**Verified on the PC** (branch `release-0.3.2`): 888/888 headless; the whole
real-UI run 4623/4623 checks in 53 scenarios (17 minutes); the release build against the own OpenCASCADE
889/889, its package (270 files, license gate PASS) and a test installer (38 checks, none failed); the lambda-capture check (only the known one in
`Duo.cpp`). **Not tried on a device.**

**Shipping** (the owner: "Ship 0.3.2"): `main` goes on from the `v0.3.1`
tag with this branch, then the tag `v0.3.2`; the tag's iPad run uploads the
build for App Review and names its number (the owner's own test list
carries it). The owner's list to tick is that note; submitting is his
word to the App Store chat. `main` had one local, never-pushed commit
raising its version to 0.4.0; it is kept as `backup/main-0.4.0-bump`.

**Next.** His round on 0.3.2 (the Gates in his list) and his word
to submit; a 0.4.0 TestFlight build from `polish` on his word; his Measure
round; then `polish` into `main` as 0.4.0.
### Session report (2026-11-13, morning to noon): a new lead; selecting faces and turning the view (branch `polish`)

**Where things stand.** FoldForm **0.3.1 (build 65) is on the App Store**
(released 2026-11-06, https://apps.apple.com/app/id6816439422). `measure`
is 0.4.0 with all of Measure; its **build 64** has been on TestFlight since
2026-11-04 and the owner's round on it has not come back: Measure is built and checked on the
PC, and **not yet tested on a device** beyond his first looks. `main` is
0.4.0 by its version only (`b981a6b`, local, never pushed). Nothing was
committed between 2026-11-05 and this session.

**The ask** (the owner, 2026-11-13, after an evening's design work on the
App Store version): "it still needs some refinement and polish ... It's
hard to select multiple faces at once, it either locks on to an edge (and
you can't tap it again to unselect it), or it deselects everything.
Navigation while designing is tough. There are locks to where you can
rotate your image. Measuring has promise but is untested so far. Please
take a look at the project and take over as lead".

**Found and fixed** (branch `polish`, from `measure`; docs/DEVLOG.md
2026-11-13 has each cause; nothing pushed):
- Selecting several faces with a finger failed for five separate reasons,
  none visible in `test_multi_face` (large faces tapped in their middles in
  a desktop-sized window): a finger's edge zone covered a small face whole;
  edges hidden under a face were pickable; a tap that picked an edge
  replaced the faces collected; the arrow standing on a selected face or
  edge swallowed the tap meant to unselect it; two quick taps on two faces
  counted as a double-tap and selected the body. Now: the middle half of a
  narrow face is the face's (`sel::PickOptions::narrowFaceShare`), hidden
  edges are out, an adding tap keeps to faces or to edges and never drops
  several of them (`InteractionController::addingPick`; only empty space or
  Clear starts again), a second tap takes a selected face or edge out also
  under its arrow, and two quick taps on two faces add both.
- The view stopped dead at the top and bottom views (`Camera::orbit` clamped
  the pitch). It now turns on over the pole and round, upside down on the
  far side, with a level horizon; a sideways drag follows the finger either
  way up (`Camera::orbitSense`), and the light swings over without a jump.
  One finger keeps the horizon level, as Shapr3D's one-finger orbit does; a
  two-finger twist to roll is not built (TD-181).
- Later the same day: "if I have a square shape cut out of a plane, and I
  try to make the hole bigger by selecting all of the faces and expanding
  them all outward, I can't do that". Faces facing different ways had no
  arrow (0.3.1 sweeps several faces along one common normal). They now move
  together on one Push/Pull arrow, each along its own normal, meeting again
  at their corners (`geom::offsetFaces`; `MultiPushPullOperation::
  eachAlongItsOwnNormal`; the step is the same `PushPullFaces`, no file
  format change); a finger held on a wall of a hole cut through takes all
  its walls. Exact on the PC: a 10 mm square hole pushed back 2 mm is 14 mm
  square with 10 faces.
- At noon: "on the iPhone Duo, I was using the Apple Pencil with it". The
  morning's tests were a finger's. The Pencil is a third input path (mouse
  events with the pen as their device, 9 px for edges and 16 px around an
  arrow, Qt's own double-click, fingers only moving the view once it is
  used). Collecting faces and unselecting under the arrow already held for
  it. Two things did not, and are fixed: two quick Pencil taps on two faces
  lost the second tap (Qt puts a double-click in its press's place), and
  with the Pencil in use a finger could only pan inside a sketch, never
  turn the view (now one finger orbits there too; Face on comes back).
  `PenFaces` (4 tests) and a Pencil pass in the `multifaces` scenario with
  real tablet events at the Duo's inner size.
- Still open from his words: **which lock he meant.** The stop at the poles
  is the only hard stop in the code, but three other things hold the view
  while designing and may be what he felt: a finger's drag that starts on
  the selected face pulls its arrow instead of turning the view; in a
  sketch one finger pans (the view cube orbits); in Pen mode fingers only
  navigate and never select. docs/MANUAL_TESTS.md 24 asks him.

**Verified on the PC** (working tree on `polish`): 999/999 headless after
the Pencil's changes (995/995 before them; 972
before; new: `tests/test_touch_faces.cpp`, 13 tests at phone and Duo sizes
through the gesture recognizer, all 13 failing on the old code; camera and
lighting over the top; the hole's walls and `OffsetFaces` by exact
volumes; `PenFaces`); the whole real-UI run 6050/6050 checks in 62 scenarios,
26 minutes, **before the Pencil's changes**, and after them 1661/1661 in
the thirteen scenarios near what changed (`multifaces` 98, `pencil`,
`sketchphone`, `sketchdrag`, `multiselect`, `extrudetouch`, `duo`, `numpad`,
`core`, `bodies`, `userguide`, `hints`, `views`): **the whole run is owed
once more before a push** (new scenario
`multifaces`: real touch events at 402 x 874 and 466 x 678, then the hole
on an iPad-sized window);
the lambda-capture check (only the known one in `Duo.cpp`). Older tests
that changed with the behaviour, each saying why: `TouchMultiSelect.TapAddsBody
...` (a phone now has a spot on a small box clear of the arrows),
`CutFlow.EdgeTakes...` (on a foreshortened face the edge has a quarter of
its width), `MultiFace.FacesFacingDifferentWays...` and
`Interaction.MeasureBetweenTwoFaces` (such faces have an arrow now), and the
`numpad` and `duo` scenarios (they tapped a face that was still selected,
which now takes it out: 110 failed checks in the day's first whole run,
which also ran into ctest's 25-minute limit, now 45). **Not tried on a
device.**

**Found on the way:** OpenCASCADE crashes (an access violation in
`BRepOffset_MakeOffset`, caught by the crash guard only some of the time)
when moved faces close a hole to nothing; `geom::offsetFaces` refuses such
a distance by geometry first and names the room (docs/DEVLOG.md; TD-182:
the one-face Offset has no such check yet). docs/FILE_FORMAT.md never listed
`PushPullFaces` and `SweepCut` (0.3.1's steps): added.

**Next.**
1. The owner's word to send a TestFlight build from `polish` (the whole
   real-UI run first, then a `[testflight]` push; it carries Measure too),
   then his checks 21 to 26 (docs/MANUAL_TESTS.md) with the Measure round
   he still owes.
2. His decision: ship the selection and view fixes soon as **0.3.2** without
   Measure (a backport onto `v0.3.1`; the changes are in `selection/`,
   `core/Camera`, `core/Lighting` and `InteractionController`), or wait and
   ship them with Measure as 0.4.0.
3. Measure's device round decides its fixes; nothing in it changed here.
4. Housekeeping on his word: four agent worktrees under `.claude/worktrees/`
   (all merged), ten local `worktree-agent-*` branches, and three merged
   branches on GitHub (`ci/purchase-ios-check`, `duo-ci`,
   `worktree-wf_9132cfe3-632-1`).

### Session report (2026-11-04, night): Measure, FoldForm 0.4.0 (branch `measure`)

**The ask** (the owner, 2026-11-03 evening): "add tools to use the iPhone as
a real life measurement tool. So rulers, photogrammetry, angles using the
fold, anything you can think of. It should be one tool to measure and
design. Be ambitious. Start your work on a new branch." Later: a TestFlight
build by morning, "very polished", photogrammetry built by us, reference
photos and measurements, and "full multi view stereo tonight, if possible".
`main` stays 0.3.1 (its tag comes on his word); this branch is 0.4.0.

**Built and merged on `measure`** (docs/MEASURE.md is the design):
- `src/measure` (`openshape_measure`, Qt-free, `test_measure`): the screen's
  scale (device table, card calibration per screen), photo straightening
  (4-point homography, `PlaneRectifier`, the straightened view and warp),
  stroke fitting (lines, arcs, circles), the fold (angle, bend, caliper,
  `SteadyReading` holds), the level, outlines, `MeasurementLog`.
- iOS hardware (`src/ui/ios/MeasureDevicesIos.mm`, `PhotoPickerIos.mm`,
  `ArMeasureIos.mm`, behind `ui/MeasureDevices.h`): the Duo's hinge
  (`UIHingeInteraction`, iOS 27.1, guarded), CoreMotion gravity in the
  window's frame, haptics, camera and PHPicker photos (upright JPEG, EXIF
  focal length), Vision rectangles and subject masks, an ARKit measuring
  view (distance, outline, box). Compiled only on GitHub's Mac (TD-166 to
  TD-169).
- The Measure workspace (`ui/MeasureController`, `MeasureScreen.qml` and
  parts): Ruler with the card check and a ring gauge, Fold (angle, bend,
  Gap), Level, Photo (Card / A4 / Letter / Other, corners with a magnifier,
  Straighten, Distance / Outline / Circle, Make sketch), Camera (AR results
  to keep, sketch or make into a box), kept measurements, and "Use 42.3 mm"
  into the value box that opened it.
- Design hooks: 1:1 Actual size, the Trace sketch tool (D),
  `createOutlineSketch` / `createCircleSketch` / `createSizedBox` (one undo
  step each), the ruler in the value box and the dimension editor.

**Verified on the PC** (head `322a002`): 894/894 headless; the full real-UI
run 4958/4958 checks (new scenarios `measure`, `measuredesign`); the
lambda-capture check (only the known `Duo.cpp:529`). Nothing tried on a
device yet; docs/MANUAL_TESTS.md has the owner's 0.4.0 round.

**First TestFlight build:** pushed at `a96d959` with `[testflight]` (the
iPad workflow uploads a branch build only then): CI 70 and iPad run 61
passed, **build 61** (0.4.0) uploaded at 01:49. The iOS code compiled on the
first try.

**Then merged, for the second build** (head after `e5484b2`):
- **Scan** (docs/SCAN.md), our own photogrammetry: an object on a sheet of
  A4 or Letter paper, 8 to 16 photos; the paper's homography gives each
  camera (the focal length from EXIF, or estimated by Zhang's constraints),
  the corner labelling is chosen by silhouette consistency, masks from
  Vision or the paper's colour, coarse-to-fine carving, **multi-view stereo**
  (PatchMatch depth maps scored by ZNCC, consistency checks, TSDF fusion
  inside the hull), Surface Nets, decimation, a closed mesh; synthetic
  12-photo ring: the U-channel +6.7 % volume (hull alone +51 %), a textured
  box +5.2 % (hull +30.9 %), stereo 0.5 s at 4 threads. The mesh becomes a
  body (`geom::solidFromMesh`, `AppController::addMeshBody`); bodies made
  from meshes hide their facet edges. The Scan screen: photos from the
  camera, the library or files, a review strip for the paper's corners,
  Build with progress and Cancel, a turning preview, Add to design.
  File → Import STL… comes with it.
- **Reference photos** in the design (`document/ReferenceImage`, a textured
  quad per photo, depth-tested, saved in the project, Set scale by two
  points; Place in design from Measure's straightened photo).
- **Measurements kept in the project** and typed by name in any value box
  (`core/Units` name resolver, `doc::ProjectMeasurement`, the Model panel's
  Measurements, the keypad's name keys, Add to project from a kept reading).

**Verified on the PC** (head `1399b77`, the Help rows after it checked on
their own): 958/958 headless; the full real-UI run 5440/5440 checks (new
scenarios `measurescan`, `scan`, `referencephoto`, `projectmeasurements`);
the lambda-capture check (only the known `Duo.cpp:529`). Nothing new tried
on a device yet: docs/MANUAL_TESTS.md, "FoldForm 0.4.0", items 1 to 10.

**The shared PC:** since 23:15 heavy runs go through one lock in FoldForm's
booked slots, `-j 10`, one at a time.

**Morning (2026-11-04), after build 62.** The owner's first look: "looking
great". He asked for the ruler on the long side when the Duo is opened, and
to **wait to compile until his testing is done**: nothing is pushed until he
says so; his fixes collect on `measure`, then one `[testflight]` push after
the full local run. Done:
- The Ruler takes the window's long side (`MeasureScreen.qml`: `rulerAcross`
  for a wide window, the readout and kept chips in a row below; `rulerDown`
  for a tall one with room, the column at its right and the Ruler's card
  hosted at its foot through `MeasureRuler.controlsHost`). The open Duo's
  scale reads 0 to 134 mm across (827 pt; it was about 85 mm down the short
  side), turned 113 mm down; iPad and desktop the same way; phones and the
  outer display unchanged; the header stays put.
- The fold: `MeasureController.foldCrease` (the window is the Duo's whole
  inner display; `setAssumeFoldingDisplay` for the acceptance run) marks the
  crease on the scale ("Fold"); a length or ring across it while the hinge
  is under 170 degrees turns amber, the tag says "Open flat" and the readout
  "fold not flat".

**Verified on the PC** (working tree on `c1e8a92`): 958/958 headless; the
real-UI scenarios `measure`, `measuredesign`, `measurescan` 559/559 checks
(new: the scale along the long side and nothing over it at four sizes, the
crease at the window's middle, bent on one half / across / opened flat);
the lambda check (only the known `Duo.cpp:529`). The first run showed the
warning cut short by the readout's width ("not flat across the f…"), so it
became "fold not flat" with a check that it fits; `measure` again: 379/379.
The full real-UI run waits for the push after the owner's round.

**Later that morning: three more from the owner's first look at 62.**
- "I'm not sure at what point a measurement is held": the Fold and the
  Level now show it (a HELD / LIVE tag over the number, a pill that fills
  over the 0.8 s, `SteadyReading::State::progress`, a line with the rule,
  "Now" beside a hold). Reading the code found a real bug under it:
  `UIHingeInteraction` reports only changes, so a still fold sent no more
  samples and the steady test never ran again (late holds or none);
  `MeasureController::tickSensors` (100 ms timer) feeds the last angle
  while it keeps still. **Measure again** now waits the whole second again
  (`clearHold` clears the window). docs/DEVLOG.md, 2026-11-04.
- "make it more clear how to implement measurements into builds": Keep says
  "tap it to use it"; a kept measurement's card has an **In the design**
  part (Add to project as its main button; once added it stays and says the
  name to type); kept ones in the project are marked; **?** beside Kept
  opens "Measurements in the design" (value box, by name, as a shape) with
  **Add all to the project**. The empty tray's text no longer says a kept
  reading types into a value box by itself (it never did).
- "built around a bicycle playing card instead of a business card": the
  card is a poker-size playing card, 63.5 x 88.9 mm (`kPlayingCard`), for
  the scale check, the caliper and the photo's Card. Build 63 still offered
  the debit/credit card ("Bank card") as a second choice; the owner, after:
  "having people take pictures of their debit card is an excellent way to
  lose trust lol let's go with the playing card": the next build has the
  playing card only (and the Photo intro no longer asks for a "bank card").
  Playing cards have no published tolerance (quoted sizes differ by up to
  0.5 mm): TD-176; docs/MANUAL_TESTS.md 14 has him lay a real ruler along
  the screen's after the card check.
- Found by the run: `ProjectMeasurementsSection`'s value field called
  `release()` after the rows were rebuilt (a TypeError, and `finished()`
  never ran); it now lets go of the keypad through what it captured.

**Verified on the PC** (working tree on `dc3baf7`): 959/959 headless (new:
the hold's progress, the playing card reference); real-UI `measure`,
`measuredesign`, `measurescan`, `projectmeasurements`, `userguide`, `files`
920/921 (the one: a check that assumed the side list on the desktop, which
now has the chip row; fixed), then `measure` and `projectmeasurements`
again after the fixes: 639/639, no QML warnings; the lambda check (only the
known `Duo.cpp:529`).

**Third TestFlight build.** The owner, 09:58: "Once you're ready, compile,
send to TestFlight". The full local run on `f502d3e` (the long-side ruler,
the hold, the design guide, the playing card): 959/959 headless, the whole
real-UI run 5484/5484 checks, the lambda check (only `Duo.cpp:529`). Pushed
`measure` with `[testflight]`: the expected build number is 63 (the v0.3.1
tag's build is then 64 or later). docs/MANUAL_TESTS.md items 11 to 14 are
this build's. CI 72 and iPad run 63 passed: **build 63** uploaded.

**Afternoon (2026-11-04): the owner's round on 63, then build 64.** He
asked what "bank card" meant ("Did you mean like a debit or credit card?")
and settled on the playing card only. After testing ("Being able to take a
picture and scale it properly then insert it into the actual design is
awesome") he asked, before his caliper, design and print test: the ruler as
close to the bezel as possible; a way to calibrate the Level; in Photo,
guides to see whether a measurement is straight, several measurements in a
bunch and side views for a drawing, an automatic outline on contrasting
paper made into a sketch, a faint overlay of the last photo; Scan on his
lined legal pad; and, on hearing it was possible, a level in FoldForm's own
camera ("would actually be elite"). Built (the lead, and four agents on
their own branches, merged into `measure`):
- The playing card only (the Photo intro had still said "Lay a bank card").
- The Ruler against the screen's edge (`MeasureRuler.atEdge`): the open
  Duo's top edge, 141 mm, the tabs at the bottom; the left edge of a tall
  window. A kept measurement's card and the guide centre in the safe area.
- Photo (`measure-photo-guides`): rulers and a grid on the straightened
  photo, a distance's angle and a snap to straight within 1.5°, every
  dimension kept on the photo (A, B, C; Keep all), a set of views (Top,
  Front, Side) and Place views (each photo at true size on its plane, a
  tapped origin at the design's origin, outlines as sketches). TD-177.
- Find outline (`measure-auto-outline`, `measure/ObjectOutline`): the part
  on contrasting paper traced to lines, arcs and holes; Make sketch (and
  Place views) draw it with its holes. Synthetic: sides within 0.02 mm,
  extruded volume within 0.02 %. TD-178.
- The Level (`measure-level-scanpaper`): Calibrate and Check end for end
  (no level surface needed); Scan: Legal paper and a paper finder for a
  yellow ruled pad. TD-179.
- The camera screen (`measure-camera`, `ios/CameraScreenIos.mm`, AVFoundation):
  a straight-down level, Scan's angle band, the last photo as an overlay,
  1x/2x/telephoto; reviewed by a second agent before its first compile
  (three run-time fixes). `kOwnCameraScreen` falls back to the system
  camera. TD-180.

**Verified on the PC** (`d8637b3`): 972/972 headless; the whole real-UI run
5974/5974 checks (new scenarios `measurephotoviews`, `measureautooutline`,
`measurelevelcal`, `measurecamerascreen`); the lambda check (only
`Duo.cpp:529`). The camera screen compiles only on GitHub's Mac and runs
only on a device. Pushed with `[testflight]` on the owner's word ("Go to
TestFlight when ready"): expected **build 64**; docs/MANUAL_TESTS.md items
15 to 20 are new.

### Session report (2026-10-31): FoldForm 0.3.0 for the App Store

**In one paragraph:** the owner chose to launch today as **FoldForm**, free
for one project with an **Unlimited Projects** in-app purchase. Three
tracks ran in parallel and are merged: the purchase (StoreKit 1 in
Objective-C++ behind `ui::Store`, the one-project rule in `ui/Purchase`,
the "Unlimited projects" sheet, Restore on the sheet and in About; iPhone
and iPad only, Windows unlimited), the rename (everything users see says
FoldForm; technical names stay, TD-154; the value box and the keypad are
now placed together, a bug the shorter title exposed), and Shell (the
abandoned 2026-09-27 experiment became tests/test_shell_retries.cpp: its
fallback returned a wrong shape and once crashed the kernel's checker;
results of retries are now measured, the C0 split works, two everyday
bodies that failed now shell, and "Try thinner walls" is said only when
true; TD-152, TD-153). The owner then reported from the Duo: "cannot figure
out how to select a line". With no hover, a tap on a line with a drawing
tool started a shape, and on the inner display the palette scrolled Select
out of sight: a finger's or pen's tap on a curve now selects it (and
switches to Select), and Edit heads the palette.

**Verified:** 844/844 headless tests; the full real-UI run 4356/4356; the
purchase's Objective-C++ compiled on CI (ipad.yml run 41211127830, Xcode
27.1, License gate PASS 15/15; a snapshot of the track, branch
`ci/purchase-ios-check`); Apple Clang caught four unused lambda captures
in the purchase scenario that GCC did not (fixed; run
`scripts/dev/check_lambda_captures.py` before pushing).

**Not verified:** the real StoreKit sandbox (needs the owner's in-app
purchase and the active agreement); the tap-to-select on a device. Only 8 agent worktrees were left (not 30,
as said on 2026-10-30); all are deleted (one held the shell experiment,
now in the tests). Three made later that day are still under
`.claude/worktrees/` (the shell, rename and review-screenshot tracks): all
merged into `main` and clean, one locked by a Claude process still
running, so they were left alone; on GitHub, the branches
`ci/purchase-ios-check` and `duo-ci` (one CI snapshot commit each) and
`worktree-wf_9132cfe3-632-1` (merged) can be deleted on the owner's word.

**Later that day: the submission audit** (read-only; build 54 is final).
What was checked and how is under "Blockers" above. Corrected in the
docs: Apple now wants a DSA status even with the EU left out; the
screenshot upload path and the 6.3" question; the description names the
LGPL libraries (docs/LICENSING.md's release step); the review notes say how
to get back to Home (File, Home); the price is 9.99; the share sheet and
Open-in lines wait for a device check; stale 0.2 / OpenShape / placeholder
lines. docs/LAUNCH_CHECKLIST.md is the owner's one list, in order.

### Session report (2026-10-30): iPhone Duo, Apple Pencil, the stale tracks merged

**In one paragraph:** after a month without changes, the five tracks left
unmerged on 2026-09-27 are on `main` (Home Rename/Duplicate/Delete, kernel
robustness from OpenShape3D, the view cube, phone sketching with face
snaps and a loupe, the keypad check); the real-UI run then found three
regressions between them, fixed. The iOS app is now built with Xcode 27.1
and the iOS 27.1 SDK, which the iPhone Duo needs to fill its inner display
(older builds run there at a phone-like size). The layout was checked and
fixed at every Duo size (outer, inner both ways round with the side bar on
either side, Split View) and keeps its state through folding. The Apple
Pencil gets palm rejection, hover on the iPad and pen/finger separation.
A Fable 5.1 agent reviewed the project; its critique is summarized below.

**What changed (and how it was verified):**

- **Merged tracks** (each built with warnings as errors and tested after its
  merge): Home project cards, kernel robustness (OpenShape3D, MIT), view
  cube, phone sketching, keypad check. Regressions the real-UI run found:
  a phone's live sizes vanished after the first corner (product fix: they
  stay, an unmeasured one shows a dash), the value box avoided the keypad's
  old position (product fix), a Text scenario double-clicked by accident
  (scenario fix).
- **iPhone Duo build:** `ipad.yml` runs on GitHub's `xcode-27` image
  (Xcode 27.1, iOS SDK 27.1, an iPhone Duo simulator); `select-xcode.sh`
  picks the newest released Xcode of a major version by its Info.plist;
  `Info.plist` declares the UIScene life cycle (required by the iOS 27 SDK)
  and every iPhone orientation. Verified: ipad.yml run 41160904873 built
  the 57 MB archive with Xcode 27.1 (branch duo-ci). The license gate
  learned two Qt files the new toolchain links. The SDK's fold API names
  (`UIHingeInteraction`, `UIViewReservedRegion`, `UIVerticalBarEdge`) are
  now known; fold-aware placement is TD-140.
- **Duo layouts** (`duo` scenario: folds and unfolds live mid-sketch,
  mid-edit, with the keypad, the Model panel and Home open): the sketch
  tool bar no longer covers the top bar on the inner display (nor in iPad
  portrait), the palette ends above the hint, unfolding keeps the Model
  panel open, the keypad is re-placed after a size or safe-area change,
  the selection is brought back into view, 44 pt keys on the outer
  display. Every window change logs one line (`window ... pt at 3x ...`).
  Safe areas are estimates until the owner's log (TD-150).
- **Apple Pencil (USB-C: no pressure, no double-tap; hover only on the
  iPad):** palm rejection (`interaction/PalmRejection`: touches beginning
  while the pen is down or within 0.5 s are ignored for their whole life),
  a finger can no longer break a pen stroke, Pencil hover highlights with
  the pen's tolerances, a hint when a finger tap is ignored in pen mode,
  the loupe for fingers only (`pencil` scenario injects Qt tablet events as
  the iOS plugin does). TD-141..143 list what is left.

**Tests:** 820 headless tests and 4050/4050 real-UI checks in 50 scenarios
(new: `pencil` 53, `duo` 265), built with warnings as errors.

**The Fable 5.1 review (2026-10-30), in short:** a capable engine (kernel
checks, crash containment, fuzzing) in an unproven product. Its top
points: the owner's decisions are the critical path (now at the top of
this file); the name collides with OpenShape3D; no automated test runs on
iOS, so touch, Pencil, keyboard and files are verified only with synthetic
events on Windows; recompute still blocks the GUI thread (TD-1); very large
files (`InteractionController.cpp` 5.2k lines, `AppController` with 65
properties); topological naming picks the nearest signature without an
ambiguity check (TD-3); the geometry cache is never read on open (TD-8);
no icons and no autosave (TD-9, TD-51); 30 stale worktrees (36 GB) and
very long docs. Recommended next: owner decisions and a beta tag; a timed
end-to-end test on the devices; commit reusing the preview (TD-1), icons,
autosave.

### Session report (2026-09-27, evening): second test pass, Loft, the App Store

**In one paragraph:** everything you reported from your iPhone and iPad this
afternoon is answered and merged except the lock-on points on a face, which
are still being built:
- pinching or panning in a sketch no longer draws;
- each line stroke starts where your finger goes down;
- you can edit a sketch by dragging (lines, circles, whole shapes) and tap a
  size to type it;
- you cut a pocket as in Shapr3D, by sketching on a face and pushing the
  shape in;
- typing 100 no longer makes the model jump through 1 and 10 mm;
- touch devices get OpenShape's own number keypad, for a finger or the
  Pencil;
- double-tapping two bodies selects both.

**Loft** is in, as you asked. For the App Store:
- a share sheet for exports, and Open in OpenShape from Files and Mail;
- a Licenses view and a source-offer route that make selling the app sound
  under the LGPL;
- a privacy policy and a support page;
- the listing texts and twelve screenshots;
- TestFlight builds can now go to a public beta.

Each feature was built in its own worktree, reviewed twice, fixed and merged
by the lead. Before every push the lead built it with warnings as errors and
ran all headless tests and the full real-UI run.

**What changed (and how it was verified):**

- **Sketching with a finger** (your reports: "when I try to zoom or navigate
  in a sketch, I just make a rectangle"; lines "from the second I touch the
  screen to … the last place my finger touched").
  - A press that the recognizer turns into a pinch or a pan is taken back.
  - A Line stroke starts where it starts.
  - Two new interaction tests feed real recognizer frames.
- **Edit a sketch by dragging** (your report: "really difficult to edit a
  sketch… I have no idea how to resize rectangles").
  - Drag lines (a rectangle's side resizes it), circle rims and centers,
    arcs, whole shapes and selections.
  - Dropped points connect.
  - Tap a selected curve's size to type it.
  - Items that can still move are blue; fully sized ones are dark.
  - Scenario `sketchdrag` (114 checks).
- **Cut a pocket the Shapr3D way** (your description of the flow).
  - Sketching on a face frames that face.
  - A tap inside the shape picks the region, not an edge.
  - Push the shape into the body to cut, or drag the shape itself.
  - The value box shows Cut depth, Height or New body.
  - Cut, Flip and Through all.
  - Scenario `extrudetouch` (106 checks).
- **Typing sizes** (your report: the model snapped to 1 mm, then 10 mm; no
  easy way to type on the iPad).
  - The preview waits for a 0.7 s pause, or for ✓ / Next.
  - On touch, OpenShape's own keypad opens instead of the system keyboard:
    digits, `+ − × ÷`, parentheses, mm/cm/in/°, Next and ✓, large enough
    for the Pencil. It also types sketch sizes and Model panel values.
  - Scenario `numpad` (404 checks).
  - Pencil handwriting (Scribble) is not supported by Qt (TD-90): tap the
    keys with the Pencil.
- **Two or more bodies on touch** (your report: "really difficult or
  impossible to select two or more objects by double tapping").
  - Double-tap adds a body; a double-tap on a selected body takes it out.
  - While bodies are selected, a single tap adds or removes one.
  - A finger's wobble on an arrow no longer moves the body.
  - Scenario `multiselect`.
- **Loft** (your request).
  - Select closed shapes on different planes in order, then Loft.
  - Smooth or Straight; New body, Join or Cut.
  - Parametric: it follows its sketches and planes, and can be suppressed
    and deleted.
  - Exact-volume tests: a frustum is 7000 mm³; circles r=10 to r=5, 30 mm
    apart, give 5497.79 mm³.
  - Scenario `loft`, which clicks the whole flow, including Cut through a
    block and switching it to Join in the Model panel.
  - Limits: TD-106 and TD-107.
- **iOS integration.**
  - Export STL/3MF/STEP opens the share sheet (slicer apps, AirDrop, Mail).
  - File → Share Project….
  - STEP files and projects open from the Files app and Mail.
  - Crash reports are symbolicated (dSYMs).
- **App Store groundwork.**
  - Licensing: About → Licenses lists every library, its license and the
    written source offer. The iOS library sources are pinned and mirrored,
    and a license gate runs in `ipad.yml`. A custom EULA is in
    docs/EULA.md. The analysis is in docs/LICENSING.md; it is not legal
    advice.
  - Listing: docs/PRIVACY.md (no data collected), docs/SUPPORT.md, and
    docs/APP_STORE.md (texts, twelve screenshots, your checklist and a
    timeline).
  - Home no longer sits under the Dynamic Island.
- **CI:** the new iOS sources test needed git and cmp in GitHub's MSYS2
  shells. They are installed now: the runs on 1760178 had failed on it.
  The license gate's first real run, on iPad build 47, reported every Qt
  file as of unknown origin. Qt for iOS ships static frameworks, which the
  gate's rules did not cover. That is fixed and self-tested; the next iPad
  run will confirm it (TD-103). A release tag needs the gate to pass.

**Tests:** 725 headless tests; 2869 real-UI checks in 44 scenarios
(both all passing on the merged main, built with warnings as errors). CI
is green on Windows, macOS, the iPad build and the Release dry run.

**Waiting for you (product decisions; details in docs/APP_STORE.md):**
1. **The name.** OpenShape3D (Laan Labs, open source under MIT) has been a
   free touch CAD app on the App Store since 2026-08-06. A paid "OpenShape"
   next to it invites confusion and possibly a rejection. Recommendation:
   rename before launch, or at least use a distinct store name such as
   "OpenShape: CAD for 3D Printing".
2. **Price.** Recommendation: USD 4.99 one-time, universal, no in-app
   purchases. About 24 sales a year cover the USD 99 developer fee.
3. **EU trader status.** A paid app makes you a trader. The EU shows your
   address, phone and email publicly: use a P.O. box, or leave the EU out.
4. **Contact details.** The email placeholders in docs/PRIVACY.md and
   docs/SUPPORT.md, and the name, address and email in docs/EULA.md.
5. **A beta release tag** (e.g. v0.3.0-beta1). It carries the iOS library
   sources that the TestFlight builds' source offer promises. `ipad.yml`
   warns until a release has them.
6. **App Store Connect** (by hand, docs/APP_STORE.md sections 1-6): the
   public beta group, then App Review, submitted by 2026-10-13 (2026-10-16
   at the latest).

**OpenShape3D, and what we take from it.** Its source is on GitHub under
the MIT license: Swift, SwiftUI and Metal over the same OpenCASCADE kernel.
Tracks port its useful parts (credited in THIRD_PARTY.md as they merge):
- kernel robustness: time limits, a repair attempt, fuzzy booleans, better
  refusals and exact volumes (merged);
- a view cube (merged);
- project Rename, Duplicate and Delete (merged);
- a check of our keypad against its tests (merged).

Queued: a section view and snap refinements. Where OpenShape is ahead:
- a Windows version;
- exact B-rep checks after every operation;
- STEP files;
- printing tools such as hole allowances and text;
- suggested sizes when an operation fails;
- the licensing route for a paid app.

**Still running:** nothing; all five tracks are merged (2026-10-30), their
real-UI scenarios still to be run (viewcube, sketchphone, typedvalues,
homeprojects, openshape3d).

**Try first:** docs/IPAD.md, iPad steps 12-18 and iPhone steps 13-17 (the
value box, two bodies, the keypad, sharing, Open in, cutting a pocket,
editing by dragging, Loft), and docs/MANUAL_TESTS.md 18-19 on Windows.

**Known limits worth knowing** (details in docs/TECHNICAL_DEBT.md):
- Scribble does not work in value fields (TD-90).
- A loft between shapes on planes only is always a new body (TD-106).
- The store screenshots are rendered on Windows (TD-95).
- The Windows installer stays unsigned until SignPath approves.

### Session report (2026-09-27, morning) — the owner's iPhone/iPad feedback

**In one paragraph:** everything you reported after trying the app on your
iPhone and iPad is fixed and merged: the value box no longer covers what
you tapped, mirrored and patterned copies are independent, the view is
easier to read at every angle (perspective, a light fixed to the world, a
grid that fades out, soft shadows), and you can align to the X/Y/Z axes and
origin planes and create your own construction axes and planes. The print
helpers you approved are in too: a +0.2 mm hole allowance and raised or cut
text in Noto Sans. Before these, the same session added STEP import, a Home
screen with project previews, the universal iPhone + iPad app, previews on a
worker thread, the README and user guide, and published v0.1.0. Each feature
was built in its own worktree, reviewed twice, fixed, then merged, built with
warnings as errors and tested by the lead (all headless tests and the full
real-UI run) before each push.

**What changed (and how it was verified):**

- **The value box keeps clear** (your report: it covered what you tapped).
  It avoids one rectangle: the selection, where the tool has taken it (a
  pushed face, a moved body), the arrows and rings, and where you tapped.
  On phones it docks below the top bar or above the hint line, on the side
  away from the selection, and moves to the top while the on-screen keyboard
  is up; on iPad and desktop it sits beside the arrow or just past the
  selection. Sketch sizes shown while drawing move out from under the
  finger. Verified: 23 placement tests and a `chipplacement` scenario that
  checks the box against the selection at phone, iPad and desktop sizes and
  taps its buttons in the phone layouts. Not checkable on Windows: the real
  on-screen keyboard (docs/IPAD.md).
- **Independent copies** (your report: mirrored copies stayed linked).
  Mirror/Pattern copies made as separate bodies and split pieces are now
  independent bodies: editing the source changes none of them (and the
  other way round). Projects saved by 0.1.0 keep their linked copies, so
  they still open as they were.
- **A clearer look** (your report: "confusing and not realistic at
  different angles", "the grid cuts off abruptly"). Perspective by default
  (the button switches; your choice is remembered), a light whose height is
  fixed to the world (tops lightest, undersides darkest) and which turns
  with you around the vertical, so two sides seen at once never share a
  shade; the grid fades out softly, also towards the horizon; a soft
  shadow where a body stands on the ground. Measured over 7 views of 4
  parts: the smallest difference in shade between two faces meeting at an
  edge went from 1 to 20 (of 255), the median from 30 to 47, nothing washed
  out (`shading` and `perspective` scenarios).
- **Axes** (your question: "can you align to an axis? And can you create
  axis?"). Align onto the X, Y or Z axis, the XY, XZ or YZ plane or the
  origin (buttons, or click the drawn axis line). **Construct → Axis**
  (through a hole or shaft, along an edge, through two points, parallel to
  X/Y/Z) and **Construct → Plane** (offset from a face or origin plane, at
  an angle through an edge, midway between two faces): Rotate about them,
  Pattern around or along them, Mirror across them, Align onto them, Sketch
  on them. They follow the faces they were made from, have their own rows
  in the Model panel, and are saved. Verified with exact geometry tests and
  the `construct` and `alignorigin` scenarios (every mode and consumer
  clicked).
- **Print helpers** (your decisions). A hole allowance for 3D printing
  (Preferences; 0.2 mm to start with) widens clearance holes and
  counterbore/countersink seats; tap drills and heat-set insert holes stay
  as they are. **Text**: select a flat face, Text, type; size, depth
  (raised or cut in), angle, bold; editable later in the Model panel.
  Noto Sans (SIL OFL) is bundled, its hashes in THIRD_PARTY.md.
- **Earlier in the same session:** STEP import (Ctrl+I; the exact geometry
  is stored in the project), 256 px project previews and a Home screen, the
  universal iPhone + iPad app (compact layout below 600x500 that adapts live,
  safe areas, touch-worded hints), previews computed on a worker thread
  (TD-1; a kernel lock keeps OpenCASCADE single-threaded), README with
  screenshots and docs/USER_GUIDE.md, SignPath signing steps ready in
  `release.yml` (docs/CODE_SIGNING.md), **v0.1.0 published** as a
  pre-release.
- **CI:** a macOS-only test failure on main (a test kept a pointer into a
  temporary list; libc++ reuses freed memory, libstdc++ happened not to)
  was fixed; CI is green on Windows, macOS, the iPad build and the release
  workflow.

**Tests:** 582 headless tests; 1879 real-UI checks in 33
scenarios; the release build (own OpenCASCADE) passes 583 tests.
`dist/OpenShape` (your desktop shortcut) is the new release build.

**Decisions made for you (all reversible):**
- The light's direction around the vertical follows the camera (a fully
  fixed light makes two sides look the same from some angles, the effect
  you reported); sketching stays in perspective, facing the sketch plane.
- Field of view 35°; perspective is the default for new installs.
- Construction axes and planes follow the step they were made from (like a
  sketch on a face), not steps added later; Rotate/Pattern/Mirror/Align use
  where the axis or plane is when you apply them.
- Text is one line on a flat face, centered where you place it; kerning is
  missing (OpenCASCADE's font reader cannot read Noto Sans's kerning table).
- Copies in old projects stay linked (so those projects look the same).

**Try first:** docs/MANUAL_TESTS.md items 14-17 (print helpers, axes and
planes, documentation, the new look) and docs/IPAD.md (items 10-12 and the
iPhone section: text, axes, the value box, the on-screen keyboard).

**Published:** you said yes, so **v0.2.0** is out as a pre-release
(https://github.com/SamuelAirs/openshape/releases/tag/v0.2.0, 2026-09-27):
installer, zip and checksums, the release notes (CHANGELOG.md, reviewed
against the code by agents before tagging), and, new with this release, the
source code of the bundled LGPL libraries (TD-46). The downloaded installer
matches its published SHA-256.

**Known limits worth knowing** (details in docs/TECHNICAL_DEBT.md): the
value box keeps clear of a fillet's edge but not its whole new surface
(TD-58); no shadows from one body onto another (TD-62); text has no
kerning and works on flat faces only (TD-60); construction methods cover
the common cases (TD-67); orbiting can still carry the eye inside a
surface; the Windows installer stays unsigned until SignPath approves.

### Overnight session report (2026-09-26)

**In one paragraph:** OpenShape now has a GPL-free Windows build with an
installer and a CI release pipeline, never loses work (recovery copies and
restore after a crash), and gained the sketch toolkit part 3, bodies and
copies, holes and print helpers, clearer failure messages, a crash-safe
kernel wrapper and 50x faster picking. Every feature was built in its own
git worktree by an agent, reviewed by two independent reviewer agents,
fixed, then merged, built with warnings as errors and tested (headless +
the full real-UI run) by the lead before each push. CI is green on
Windows, macOS, the iPad build and the new release workflow.

**What changed, by area (and how it was verified):**

- **Installable on Windows (TD-17, TD-6, TD-34 resolved).** OpenCASCADE
  7.9.3 is rebuilt from source without FFmpeg/FreeImage/TBB
  (`scripts/windows/build-occt.sh`, SHA-256-pinned, MSYS2's patches); a
  `msys2-ucrt64-release` preset builds against it; the package has **no GPL
  files** (a license gate traces every file to its package and fails the
  build otherwise): 269 files / 160 MB instead of 364 / 292 MB, 24 MSYS2
  packages instead of 92, packaged in ~1.5 min instead of 5. Per-user NSIS
  installer (no admin; Start menu, uninstaller, `.openshape` association,
  icon, MPL page) 40 MB, portable zip 59 MB, SHA256SUMS. `.ico` and version
  info in the exe; the version comes from CMake everywhere.
  `.github/workflows/release.yml`: tag `v*` → GitHub Release; pushes that
  touch packaging → artifact. Verified: the packaged app passes the full
  real-UI run with `PATH` reduced to System32; installer tests (silent and
  clicking through the dialogs) install, upgrade, uninstall and leave
  nothing behind; **CI Release #1 green** (OCCT built in 44 min, cached now;
  362 tests against it; installer test passed on the runner).
- **Reliable.** Recovery copies of unsaved work (3 s after edits settle, at
  least every minute, and when the app loses focus; ~8 ms each), a restore
  prompt after a crash, a one-line crash log (Windows and POSIX), remembered
  window, recent files, Preferences (units, grid snap, recovery interval).
  Stress tests (random undo/redo and save/open sessions) and a project-file
  fuzzer found and fixed 7 real bugs (a kernel crash, deep-JSON stack
  overflow, id wrap-around, non-transitive recompute, a vanishing body,
  booleans mutating their inputs, a typed-flag exception). Crashes inside
  OpenCASCADE become failed steps; crashes elsewhere are still real crashes
  (logged, and reported by Windows / TestFlight). Failure messages name a
  size that works ("Try 19.5 mm or less."); operations that would change
  nothing say so. Picking uses a BVH: hover 2.5–3.1 ms → 0.04–0.07 ms on a
  249-face enclosure.
- **Modeling.** Sketch: center rectangle (E), polygon (P, across flats),
  tangent arc (G), constraint glyphs you can tap and delete, sketch mirror
  and pattern, angle dimension; the sketch tools moved to a left palette.
  Bodies: Duplicate (Ctrl+D), Split into bodies (parametric), Mirror/Pattern
  as separate bodies (copies follow the source), Rotate about a picked edge,
  hole axis or corner. Holes: counterbore and countersink on a hole's rim
  (M2–M6, ISO 4762/10642), a Hole tool (click points on a face, snapping,
  typed X/Y, ISO 273 close/normal fit, tap drill, through all), extrude with
  draft. All verified with exact volumes and bounding boxes, and clicked in
  the real UI.
- **Test infrastructure.** The real-UI acceptance run is split into
  self-registering scenarios (19 now, 641 checks) with `--scenario`; all
  automated GUI runs take a machine-wide lock; failed checks log what the
  last click hit (this diagnosed the CI Mac's small-window failures: tools
  waiting for a face now pick faces, not edges or sketch profiles).
- **iPad.** Unused Qt Controls styles no longer linked (TD-36): 50 → 47 MB.
  The Mac CI acceptance run improved from 127/144 to 135/144 (TD-35).

**Decisions made for you (all reversible):**
- Installer: per user (no admin), desktop shortcut off by default,
  publisher "OpenShape contributors", version 0.1.0 as a pre-release.
- Recovery: default every minute (Off / 30 s / 1 min / 5 min in
  Preferences); copies omit the geometry cache (8 ms instead of 234 ms).
- Polygon sizes are across flats (a nut's wrench size); pattern counts
  include the original; the sketch tools sit in a left palette.
- Split into bodies is never automatic (a toast suggests it) and keeps the
  largest piece; separate-body copies follow their source; Duplicate is a
  fully independent copy.
- Screw tables: ISO values; the FDM allowance you chose (+0.2 mm) is added
  on top (Preferences), the tables stay ISO.
- The app always uses the light color scheme (dark Windows made menus black).
- The House AI service was paused overnight (with your OK) to free memory
  for parallel builds; it was started again at ~09:40 (running).

**Incident:** an installer test run by an agent deleted your desktop
shortcut (`OneDrive\Desktop\OpenShape.lnk`). It was recreated with the
same target (`dist\OpenShape\OpenShape.exe`) and working folder; if you
had added arguments (e.g. `--touch`), add them again. The test scripts now
refuse to run a setup that could touch the real desktop.

### Earlier notes

- **State:** the six overnight branches are merged into `main` (release
  engineering; app shell and recovery; sketch toolkit 3; bodies and copies;
  robustness and speed; holes and draft), together with the lead's
  integration fixes (`git log --oneline 8a60fe1..HEAD`). `release.yml` ran
  green on GitHub once (Release #1; building OpenCASCADE took 44 min there,
  later runs use the cache). Batch 3 of the overnight plan (onboarding, user
  guide, the `v0.1.0` tag and GitHub Release) had not started when these
  notes were written; the morning report above has anything later. If the
  working tree is not clean, someone changed it after this note.
- **Verify first** (Git Bash, `export PATH=$HOME/msys64/ucrt64/bin:$PATH`):
  - dev build: `cmake --preset msys2-ucrt64 && cmake --build build/msys2-ucrt64 && ctest --test-dir build/msys2-ucrt64 -LE gui`
    (393 pass);
  - real UI, only when nobody is using the mouse:
    `ctest --test-dir build/msys2-ucrt64 -L gui` (641 checks in 19
    scenarios); one scenario:
    `build/msys2-ucrt64/bin/OpenShape.exe --acceptance out --scenario bodies`
    (names under "Tests currently passing");
  - release build with the own OCCT (BUILDING.md section 6):
    `ctest --test-dir build/msys2-ucrt64-release -LE gui` (362 pass); its
    package has 269 files / 160 MB and must end with `License gate: PASS`;
    installer 40 MB, zip 59 MB.
- **Waiting on the owner:** the Apple-side setup in docs/IPAD.md section 1
  (Apple Developer enrollment, pending since 2026-09-25; then App ID, app
  record, API key and four GitHub secrets) before the first TestFlight
  build; the questions in the morning report above.
- **Last session (2026-09-25):** the owner modeled hands-on while the debug
  log was watched; everything they reported was fixed (right-click ends a
  line, sketching on a sketch continues it, separate pieces are flagged and
  joins that miss make new bodies, Model-panel rows highlight their
  geometry, booleans are reachable). Then their priorities were built in
  order: booleans + Align, Rotate, Mirror/Pattern, the sketch toolkit (arcs,
  eight constraints, construction), direct face edits, touch & pen
  groundwork. Details and lessons: docs/DEVLOG.md.
- **Latest (same day, later):** license MPL-2.0 applied; the repository was
  checked for anything sensitive (nothing found) and made public by the
  owner; push/pull shows and sets the part's size; X/Y/Z axes and an
  axis marker; slot, trim, corner fillet and offset in sketches; extrude
  symmetric and up to a face; push/pull takes fillets and chamfers along;
  touch layout with a Pen switch; About box; license list in the package;
  iPad build prepared (docs/IPAD.md).
- **iPad via GitHub + TestFlight (2026-09-25, in progress):** the owner's
  MacBook is too old for current Xcode, so the iPad app is built on GitHub's
  Macs (the repository is public, so they are free) and delivered with
  TestFlight to their iPad Air 11" (M2, iPadOS 26.6.1). Written: the macOS
  CI job (build, tests, Metal screenshot, acceptance run), `ipad.yml` and
  `scripts/ios/*` (iOS libraries, Qt for iOS, unsigned archive, cloud-signed
  TestFlight upload), an App Store icon. Verified on CI: the Mac app
  builds and passes its tests; the iPad app archive builds with its QML
  plugins linked (the first archives had none: see DEVLOG); it is 47 MB
  since only the Basic Controls style is linked (was 50 MB, TD-36).
  Signing/TestFlight waits for the owner's Apple Developer enrollment and
  the secrets (docs/IPAD.md).
- **Owner decisions:** the license is **MPL-2.0** (chosen 2026-09-25; see
  docs/LICENSING.md). Their global git
  `user.email` is malformed but they don't mind; this repository sets its
  own (GitHub noreply address).
- **Owner decisions for the overnight session (2026-09-25, evening):**
  - Permissions granted for the night: push to `main` as often as needed
    (after build + tests, waiting for CI between pushes); download sources
    and packages (OpenCASCADE's source for a GPL-free rebuild, MSYS2
    packages such as NSIS); run the real-UI acceptance tests while they
    sleep (never two at once); a tag-triggered CI release workflow and a
    first tag + GitHub Release (v0.1.0, pre-release).
  - Keeping the PC awake: not needed (their power plan handles it).
  - "An actual application" means, all four: a **Windows installer and
    release**, **reliability** (autosave, crash recovery, speed), **modeling
    features**, **help and onboarding**.
  - Modeling features wanted, all four groups: sketch toolkit part 3; bodies
    and copies (split pieces, pattern/mirror as bodies, rotate about an
    edge/point); holes and print helpers (counterbore/countersink, draft,
    text/emboss); files and settings (STEP import, recent files,
    thumbnails, preferences, shortcut reference).
  - Autosave: **recovery copies** (written periodically and after edits into
    the app's data folder; the user's file changes only on Save; restore is
    offered after a crash).
  - Apple Developer enrollment: **still pending**. Polish the iPad build
    anyway (what can be checked without a device).
  - Bugs: nothing new; they have not used the app since the last session.
  - **Later the same night:** the owner wants OpenShape on their phone —
    their current iPhone and the new foldable **iPhone Duo** (announced
    2026-09-09, ships 2026-10-23 with iOS 27: 7.6" inner display wider than
    tall, 5.4" outer display, Split View) — possibly to sell apps. So the
    iOS app becomes universal (iPhone + iPad) with a layout that adapts to
    any window size (phone portrait/landscape, the Duo folded and open,
    Split View halves). Their current phone is an **iPhone 16 Pro** (6.3",
    402x874 pt, Dynamic Island). The app stays free and open source on
    GitHub; a paid App Store build may follow — they see no licensing issue,
    and indeed the public source and build scripts cover the LGPL relinking
    requirement for the statically linked iOS libraries (notices and source
    links remain; docs/LICENSING.md).
- **Owner decisions and feedback, 2026-09-26 late morning:** Apple
  Developer access approved and the TestFlight secrets set: the app ran on
  their iPhone 16 Pro and iPad. Feedback: (1) the value box (input field
  and its buttons) often covers what they tapped — seen in a screen
  recording on the iPhone, a fillet's Radius box beside the arrow over the
  tapped edge; (2) after mirroring into two objects, the geometry stays
  linked (the copy follows the original) — they expect independent bodies.
  Decisions: publish v0.1.0 (tagged); code signing through **SignPath
  Foundation** (free for open source; the owner applies, then two GitHub
  secrets); add a default **FDM clearance allowance (+0.2 mm)** for screw
  holes; **Noto Sans** (SIL OFL) for text emboss/deboss; real-UI tests may
  run while they are away from the PC. They applied to SignPath Foundation
  the same day (waiting for approval; the repository side is ready:
  docs/CODE_SIGNING.md). SignPath concerns only the Windows download: the
  iPhone/iPad app is signed by Apple (TestFlight / App Store).
- **CI:** every push runs Windows and macOS (`ci.yml`, free since the
  repository is public; documentation-only pushes skip it). The macOS
  acceptance run (`continue-on-error`, a 1024x653 window) passed completely
  for the first time in CI #32 (`aa4b8d3`), after the face-picking fix and
  the wait for camera animations (TD-35). `ipad.yml` builds the iPad
  archive; `release.yml` builds, tests and packages the release (a `v*` tag
  publishes it). Run/job status and annotations can be read through the
  public API without a login (`scripts/dev/ci_status.py`); failed steps
  report their error lines there.
- **Working with the owner:** they test hands-on and report issues while you
  watch the log (`OPENSHAPE_LOG=debug`, `scripts/dev/watch_log.py`). For each
  report: reproduce, fix, add a check that clicks the fixed path, re-package
  so their shortcut runs the fix. Shapr3D is the reference for UX questions.
  Push in batches: a newer push cancels a CI run still in progress.

## Overnight plan (2026-09-25 → 26)

Goal: a shippable application — installable, reliable, complete enough for
real printable parts, discoverable. Executed in batches; after each batch:
merge, build with warnings as errors, all tests (headless + real UI),
commit, push, CI green before the next risky change. Each track ran in its
own git worktree, was reviewed twice and fixed before the merge.

- **Batch 0 (done):** the real-UI acceptance run is split into
  self-registering scenarios (one file per feature area, `--scenario`), and
  automated GUI runs take a machine-wide lock so parallel work never runs
  two at once.
- **Batch 1 (done, all five tracks merged):**
  1. *Release engineering* — **done:** OCCT rebuilt without FFmpeg/FreeImage
     (TD-17), release preset, `.ico` icon and version info in the `.exe`,
     per-user NSIS installer (Start menu, uninstaller, `.openshape`
     association), portable zip, license gate (no GPL files), size (TD-6:
     292 → 158 MB) and packaging speed (TD-34: ~5 min → 45 s),
     `release.yml` (ran green once). Left: code signing (TD-44).
  2. *App shell & reliability* — **done:** recovery copies + restore after a
     crash, remembered window geometry, recent files, preferences; high-DPI
     checked with screenshots at 150 % and 200 %.
  3. *Sketch toolkit part 3* — **done except TD-27:** center rectangle,
     polygon, tangent arc, constraint glyphs, sketch mirror/pattern (TD-28,
     part), angle dimension. Coplanar sketches (TD-27) need their own task.
  4. *Bodies & copies* — **done:** split pieces into bodies (TD-22),
     mirror/pattern as separate bodies (TD-26), duplicate a body, rotate
     about a picked edge or point (TD-24).
  5. *Robustness & speed* — **done:** save/open and undo/redo stress tests,
     a project-file fuzz test, BVH picking (TD-2, TD-20), a 249-face
     benchmark part, failure messages. Seven real bugs found and fixed, a
     kernel crash among them.
  - Also by the lead: iPad links only the Basic style (TD-36, 50 → 47 MB);
    tools waiting for a face pick faces only (the CI Mac acceptance run now passes every check); the
    runner waits for camera animations and logs what a failed check's last
    click hit; OpenCASCADE's signal handlers active only during kernel calls
    (`KernelSignalScope`, TD-41).
- **Batch 2 (partly done):** holes & print helpers — **counterbore/
  countersink, the Hole tool and extrude with draft done; text emboss not
  started** (it needs a font; downloading one waits for the owner's OK in
  chat). **Not started:** STEP import in the UI, thumbnails, start screen
  with recent projects; responsiveness (previews on a worker thread TD-1/
  TD-4, TD-18, TD-19; measured before/after); **iPhone + iPad** (universal
  iOS app; a compact layout for phone-sized and Split View windows that
  adapts live when the iPhone Duo folds or unfolds; safe areas; Files
  open/save; touch-aware hints; TD-35).
- **Batch 3 (not started when this was written):** first-run guidance, help
  card and shortcut reference; README with screenshots and
  `docs/USER_GUIDE.md`; v0.1.0 tag → GitHub Release (pre-release); final
  package; morning report.

## What works (verified)

- Build: Windows 11, MSYS2 UCRT64, GCC 16.2, Qt 6.11.2, OCCT 7.9.3, Direct3D 11
  (RX 7800 XT). Clean configure+build verified in a fresh directory, also with
  `-DOPENSHAPE_WARNINGS_AS_ERRORS=ON` (as CI uses). A release preset
  (`msys2-ucrt64-release`) links OpenShape's own OCCT 7.9.3 build.
- **Windows release** (BUILDING.md section 6): OCCT built from the upstream
  tag with MSYS2's source patches but without FFmpeg, FreeImage, TBB, VTK
  and Draw (`scripts/windows/build-occt.sh`); a license gate that traces
  every packaged file to our build, our OCCT or an MSYS2 package and fails
  on GPL or untraceable files; a per-user NSIS installer (no administrator
  rights; Start-menu entry, optional desktop shortcut, Apps & features
  entry, `.openshape` association with the app icon; upgrades in place;
  the uninstaller keeps projects, settings and the data folder); a portable
  zip and SHA256SUMS (reproducible); icon and version information in the
  `.exe`; `release.yml` (a `v*` tag publishes a GitHub pre-release). The
  packaged release app passed the full acceptance run with only
  `C:\Windows\System32` on `PATH`; the installer passed its silent test
  (42/42) and its dialogs are clicked through by UI Automation
  (`scripts/windows/test-installer-dialogs.ps1`).
- App launches; QRhi viewport with MSAA, lighting, thick edges, adaptive grid,
  X/Y/Z axes (red/green/blue) and an orientation marker above the view buttons.
- Box creation; orbit (about the point under the cursor), pan, zoom-to-cursor,
  animated standard views, fit, ortho/perspective.
- Face and edge hover highlighting and selection; double-click body selection;
  touch/pen taps additive; larger touch tolerances. Only a left click or tap
  selects; right/middle buttons orbit/pan. Picking uses bounding-volume
  hierarchies per mesh, with results identical to the linear scan (TD-2).
  Tools waiting for a face (Mirror, Extrude up to face) pick faces only;
  Align ignores sketch profiles.
- Push/pull of planar faces, fillet and chamfer of edges: arrow manipulator,
  drag with zoom-aware snapping, live preview, typed unit-aware values,
  Enter/click-away commit, Esc cancel. **A clicked flat face shows the part's
  size to the parallel face behind it** (Height/Width/Depth/Thickness, with a
  blue measurement line); dragging or typing sets that size directly, and
  `+5` / `-5` change it by that much (owner request). Without a parallel
  face behind, the value is the distance moved.
- Sketching on the XY/XZ/YZ planes or a flat face: line, rectangle, circle
  and 3-point **arc** tools; endpoint/origin/midpoint snaps; horizontal/
  vertical inference; typed dimensions (incl. arc radius); click-to-edit
  dimension labels; constraints: horizontal, vertical, coincident, length,
  diameter, radius, horizontal/vertical distance, **parallel, perpendicular,
  equal, tangent, concentric, on line, midpoint**; construction toggle;
  point dragging; DOF status; delete. Right-click or Esc ends a line chain.
  Sketching on a sketch (or on a plane that already has one) continues it,
  so new curves split its shapes.
- PlaneGCS solver (vendored, unmodified) with conflict detection.
- Closed-profile detection; profile picking; extrude as new body, join or cut.
  An automatic join that would not touch the body becomes a new body, and so
  does an automatic cut that would remove nothing.
- Undo/redo for all edits (including every sketch step); failed operations
  never enter history.
- Save/open `.openshape` (versioned, validated, atomic save); STEP/STL/3MF export.
- Milestone 1 bracket built through the real UI by the acceptance runner,
  exported, then edited to 8 mm in the history panel with the holes staying through.
- Model panel: edit any step's values after reopening; failures explained in
  place; suppress/delete/hide. Hovering a row highlights it in the view (a
  step's new geometry, e.g. the fillet surface); clicking a body row selects
  the body, Shift adds. Steps that leave a body in several pieces are flagged.
  Changes propagate through chains of dependent bodies (transitive recompute).
- Sketches on faces follow their faces; through-all cuts.
- Shell, Move (X/Y/Z arrows), Rotate (X/Y/Z rings, 15° snaps), Revolve —
  editable history steps.
- **Sketch tools, part 2**: slot (O), trim (T: click a piece, shown red
  first), fillet on selected corner points (editable R; the sharp corner is
  kept as a reference), offset of selected curves (side by pointer, typed
  distance), "On circle" constraint.
- **Sketch tools, part 3**: center rectangle (E; stays centered), polygon (P;
  regular by construction, sized across flats, side count by typing or
  -/+), tangent arc (G; starts on a free end, chains, arcs join smoothly),
  constraint glyphs (H, V, ∥, ⊥, =, T, …) beside the geometry (select one
  and Delete; a click near a line still selects the line), sketch Mirror
  across a line (Symmetric constraint; half a profile becomes one closed
  shape) and Pattern (linear or circular; copies keep an Equal radius),
  angle dimension between two lines. The sketch tools sit in a scrollable
  palette on the left (Draw / Edit).
- **Extrude options**: Symmetric (total thickness, centered), Up to face
  (click a parallel flat face) and **Draft** (typed angle: tapered walls
  with sharp corners, squares become pyramid frustums and circles cone
  frustums; negative widens; refused when the walls would close before the
  full height).
- **Push/pull takes rounded and bevelled edges along**: fillets and chamfers
  around a pushed face keep their size (split, move, fill; exact volume
  check; otherwise the classic push/pull). New steps only (`keepEdges`).
- **Touch layout**: 44 pt controls and a Pen switch once touch is used (from
  the start on a tablet; `--touch` shows it on Windows); the tool palette
  scrolls when short.
- **About box** (File → About OpenShape): license, source link, bundled
  components; the Windows package carries THIRD_PARTY_LICENSES.txt for every
  bundled library with its source archive.
- **Direct face edits**: select holes, fillets, chamfers or bosses and press
  Delete to remove them (the neighbours heal the gap); click a hole or shaft
  wall and type its new diameter (print tolerance); offset other faces with
  their neighbours following (refused when they cannot follow).
- **Mirror** a body across a flat face or an origin plane (joined), and
  **Pattern** it in a row (X/Y/Z or along an edge) or around an axis (X/Y/Z
  or a hole/shaft), count/spacing/angle editable later. **Separate bodies**
  makes each copy its own body that follows the source (up to 100).
- **Bodies**: **Duplicate** (Ctrl+D, the action bar or the body's Model-panel
  row: an independent copy, selected with the Move arrows); **Split into
  bodies** for a body in several pieces (the largest piece stays, every
  other piece becomes a body that follows upstream edits; a cut or Subtract
  that leaves pieces says so); **Rotate about** a clicked straight edge or
  hole/shaft (one ring) or around a clicked corner or circle ("Center pivot"
  goes back). Deleting a body that others are built from hides it instead
  and says why.
- **Align**: a face/edge/circle of one body onto a face/edge/circle of another
  (touching faces, collinear edges, concentric holes/shafts), Flip, offset
  arrow, or "Onto ground" to lay a flat face on the build plate.
- **Booleans reachable in the UI**: Union / Subtract / Intersect for two or
  more bodies from the selection action bar or the Combine palette; Swap
  flips which body is cut; one undo step.
- **Holes**: on a hole's rim, **Counterbore** and **Countersink** next to
  Heat-set insert (M2–M6 screw presets, also on blind holes; refused with a
  reason when the head is not wider than the hole, reaches through the part
  or is deeper than the hole). The **Hole tool** (a flat face's Hole action
  or the Modify palette): click to place holes, snapping to the face's
  center and edge middles and lining up with them, with circles and with
  placed holes; typed X/Y or "From last hole"; M2–M6 × close fit / normal
  fit (ISO 273) / tap; Through all or a depth; Counterbore / Countersink;
  Remove hole; one undoable step whose holes follow the face.
- Modify/Combine tool palette: each tool runs with a fitting selection or says
  what to select.
- **Failure messages say what to try**: refused fillets, chamfers and shells
  name a size that works while previewing ("Try 19.5 mm or less.", in the
  document's unit); operations that would change nothing are refused with a
  reason; a step that turns into a no-op after an upstream edit shows a
  warning and the steps after it still build; a refusal without a value
  chip (Mirror) shows in red in the hint line.
- **Recovery copies**: while a document has unsaved changes, a copy goes to
  the app's data folder 3 s after edits settle, at least every minute
  (Preferences: Off / 30 s / 1 min / 5 min) and when the app goes to the
  background; the user's file changes only on Save. After a crash, or any
  exit with unsaved work the user did not discard, the next start offers
  Restore / Discard / Decide later. An unexpected termination writes one
  log line with module and offset (TD-39).
- **Kernel faults become failed steps**: an access violation inside an
  OpenCASCADE call ends as a failed step with a message; a crash anywhere
  else is a real crash, logged and left to the OS crash reporter (TD-41).
- **App shell**: File → Open Recent (last 10 existing projects, Clear
  Recent); File → Preferences (Ctrl+,: units for new documents, grid
  snapping in sketches, recovery interval); the window comes back where it
  was (clamped to the screens present; a first window fits scaled screens);
  the unsaved-changes question is an overlay (Save / Don't Save / Cancel)
  that blocks the window's shortcuts; light color scheme on any Windows
  theme. `--acceptance`, `--demo` and `--screenshot` use a throw-away
  settings and recovery folder.
- Measure (distance / parallel gap / angle), heat-set insert helper, help overlay (F1).
- `OPENSHAPE_LOG=debug` logs per-operation timings.

## Performance (measured, i5-13500)

21-face filleted part:

| | Before 2026-09-25 fix | Now |
|---|---|---|
| Push/pull drag preview (per pointer move) | 130 ms | 37-40 ms |
| Body tessellation (820 triangles) | 43 ms | 1-4 ms |
| Recompute after an upstream edit | 57 ms | 14-17 ms |

The preview moves the fillets along (split + fuse, ~33 ms of kernel time
on this part; the old prism + boolean against tangent fillets took 38 ms).
The tessellation figure depends on whether the body's faces were already
meshed by earlier previews (0.9 ms warm, ~4 ms cold).

249-face enclosure (shelled, rounded corners, 95 vents with chamfers, screw
bosses with pilot holes; 25k triangles; RelWithDebInfo, machine shared with
other builds):

| Measurement | Result |
|---|---|
| Tessellation | 85-108 ms |
| Building the pick hierarchies | 7-9 ms per mesh |
| Push/pull drag preview on the rim | 171-195 ms per move (about 170 ms kernel, 17-19 ms meshing) |
| Fillet drag preview on a boss edge | 52-69 ms |
| Recompute after the box height edit | 630-1015 ms |
| Hover pick, bodies only | 2.5-3.1 ms before the hierarchies, 0.04-0.07 ms after |
| Hover pick with sketch profiles | 0.10 ms |

On a realistic maker part the GUI-thread previews and recompute are a
visible stall: the case for previews on a worker thread (TD-1). OCCT's
non-destructive booleans cost nothing measurable. A recovery copy of a
21-body, 1528-face model takes 7.6 ms (a full save with the geometry cache:
234 ms). Re-measure with `bench_session` (BUILDING.md, "Developer tools").

## Partially implemented

- iPhone / iPad: the universal app runs on the owner's iPhone 16 Pro and
  iPad through TestFlight; the value box's docking above the on-screen
  keyboard and the Pencil palm check are untried on a device
  (docs/IPAD.md); the iPhone Duo ships 2026-10-23.
- Windows release: works end to end locally and on CI, but the installer
  and exe are unsigned, so SmartScreen warns (TD-44); SignPath Foundation's
  approval is pending (docs/CODE_SIGNING.md). CLAUDE.md's "Package"
  command makes the dev package (not distributable; the script says so).
- Sketch toolkit part 3 without TD-27 (separate sketches on one plane still
  do not split each other's shapes) and TD-28's remainder (no center-point
  arc; a sketch pattern's spacing cannot be edited after Apply).
- Hole tool: positions cannot be changed once the step is applied (TD-47).
- Text: one line on a flat face, no kerning, Noto Sans only (TD-60).
- Construction geometry: axes and planes only (no points), common
  construction methods (TD-67); consumers use a datum where it is when
  applied (TD-65).

## Broken / missing

- Recompute after an edit still runs on the GUI thread (previews do not):
  up to 1 s on the 249-face enclosure.
- CI covers Windows and macOS; Linux is unverified.
- Sketch: no splines, text in sketches or center-point arc.
- No shadows cast by one body onto another (TD-62).
- Push/pull carries fillets only where everything it moves through is
  straight walls; elsewhere it falls back to prism + boolean (TD-21).

## Recent architectural decisions

- Tight bounding boxes are cached per Shape; display paths (mesh resolution,
  camera, signature scale) use `approximateBoundingBox` (microseconds).
- A step's highlight is derived from kernel identity: faces of its output not
  present in its input, preferring those on new surface objects
  (`facesCreatedBy`), falling back to all changed faces (`facesChangedBy`).
- Operations can revise automatic choices after seeing the preview
  (`Operation::reconsider`), used for join -> new body.
- Every user-facing action gets at least one acceptance check that reaches it
  by clicking (booleans were unreachable while headless tests passed).
- Rotate and Align are Move steps with an optional rotation (`MoveFeature` +
  `RigidMotion`): one feature kind, one file-format entry. Align stores the
  resulting motion, not a link to its target.
- Mirror and Pattern join their copies into the body in one General Fuse
  pass; their plane/axis/direction is stored as geometry.
- Kernel results are checked against an invariant of the intent (shell
  removes volume, defeaturing changes the shape, offset face changes the
  volume by about area x distance): OCCT can report success with a wrong
  result.
- Touch gestures are recognized by a Qt-free class (`TouchGestureRecognizer`)
  so they are unit-tested; two fingers do not navigate until they move, which
  makes two-/three-finger taps usable as undo/redo.
- A line and an arc tangent at a shared end are solved as a direction
  (PlaneGCS angle constraint, as FreeCAD does): "line touches circle" plus
  the shared point is degenerate there (false DOF, false conflicts).
- Push/pull keeps edge treatments by splitting the part below them, moving
  the top piece and filling the gap with the cross-section; a new
  `keepEdges` flag keeps older files computing as they did.
- OpenCASCADE's signal handlers are active only while a kernel call runs
  (`KernelSignalScope`), and every kernel try block uses
  `OCC_CATCH_SIGNALS`: faults inside the kernel become failed steps, crashes
  elsewhere stay real crashes. All booleans run in OCCT's non-destructive
  mode (by default they changed their inputs' tolerances in place).
- "Nothing would change" (`ErrorCode::NoEffect`) refuses a new step, but in
  recompute it is a warning that passes the input through, so older files
  and upstream edits never hide the later steps.
- New feature kinds `Split`, `SplitPiece` and `Copy` make pieces and copies
  bodies that follow their source; a body others are built from is hidden
  instead of deleted; Duplicate copies Combine tools and shares Copy/Split
  sources (decided by the kind of reference, not by visibility).
- Recovery copies are ordinary project files without the geometry cache,
  one per running app, marked live by a `QLockFile`.
- Hole-tool positions are stored in the face's frame (as sketches on faces
  are); rim heads extend `HoleFeature` with a type; screw and insert tables
  live in one file (`document/Fasteners`).
- A change that older builds would build wrongly is written so they refuse
  the file ("newer version"): countersinks have no `depth`, a drafted
  extrusion keeps its distance under `draft`.

## Known technical risks

- Kernel crash containment (TD-41): after a caught crash, objects leak and
  OCCT's state is not guaranteed; it relies on the C runtime's signal path
  (a crash handler must chain to the previous one); worker threads (TD-1)
  will need `OSD::SetThreadLocalSignal`. The crash found by the stress test
  (a General Fuse on a filleted two-piece body) is not reported upstream
  yet.
- OCCT's General Fuse on degenerate (tangent) contact gives run-dependent
  results, one of them "success" with lost volume, which our checks miss
  (TD-42).
- Release builds link our own OCCT, while the dev build and `ci.yml` test
  MSYS2's (same version and patches, different options; TD-45). When MSYS2
  moves to a newer OCCT, update `build-occt.sh` with it.
- THIRD_PARTY_LICENSES.txt points to MSYS2's source archives as the LGPL
  "corresponding source"; MSYS2 may delete old versions (TD-46): from 0.2.0
  on, releases attach them (with OpenCASCADE's source and patches); the
  v0.1.0 release still lacks them.
- Unsigned installer and exe: SmartScreen warns (TD-44).
- Topological naming on symmetric parts after large upstream edits (TD-3).
- Previews run on a worker thread under one kernel lock (TD-1, TD-4):
  anything new that calls OpenCASCADE must take it (CONTRIBUTING.md);
  recompute after an edit still runs on the GUI thread.
- QRhi via GuiPrivate ties builds to a Qt minor version (TD-5).
- Smaller limits recorded for later: failed history rows do not suggest a
  working size (TD-43); Hole-tool positions are fixed once applied and all
  holes of a step share one size (TD-47); the draft's "closes up" check is
  analytic per edge, so a nearly closed top is refused (TD-48).

## Next concrete tasks

Nothing here starts before the owner asks; App Review's answer and the Duo
log come first.

### When the owner's Duo log arrives (docs/IPAD.md, "The iPhone Duo", steps 7 and 8)

1. **Real sizes and safe areas.** `ui/WindowMetricsLog` wrote one line per
   change: `window <w>x<h> pt at <n>x (<px>), safe area top .. right ..
   bottom .. left .., usable .., <compact|regular> layout; screen ...`.
   Expect one each for the outer display upright and sideways, the inner
   display with the side bar right and left, the inner display turned, and
   a Split View half. Put the logged sizes and insets into the `Screen`
   constants of `src/app/acceptance/Duo.cpp` (`kOuter` 466x678 {59,0,34,0},
   `kOuterSideways`, `kInnerBarRight` 951x669 {0,84,20,0}, `kInnerBarLeft`,
   `kInnerTurned`, `kSplitHalf`), the table in docs/IPAD.md ("The iPhone
   Duo") and the `--safe-area` examples in BUILDING.md; close TD-150.
2. **What the new numbers break.** Run the `duo` scenario and the phone
   scenarios that place things against the edges (`compact`, `sketchphone`,
   `typedvalues`, `purchase`, `homeprojects`) through the real UI (it moves
   the mouse: when the owner is away), plus the headless suite. A control
   outside the real safe area is a layout fix in `ui/qml/Main.qml`, kept by
   the scenario's existing "inside the safe area" checks; never loosen a
   check to fit.
3. **Tap-to-select in a sketch** (cfe65a6, `SketchSession::pointerRelease`).
   When a finger or pen tap selected a line, the log has `user message: A
   tap on a line selects it, and Select is on now...` (once per sketch).
   If the owner's tap did not select and that line is missing, the causes
   in the code, in order: the tap counted as a stroke (moved more than
   `InputProfile::forDevice(..).dragThreshold`, `dragging_`), the pick
   missed (`pickReach(device)` at the Duo's 3x), or the tap was not one
   that would only have begun a shape (`pressBeganShape_`, e.g. a second
   corner) or it hit a point (which starts a shape there, by design). The
   log does not show which: if the owner's description does
   not settle it, add one Info line per touch tap in a sketch (device,
   distance moved, what was hit) and ask for one more log rather than
   guess. The fix starts as a failing test in
   `tests/test_sketch_phone.cpp` (beside
   `SketchPhone.ATapOnALineSelectsItWhileADrawingToolIsOn`), then the
   `sketchphone` scenario.
4. **Duo screenshots:** with the real sizes known, add the outer (466x678
   pt = 1398 x 2034) and inner (669x951 pt = 2007 x 2853) shots to
   `scripts/dev/appstore_screenshots.sh` and the check script (TD-95).
   Apple shows an "optimized for iPhone Duo" badge with them and requires
   them from April 2027 for apps built with the iOS 27.1 SDK.

### 0.3.1, in this order

`main` says 0.3.1 (CMakeLists.txt, CHANGELOG.md). Pushed on 2026-11-04
(e6576ff): TestFlight build 55. Every push of `main` uploads a
TestFlight build (ipad.yml). Before each push: the headless suite, the
real-UI run and
`scripts/dev/check_lambda_captures.py` (its one report, `Duo.cpp:400`
capture `st`, is a `std::shared_ptr` kept alive on purpose: Apple Clang does
not warn about a capture that is not trivially copyable). Tag `v0.3.1` when
the owner wants it in the store.

**Done on `main` (2026-11-01, pushed 2026-11-04, TestFlight build 55):**

1. **The project limit's leak (TD-155)**, 10b22a2: projects in the app
   folder's subfolders count too (not `Exports`, the `Inbox`, hidden
   folders such as `.Trash`).
2. **The jumping pinch (the owner's Duo recording, 2026-11-03)**, 7955d68:
   with a face selected on a larger touch window, each zoom step moved the
   value box and Main.qml's `revealSelection` then zoomed out and panned
   the view to uncover the selection, mid-pinch.
   `InteractionController::revealKeepClear` now refuses while the user
   moves the view and for 0.5 s after (`kNavigationQuiet`), and a
   perspective zoom picks its depth once per gesture.
   `Touch.ReplayedPinchWithAFaceSelectedZoomsSteadilyAboutTheFingers`
   replays a two-finger pinch through the recognizer (fails without the
   fix from its second frame). Not yet confirmed against the Duo's own log.
3. **Several faces at once, and pushing them through (the owner's request
   of 2026-11-03)**, b88f546 and 9d4b66a: the selection model (a tap adds a face of the
   same body, a tap on a selected one takes it out, empty space or Clear
   starts again, the count in the summary, Cmd-click with a keyboard, a
   0.5 s hold for a whole step's faces), one arrow for faces facing the
   same way (`MultiPushPullOperation`, `doc::PushPullFacesFeature`), and
   faces pushed in cut, also into another body (`doc::SweepCutFeature`,
   one undo step, shown in the preview). Shell only when chosen.
   `tests/test_multi_face.cpp` (engraved "Fold": volume and a closed STL;
   two tops pushed through a bar into a plate). TD-156.
4. **The value box on the Duo's inner display**, 9d4b66a: docked at the
   top or bottom edge first (`ChipPlacementInput::dockFirst`, both sides
   under 720 points), and the view no longer moves when it appears there.
   The tool column already keeps to the safe area the system reports; the
   real insets come with the owner's log (TD-150). TD-157.

The real-UI run after these: 4356/4356 real-UI checks in 907 s run directly (ctest's 900 s timeout ended the first full run just short of the end, all checks passed until then; its timeout is now 1500 s, 03ad90b), and 855/855 headless.

**What the owner should try on the Duo** (the first 0.3.1 TestFlight
build, once the coordinator says to push):

- Raised text on a box: hold a finger on a letter for half a second: all
  of the text is selected and the message says how many faces. Drag the
  arrow into the box (or type -1.5 on the keypad): the letters are cut in
  0.5 mm. Undo brings them back in one step.
- Tap one face, then another face facing the same way: both stay
  selected, the tools stay Push/Pull, the summary says "2 faces". Tap one
  of them again: it is taken out. Clear, or a tap on empty space, starts
  again.
- With a face selected, pinch in and out and pan with two fingers: the
  part follows the fingers without jumping, and the value box goes to the
  top or bottom edge, not over the part.
- Send Logs/openshape.log afterwards (the `window ...` lines: TD-150).

**Next, in this order:**

1. **Fixes from App Review and the Duo log** (above). A rejection that
   needs a new build is the owner's call; simplest is to rename the App
   Store version to 0.3.1 and submit the `v0.3.1` tag's build.
2. **The written source offer's contact** (decided 2026-10-31):
   ayers177@gmail.com instead of the issue tracker (TD-102): more than the
   one line (`kSourceContactUrl` in `src/ui/Licenses.h`):
   `tests/test_uistate.cpp` checks a filled-in offer for any `@` to catch a
   placeholder left over, so those checks must look for `@NAME@`
   placeholders instead, and the `licenses` scenario should run once after.
   With it, optionally `NSPrivacyAccessedAPICategoryUserDefaults` (CA92.1)
   in the privacy manifest: not required by Apple's list today (it names
   `NSUserDefaults`; QSettings on iOS uses `CFPreferences`; Qt 6.11.2 calls
   `NSUserDefaults` only on macOS), no ITMS-91053 for build 54.
3. **Real autosave** (TD-51): a project that has a file saves itself after
   each committed step (debounced) and when the app goes to the
   background; an untitled one keeps the recovery copy and gets a file only
   when named, so autosave never creates a project nor meets the
   one-project limit. Check first that `io::ProjectFile` writes to a
   temporary file and renames. Tests: when a save happens, a failed save
   keeps the recovery copy, an acceptance scenario that edits, backgrounds
   and reads the file back.
4. **Icons for the text-only buttons** (TD-9): one original set (SVG in
   `resources/icons`, MPL), for the palette and strip, the top bar, Home's
   card menu and the sketch tool bar; each button keeps its `objectName`
   and its text as the accessible name and tooltip; retake the screenshots
   (TD-95).
5. **Reuse the preview on confirm for large parts** (TD-1): take the
   preview's shape when the document and the operation's inputs are
   unchanged since it was computed; measure with
   `tools/bench/bench_session.cpp`; a test compares it with a recompute.

### Later (from the 2026-09-27 list)

- The owner's device test pass (docs/IPAD.md, iPad 12-18 and iPhone 13-18;
  docs/MANUAL_TESTS.md): act on what they report.
- When SignPath approves: the owner follows docs/CODE_SIGNING.md, then a
  test signing through release.yml.
- Follow-ups: Loft joins or cuts a body it runs into from planes only
  (TD-106) and guide rails (TD-107); Scribble in value fields (TD-90);
  keep the value box off a fillet's whole new surface (TD-58); orbiting
  should not carry the eye inside a surface.
- Sketch: separate sketches on one plane should interact (TD-27);
  center-point arc, editable pattern spacing (TD-28); splines.
- Hole tool follow-ups (TD-47): edit positions after applying, per-hole
  sizes; draft for Revolve and push/pull (TD-48). Construction points and
  more methods (TD-64, TD-67); text kerning and text on curved faces
  (TD-60).
- Reliability follow-ups: report the OCCT crash upstream (TD-41), check
  unions against their inputs (TD-42), suggest sizes for failed history
  rows (TD-43); recompute off the GUI thread.

## Tests currently passing

1008/1008 headless on the release build and 1007/1007 on the development build (`ctest -LE gui`, 2026-12-21, `polish`: the Level on any edge); 1005/1005 (2026-12-19, `polish`: 0.4.0 without the Scan tab, the Measure store scenes); 1004/1004 (2026-11-13 night, `polish`: Sam's basket, the reveal, Photo's height); 999/999 the same afternoon (branch `polish`: 0.4.0 with Measure, the selection and view fixes and faces moving each their own way; 888/888 the same day for 0.3.2, branch `release-0.3.2`, without Measure; 972/972 on 2026-11-04, `measure`; 859/859 on 2026-11-03, `main` at 0.3.1 with the loading card; 858/858 on 2026-11-02; 855/855 on 2026-11-01; 844/844 for the `v0.3.0` code on 2026-10-31): GTest suites for core, geometry
(including text, construction geometry and loft), profiles, sketch model and
solver (dragging, snapping and connecting), document, commands, project
files, recovery copies and recent files, UI state, camera, picking, bodies
and copies, holes and draft, robustness (stress sessions, file fuzzing,
failure messages, kernel faults on worker threads), async previews,
value-box placement, contact shadows, touch wording, touch selection and
the cut flow, the typing pause and the numeric keypad, typed values and
units, the view cube, phone sketching (face references, loupe placement),
palm rejection and pen hover, window metrics for the Duo,
project rename/duplicate/delete, kernel hardening (time limits, repairs,
BRep fuzzing, inputs left untouched), and the interaction
scripts; the license texts, the license gate's self-test and the iOS
sources scripts.

`acceptance_gui`: 6437/6437 checks through the real UI in 63 scenarios (2026-12-21, `polish` as 0.4.0 will be tagged: 26 minutes; the packaged Windows app 6437 of 6437); 6103/6103 (2026-12-19, `polish`, Scan's tab gone: 26 minutes); 6082/6082 checks through the real UI in 63 scenarios (2026-11-14, `polish` with Part height's label: 25 minutes); 6081/6081 (2026-11-13 night, `polish` with the basket's fixes, the reveal and Photo's height: 26 minutes); 6071/6072 (2026-11-13 afternoon, `polish` with the Pencil's changes and `main` merged in: 25 minutes; the one failure was a check in `measuredesign` that could not see the view turn, corrected and passed alone 113/113, so 6073 checks now); 6050/6050 in 62 scenarios that morning (26 minutes; ctest's limit for it is 45 minutes since that day, when a run first passed the old 25); 4623/4623 in 53 scenarios, 17 minutes, the same day for 0.3.2; 4452/4452 checks in 51 scenarios
(2026-11-01, `main` at 0.3.1 with the Duo fixes: 907 s, past ctest's
old 900 s timeout, now 1500 s)
(`OpenShape.exe --acceptance <dir>`; names in the log's summary line and
under `src/app/acceptance/`). Build with `-DOPENSHAPE_WARNINGS_AS_ERRORS=ON`
(as CI does): 0 warnings.

## Platforms verified

| Platform | Build | Tests | Runs |
|---|---|---|---|
| Windows 11 x64 (MSYS2 UCRT64, D3D11), dev build | ✅ | ✅ 1007/1007 (2026-12-21, `polish`) | ✅ 6437/6437 real-UI checks |
| Windows 11 x64, release build (own OCCT) | ✅ | ✅ 1008/1008 (2026-12-21, `polish`) | ✅ packaged app with only System32 on `PATH`: 6437/6437 real-UI checks; installer test 42/42 |
| GitHub Windows runner (`release.yml`) | ✅ | ✅ | ✅ silent installer test (Release #1) |
| Linux | ⬜ | ⬜ | ⬜ |
| macOS 15 (CI, Xcode 26.3, Metal) | ✅ | ✅ | ✅ screenshot; the full acceptance run passes in a 1024x653 window (CI #32) |
| iOS / iPadOS (universal CI archive, arm64) | ✅ Xcode 27.1, iOS SDK 27.1 (2026-10-30) | — | ✅ TestFlight on the owner's iPhone 16 Pro and iPad (by hand); the iPhone Duo still to try |
