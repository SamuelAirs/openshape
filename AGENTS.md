# FoldForm (code name OpenShape): notes for agents

FoldForm is a direct-modeling CAD app for 3D printing: C++20, Qt 6, OpenCASCADE; a Windows program and one iPhone/iPad app.
Users see "FoldForm"; the code, this repository, `OpenShape.exe` and `.openshape` files keep the name OpenShape (`README.md`).

## Read first, in this order
1. `PROJECT_STATUS.md`: the note at its top, then the two newest session reports under "Handoff: where we left off". The rest of its 2,000 lines is history.
2. `BUILDING.md`: "Windows" steps 3, 5 and 6, and the list "Before tagging a release".
3. `docs/LAUNCH_CHECKLIST.md`: the first 48 lines (what the owner still does for the current version).
4. As the work needs: `docs/APP_STORE.md` section 6 and its marked text blocks; `docs/IPAD.md` sections 2 and 3; `docs/LICENSING.md`, "Releasing an App Store (or public beta) version"; `CONTRIBUTING.md`; `ARCHITECTURE.md`; `docs/TECHNICAL_DEBT.md`.
5. `docs/HANDOVER.md` is the state of 2026-11-03: history.

## Build and test (Windows, MSYS2 UCRT64; Git Bash in the repository root)
- `export PATH=$HOME/msys64/ucrt64/bin:$HOME/msys64/usr/bin:$PATH`, `cmake --preset msys2-ucrt64 -DOPENSHAPE_WARNINGS_AS_ERRORS=ON -DOPENSHAPE_BUILD_TOOLS=ON`, then `cmake --build build/msys2-ucrt64`.
- Headless tests: `ctest --test-dir build/msys2-ucrt64 -LE gui`.
- The real-UI run (`ctest` without `-LE gui`, or `OpenShape.exe --acceptance <folder>`) opens the window and moves the pointer for about 26 minutes.
- `python scripts/dev/check_lambda_captures.py` before pushing new lambdas (`CONTRIBUTING.md`).
- The release check before a tag: `BUILDING.md`, "Before tagging a release", step 4 (preset `msys2-ucrt64-release`, `scripts/package-windows.sh`, `scripts/windows/make-installer.sh`, `scripts\windows\test-installer.ps1`).
- The iOS app is built on GitHub's Macs only (`.github/workflows/ipad.yml`); nothing here builds it.

## What a push starts (`.github/workflows/`)
- GitHub only compiles: no workflow runs the test suite (`ci.yml`; `release.yml`, "No tests here").
- A branch push that changes only `**.md`, `docs/**`, `LICENSE` or `scripts/dev/**` starts nothing.
- Any other branch push starts `ci.yml` (Windows and macOS compile) and `ipad.yml` (the iOS archive).
- `ipad.yml` uploads its build to TestFlight on a push to `main`, on a tag `v*`, or when the head commit's message contains `[testflight]`.
- A tag `v<version>` starts `ipad.yml` (the App Store build) and `release.yml`, which publishes a GitHub release with the Windows installer (a pre-release for 0.x).
- A push to `main` that changes the packaging files starts `release.yml` without publishing; one that changes `attach-sources.yml` starts that workflow.
- `[skip ci]` in the head commit's message stops every run of a push, a tag's too (`PROJECT_STATUS.md`).
- Results without a login: `python scripts/dev/ci_status.py status`, `watch` or `report <run id>`.

## Limits
- A tag, a submission to App Review and every write to App Store Connect wait for the owner's word (`PROJECT_STATUS.md`, "Next, each on Sam's word"; `docs/LAUNCH_CHECKLIST.md`).
- Only a release tag's build goes to App Review, and only once the tag's GitHub release lists `OpenShape-<version>-ios-sources.tar` (`BUILDING.md`, "Before tagging a release", step 5).
- The real-UI run and the installer tests take the screen: not while the owner is at the PC (`PROJECT_STATUS.md`, 2026-12-19).
- The installer tests take only a setup made with `OPENSHAPE_TEST_DESKTOP_DIR` (`BUILDING.md`, "Installer test").
- OpenCASCADE headers are included only in `src/geometry/` (`CONTRIBUTING.md`).
- The signing keys are GitHub repository secrets, not files (`docs/IPAD.md` section 1, step 5; `docs/CODE_SIGNING.md`).
- On the owner's PC his own rules also hold: `C:\Users\ayers\.claude\CLAUDE.md` (his Mac mini is off limits) and `C:\Users\ayers\Notes\CLAUDE.md` (book a heavy run first; no secrets in notes).

## Traps
- The release preset builds at `-O3` and can stop where CI's preset passes: `src/measure/ScanStereo.cpp`, 2026-12-21 (`PROJECT_STATUS.md`).
- A push to `main` uploads a TestFlight build; for one build per version, push the tag only (`PROJECT_STATUS.md`, 2026-12-19).
- Right after a tag, raise the version in `CMakeLists.txt` and add `## <next> (unreleased)` to `CHANGELOG.md`: App Store Connect takes no more builds of a version in review (`BUILDING.md`, step 6).
- `release.yml` refuses a tag that differs from the version in `CMakeLists.txt`, or whose `CHANGELOG.md` section is missing or says "(unreleased)".
- Scan is parked: `scanOffered_` in `src/ui/MeasureController.h` is false, and nothing in the app turns it on.
