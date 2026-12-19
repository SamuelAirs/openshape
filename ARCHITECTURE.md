# OpenShape Architecture

The product is called FoldForm; the code, repository, executable and file
format keep the name OpenShape (docs/TECHNICAL_DEBT.md, TD-154).

This document describes the architecture **as it is implemented today**.
Technology choices and the alternatives considered are in
[docs/TECHNOLOGY_EVALUATION.md](docs/TECHNOLOGY_EVALUATION.md).

## Principles

1. The exact B-rep (OpenCASCADE) is the authoritative geometry. Meshes are
   derived, disposable display/pick/export artifacts.
2. The parametric document (features + parameters) is the source of truth.
   Geometry is regenerated from it; stored geometry is only a cache.
3. Everything below the UI is Qt-free and unit-tested headlessly. The Qt layer
   translates input and draws; it contains no modeling logic.
4. Every document edit is a `Command` on the undo stack. Previews never touch
   the document.
5. Kernel failures never escape as exceptions: they become `Result`s with a
   user message and a developer message.
6. Persistent identity is UUIDs. Kernel topology indices are transient.

## Layers

```
 Input devices (mouse, touch, pen, keyboard)
        │  Qt events
        ▼
 ui/        ViewportItem (QQuickRhiItem), AppController (QObject bridge), QML
        │  PointerEvent / Key / numeric text      ▲ properties, RenderScene
        ▼                                         │
 interaction/  InteractionController ── Operations (PushPull, Edge, OffsetFace,
        │         │   Shell, Extrude, Revolve, Move, Rotate, Align, Mirror,
        │         │   Pattern, Insert, Head, Hole, Text, Loft)
        │         │  camera, hover, selection, manipulators (arrows, rings), previews
        │         ├─ OverlayPlacement (value chip clear of the selection, labels clear of a finger, the sketch loupe)
        │         ├─ SketchReferences (the face sketched on, as snap-only reference geometry; geom::planeReferences)
        │         ├─ TypingPause (typed values previewed once typing pauses), NumericKeypad (touch keypad model, placement)
        │         ├─ SketchSession (tools, snapping, inference, typed dimensions)
        │         ├─ TouchGestureRecognizer (touch frames → pointer, pan/pinch, undo/redo), PalmRejection (the hand holding a pen)
        │         ▼
        │   selection/  picking (CPU ray/segment/profile, BVH per mesh), SelectionSet (+signatures)
        ▼
 commands/  Command + UndoStack (CreateBody, AddFeature, SetParameter, EditSketch…)
        ▼
 document/  Document → Sketches, Datums + Bodies → Feature history (Box, PushPull,
        │            Fillet, Chamfer, Shell, Extrude, Revolve, Hole, Move,
        │            Combine, Mirror, Pattern, DeleteFaces, OffsetFace, Text, Loft, …);
        │            SketchProfiles bridge
        ├──────────────────────────────┐
        ▼                              ▼
 geometry/  Shape, Modeling,       sketch/  Sketch model (points, lines, circles,
   Profiles, Loft, Tessellation,            arcs, constraints) + SketchSolver
   TopoSignature, Exchange                        ▼
        ▼                             PlaneGCS (vendored, shared lib, Eigen)
 OpenCASCADE 7.9 (only included inside geometry/)

 render/    ViewportRenderer (QRhi) — consumes interaction::RenderScene
 io/        .openshape project container (ZIP + JSON), recovery copies, recent-files list, project file rename/duplicate/delete (Home)
 core/      Result, Log, Uuid, Units, Math, Camera, Lighting, Timer
 measure/   ScreenScale, Homography (PlaneRectifier), StrokeFit, Fold, Level, Outline, Measurement (docs/MEASURE.md)
```

Library targets and their dependencies (`src/CMakeLists.txt`):

| Target | Depends on | Qt? | Notes |
|---|---|---|---|
| `openshape_core` | – | no | logging, UUID, units, math, camera |
| `openshape_measure` | core, nlohmann_json (private) | no | the Measure tools' math: screen scale, photo homography and straightening, stroke fitting, fold and level, outlines, the measurements list (docs/MEASURE.md) |
| `openshape_geometry` | core, OCCT (private) | no | **only** place OCCT headers are included |
| `planegcs` (shared) | Eigen | no | vendored FreeCAD solver, C++23, unmodified |
| `openshape_sketch` | core, planegcs (private) | no | sketch model; only `SketchSolver.cpp` sees PlaneGCS |
| `openshape_document` | geometry, sketch, nlohmann_json | no | sketches, features, bodies, recompute |
| `openshape_commands` | document | no | undo/redo |
| `openshape_selection` | document | no | picking, selection sets |
| `openshape_interaction` | commands, selection | no | controller, manipulators, operations |
| `openshape_io` | document, libzip (private) | no | project files, recovery store, recent-files list |
| `openshape_samples` | commands | no | the sample projects' build steps (`OpenShape --write-samples` writes `resources/samples`, which the app ships; Home lists them) |
| `openshape_render` | interaction, Qt Gui/GuiPrivate/Quick | yes | QRhi renderer + shaders |
| `openshape_uistate` | io, Qt Core | yes | settings (`AppSettings`), recovery sessions (`RecoverySession`), the built-in license texts (`Licenses`, `:/openshape/licenses`) |
| `openshape_ui` | render, io, uistate, Qt Quick/Controls | yes | QML module `OpenShape` |
| `openshape` (exe) | ui | yes | `OpenShape.exe` |

## Core types

- `Result<T>` / `Status` (`core/Result.h`): success value or `ErrorCode` +
  `userMessage` ("Unable to create this fillet. Try a smaller radius.") +
  `developerMessage` (kernel detail, logged).
- `Uuid` (`core/Uuid.h`): RFC 4122 v4, the identity of bodies and features.
- Units (`core/Units.h`): **millimeters are the only internal unit**. Input is
  parsed with `parseLength(text, displayUnit)`, which accepts units (`1in`,
  `2.5cm`, `2ft`, `1' 2"`: feet then inches without an operator add) and
  arithmetic (`20+5`, `(10+2)*3`; the signs `×` `÷` `−` count as `* / -`; a
  leading `=` is allowed). A bare number uses the document display unit; a
  typed unit beats it. `parseAngle` is the same parser with degrees (`deg`,
  `°`, `rad`) as its units: a length unit on an angle, or an angle unit on a
  length, is refused with a message (cases from OpenShape3D's keypad tests:
  `tests/test_units.cpp`, `tests/test_typed_values.cpp`). There is no feet
  display unit (TD-135). Saved files state `"lengthUnit": "mm"`. With a
  `NameResolver` both parsers read names as values (`shelf_depth - 2`): the
  project's measurements, which every typed-value path passes through
  `Document::valueNames()` (`doc::ProjectMeasurement`, one undoable
  `SetProjectMeasurementsCommand`, the file's `measurements`; a name is
  evaluated when typed, steps store numbers: docs/MEASURE.md,
  "Measurements in the project").
- `Camera` (`core/Camera.h`): Z-up turntable, perspective by default (35
  degree vertical field of view: depth cues, so a box cannot flip in the
  viewer's mind), orthographic optional (the View buttons' toggle, remembered
  in QSettings `view/perspective`). Pure math shared by picking, interaction
  and rendering. The turntable has no stop at the poles: the pitch runs on
  beyond +-90 degrees, where the view is upside down (`upsideDown()`), and a
  drag takes `orbitSense()` once where it starts so that a sideways drag
  carries the model with the finger either way up.
- `StudioLighting` (`core/Lighting.h`): the viewport's lighting model, one
  formula for the GPU (the renderer passes its numbers to `mesh.frag`) and
  the CPU (project thumbnails, `tests/test_lighting.cpp`). See Rendering.
- Logging (`core/Log.h`): categories APP, DOCUMENT, COMMAND, GEOMETRY, KERNEL,
  SKETCH, CONSTRAINT, SELECTION, INTERACTION, RENDER, FILE, PERFORMANCE.
  `ScopedTimer` logs kernel/tessellation/recompute/file timings at debug level.

## Geometry adapter (`geometry/`)

- `Shape` is an immutable, shared, opaque handle. Its topology index maps
  (faces/edges/vertices) are built once. Indices are **0-based and only valid
  for that Shape instance**. Booleans run non-destructive (`runBoolean`):
  by default OCCT widens tolerances of its inputs' sub-shapes in place, which
  changed cached step outputs under later steps (found by the undo/redo
  stress test). Meshing still writes triangulations into shapes, which
  other shapes share (a preview result shares most faces with its body):
  hence the kernel lock (see Threads).
- `Modeling.h`: box, cylinder, push/pull of a planar face (prism + fuse/cut +
  `ShapeUpgrade_UnifySameDomain`), fillet, chamfer, shell, booleans,
  transforms, direct face edits, measurements (volume, area, optimal bounding
  box, `measure`: distance / parallel gap / angle), face/edge info, BRep
  (de)serialization. Every call is wrapped in `guarded()` (catches
  `Standard_Failure`) and results pass `finishSolid()` (unwraps single solids,
  rejects empty results, runs `BRepCheck_Analyzer`, and adds a `Result`
  warning when the result is in several pieces).
- **Kernel crashes become failures.** OCCT can dereference null pointers on
  valid input (the stress test found a General Fuse that crashed in its solid
  classifier on blend corners with degenerate edges). The first kernel call
  installs OCCT's signal handlers (`OSD::SetSignal`, `SetUnhandled` mode, no
  floating-point traps); OCCT is built with `OCC_CONVERT_SIGNALS` (MSYS2,
  Homebrew, Linux), so an access violation jumps to the nearest
  `OCC_CATCH_SIGNALS`: OCCT's own algorithms then report a failed build, and
  our try blocks (`guarded()`, `OS_KERNEL_SIGNALS_TO_EXCEPTIONS` in
  `internal/KernelUtil.h`) rethrow it as a `Standard_Failure`. Locks stay
  outside those try blocks (a jump skips destructors).
- **Kernel "success" is verified.** OCCT sometimes reports success with an
  unchanged or wrong result, so operations check a cheap invariant of their
  intent: `shell` must remove volume; `deleteFaces` (`BRepAlgoAPI_Defeaturing`)
  must change the shape; `offsetFace` (`BRepOffset_MakeOffset` with one face
  offset; the skin-mode result is a shell, closed into a solid) must change
  the volume by about area × distance (within 25 %), otherwise the
  neighbours could not follow (e.g. tangent fillets) and the edit is refused.
- **Nothing fails silently or does nothing silently.** A subtraction must
  remove volume, a mirror or pattern must add some, an intersection must
  leave some: otherwise the operation fails with `ErrorCode::NoEffect` (or
  `EmptyResult`) and a message saying why ("This cut does not reach the
  body…", "The copies land on top of the original…"); features reword the
  kernel layer's generic text for their context (`reworded()` in
  `Feature.cpp`). A **new** step that would change nothing is refused
  (previews, `AddFeatureCommand`, a direct-manipulation `SetParameterCommand`);
  during history recompute such a step passes its input on as an `Ok` step
  with a warning note, so an upstream edit that moves a cut off the body, or
  a file from an older version, does not block the steps after it.
- **Refused sizes name one that works** (`geom::SizeAdvice`). Only
  interactive previews ask for it (`EvalContext::interactive`, set by
  `Document::preview`): a fillet, chamfer or shell the kernel refuses is then
  retried to find the largest size that works, and the message names it in
  the document's display unit ("The radius is too large for this edge. Try
  2.9 mm or less."). The search (`geom::detail::largestWorkingSize`) tries
  0.1 mm first (fails: "at any size"), then bisects geometrically while the
  bounds are far apart (a value typed 100x too large) and arithmetically
  after; at most 10 attempts, none that would end past 600 ms judged by the
  slowest attempt so far; if it stops before the bounds are within 1.5x it
  keeps the general wording. The last answer is cached for drags. History
  recompute and file loading use the general wording ("Try a smaller
  radius."), so a failing step costs no extra kernel attempts per rebuild.
  An edge between tangent faces is reported as having no corner to round.
- Rigid motions: `RigidMotion` (`Shape.h`: rotate about the axis through
  `center`, then translate) and `transformed`; `mirrored`; `mirrorJoined`
  and `repeatJoined` fuse the original and all copies in one General Fuse
  pass (`fuseInOnePass`; pairwise fusing is quadratic).
- Align: `alignFrame(shape, kind, index)` reduces a face or edge to a point
  and a direction (flat faces: centroid + outward normal, *sided*; straight
  edges: midpoint + direction; circles, cylinders, cones: center + axis).
  `alignMotion(source, target, flip, offset)` is the motion that brings one
  onto the other: sided pairs end up touching, facing each other; others
  become parallel with the smaller rotation. A frame's `extent` says what it
  stands for: `Finite` (a face or edge: the points coincide), `Line` or
  `Plane` (an endless axis or plane: X/Y/Z, the origin planes, construction
  axes and planes; the source lands on its nearest point there, since the
  rotation turns about the source point) or `Point` (the origin: the body
  only moves).
- `FaceInfo` has `point` (a point on the face where `normal` is taken; a full
  cylinder's centroid lies on its axis, off the face) and, for cylinders and
  cones, `axisOrigin` / `axisDirection` / `radius`.
- Bounding boxes: `boundingBox()` is the tight (optimal) box, computed once
  per Shape and cached in `ShapeData` (it costs tens of ms on curved parts);
  `approximateBoundingBox()` is a conservative microsecond box for camera
  fitting, mesh resolution and scale normalization.
- `facesChangedBy` / `facesCreatedBy(before, after, current)`: which faces of
  the current shape a step created or changed, by kernel identity (and, for
  "created", new surface objects). Drives the Model panel highlight.
- `Tessellation.h`: `BRepMesh_IncrementalMesh` (faces meshed in parallel) →
  `Mesh` with per-triangle face ids, contiguous per-face triangle ranges (`faceTriangleOffset`) and per-edge
  polylines taken from the triangulation (so edges sit exactly on mesh vertices).
  Meshing stores triangulations in the faces and polygons in the edges, and
  a preview result shares most faces and edges with its body: meshed in
  place, every preview left its polygons on the body's edges (a filleted
  cube's BRep text grew from 93 KB to 1.3 MB over 40 previews, and the
  project file's geometry cache with it). Previews are therefore meshed
  `isolated`: on a copy of the topology (`BRepBuilderAPI_Copy` without
  geometry, with the existing meshes, which the mesher reuses): 22 ms
  instead of 18 ms for the enclosure's rim preview.
- `pushPullFaceKeepingEdges`: push/pull that takes fillets and chamfers
  along: split the part on a plane just below the face's non-wall
  neighbours, move the top piece, fill the gap with the extruded
  cross-section (or take out a slab), fuse; everything the moving band
  passes through must be a wall and the volume must change by exactly
  cross-section x distance, else `ErrorCode::Unsupported` and the caller
  uses `pushPullFace`.
- `extrudeFacesDrafted` (Profiles.h, `DraftExtrude.cpp`): a straight prism
  whose side faces `BRepOffsetAPI_DraftAngle` tilts about the profile's
  plane (planes stay planes, cylinders become cones, corners stay sharp).
  Before any kernel work the far end is checked analytically: lines
  shorten by inset x tan(turn / 2) at each corner, circles and arcs around
  the material shrink by the inset, around holes they grow; an edge that
  would vanish refuses the draft with a plain message
  (`BRepOffsetAPI_MakeOffset` could answer this, but crashed in its medial
  axis on a square with a small round hole). After it, a positive draft
  must remove volume and a negative one add some.
- `loftFaces` (`Loft.h`): a solid through flat profiles (region faces) in
  order, `BRepOffsetAPI_ThruSections` (solid, `ruled` for Straight, the
  input never modified: `SetMutableInput(false)`, `CheckCompatibility` so
  starting points and directions avoid twists and loops with different
  edge counts are split to match, square to circle). Refused before any
  kernel work: fewer than two profiles, a profile that is not one flat face,
  two profiles in a row in one plane (not in a row is fine: an arch back
  to the ground), different numbers of holes. Holes are lofted separately
  (each paired with the nearest hole of the profile before, measured from
  the profiles' middles) and cut out, and must take exactly their own
  volume (else a hole's loft breaks through the outside). Each loft is
  checked: its end faces must be exactly the first and last profile (area
  in their planes), its volume positive, and `BRepAlgoAPI_Check` finds no
  self-interference (a twist, profiles cutting through each other); ~160 ms
  for a three-profile smooth loft with the checks. ThruSections carries
  every side on a B-spline, also flat ones (a pyramid frustum's sides):
  those (`GeomLib_IsPlanarSurface`) are rebuilt as planes and the faces
  sewn into a solid again, kept only when valid and of the same volume, so
  push/pull, sketches and holes take them as flat faces.
- `offsetCurves` (Profiles.h): offsets one connected chain of planar curves
  (`BRepOffsetAPI_MakeOffset`, sharp corners) for the sketch Offset action.
- `pointOnFace` (a point inside a flat face, away from holes) and
  `faceThickness` (distance to the parallel face straight behind, by a line
  intersection with `IntCurvesFace_ShapeIntersector`) back push/pull's size.
- `Profiles.h`: planar curves (lines, circles, counter-clockwise arcs) →
  regions (see Sketches).
- `TopoSignature.h`: interim topological naming (see below).
- `Exchange.h`: STEP AP214 import/export, binary/ASCII STL export. Both STEP
  directions go through an XCAF document (`STEPCAFControl_*`): export writes
  one product per body named after it (each body wrapped in a compound of
  its own, so bodies sharing a kernel shape stay separate and a moved body
  is no assembly), in mm, inches or meters (`StepWriteOptions`); import
  flattens assemblies with their placements, names each solid after its
  product (a part without a name takes its assembly's; OCCT's placeholder
  "Open CASCADE STEP translator ..." is no name), converts any unit to mm,
  closes closed shells into solids, repairs damaged solids with ShapeFix
  (or skips them) and reports open surfaces and curves as warnings. Curves
  on round faces (cylinders, cones, spheres, tori) are rebuilt from the 3D
  edges: the file's are rounded (OCCT writes 13 digits) and made the first
  push/pull on an imported fillet produce unorientable faces.
- **Booleans never modify their arguments** (`runBoolean`,
  `SetNonDestructive`): OCCT otherwise updates argument shapes in place, and
  Shapes are shared and immutable (cached step outputs, imported geometry).
- `Holes.h`: `drillHoles` cuts any number of round holes in one boolean
  (`HoleCut`: entry point, direction, diameter, depth or through all, and a
  counterbore or countersink head; `drillShaft = false` cuts only the head
  on an existing hole, whose depth or through-all is then given). Tools are
  analytic cylinders and cones (the shaft starts inside the head, a
  countersink cone runs on past the hole's wall, halfway to a blind hole's
  bottom at most, so no faces coincide). Checked: sizes before any kernel call, then the
  cut must remove something and no more than the tools hold. `headVolume`
  is the exact ring or frustum a head takes from solid material;
  `materialDepth` measures along a line how much material follows a
  surface point, `emptyDepth` how much empty space follows a point (a
  hole's depth from its opening; 0 inside material). The side is read from
  the normal of the first face hit: `BRepClass3d_SolidClassifier` crashed
  inside Extrema on a plain holed plate.
- `Text.h` (emboss / deboss): fonts are **registered by id from bytes**
  (`registerFont`; the UI layer passes the Noto Sans built into the
  executable, tests the same files from the source tree); the geometry
  layer never looks for system fonts, and FreeType's fallback to other
  fonts is off, so a step makes the same letters everywhere. FreeType runs
  inside OpenCASCADE, so every font call takes the kernel lock (`guarded()`,
  and a `KernelLock` in `checkText`).
  `StdPrs_BRepFont` (TKV3d; `Font_BRepFont` is an alias) only initializes
  from a file path, so a small subclass feeds its `Font_FTFont` (TKService,
  FreeType) from memory with the same scale (72 pt at 4800 dpi: one em is
  the requested size). Glyphs are laid out with the font's advances (no
  shaping: one line, left to right). `Font_FTFont` asks FreeType's
  `FT_Get_Kerning`, which reads only a legacy `kern` table; Noto Sans keeps
  its kerning in GPOS, so its letters are not kerned (TD-60). `size` is the **capital
  height**: the em size is `size` / (an "H"'s height per em, measured once
  per font). Each glyph instance is copied (repeated letters share a cached
  shape) and its wires re-oriented by `ShapeFix_Face::FixOrientation`
  (OCCT's glyph builder leaves the outline's direction to "ShapeFix", as
  its source says; a face still of negative area is reversed); counters
  (O, A, B) are holes in the faces. `embossText` extrudes the faces from the face's plane (as push/pull
  does; a lead into the material would hang a sliver into a hole under
  raised letters), fuses or cuts them in one boolean, and checks the volume
  changed the right way by no more than the letters' area x |depth|
  (tests: exactly area x depth, 1e-5 relative). `checkText` refuses, in
  plain words, empty text, line breaks, control characters, invalid UTF-8,
  more than 200 characters, a character the font lacks, a size outside
  0.5-1000 mm and a font that is not registered.

## Document model (`document/`)

```
Document (UUID, display unit)
 └─ Body (UUID, name, visible)
     └─ Feature history: Box → PushPull → Fillet → Chamfer → …
```

- A `Feature` is a pure function `compute(inputShape) → Result<Shape>` of its
  parameters and the body's shape before it. Base features (Box) ignore input.
- `Body::recompute(fromIndex)` re-evaluates from the first changed feature,
  reusing cached outputs before it. Evaluation **stops at the first failure**:
  the failed feature is `Failed` (with user/developer messages), later ones are
  `NotComputed`, and the body shows the last good shape. Nothing is deleted.
  A recompute that starts after a failed step (editing a blocked step) keeps
  that last good shape too (it once left the body empty). A step that
  changes nothing (`ErrorCode::NoEffect`) is not a failure here: it is `Ok`
  with its input as output, `error` set and a `note` shown as a warning.
- Features expose editable scalar `parameters()` (e.g. box width, push/pull
  distance, fillet radius, pattern count) — the basis for history editing.
- Feature kinds (`FeatureKind`, stored by name): Box, and Extrude / Revolve
  / Loft (base features when they make a new body); PushPull, Fillet, Chamfer,
  Shell, Hole (at a circular rim: a plain cylinder such as a heat-set
  insert's pilot hole, or a counterbore / countersink for a screw head,
  whose exact ring or frustum volume is verified, and which measures the
  existing hole's depth first (`geom::emptyDepth`); sizes from
  `document/Fasteners`, the one place for screw and insert tables with
  their sources and for the **FDM hole allowance**: `holeDiameterFor`,
  `counterboreDiameterFor` and `countersinkDiameterFor` add it — a
  Preferences value, 0.2 mm by default, 0-1 mm — to clearance fits and
  head seats, never to tap drills or heat-set insert pilots (already
  sized for printing); steps store the resulting diameter, so files do
  not depend on the preference, and the preset's name says it, e.g. "M3
  close fit +0.2 mm"), Holes (the Hole tool: holes at points on a flat face,
  stored in the face's frame like a sketch on it, so they follow the face;
  diameter, depth or through all, optional counterbore / countersink),
  Text (one line of text raised from or cut into a flat face, centered at
  a point in the face's frame like the Hole tool's, so it follows the face;
  words, capital height, signed depth, angle and a font id; the words are
  a *string parameter* — `Feature::textParameters()` /
  `setTextParameter`, `cmd::SetTextParameterCommand` — which the Model
  panel edits like the numbers), Move (a translation plus an
  optional rotation: Rotate and Align steps are Moves), Combine (with a tool
  body), Mirror (the image joined into the body; with `keepOriginal` off the
  body becomes its image: the last step of a mirror copy) and Pattern
  (copies joined into the body), DeleteFaces, OffsetFace, Split (below),
  SplitPiece and Copy (base features that follow another body: split-off
  pieces and "Separate bodies" copies in files from before independent
  copies; they still load and compute, the UI no longer makes them) and
  Imported (a base feature holding a STEP-imported solid's exact geometry;
  projects store it in `imports/`, see Files). Planes, axes and directions are stored as geometry, not as
  references; only faces/edges (`FaceRef` / `EdgeRef`), sketches and tool
  bodies are references. So an Align or Mirror step does not follow the face
  it was aimed at when that face moves later.
- A successful step can carry a `FeatureState::note` (from `Result`
  warnings, e.g. "The body is now in 2 separate pieces."); the Model panel
  shows it in amber (unless a later Split step dealt with the pieces).
- **Split into bodies** (`cmd::makeSplitBodyCommand`, one undo step): a
  `Split` step keeps the body's largest piece and records every piece's
  `geom::SolidSignature` (volume, centroid, box); each other piece becomes a
  new, independent body: a copy of the body's history
  (`DuplicateBodyCommand`, with its own hidden copies of the sketches and
  consumed tools it uses) ending in a `Split` step that lists that piece
  first, so it keeps that piece. Pieces are found by `SplitFeature::assign`
  (`geom::matchSolids`: the kept piece picks first, then the closest pairs,
  rejecting pieces that moved more than their size). Pieces that appear
  upstream later stay in the body whose history grew them; editing one
  piece (or the body it came from) never changes another. Files from
  before independent pieces hold `SplitPiece` bodies (piece *k* of the
  parent's shape just before its Split step, following every upstream edit
  through `recomputeDependents`); they still load and compute as before.
  Each piece of an imported body stores its geometry again, so a split that
  would take the project beyond `Document::importedGeometryLimit` is
  refused before anything changes (see `DuplicateBodyCommand`).
- `Document::preview(body, feature)` evaluates a feature without mutating
  anything; interactive previews use it. `Document::snapshot()` copies the
  bodies (histories, cached step results, shapes shared: they are
  immutable), sketches and datums for the preview worker (0.04 ms for a
  21-body model).
- **Construction axes and planes** (`doc::Datum`, `document/Datum`): document
  objects beside sketches and bodies (`Document::datums()`, add / remove /
  replace, `datumRevision()`), each made by a `DatumMethod` from 0-2
  `GeometryRef`s: a face, edge, corner (`Vertex`: the end of an edge nearest
  the recorded point) or circle center of the output of one step of a body,
  captured from the body's shown step (`makeGeometryRef`) with the usual
  signatures. Axes: through a hole / shaft / circle, along a straight edge,
  through two points, parallel to X/Y/Z through a point; planes: offset from
  a flat face or an origin plane, through a straight edge at an angle to a
  face it runs along, midway between two parallel faces. `resolveDatum` =
  `resolveDatumRefs` (the kernel work: finding the faces and edges again,
  `ResolvedRef` facts) + `datumGeometry` (plain arithmetic, so the Plane
  tool's arrow previews without the kernel). `Document::syncDatums` (first
  thing in `syncSketchAttachments`, after every change) re-resolves them;
  one that no longer resolves keeps its last `DatumGeometry` with a plain
  error ("The step it was made from is gone."), like a body's last good
  shape. A reference names a step, like a sketch's attachment, so a datum
  follows edits of that step and earlier ones, not later steps (TD-64).
  Commands: `AddDatumCommand`, `EditDatumCommand` (visibility, name,
  distance / angle; before/after snapshots), `DeleteDatumCommand` (sketches
  on the plane stay where they are and follow it again after undo). The
  Add and Edit commands, the Plane tool's value and `Datum::setParameter`
  refuse what the file could not read back (`checkDatumValues`: an offset
  beyond +-`kMaxDatumDistance` = 10^6 mm, an angle beyond +-180 degrees).
  Steps that use a datum (Rotate, Pattern, Mirror, Align) store its
  position as geometry (TD-65); only a sketch references one (below). An
  independent copy (`DuplicateBodyCommand`) of a body with a sketch on a
  plane made from something it copies takes a hidden copy of that plane
  (`Datum::copyWithId`, references re-pointed at the copy, added before the
  sketches and bodies, removed after them), so editing the source never
  moves the copy; a plane made from other bodies or an origin plane stays
  shared, like a face of another body.
- `shapeRevision()` changes whenever a body's shape changes; views use it to
  know when to re-tessellate and when topology indices are stale.
- **Reference photos** (`document/ReferenceImage`): a picture placed at true
  size on a plane to model or sketch over (docs/MEASURE.md). Not geometry:
  nothing depends on one, adding or changing one recomputes nothing, and it
  is never picked in the view. A photo holds its picture
  (`ReferenceImageData`: the file's bytes as they came, JPEG or PNG, its
  pixel size, an FNV-1a hash and a `key` for the renderer; shared by copies,
  undo snapshots, document snapshots and the render scene, never copied)
  and its placement: the plane (`XY` / `XZ` / `YZ` with the frames sketches
  on them use, or a construction plane's id, `sketchPlaneOn` its geometry),
  its center (u, v) on that plane, a rotation, a width in mm (the height
  follows the picture's aspect), opacity 0.1-1 and visibility; `unscaled`
  marks a photo added without a known scale. `referenceFrame` /
  `referenceCorners` / `referenceLocal` place it. Commands:
  `AddReferenceImageCommand`, `EditReferenceImageCommand` (any property,
  before/after snapshots; one undo step per Model panel edit and per Set
  scale), `DeleteReferenceImageCommand`; `checkReferenceValues` refuses what
  the file could not read back. `DeleteDatumCommand` moves the photos on the
  plane to the ground (same center, rotation and size) and undo puts them
  back. `Document::referenceRevision()` changes with them and with the
  construction planes.

## Sketches (`sketch/`, `document/SketchProfiles`)

- A `Sketch` (UUID) lives on a `Plane` (origin + orthonormal x/y axes) and holds
  points, lines, circles, arcs (counter-clockwise from start to end around
  the center; PlaneGCS `Arc` plus its arc rules) and constraints under
  per-sketch integer ids (id 1 is the fixed origin). Positions are always the
  last solved state. Curves flagged `construction` never become profiles.
- Constraints: coincident, horizontal, vertical, distance, horizontal/vertical
  distance (signed), diameter, radius (arcs), parallel, perpendicular, equal
  (lengths or radii), tangent (line or round to round), concentric, point on
  line, point on circle, midpoint, symmetric (two points across a line: the
  only kind with a third entity, `c`), angle (between two lines: stored as
  the signed angle between their directions, shown and edited as the angle
  at their corner). A line and an arc tangent at a shared end
  are solved as a direction (angle constraint), not "line touches circle";
  two arcs tangent at a shared end likewise tie their end angles (equal, or
  half a turn apart for an S-bend), never circle-to-circle tangency.
  `sketch/SketchEdit` holds the edits behind tools that change geometry:
  `addSlot`, `filletCorner` (keeps the corner as a reference point on both
  lines), `trimAt` / `trimPreview` (pieces between crossings; new ends kept
  on the curves they meet; a construction curve that only touches — a
  polygon's inner circle — is no crossing), `addCenterRectangle`, `addPolygon`,
  `mirrorCurves` (copies held by `Symmetric` constraints across a line;
  points on the axis are shared and kept on it) and `patternCurves` (linear
  or circular copies with their shape constraints; circles and arcs keep an
  Equal radius to the original). `solve()` / `solveDragging()` build a PlaneGCS
  system per call (DogLeg), write positions back, and report DOF plus
  conflicting/redundant constraints. A failed solve never changes the sketch.
  `solveDragging(sketch, targets)` takes any number of `DragTarget`s, each
  one temporary PlaneGCS constraint (solved after the real ones, as closely
  as they allow, least squares over all pulls, never stored): `point` pulls
  a point to a position (a line or shape moved as a whole is one per point),
  `rim` makes a circle or arc pass through a position (its center holds
  weakly, so a circle whose diameter is fixed moves instead; an arc keeps
  its angles weakly, so its ends move out along their radii). The report's
  `movable` lists the points, lines, circles and arcs owning a parameter
  PlaneGCS's diagnosis still finds free (its dependent parameters); the rest
  are fixed item by item. `mergePoints` (a point dropped on another: curves
  and constraints move over, meaningless or repeated constraints go),
  `connectedCurves` (the curves joined end to end, directly or by
  Coincident) and `curvePoints` are in `SketchEdit`.
- Profiles: `geom::findRegions` splits a large face on the sketch plane with
  all sketch curves via OCCT's General Fuse (`BRepAlgoAPI_Splitter`) and keeps
  the bounded pieces — this handles nesting, crossings and dangling lines
  without our own arrangement code. `ProfileRef` = an interior point (sketch
  coordinates) plus area; it resolves to the region containing that point.
- A sketch created on a face stores an `Attachment` (body, feature whose
  output holds the face, face signature). `effectivePlane()` re-resolves the
  face during recompute (only from features *before* the one being
  evaluated), and `Document::syncSketchAttachments()` writes the resolved
  plane back after every change, so sketches ride along with their faces.
  A sketch on a construction plane stores its `datumPlane` id instead;
  `effectivePlane()` resolves that datum with the same context
  (`sketchPlaneOn`: the world origin projected onto the plane, x horizontal
  where possible), so an extrusion from it follows the plane, and the plane
  follows its face.
- `ExtrudeFeature` references a sketch UUID and profile refs; mode NewBody
  (base feature), Join or Cut; cuts can be "through all". `Feature::compute` receives an `EvalContext`
  for such lookups, `Feature::dependencies()` declares them, and
  `Document::replaceSketch` recomputes dependent bodies. Deleting a sketch that
  a feature uses is refused. `recomputeDependents` follows dependencies
  transitively (A combines with B, B with C: editing C updates B, then A),
  so the order of bodies in a file does not matter; a cycle from a hostile
  file stops after a bounded number of recomputes per body.
- `LoftFeature` references its profiles as `LoftSection`s (a sketch UUID
  and a profile ref each: every section may come from another sketch, in
  its own plane); `dependencies()` lists each sketch once, so an edited
  sketch, a moved construction plane (`syncSketchAttachments` moves the
  sketch, then recomputes its dependents) or a moved face recomputes the
  loft. Each sketch's regions are found once per compute (on its
  `effectivePlane`), then `geom::loftFaces`; mode NewBody / Join / Cut as
  for Extrude. Its options are *choice* parameters: `textParameters()` with
  `TextParameterInfo::choices` ("sections": Smooth / Straight; for a join
  or cut "mode": Join / Cut), set through `SetTextParameterCommand` like a
  Text step's words; the Model panel shows them as buttons.

## Topological naming (interim strategy)

See [docs/TOPOLOGICAL_NAMING.md](docs/TOPOLOGICAL_NAMING.md). In short:
feature references to faces/edges store a **topology index hint plus a
geometric signature** (surface/curve kind, normal/tangent, centroid/midpoint,
area/length). On recompute the hint is accepted only if it still matches the
signature exactly; otherwise the best-scoring candidate is chosen, and
resolution fails loudly (feature marked failed) rather than guessing wildly.
Selections use the same mechanism so a pushed face stays selected.

## Commands (`commands/`)

`Command::execute()` (also used for redo) and `undo()`. Commands hold UUIDs,
never pointers, so they survive objects being destroyed and recreated.
`execute()` must leave the document untouched on failure — e.g.
`AddFeatureCommand` removes the feature again if it fails to compute, so a
too-large fillet never enters history. `UndoStack` discards the redo branch on
a new command, tracks the clean state for "unsaved changes", and caps depth.

`DuplicateBodyCommand` makes an independent copy ("<name> copy"): the
history is cloned with fresh ids (`Feature::cloneWithNewId`), and what
belongs to that history alone is copied too — the sketches its steps use
(copied hidden, so they do not sit on the source's) and the tool bodies its
Combine steps consumed (copied hidden, recursively) — then every reference is
re-pointed at the copies (`Feature::remapReferences`, sketch attachments and
host bodies). Editing the copy (a step, its sketch, its tool) never changes
the source, nor the other way round. A body from before independent copies
whose base step follows another body (a `Copy`, a `SplitPiece`) is copied
without that link: the base step is replaced by the other body's history
(resolved the same way; up to its Split step for a piece) and the step that
made it (a Mirror keeping the image, a Move, a Split keeping the piece), so
the copy follows nothing; only when that body cannot be built up to there
does the copy keep the old step (shared, like before).
What is copied depends on the kind of reference, never on visibility (a tool
shown again is still consumed; a hidden source is still shared). The copy's
id is fixed at construction so the UI can select it and redo recreates it.
The same command makes Mirror and Pattern copies and split-off pieces (a
name and one more step after the cloned history: a Mirror step keeping only
the image, a Move step, a Split step; `makeCopyBodiesCommand` groups several
into one undo step) and refuses when that step fails or changes nothing.
The cloned steps **take over the source's results** (`Body::adoptResults`,
`Document::addBody`'s `computeFrom`: the shapes are shared, only the added
step is computed): 10 pattern copies of a 14-step body took 18 ms instead of
about 3.3 s (333 ms per recompute of that history). A resolved legacy
history differs from the source's, so it is computed in full.
Each copied Imported step is one more `imports/` entry in the project: the
command refuses (plainly, changing nothing) a copy that would take the
document beyond `Document::importedGeometryLimit` (512 MiB, what a project
can save; lower only in tests), and `cmd::checkImportedCopiesFit` /
`DuplicateBodyCommand::importedBytesOfCopy` let Mirror, Pattern and Split
check before they start.

## Interaction (`interaction/`)

`InteractionController` owns the camera, the tessellation cache
(`SceneCache`), hover state, the `SelectionSet` and the active `Operation`.
It consumes framework-neutral events (`PointerEvent` with device kind
Mouse/Touch/Pen, `Key`, value text) and produces a `RenderScene` plus UI state.

- **Pointer state machine:** press → *pending*; moving past a device-dependent
  threshold turns it into orbit (left/right drag, 1-finger), pan (middle or
  Shift+left, 2-finger), or a manipulator drag (press on the arrow).
  Release without moving is a click (select).
- **Selection:** faces and edges (edges win within tolerance; hidden edges are
  rejected by a depth test against the visible face, and by one along the
  edge's own line of sight: the edges a shallow feature hides under its top).
  Mouse click replaces,
  Shift/Ctrl adds; touch and pen taps are additive by default (no modifier
  keys on tablets); tapping empty space clears. Double-click selects the body.
  `InputProfile` gives touch 3× larger pick/grab tolerances. For a finger or
  a pen, a face narrower than the two edge zones keeps its middle half
  (`sel::PickOptions::narrowFaceShare`). A tap that adds keeps to the kind
  being collected and never drops several faces or edges
  (`InteractionController::addingPick`): with faces selected the face under
  the finger, with edges selected an edge at the finger's whole reach; a
  tap on a selected face or edge under its arrow takes it out
  (`tapBesideHandle`); two quick taps on two different faces are two taps,
  not a double-tap (`PressMemo::subShapes`). The tests for all of it run at
  phone and Duo sizes on small faces (`tests/test_touch_faces.cpp`, the
  `multifaces` scenario).
- **Picking acceleration:** `SceneCache` builds a `sel::PickAccelerator`
  with every body mesh (two bounding-volume hierarchies: triangles and edge
  segments, median splits, 4 items per leaf; ~9 ms for 25k triangles). Face
  picking walks the triangle tree for the nearest hit (ties go to the lowest
  triangle index, like the linear scan); edge picking collects the segments
  whose boxes come within the pixel tolerance of the pick line (the
  tolerance times the pixel size at the box's far side, so the cull is
  conservative) and runs the unchanged per-segment logic on them in mesh
  order. Results are identical to the linear scan, which remains the path
  for targets without an accelerator (tests compare the two). The point of
  an edge under the cursor is interpolated perspective-correctly (1/depth
  is linear on screen): taken linearly, a visible long edge failed the
  occlusion test in perspective. The ray-triangle test has a 1e-9
  barycentric tolerance, so a ray through the diagonal two triangles share
  (a face's center) hits one of them. An unused sketch profile clearly in
  front of a picked edge wins over the edge, unless the edge lies in the
  sketch's plane (the far edge of the face it was drawn on, a body's bottom
  edge beside a ground sketch: a receding plane is nearer the eye a few
  pixels inside such an edge) or the surface under the cursor is in front
  of the sketch.
- **Push/pull shows the size:** `PushPullOperation` places its arrow on the
  face (`geom::pointOnFace`: a washer's centroid is in its hole) and measures
  the part behind it (`geom::faceThickness`: a line into the material must
  leave through a parallel flat face). Then its value is that thickness
  (label Height/Width/Depth by the face's axis, else Thickness): typed and
  dragged values set it, `makeFeature` stores the difference as the PushPull
  distance, and the render scene gets a `Measure`-style line from the
  opposite face to the face. Otherwise the value is the distance moved.
- **Operations:** selecting one planar face arms `PushPullOperation`; selecting
  edges of one body arms `EdgeOperation` (fillet, switchable to chamfer). An
  operation owns a `LinearManipulator` (arrow), a value, a live preview mesh
  and an error. Dragging maps the pointer ray to the arrow axis (closest-point
  between lines, with a screen-space fallback when the axis faces the viewer)
  and snaps to zoom-dependent increments (1/2/5×10ⁿ mm; Alt disables).
  Typing sets exact values. Enter or clicking elsewhere commits a command;
  Esc clears the value, a second Esc clears the selection.
- **Camera:** orbit about the point under the cursor, pan and zoom keep the
  point under the cursor fixed, animated standard views and fit. In
  perspective the wheel and pinch zoom head for the surface under the
  pointer (`InteractionController::zoomAt`: the target first moves along the
  view axis to the picked depth, which leaves the image unchanged), so
  zooming in approaches that surface and never passes through it; the eye
  stops `Camera::kMinDistance` (0.05 mm, five times the near plane's floor)
  from it, so the near plane never cuts it either. Switching the projection
  during a view animation also switches the animation's start and end views
  (`Camera::setProjection`), so the view shown is the one remembered.
  **View cube** (`interaction/ViewCube`, Qt-free; drawn by `AxisTriad.qml`,
  object name `axisTriad`): a cube [-1, 1]^3 in world orientation drawn with
  the camera's rotation only and a fixed orthographic box (±1.65: the
  outline fits head-on and isometric; a corner looked at square across a
  diagonal, sqrt(3) out, overshoots the item by 2 px). `ViewCube::layout` gives each face as the
  affine image of its label square (origin, across, down: exact, the cube is
  orthographic), so QML maps a 100x100 item onto the face with one
  `Matrix4x4` (the label on it reads upright from the face's standard view)
  and draws only faces turned toward the viewer (convex: no sorting); labels
  fade in above a facing of 0.25; the twelve edges are tinted by axis.
  `ViewCube::hit` casts an orthographic ray through the tap in cube space
  (slab intersection): a hit with all three coordinates beyond 0.55 is a
  corner (`Camera::lookFrom` its diagonal), otherwise the dominant axis is
  a face (its `StandardView`, the same as the View menu's). A drag that
  starts on the cube is the item's own `MouseArea` (`preventStealing`), so it
  never reaches `ViewportItem`, and orbits by the same pixels-to-radians rate
  as the view (`InteractionController::orbitBy`, around the view's center)
  whatever tool is armed. Adapted from OpenShape3D (MIT,
  `third_party/openshape3d`). Sketches
  keep the projection: the view faces the sketch plane head-on, which
  perspective shows undistorted.
- **Sketch mode:** `startSketch()` creates a sketch on the selected planar face
  (host body recorded) or the XY plane, animates the view to face it, and hands
  input to a `SketchSession`. The session edits a working copy; tools are
  Select, Line, Rectangle, Center rectangle (the center is the midpoint of a
  construction diagonal, so it stays centered), Polygon (regular: corners on
  a construction circle and equal sides; an inner construction circle
  touching one side carries the size across flats; a `SketchCounter` shows
  the side count with -/+ buttons), Circle, Arc (3-point: start,
  end, then bend; a typed radius locks it), Tangent arc (starts on the end
  of a line or arc, tangent to it, and chains on from its own end), Slot
  (two centers, then the width) and Trim (click a piece, previewed red);
  the tools sit in a palette on the left (`tool_<id>` object names). Selected curves offer Offset (a mode: the pointer
  picks the side, a typed distance fixes it, click/Enter applies); selected
  corner points offer Fillet; selected curves also offer Mirror (the next
  click on a line mirrors them, previewed while hovering) and Pattern (a
  mode: Linear / Circular, clicks set the step or the center, typed
  spacing/angle and count, a -/+ counter, Enter or Apply adds the copies). Starting a sketch on a plane where a visible sketch
  already lies (exactly coplanar), or with one of its profiles selected,
  reopens that sketch instead, so new curves split its shapes. Selecting
  sketch items offers constraint and Construction actions (`contextActions`).
  Snapping order: existing points (incl.
  origin) → line midpoints → horizontal/vertical inference relative to the
  shape start → zoom-dependent grid. Inferred H/V becomes a constraint only
  when shown during drawing. Typed values (width/height, diameter, length) lock
  the shape and become dimension constraints. Every completed action commits
  one `EditSketchCommand` (full before/after snapshots). Undo that removes
  the sketch exits sketch mode.
  **Dragging in the Select tool** (mouse, pen and finger alike; `Grab` in
  `SketchSession`): the press decides what is held — a point (it snaps to
  other points, line midpoints, curves — never its own curves nor what moves
  with it — then the grid, and on release it is merged into the point it
  landed on or held there by Midpoint / On line / On circle: "Connect
  point"); a line, an arc's center or one of several selected items
  (`Rigid`: every point moves by the pointer's travel on the plane, in grid
  steps); a circle's or arc's rim (`Rim`: the radius, in grid steps); a
  press inside the selected closed region (`Region`: the curves bounding it,
  found at the drag's start by classifying a hair to each side of each
  curve; it stays selected through the drag). A press inside a region not
  selected is not taken, so a drag there orbits (a sketch may fill a
  phone's view) and the controller's tap on it calls `tapBackground`, which
  selects it. A point already held on a curve does not snap to that curve
  again, nor to a line next to one of its own, and a drop never merges
  points where two lines or arcs would coincide (`mergePoints` refuses);
  a join that would add a redundant constraint is not made. Every
  move re-solves from the drag's start with `solveDragging`, so constraints
  and dimensions hold and what cannot move stays; a grab of which nothing is
  movable (`SolveReport::movable`) is refused once with "Fully sized: change
  or remove a dimension to move it." The release commits one step ("Move
  line", "Resize circle", "Move shape", …) and keeps the selection; a drag
  that moved nothing counts as a tap; a cancelled press (a second finger)
  puts everything back. A tap inside a closed region selects the region
  (`selectedRegion`), whose one action, Extrude, is the controller's
  (`extrudeSketchRegion`: finishes the sketch, selects the profile under the
  tapped point and anchors its arrow there). A double-click or double-tap on
  a curve selects its `connectedCurves` chain. One selected line, circle or
  arc whose size can still take a dimension (`sizeDimension`: the Distance /
  Diameter / Radius at the present size solves without a new redundant
  constraint; cached per change of the working copy) shows a
  `SketchLabel::Kind::Size` label (length, Ø, R; dimmer than a dimension),
  beside it and outside the region a side bounds; in the touch layout 44 px
  off (`kSizeLabelTouchOffset`), so its 44 px tap target ends beyond a
  finger's reach of the curve. `setDimension(curveId, …)` adds that
  dimension, then sets the typed value (one step).
  Lines, circles, arcs and points are drawn movable (accent) or fixed (the
  dark "defined" color) item by item from `SolveReport::movable`.
- **Operations with several handles:** an `Operation` may expose several
  arrows (`handleCount()`); the grabbed one becomes active and receives drags
  and typed values. `MoveOperation` uses this for X/Y/Z (axis-colored).
  `RotateOperation` exposes three `RingManipulator`s instead (`ringCount()`:
  constant screen size, the angle unwrapped past ±180°, a screen-space
  fallback when a ring is seen edge-on; 15° snaps, Alt for 1°). Clicking a
  straight edge (of any body) or a hole/shaft makes it the axis — one ring around it, its
  direction's largest component positive; clicking an edge near its end (a
  corner) or a circular edge moves the X/Y/Z rings' pivot there; "Center
  pivot" goes back. The typed or dragged angle is kept. It is stored as the
  usual Move step with a rotation center and axis (no file format change).
  A ring is grabbed only once the pointer moves: a click on a ring activates
  it, except over an edge in Rotate, where it picks the edge (the rings
  cover edges near the body's center).
- **Previews off the GUI thread** (`Operation::setValue`, `PreviewWorker`):
  `setValue` checks the value at once (`checkValue`, the neutral value),
  then - when the operation has a `PreviewScheduler` (the app; headless
  tests stay synchronous) - hands the worker a self-contained job: a
  `clone()` of the operation and a `Document::snapshot()` (cached per
  document and undo revision), and returns. The job runs on the single
  preview worker thread exactly what the synchronous path runs:
  `resetAutomaticChoices`, `computePreview` (`makeFeature` +
  `Document::preview`), `reconsider`/`reconsiderRefusal`, `tessellate`.
  The latest request wins: a newer value replaces a job that has not
  started; a running one finishes. Its result comes back as a queued call
  (`InteractionController::deliverPreviews`, which the UI calls when the
  worker's notify arrives) and `Operation::acceptPreview` decides: another
  operation's, or older than the shown one or than a reset (Esc, a sync
  refusal) or a parameter change - dropped; the newest request's - shown
  with its error and automatic choices (`adoptAutomaticChoices`); a
  superseded value's - shown if it worked (the preview keeps up during a
  drag), its error dropped. Only drag steps and typed values
  (`setValue(..., Change::ValueOnly)`) let earlier results keep up; every
  other `setValue` (the setters: mode, Through all, count, preset, target)
  is a parameter change, after which an earlier request's result is the
  old geometry and is dropped. The last good preview stays on screen
  meanwhile; `previewMeshBody()` says which body it stands in for.
  `canCommit()` counts a pending preview as committable (`previewUsable()`):
  the command computes the step again; commit waits for it only when an
  automatic choice depends on it (`commitNeedsPreview`: an extrusion that
  becomes a new body), and drops a job that has not started. When the
  command refuses a value whose preview had not come back, that refusal
  becomes the value's verdict (`refusePendingValue`: the message in the
  value chip, no preview, nothing left pending), as a refused preview's
  would be; the tool stays as it was (one-shot resets - Align, Mirror and
  Pattern back to Move, the Hole tool's remembered settings - happen only
  once the command is accepted), and the value chip keeps the keyboard
  (`AppController::commitOperation` returns whether it applied). Tab to
  the next field (the Hole tool's X, Y) waits for the typed value's verdict
  (`confirmValueText`), so a hole typed off the face keeps its field; a
  keystroke never waits. A click elsewhere first takes a finished preview's verdict
  (`deliverPreviews`); when the command refuses a value whose preview had
  not come back yet, the click goes on to select, as it does when the
  refusal is shown (`applyBeforeSelecting`); Import, Duplicate, Split and a
  Model panel row go on the same way (`applyPendingValue`). Random sessions through these entry points give
  the same documents and operations with and without the worker
  (`AsyncPreview.RandomSessionsMatchSynchronousOnes`). Operations
  created while previews are asynchronous get the scheduler
  (`PreviewSchedulerScope` in `rebuildOperation`), so Pattern's, the
  insert's and the counterbore's first previews are computed on the worker
  too. An operation
  without `clone()` keeps synchronous previews. The UI reads selection
  facts (`selectionSummary`, which face actions to offer) from a cache
  keyed by the selection and its bodies' shape revisions, so a drag step
  makes no kernel call on the GUI thread (a test counts them).
- **Operation hooks** (`Operation.h`): `prompt()` while a further pick is
  needed (Align's target, Mirror's plane); `labelAnchor()` for a value editor
  without an arrow; `neutralValue()` (what Esc returns to, e.g. a hole's
  current diameter, a push/pull's thickness); `neutralIsIdentity()` (the
  neutral value means no preview; Align previews at 0); `relativeBase()`
  (typed `+5` / `-5` are relative to it); `checkValue()` (refuse a value
  before any kernel call, e.g. a thickness of 0);
  `resetAutomaticChoices()` / `reconsider()` (revise an automatic choice once
  the preview is known: an extrusion's new body, Mirror's and Pattern's
  separate bodies); `canCommit()`; `clearPreview()`; `previewsShape()` /
  `refreshPreview()` (a preview that is not a body's shape, worked out on
  the calling thread without the kernel: the Axis / Plane tool).
- **Face/body actions:** a single flat face arms Push/Pull and offers Shell,
  Sketch, Hole, Text, Align and Delete face; a single cylindrical face (hole, shaft) arms
  Offset, typed as a diameter; several faces arm Shell. The Delete key on
  selected faces adds a DeleteFaces step. Edges arm Fillet (switchable to
  Chamfer; a hole rim also offers the heat-set insert, Counterbore and
  Countersink: `HeadOperation`, M2-M6 screw presets in the value chip, a
  radial arrow for the diameter and, for a counterbore, one into the hole
  for the depth; the screw size chosen last is kept; one edge offers Align).
  One body (double-click, or its Model-panel row) arms Move and offers Rotate,
  Mirror, Pattern and Duplicate (`BodyTool`; Duplicate is also Ctrl+D and a
  button in the body's expanded Model-panel row; the copy comes out selected
  with the Move arrows, ready to drag away), and "Split into bodies" when it
  is in several pieces (also under the body's warning in the Model panel and
  on the expanded step that left the pieces; a committed step, or a Subtract
  or Intersect, that leaves new pieces says so in a message:
  `suggestSplit`). The Delete key deletes the selected bodies in one undo
  step (`deleteBodies`), except a body that others are built from
  (`Document::bodiesUsing`: bodies that consumed it as a tool; in files from
  before independent copies also its split-off pieces and separate copies):
  that one is hidden instead, with a message, and a
  hidden one cannot be deleted (its Model-panel row says why). Two or more bodies offer Union / Subtract /
  Intersect, applied as one `CompositeCommand` (add `Combine` steps + hide the
  tool bodies); the first selected body is kept and Swap exchanges the two.
  A body built from the other (a Copy or SplitPiece of it, in older files)
  cannot be its tool: Union and Intersect then keep the result in the copy
  instead.
- **Hole tool:** "Hole" on a single flat face (or the palette) arms
  `HoleOperation` (no arrows; the value chip is placed from the current
  hole, `labelAnchor()`, clear of the face). Clicks on that face (picked as faces only) add holes:
  `snap()` puts a click within two pick tolerances onto the face's center
  (of its outline's bounding rectangle, `geom::faceOutline`) or a straight
  edge's middle, and otherwise lines X and Y up with those, with circles on
  the face and with the holes placed so far (a snap that lands off the
  face, e.g. the center of a ring-shaped face, is not taken); hovering shows
  where the hole would go. A click on a placed hole makes it the current
  one; Remove hole drops it. A position typed off the face fails the preview
  with "Hole N is off the face" (the step's own "no longer lies on its
  face" is for upstream changes), so Apply waits for a pending preview
  (`commitNeedsPreview`). Previews run on the preview worker like the
  others. Snapping (hover and clicks) tests points against the outline's
  boundary segments (`geom::outlineContains`: curved edges as chords within
  1e-5 of the face's size), not the kernel's classifier, so hovering never
  waits for a preview's kernel call (it did for 110 ms on the enclosure's
  wall); the preview itself checks the holes exactly (`faceContains`).
  Hole again keeps the placed holes. The chip
  edits one field at a time (`field:` actions, Tab = `nextField`):
  diameter, depth (when not through all) and the current hole's X / Y from
  the face's reference corner (the outline's minimum corner) or from the
  hole before it. Screw size (M2-M6) x fit (close / normal per ISO 273, or
  tap) sets the diameter; Counterbore / Countersink use the size's head
  table (clearance fits and heads plus the print allowance,
  `HoleSettings::allowance`). Everything placed is one Holes step; Esc leaves the tool; the
  settings are remembered for the next face (`HoleSettings`). The chip's
  actions wrap at 460 px (a hidden row measures their natural width).
- **Text tool:** "Text" on a single flat face (or the palette) arms
  `TextOperation` when a font is registered (otherwise it says text is not
  available). The text starts at the face's center; clicks on that face
  (faces only) move it, snapping like the Hole tool (`snap()`: the center,
  the straight edges' middles, else lined up with them). One arrow at the
  text's center along the face normal sets the signed depth (out = emboss,
  in = deboss; Emboss / Deboss flip the sign). The chip edits one field at
  a time (`field:depth|size|angle`, Tab = `nextField`; grabbing the arrow
  returns to the depth), `angle:0/90/180/270` set the angle, Bold switches
  to Noto Sans Bold when it is built in. The words are typed in a text
  field in the chip (`InteractionController::setOperationText`, previewed
  at once): it takes the keys when the tool opens, remembered words
  selected so typing replaces them (on a tablet the keyboard comes up);
  while the tool is open, every printable key typed in the view goes to it,
  digits and - . + too ("3D", "V2"), AltGr (Ctrl+Alt) characters too, and
  Backspace/Delete erase in it, with Ctrl or Alt a word (B / K / F are off;
  `keyPress` never deletes the face while the tool is open). Until the
  words were typed in this use (`TextOperation::wordsTyped()`, QML
  `operationTextTyped`) the first key typed in the view replaces them, also
  after a click placed them. The same words sent again (Enter in the field)
  keep the preview shown or computing. The Depth, Size and Angle buttons put the
  keys in the value field (so does Tab from the words). A value refused in
  its field (an angle beyond +-360 degrees, a size out of range) stays there
  with its message: switching fields, options and `settings()` keep the
  last accepted one (`storeValue`). The chip sits
  beside the letters, not over them (`textCorners()`). Enter with nothing
  typed says "Type the text first." A typed angle beyond +-360 degrees is
  refused; the step stores the direction in [0, 2 pi)
  (`TextFeature::normalizedAngle`, which also reads a file's angle of many
  turns instead of refusing it). Undo of a words edit puts the old words
  back unchecked (`Feature::restoreTextParameter`: a file may hold words the
  geometry cannot make). One Text step; the settings (words, size,
  depth, angle, bold) are remembered for the next face (`TextSettings`).
  The remembered words preview when the tool opens, but a click elsewhere
  (or picking a body in the Model panel, Duplicate, Split, Import) applies
  them only when something was typed, placed or changed in this use of the
  tool (`TextOperation::edited()`); otherwise the tool closes and the click
  selects as usual. Enter and the chip's Apply always apply. Previews run
  on the preview worker (`clone()`); snapping and placing test the face's
  outline (`geom::outlineContains`, as the Hole tool), never the kernel; the
  letters' box for `textCorners()` is measured with the preview on the
  worker and adopted with it (`adoptAutomaticChoices`), so the GUI thread
  never measures glyphs; Apply waits for a pending preview
  (`commitNeedsPreview`: "The text's center is off the face" is the
  tool's wording, the step's is for upstream changes).
- **Align:** Align on a face or edge creates an `AlignOperation` that waits
  for a target (`prompt()`), then previews at offset 0; the arrow adds an
  offset along the target, Flip reverses, "Onto ground" (flat faces) lays
  the face on the XY plane. Targets: a face or edge of another body, an
  origin axis, origin plane or the origin (`setOriginTarget`, actions
  `origin:x` ... `origin:point`, or a click on an X/Y/Z line drawn through
  the origin: `PickKind::OriginAxis`, picked like an edge while Align waits,
  hidden behind bodies, highlighted on hover), or a construction axis or
  plane (`setDatumTarget`). Endless targets use `AlignFrame::Extent`; an
  origin plane faces the side the body is on, so a flat face ends up
  touching it from there. It commits as a Move step named "Align": a
  one-time placement, not linked to the target.
- **Construct (Axis, Plane):** `runTool("axis" / "plane")` starts a
  `DatumOperation` (`datumTool_` keeps it across document changes; another
  tool ends it, and so does any selection: the tool runs with nothing
  selected, so a body picked in the Model panel or by a double-click ends
  it in `rebuildOperation`) whose modes are its actions (`datum:axis`,
  `datum:twoPoints`, `datum:parallel:<0-2>`, `datum:offset`,
  `datum:origin:<0-2>`, `datum:angle`, `datum:midway`). Clicks on faces and
  edges are its picks (`pick()` says why one does not fit); a fitting
  selection is taken as the first pick. The offset plane has an arrow along
  the face normal (value = distance), the angled plane a value chip at the
  edge (value = degrees; the flat face along the edge facing up the most is
  taken until another is clicked). The picks are resolved when made
  (`resolveDatumRefs`) and again after a document change; values only
  recompute the position (`refreshPreview`, `previewsShape()` false: no
  worker, no kernel while dragging). Esc drops the last pick, Enter / Apply
  / a click on empty space commits an `AddDatumCommand`, and the new datum
  comes out selected (Sketch on a plane, Hide, Delete). Datums are picked
  on their drawn lines (`pickDatumLine`: like edges, hidden behind faces,
  an edge nearer the pointer wins unless the line passes in front of it
  there and is within 2 px: drawn over the edge, the line is what the user
  sees; `lineBeatsBodyHit`, also for the origin axis lines) and inside a
  plane's square only where nothing else is hit (`pickDatumPlane`);
  `SelectionKind::Datum` and
  `PickKind::Datum` carry the datum's id in `bodyId`. Consumers take a
  clicked datum while they wait: Rotate (an axis: one ring about it),
  Pattern (an axis: `setAxisLine`, the direction or the circular axis),
  Mirror (a plane: `setPlane`), Align (either), Sketch (a selected plane:
  `startSketch` sets `datumPlane`).
- **Extrude options:** Symmetric makes the value the total thickness
  (`displayOffset` = value / 2); "Up to face" makes the next face click set
  the distance to a parallel flat face (`ExtrudeOperation::extendToFace`,
  stored as a plain distance). "Draft" makes the value chip edit the draft
  angle instead (degrees; the operation's second "handle" without an arrow,
  so grabbing the arrow returns to the distance); the step stores
  `draftAngle` and the Model panel always offers it. Push/pull steps from
  the UI set `keepEdges`.
- **Mirror / Pattern:** Mirror waits for a flat face or a construction plane
  (or an origin plane from the action bar) and has no value; Apply or Enter
  commits. Pattern previews right away (spacing = the body's extent plus
  5 mm); the arrow sets the spacing (angle when circular), ± copy changes
  the count, and clicking an edge, a hole/shaft or a construction axis sets
  the direction or axis. Copies that touch or
  overlap the body are joined into it (one Mirror or Pattern step: a half
  part mirrored across its own face becomes one symmetric body). Copies
  that touch neither the body nor each other (the joined preview has
  (copies + 1) times the body's pieces: `reconsider`, as for an extrusion's
  new body; a body in pieces mirrored across one piece's face joins) become
  **separate, independent bodies** as in Shapr3D, unless there would be
  more than 100 or their imported geometry would not fit in the project;
  the "Separate bodies" option shows the choice and overrides it both ways
  (`separateIsAutomatic()` tells which). Each separate copy is a new body
  (one undo step for all, named like new bodies) made by
  `DuplicateBodyCommand`: the source's history cloned, then a Mirror step
  with `keepOriginal` off or a Move step named "Pattern copy". Editing or
  moving the source later never changes a copy, nor the other way round.
  Their preview shows the source and the copies side by side, unfused
  (`Operation::computePreview`); a message says what happened ("Mirrored as
  a separate body: the image does not touch the original."), and so does
  the hint line before.
- **Profiles in model mode:** sketch regions are pickable, tested on their
  display meshes (no kernel call while hovering; TD-20) (a region lying on a
  face wins over the face; a consumed sketch's region only when it is
  coplanar with the body face hit, so used sketches do not steal clicks);
  selecting profiles arms `ExtrudeOperation`, whose
  arrow follows the plane normal. For sketches on a body, pulling out joins
  and pushing in cuts, unless overridden (New body / Join / Cut). An
  automatic join whose preview would add separate pieces becomes a new body
  (`Operation::reconsider` revises automatic choices after a preview), and
  so does an automatic cut that would remove nothing (a profile beside the
  body pushed in: `reconsiderRefusal` on `ErrorCode::NoEffect`). A cut
  chosen explicitly is refused with the reason instead, and so is a Join
  (Extrude or Revolve) that adds no volume (`joinAdding` in Feature.cpp:
  `NoEffect`, a warning in recompute for older files). For a face sketch
  **Cut means into the body**: `ExtrudeOperation::chooseMode` turns a value
  pointing out of it (Join / New body turn one pointing in), `typedValue`
  makes a depth typed while Cut is chosen go in, and while Cut is chosen
  the arrow points into the body (`arrowIntoBody`: `handle` /
  `handleOffset` / `valueFromOffset` flip; the value stays the signed
  distance along the sketch normal, as stored and shown in the Model
  panel). Flip negates the value (a face sketch's mode is automatic again);
  Esc back to 0 drops a chosen mode. The value label says what it makes
  (`valueLabel`: Cut depth / Height / New body; Thickness, Draft). A sketch
  on **no body** (origin or construction plane) decides from geometry
  (`findTarget`, from the first preview pass, then `reconsider` recomputes
  against the body): the bodies whose boxes meet the extrusion's, largest
  overlap first; Cut against the first it removes material from; else Join
  with one the profile lies on and is pulled away from (the extrusion
  nudged 0.01 mm back toward its sketch overlaps the body; touching a
  body's side only stays a new body); else a new body. Join / Cut chosen
  with no such body is refused (`targetMissing_`). New body / Join / Cut
  are always offered, first in the row (Through all next when cutting),
  Extrude / Revolve / Edit sketch last. The arrow starts where the profile
  was tapped (`profileTap_`), and on touch a finger drag that starts on the
  selected profile (or a single selected flat face for Push/Pull) drags the
  active arrow along its axis through the pressed point
  (`selectedRegionAt`, `drag_.region`); a mouse drag there orbits.
- **Sketch framing:** `startSketch` on a face (its display mesh's box) or a
  construction plane (its drawn outline) calls `alignViewTo(plane, frame)`,
  which fits that box and the sketch into the part of the view the sketch's
  controls leave free (`frameInsets`, from Main.qml: below the tool bar,
  above the hint over the phone's tool strip, right of the desktop palette)
  with a margin of 1.15 on touch, 1.6 with a mouse, never closer than 10 mm
  across. On a phone a 20 mm face then spans ~16 px/mm: the sketch grid and
  the arrows snap in 1 mm (the fitted view gave 6 px/mm, 2 mm steps).
  With several faces selected (touch taps add) Sketch uses the last flat one.
- **Edges under a sketch on touch:** in `pickAt`, an edge of the sketch's
  host body lying in the plane of the sketch region under the tap, or an
  edge of the pocket seen through a used sketch's region, wins only within
  a mouse's reach (6 px); beyond it the tap goes to the region (unused, not
  behind the surface) or to the face seen through it (the pocket's floor).
  Elsewhere, and under a sketch on no body (a base plate outline on the
  ground around a box), edges keep a finger's 18 px (TD-83).
- **A cancelled manipulator drag** (a pinch or two-finger pan whose first
  finger had already moved the arrow, the profile or the face) puts the
  value and the active handle back (`drag_.valueBefore`, `cancelPointer`).
- **Loft:** Shift-click (any tap on touch) adds profiles of the same sketch,
  or of another sketch whose plane differs from the last profile selected
  (a loft's next section, in selection order); a profile of another sketch
  in the same plane starts a new selection (they could neither extrude
  together nor loft). Profiles of several sketches arm nothing: the
  selection's actions offer **Loft** when they do not all lie in one plane
  (`profilesOnSeveralPlanes`, plane arithmetic only). Loft (the action, or
  `runTool("loft")` from the Create palette, which explains what to select
  otherwise) sets `profileOperationKind_ = Loft`; `rebuildOperation` then
  makes a `LoftOperation` from the selected sections and previews it at once
  (no value, no handles: its actions stay in the selection bar, like
  Mirror's). Smooth / Straight and a chosen mode live in the controller
  (`loftRuled_`, `loftMode_`) while the selection lasts, so a tap that adds
  or removes a section (not an Apply: `click` skips the apply-before-select
  for a loft and a profile under an additive press) rebuilds the loft with
  them. The host is the (shown) host body of the first section, in
  selection order, whose sketch lies on a body's face (not necessarily the
  first section): an automatic join, or a new body when the preview's join would not touch it
  (`reconsider`, `commitNeedsPreview`); without a host always a new body.
  A profile's extrusion arrow (armed by the first click) often points up
  through the next profile on screen: a press on an untouched extrusion's
  arrow (value 0) released without moving, over a profile on another
  plane, is a click on that profile (`pointerRelease`, `Drag::travel`).
  The arrow starts where the profile was clicked, so a click under the next
  profile puts it there. A small profile sketched on a construction plane
  seen from afar has the plane's outline within a finger's reach all
  round: in `pickAt` a tap inside a profile of a sketch on that plane takes
  the profile unless the outline is within a mouse's reach (6 px).
- **Touch:** `TouchGestureRecognizer` (Qt-free) turns touch frames into
  intents — one-finger pointer press/move/release and double-tap, two-finger
  pan/pinch once they move past a threshold, quick two/three-finger taps as
  undo/redo; `ViewportItem` only converts `QTouchEvent`s. A double-tap pairs
  two quick still taps (lift to touch within 0.35 s, within 32 px). Its two
  taps have already clicked by the time it arrives, so
  `InteractionController::pointerDoubleClick` works on the selection from
  before its first press (`PressMemo`, kept for the last two left presses;
  Qt's mouse double-click uses the same memo) and toggles the body under it
  into that selection; with no press on record it takes the selection as it
  is. Two taps on two different bodies stay two taps (each one's click
  stands); a pending value is applied first unless a click of the
  double-click was a pick for the tool (`PressMemo::toolPick`: Mirror's
  plane, Align's target, Rotate's axis, a hole's spot), as a single click
  there never applies; Qt's second mouse press is kept as a pending drag
  (`Drag::doubleClicked` only stops its click), so a drag after a
  double-click still orbits. On touch and pen, a tap on a body while bodies are selected toggles
  that body (not a face), and a tap in the outer part of a Move arrow's
  finger zone on an unselected body is that body's tap (`tapBesideHandle`;
  never after a drag, a ring's included);
  a finger's press on an arrow moves nothing until it passes the drag
  threshold. Pen mode (turned on
  by the first pen press, or the Pen switch) makes finger presses
  navigation-only; a finger tap on the model or in a sketch that pen mode
  ignores shows `kPenFingerHint` (at most every 10 s). **Pen (Apple
  Pencil):** Qt's iOS plugin delivers it as tablet events and Qt turns
  those no item takes into mouse events (a hover into a Qt Quick hover
  event that no longer names the pen). `ViewportItem` watches the window's
  tablet events: a press or release feeds `interact::PalmRejection`
  (Qt-free, steady-clock seconds), whose filter drops, for their whole
  life, finger touches that begin while the pen is down or within 0.5 s
  of it lifting, before `TouchGestureRecognizer` sees them; touches down
  when the pen lands are ended (`TouchGestureRecognizer::abandon`: a
  pending one-finger press is cancelled, a pan stops, no undo tap). The
  last tablet hover position marks a hover event as the pen's, so the pen
  hovers with its own tolerances (`InputProfile`). The controller keeps
  the pen and the fingers apart too: a finger pressing during a pen drag
  is ignored until it lifts, the pen's press cancels a finger's drag, and a
  system touch cancel ends only a finger's press (`cancelPointer(device)`).
  The sketch loupe is for fingers only. `AppController::touchMode` (on after a touch, off after a
  real mouse click, on from the start on iOS/Android, `--touch` on the
  command line) makes `Theme.controlHeight` 44 and shows the Pen switch. The
  flag itself lives in `InteractionController::touchLayout()` (AppController
  only reads and sets it), so the on-canvas targets of the sketch session and
  the QML controls can never disagree. **Touch wording:** hints, prompts and
  messages are written for mouse and keyboard; in the touch layout
  `interact::touchWording()` (Qt-free, `interaction/TouchWording`) rewrites
  them — hand-written versions of known sentences ("Shift-click adds more" →
  "tap more to add them", "Esc ends the line" → "tap Line again to end the
  line", "Enter applies" → "✓ applies") and word rules (click → tap) —
  for messages at their source in the interaction layer
  (`InteractionController::forInput`: tool explanations, the sketch
  session's messages, instructions returned in a `Status`), and through
  `touchWording()` in `Main.qml`'s `hintText()` for hints and prompts. Only
  the app's own texts are reworded: `AppController::notifyMessage` passes
  messages on as they are, so a file, project or body name in one ("Exported
  Click lid.stl") is never changed. The help card has a touch text per row
  (`Theme.touch`). `tests/test_touch_wording.cpp` collects every sketch
  hint, tool explanation and operation prompt, the QML hints and the help
  rows, and fails on a mouse or keyboard word left in a touch text. No
  information lives only in a tooltip (tooltips are off in the touch
  layout; what they said is on the help card). A finger or pen tap on
  empty space gives up an Align or Mirror still waiting for its target (a
  mouse keeps waiting).
- **Window-size layout (phones, Split View):** the QML layout follows the
  window, not the device. `Theme.compact` (window narrower than 600 or
  shorter than 500 logical px, bound live from `Main.qml`) turns the
  Create/Modify/Combine palette and the sketch's Draw/Edit palette into a
  strip along the bottom edge that scrolls sideways (the same buttons and
  object names: a `GridLayout` whose `flow` switches), hides the Model panel
  behind a **Model** button (it slides in from the right; `historyOpen`),
  folds the view buttons into a menu behind a **View** button next to the
  view cube (`viewMenuOpen`; the same buttons, in columns when short),
  makes action rows scroll sideways (`ScrollRow.qml`) and the hint one line
  (a tap shows all of it). Positions derive from the window size
  (`Main.stripTop`, `bottomStackTop`), never from each other in a circle.
  **Safe areas:** `Theme.safeTop/Right/Bottom/Left` come from Qt's
  `SafeArea` attached type (Qt 6.9+: the Dynamic Island or notch, rounded
  corners, the home indicator), or from `--safe-area` on the desktop;
  controls keep `Theme.insetTop/...` from the window edges while the 3D view
  fills the whole window (`ApplicationWindow` padding 0). Overlays center
  their cards in the safe rectangle. Regular windows (desktop, iPad full
  screen) look as before.
  **A window that changes live** (a phone turned, Split View, the iPhone
  Duo folded or unfolded: 466x678 outer, 951x669 inner with an 84 pt side
  bar of status icons on one side, docs/IPAD.md): state lives in the
  controller and in window properties, not in the layout, so nothing is
  lost (`historyOpen` closes only when the history empties, not when the
  Model button goes away). `Main.windowChanged()` (size and safe-area
  changes) re-places an open keypad and, on touch, calls
  `revealSelection()`: when the selection is out of sight, or (a regular
  window) the value box sits within its margin of it, the view moves the
  selection into the largest room the controls, the value box and the
  keypad leave (`interact::largestFreeRect`, a pure function;
  `InteractionController::revealKeepClear` uses the keep-clear bounds
  before clipping, so a selection a fold left off screen comes back); it
  also runs when the value box's placement changes in a regular touch
  window. A short phone held upright docks a keypad of 44 pt keys
  (`NumericKeypad.shortKeys`); a narrow value box narrows its field; the
  sketch's tool bar goes beside the top bar when it fits before the Model
  panel, else below the top bar (right of the palette in a regular
  window); the regular sketch palette ends above a stacked hint
  (`paletteMaxBottom`). `ui/WindowMetricsLog` logs one Info line (so it
  is in Logs/openshape.log on iOS) per settled change of the window's
  size, pixel ratio, safe area (or `--safe-area`'s), layout
  (`Main.compactLayout`) or screen; the line is a pure function
  (`ui/WindowMetrics`, tested in `test_uistate`).
- **Where the value chip goes** (`interaction/OverlayPlacement`, Qt-free):
  the chip never covers the **keep-clear rectangle**
  (`InteractionController::keepClearRect`, exposed as
  `AppController.keepClearRect` with `viewChanged`): the screen bounds of
  the selection (face triangles and edge polylines of the display mesh, a
  body's or profile's mesh box corners), the same bounds moved by the
  operation's shifts (`Operation::carriedSelection`: by default the active
  arrow's base to its tip, a pushed face; a Move's whole translation, since
  each arrow's base already carries the other axes' travel; both ends of a
  symmetric extrusion; none for Revolve's arc or a head's diameter) as the
  operation has them now and as the preview on screen had them
  (`Operation::previewCarry`, from the worker's copy: while a newer value
  computes, the shown preview is of an earlier one, also ahead of the arrow
  after a drag back), the shown preview's box when it is itself what moves
  or is made (`Carry::wholePreview`: a moved, turned or aligned body, a
  mirror's or pattern's copies, a new body; the box is measured on the
  worker, `PreviewOutcome::bounds`), the arrows (with their head
  radius) and rings, a hole's position (Hole tool) and the last press that
  could select or act (a left click, a tap, the pen: not a finger resting in
  pen mode, not a right or middle button) while the view and the selection
  it left are unchanged (what a press selects is recorded with it while its
  release is handled: `pressHandling_`, `notePressSelection`; a selection
  made another way, such as the Model panel, forgets it); clipped to the
  viewport; none in sketch mode. It reads display meshes (`SceneCache`),
  the preview's box and the operation's own members only, so neither it
  nor the chip's placement calls the kernel on the GUI thread during a drag
  (`AsyncPreview.ValueChipKeepsClearOfTheShownPreview`,
  `AsyncPreview.MovedBodyKeptClearWhileItsPreviewComputes`).
  `placeValueChip(input, previous)` is a pure function of rectangles (the
  area inside the safe insets, the controls to avoid with an 8 px gap, the
  chip's size, the tip, the keep-clear rectangle with a 10 px margin, 20 px
  on touch): **compact** windows dock the chip in the first spot beside
  the controls from the top (below the top bar; in landscape that is the
  top bar's row) or from the bottom (above the hint), on the side farther
  from the keep-clear rectangle (a clear side first, the bottom on a tie),
  and keep that side while it stays clear and always while an arrow or
  ring is dragged (`manipulatorDragging`), and below the top bar while the
  value is typed on a touch screen (`typing`: the field has the focus, so the
  on-screen keyboard covers the bottom); **regular** windows try right,
  left, above and below the tip (next to it, else on that side just past
  the keep-clear rectangle, the field level with the tip), then the free
  spot nearest each corner of the area (a first-fit search over the edges of
  the area and the obstacles: complete, so a free spot is always found when
  one exists), nearest to the tip first, and dock like a phone when none is
  clear. The previous spot is kept while it is still clear, so the chip
  moves with the arrow instead of jumping; `InteractionController::placeValueChip`
  remembers it per selection and operation (a new selection, or the next
  operation after none, chooses afresh). The first placements of a new
  selection come while the chip is still being laid out (its actions
  appear, it grows), so until the tip or the keep-clear rectangle moves (or
  a drag starts) each one chooses afresh for the chip's current size. QML
  (`Main.qml`) passes the layout to `AppController.placeValueChip` from one
  binding and places the chip from the result, with the on-screen
  keyboard's rectangle (`Qt.inputMethod.keyboardRectangle`, while it is up)
  among the controls to avoid; a phone held sideways shows
  the chip as one row (`ValueChip.singleRow`: the actions beside the field).
  **Live sketch values** (`SketchSession::labels`): after a touch or pen
  input (or in the touch layout) the typed-value labels and inference hints
  whose box falls under the finger or the hand below it
  (`fingerShadow`: 56 px either side, from 36 px above the contact down)
  move above the finger, stacked (`keepLabelsClearOfFinger`), or beside it
  near the top of the window (a long stack starts higher, to end above the
  bottom inset), whole and inside the safe area (the window's
  safe insets reach the sketch through `AppController.safeInsets` ->
  `InteractionController::setSafeInsets` -> `SketchSession::setSafeInsets`).
- **Typed values wait for a pause** (`interaction/TypingPause`, Qt-free,
  the time passed in): keys typed into the value chip
  (`AppController.typeValueText`) or into a sketch's focused live value
  (`typeSketchValue`) go to `InteractionController::typeValue(target,
  text)`, which only keeps the whole text so far; it is parsed and
  previewed once typing pauses (`TypingPause::kPause`, 0.7 s: the UI's
  single-shot `QTimer` calls `advanceTyping()` at `typingDeadline()`), or
  at once when it is confirmed: `flushTyping()` (leaving the field, Tab /
  Next, a press in the view, an action, a commit, `setValueText` /
  `confirmValueText` for Enter; Esc in the value box, which leaves the
  field and keeps the value as before the pause). Cancelling the step,
  Esc while drawing (the shape goes), undo/redo, a new document, a new
  sketch tool drop it (`dropTyping()`). A refused text's message is
  `typedValueError()`; a sketch value's goes with its shape (Tab to the
  next value, a tap in the view, the shape finished or dropped). The acceptance runner waits for a
  pending pause like for a preview. Model panel values and sketch
  dimensions are applied only on Enter / ✓, so they never previewed per
  key. Tests: `test_typing_pause.cpp` (a test clock; worker jobs counted).
- **The numeric keypad** (touch; `interaction/NumericKeypad`, Qt-free, and
  `ui/qml/NumericKeypad.qml`): `keypadLayout(mode, hasNext, wide)` gives the keys
  (5 columns: digits, `.`, `+ − × ÷`, parentheses, mm / cm / in or °, ⌫,
  C, Next, ✓; digits only for a count; `wide`, a phone held sideways: 7
  columns and 4 rows, so it fits below the top row of controls), `pressKeypadKey(state, key, mode)`
  edits the text (a unit replaces the unit the text ends with; ⌫ takes a
  whole unit, never leaving `25m`; the value shown selected is replaced by
  the first key) and `typeIntoKeypad` adds a hardware keyboard's
  characters. QML reaches them through `AppController.keypadRows /
  keypadPress / keypadType`. On touch the numeric `TextField`s (value
  chip, sketch dimension editor, Model panel numbers) are `readOnly`, so
  they take no input method and the system keyboard stays down (checked
  in the acceptance run with an `ImEnabled` query on the focus object);
  the keypad types into its **client** (a JS object: `mode()`,
  `hasNext()`, `text()`, `replacing()`, `setText()`, `next()`, `done()`,
  `target()`, `keepClear`), attached when a field gains the focus and
  detached when it loses it; their `Keys.onPressed` passes a hardware
  keyboard's keys to `hardwareKey()`. A sketch's live values have no field:
  a tap on one (`AppController.focusSketchInput`) attaches a client that
  gives the keypad itself the focus (keys go to `SketchOverlay.handleKey`;
  it closes when the focus goes, e.g. a tap in the view) and shows the
  typed text in a display line, named (`sketchLabels[].name` from
  `sketchInputName`: "Width"; the live values show only numbers, and the
  touch hints say "tap the width or height"); its keys follow the live value
  (`sketchLabels[].keypadMode` from `keypadModeForSketchInput`: a count
  for sides and a pattern's count, degrees for a pattern's angle, which
  takes the value box's arithmetic, as do angle dimensions: `parseAngle`).
  A dimension's field closing because a live value took the keypad
  (`typeIntoInput`) leaves the focus with the keypad. The dimension field
  opens with its label's text; its check mark calls
  `AppController.setSketchDimension` when the text was changed and
  `keepSketchDimension` (`SketchSession::keepDimension`: the exact value,
  no history step for a dimension) when not. Losing the focus applies a
  changed text (refused: the field stays with its message) and calls
  `AppController.swallowViewPress`: when the focus went to the view,
  `ViewportItem::focusForPress` sees it and drops that press, its moves and
  its release (the tap only closes the field; TD-137). The field follows
  its label when the view moves (`viewChanged`), moving off the keypad; its
  message and a live value's message go above the keypad rather than under
  it. `pressKeypadKey`: × and ÷ on the value shown work on it (95 mm × 2),
  the other keys replace it.
  On iOS a read-only field gets Qt's `QIOSTextResponder`, a plain
  `UIResponder` without `UIKeyInput`, so no keyboard shows (Qt 6.11
  `qiosinputcontext.mm`). `placeKeypad` (pure): docked along the
  bottom in a compact window held upright; held sideways, in a bottom
  corner (away from the value box, else the other, else along the bottom
  beside a control), off the value box and the top row's buttons (the tool
  strip and the hint are not avoided there), else off the value box
  covering the fewest controls (the chip docks at the top while typing, and
  `InteractionController::revealKeepClear(region)` pans, zooming out if
  needed, so the keep-clear rectangle lies between them); otherwise beside
  the value box (below, above, right, left; centered on that side, then
  flush with either end), then a corner, clear of the value box, the
  controls and the keep-clear rectangle (`keepClearRect`, or
  `sketchScreenRect()` for a sketch's values), else docked. `Main.qml`
  places it when a client attaches and when the window changes size (not
  while the chip moves: no binding loop), and adds it to
  `chipObstacles()`. The Text tool's words keep the system keyboard;
  numeric fields ask for numbers (`Qt.ImhPreferNumbers`) wherever the
  system keyboard is used. Tests: `test_numeric_keypad.cpp`,
  `test_typed_values.cpp`; acceptance scenarios `numpad` and `typedvalues`.
- **Buttons:** only a left click (or tap) selects and applies a pending value;
  right/middle drags orbit/pan and their clicks do nothing in 3D. In sketch
  mode a right click acts like Esc (ends the line chain, then leaves the tool).
- **Tools and actions:** `contextActions()` lists what the selection offers;
  the UI shows them in the value chip while a manipulator is active and in the
  selection action bar otherwise (`barAction_<id>` object names, used by the
  acceptance run). `runTool(id)` backs the Modify/Combine/Construct palette
  (ids: pushpull, fillet, chamfer, shell, offset, hole, text, move, rotate,
  mirror, pattern, align, union, subtract, intersect, measure, axis, plane):
  it runs the tool when the selection fits and otherwise explains what to
  select (axis and plane always start, taking a fitting selection as a first
  pick).

## Measure (`measure/`, `ui/MeasureDevices`, `ui/MeasureController`)

FoldForm 0.4's measuring tools (docs/MEASURE.md): the screen as a ruler at
true scale, the iPhone Duo's hinge as a protractor and caliper, the motion
sensors as a level, a photo straightened onto a card or a sheet of paper,
ARKit's camera view, and the measurements kept for typing into value boxes.

- `measure/` (`openshape_measure`, Qt-free, `tests/test_measure.cpp`):
  `ScreenScale` (points per millimeter: a device table, the monitor's
  reported size, or a card calibration keyed by the screen's point size),
  `Homography` (a 4-point DLT with Hartley normalization; `PlaneRectifier`
  maps a photo to the surface of a reference rectangle, choosing the long
  side from the photo and never mirroring; `planRectifiedView` and
  `warpToView` draw the straightened photo), `StrokeFit` (resample, smooth,
  Ramer-Douglas-Peucker, greedy three-point arcs checked against every
  sample, one circle for a round closed stroke), `Fold` (hinge angle, bend,
  the caliper's 2 L sin(θ/2), `SteadyReading`: exponential smoothing and a
  hold when still), `Level` (gravity in the window's frame to slope, bubble
  and edge angle), `Outline`, `Measurement` (`MeasurementLog`, JSON).
- `ui/MeasureDevices.h`: the hardware as `std::function`s, empty where the
  platform has none (`platformMeasureDevices()`: iOS fills them in
  `src/ui/ios/`; the desktop returns an empty set), so the acceptance run
  can put in stand-ins and the desktop says what needs a phone.
- Scan (docs/SCAN.md), FoldForm's own photogrammetry, also in
  `measure/`. **Parked since 0.4.0**: the app offers no Scan tab
  (`MeasureController::scanOffered` is off); Photo's Part height and Height
  still use `ScanPose`, Import STL the mesh-to-body code, and the tests and
  the `measurescan` scenario keep the rest working. `ScanPose` (the focal length from the paper's homography by
  Zhang's constraints, or EXIF; poses), `ScanMask` (subject masks or the
  paper's colour model: object / background / unknown), `Scan` (`calibrate`:
  the paper's corner labelling chosen by silhouette consistency; `carve`:
  coarse-to-fine voxels, carved by confident background in a photo;
  `extractSurface`: Surface Nets, the bottom closed on the paper, Taubin
  smoothing, quadric decimation, a closed oriented mesh), `ScanStereo`
  (`refineWithStereo`: PatchMatch depth maps scored by ZNCC between
  neighbouring photos, geometric consistency, TSDF fusion inside the hull;
  only removes volume), `PaperDetect`, `MeshTools`, `ScanSynthetic` (a ray
  caster for the tests, the demo and the acceptance run). `runScan` chains
  them (`ScanOptions::stereo`). A mesh becomes a body through
  `geom::solidFromMesh` (sewing, coplanar faces unified) and
  `AppController::addMeshBody`, stored like an imported STEP body; the
  tessellation hides the facet edges of bodies made from meshes.
- `ui/MeasureController`: the workspace's state for QML (`app.measure`):
  the current screen's scale, the sensors (watched only while the
  workspace is open), the photo session (picked or opened, corners, the
  straightened image made on a worker thread), AR results, the
  measurements (AppSettings), and the calls that make geometry
  (`AppController::createOutlineSketch`, `createCircleSketch`,
  `createSizedBox`).

### Reference photos in the app

`AppController::addReferenceImage(file, mmPerPixel, plane)` (the Measure
workspace's straightened photo, whose mm per pixel is exact, or File → Add
Reference Photo… on the desktop, at an unknown scale) reads the picture with
`QImageReader` (EXIF orientation applied), keeps the file's own bytes when it
is a JPEG or PNG stored upright and at most 4096 px, and otherwise re-encodes
it (scaled to 4096 px, JPEG, PNG with transparency);
`InteractionController::addReferenceImage` pushes the command and frames the
view on it (`frameReference`, facing its plane outside a sketch). Set scale
(`startReferenceScale`, `ReferenceScaleOverlay.qml`): while it runs,
`ViewportItem` hands the left button, one finger and the pen to
`AppController::referenceScalePointer` (right / middle drags, the wheel and
two-finger gestures still move the view); the points are kept in the photo's
own coordinates (`referencePointAt`: the ray meets its plane), so they stay
on it as the view moves, a finger's point shows a loupe (a
`ShaderEffectSource` of the view, as the sketch's), and the real distance
typed scales the photo about its center (`scaleReference`, one undo step).

## Threads

- **GUI thread:** Qt events, QML, the interaction core, commands and
  recompute, meshing of changed bodies (`SceneCache`), file I/O.
- **Render thread** (Qt Quick's threaded render loop): `ViewportRenderer`
  copies the `RenderScene` in `synchronize()` while the GUI thread waits.
- **Preview worker** (`interaction/PreviewWorker`, one `std::thread`, owned
  by `InteractionController` after `enableAsyncPreviews`, which the app
  calls): computes and meshes previews on document snapshots. Its log
  lines start with `[worker] `.
- **OpenCASCADE's own threads:** `BRepMesh` meshes faces in parallel inside
  one call.
- **The kernel lock** (`geometry/internal/KernelUtil.h`, TD-4): one thread
  at a time runs OpenCASCADE code. Every kernel entry takes it: the
  `OS_KERNEL_SIGNALS_TO_EXCEPTIONS` scope (so `guarded()`), and a
  `KernelLock` in the functions without one (volume, bounding boxes,
  `solids`, `isValid`, ...). It is recursive, and a scope releases at its
  end the locks a kernel fault jumped over. Meshing writes triangulations
  into faces and polygons into edges that other shapes share, and nearly
  every algorithm reads edges' lists of representations, so a lock around
  meshing alone would not do. With the lock held, OCCT's signal handlers
  are installed and removed by the thread that runs the kernel code (the
  Windows C runtime keeps them per thread): a fault on the worker becomes
  a failed preview like one on the GUI thread (tested). On Windows the
  handler is our own (`onKernelSignal`): OCCT's leaves a process-wide mutex
  locked after a fault, and a later fault on the other thread froze the app
  (`KernelThreads.FaultsOnTwoThreadsInTurnAreAllContained`). On POSIX
  (macOS, iPad) handlers belong to the process, so a kernel call installs
  a dispatcher instead that hands a fault to OCCT only when the faulting
  thread is inside a kernel try block (`Standard_ErrorHandler::IsInTryBlock`,
  per thread); a crash on any other thread meanwhile reaches the crash log
  and the system's crash report as before
  (`KernelThreads.FaultOnAnotherThreadDuringAKernelCallIsNotTheKernels`). The tight
  bounding-box cache in `ShapeData` is guarded by it too (a
  `std::call_once` would stay blocked after a fault jumped out of it).
  While a preview computes, a GUI-thread kernel call (a click on another
  face, a commit's recompute) waits for the worker's current kernel call;
  `geom::interactiveKernelWaits()` counts these waits and the log shows
  them ("gui: waiting for the kernel ... took N ms"). During a drag the GUI
  thread makes none.
- **Where the time goes** (bench_session, a 20-step push/pull drag on the
  249-face enclosure's rim): with previews on the GUI thread each pointer
  move blocked it for 133 ms on average, 259 ms at most; on the worker,
  0.1 ms at most. In the real window (acceptance scenario `previews`, a
  119-face tray) the longest pointer move went from 90 ms to 0.6 ms.
  `ViewportItem` times each pointer move (controller plus the QML updates
  it causes) and `AppController` logs slow ones and each drag's longest.

## Rendering (`render/`, `ui/ViewportItem`)

`ViewportItem` is a `QQuickRhiItem`, so the viewport is part of the Qt Quick
scene (QML overlays compose naturally) and runs on whatever backend Qt Quick
uses (Direct3D 11 on Windows by default, Vulkan/Metal/OpenGL elsewhere).
`ViewportRenderer` copies a `RenderScene` in `synchronize()` (GUI thread
blocked) and draws with 4x MSAA:

1. bodies (lit, two-sided shading), keyed by mesh key so unchanged bodies are
   never re-uploaded;
2. the ground (depth-tested, no depth write, pushed 1.5 px of depth away
   from the viewer so a body's bottom face on the ground hides it): soft
   **contact shadows**, the **grid** and the X/Y/Z **axes** (the orientation
   marker, the view cube, is QML: `AxisTriad.qml` from
   `AppController::viewCube`, see "View cube" below);
3. face highlights (hover, selection, and the orange Model-panel highlight
   with adjacent ranges merged) as **index sub-ranges of the body mesh** (no
   extra buffers);
4. edges as screen-space expanded quads (constant pixel width, depth bias);
5. sketches: profile fills (cached meshes), curves batched per style, point
   markers as zero-length line quads; the sketch being edited draws on top.
   Construction axes and planes come through the same path
   (`addDatumDrawing`: one `RenderSketch`, style `Reference`, orange; an
   axis as dashes across the model, a plane as its outline plus a
   two-triangle fill flagged `reference`, cached per plane position; hover,
   selection, the Model-panel highlight and the Axis / Plane tool's preview
   use the sketch styles; a failed one is drawn as a conflict);
6. manipulator arrows and rotation rings on top (no depth test), sized in
   screen pixels.

**Lighting** (`core/Lighting.h`, evaluated in world space by `mesh.frag`):
a sky/ground hemisphere ambient (0.72 for a face turned up, 0.44 turned
down) and a key light at a fixed 50 degree elevation make up-facing faces
the lightest and down-facing ones the darkest from every angle; the key
light's direction around the vertical stays 50 degrees to the viewer's
left (a turntable rig: with lights fixed in the world, some turn of any
box shows two sides in the same shade, and a part seen from behind is in
shadow), so the two sides of a box always differ, the left one lighter; a
faint fill from the viewer and a soft Blinn highlight (strength 0.08,
exponent 40) show curvature. Two-sided without relying on winding: a normal
turned away from the viewer (the eye minus the fragment in perspective, the
view direction in orthographic) is flipped. The acceptance scenario
`shading` measures it on the rendered window (face centres of a cube, a
rounded cube and a plate, 10 views x 2 projections): faces meeting at an
edge differ by at least 21 of 255 levels (it was 0-1 for the two sides in
the isometric view before), tops are lighter than sides, undersides darker,
nothing below 70 or above 229 (the background is ~237). On whole models
(`--face-contrast`: every visible face's median shade; the `committed`
box, `rounded`, `bracket` and `enclosure` demos from 7 views: iso,
orbiting, from behind, low, high, below), the faces meeting at a sharp
edge differ by at least 20 levels, median 47, in both projections; with
the earlier view-space lighting it was 1, median 30, and 11 of 88 pairs
under 8 levels (the two sides seen at once in the isometric, orbiting and
back views). Faces range from 94 (an underside) to 208.

**Depth bias** (edges, sketch curves and fills over faces; the ground
behind them): a point is moved along its view ray by N device pixels' worth
of depth at its distance (`biasedClip` in the vertex shaders: scale by
1 - N x pixel size at depth 1 in perspective, shift z in orthographic).
It replaced a fixed offset in normalized depth, which in perspective came to
~30 mm at the model and showed hidden edges through the body.

**Grid** (`shaders/grid.vert` / `grid.frag`, one quad on z = 0): minor and
major lines computed per pixel from the world position (anti-aliased with
screen-space derivatives), fading out between half the grid's radius and
the radius, with distance from the eye in perspective (the far side, towards
the horizon, first), where neighbouring lines come closer than ~10 px (a
receding plane: no moire) and when the plane is seen nearly edge-on. The
interaction layer picks the spacing (`snapIncrement` for ~14 px on the
ground below the target: in perspective the target can sit on a tall part's
top), the center (on a major line near the target) and the
radius (`InteractionController::groundGrid`: about a view's width around the
target, at least twice the distance to the visible bodies' farthest
footprint corner, so the lines under a model never fade). The axes are
line quads in the line shader's fading mode, reaching 1.5 times the grid's
radius (near the eye they fade too: the Z axis seen from above); the Z
axis's half on the far side of the ground is drawn at 30 % (drawn fully,
the part below the ground read as a line on the ground running towards the
viewer). The
`perspective` scenario follows a major grid line across the fade on the
rendered window, in both projections, and checks that it falls smoothly to
nothing (a hard border shows as a step of 17-24 levels).

**Contact shadows** (`interaction/ContactShadow`, `shaders/shadow.vert`):
the triangles of a body's lowest faces that face straight down (its exact
footprint: an L-shaped part casts an L), flattened onto the ground and drawn
as 37 faint instances spread over a disc (the center and three rings of
12), which add up to a blurred footprint; strength 0.22 when resting on the
ground, fading out as the body rises to half its footprint size, blur 8 %
of the footprint (0.5-6 mm) plus half the height. Not drawn when the eye is
below the ground. Computed once per uploaded mesh.

All shaders share one uniform block (`UniformData`: matrices, colour,
per-draw parameters, eye, pixel scale, lights, grid and fade parameters);
all draws share one dynamic uniform buffer with per-draw offsets.

Sketch labels (dimensions, sizes, live inputs, inference hints, constraint
glyphs) are QML items positioned from `SketchSession::labels()` screen
coordinates. Dimension and size labels (`dimensionLabel_<id>`,
`sizeLabel_<curve id>`) take a tap (at least 44 px in the touch layout) and
open the `dimensionEditor` on them; for a size it applies through
`setSketchDimension` with the curve's id (ids of entities and constraints
share one counter per sketch).
Constraint glyphs (H, V, ∥, ⊥, =, T, …; not for dimensions, and hidden while
a shape is being drawn) sit beside their geometry, on the outer side of a
line, and slide along it to stay clear of each other, the dimension labels
and the points; a glyph with no clear spot nearby is left out until the view
is zoomed in. Dimension labels count as pills (about 7.5 px per character
plus padding, 24 px high), not points. The glyph items take no input: with
the Select tool `SketchSession` resolves a click or tap itself — a point or
curve within pick reach wins, and only then a glyph whose square target
(24 px, 40 px in the touch layout) holds the pointer — so a glyph never
steals a tap meant for the geometry beside it, and drawing tools ignore
glyphs. A glyph's center stays out of pick reach of points and curves, so
tapping the glyph itself always reaches it. Clicking one selects the
constraint (`constraintIcon_<id>`), never mixed with geometry, and its
geometry is highlighted; Delete removes it.

Reference photos (`RenderReferenceImage`: the picture, its four corners,
its plane's front normal, opacity, an outline while its Model panel row is
hovered or open) are textured quads (`shaders/photo.vert` / `photo.frag`)
with their own shader resource bindings (the shared uniform block plus the
picture's texture and a linear sampler, trilinear across generated mipmaps):
each picture is decoded (`QImage::fromData`) and uploaded once per
`ReferenceImageData::key` and released when the photo leaves the scene. They
are drawn after the bodies and the grid, before edges, highlights and
sketches, alpha-blended at their opacity, depth-tested (`LessOrEqual`)
without depth writes and pushed `kGroundBiasPx` behind their plane along
the view ray, as the grid is: a body in front hides a photo, a face lying on
its plane always wins (from both sides, so it never z-fights), and sketch
curves and fills on the plane, pulled towards the viewer, draw over it. The
quad is not culled: from behind its plane the picture shows mirrored, at
half its opacity and half grey.

Shaders are GLSL 440 compiled by `qt_add_shaders` into `.qsb` packages
(SPIR-V, HLSL, MSL, GLSL), so they run on Direct3D 11 and on Metal (macOS,
iPadOS) unchanged.

## History panel

`InteractionController::historyRows()` flattens sketches, construction axes
and planes (kind `datum`: what they are made from, a failure's reason, the
offset plane's distance or the angled plane's angle as parameters), bodies
and each body's features into rows (name, detail, status — ok, warning,
failed, blocked, suppressed — explanation, editable parameters: lengths,
angles, counts, and strings such as a Text step's words, `Parameter::isText`,
which `setFeatureParameter` takes as typed; a string with `choices`, a
loft's Smooth / Straight, is a row of buttons `historyChoice_<id>_<key>_<choice>`
in `HistoryPanel.qml` that pass the choice to `setFeatureParameter`).
Clicking a datum's row selects it (`selectDatum`); Hide / Show and Delete
push `EditDatumCommand` / `DeleteDatumCommand`, and `setFeatureParameter`
edits a datum's value when the id is a datum's. Reference photos come after
the construction geometry (kind `reference`, a photo icon; `InteractionReferences.cpp`):
Width, Opacity (percent, the keypad's digits), Rotation, X, Y and the Plane
(choices: Ground, Front, Right and the construction planes by name), edited
through `setFeatureParameter` like a step's (`setReferenceParameter`), Set
scale (`historySetScale_<id>`), Hide / Show and Delete; a photo whose picture
is missing from its file is marked failed. Hovering or opening the row
outlines the photo (and shows it when hidden).
`AppController` gives QML new rows (`historyChanged`) and a new action list
(`contextActionsChanged`) only when they differ from the last ones: a new
list rebuilds the panel's delegates, and most state changes (a drag step, a
preview arriving) change neither (TD-18). Hovering a row
calls `setHistoryHighlight(id)`: bodies and base features highlight the whole
body, other steps their new faces (`facesCreatedBy`, falling back to
`facesChangedBy`), sketches draw highlighted even when hidden. Clicking a
body row calls `selectBody(id, additive)` (Shift toggles); a tap on it in
the touch layout calls `addBodyToSelection` (`BodyPick::Add`: adds, never
takes out, so tapping the row again to fold it keeps the body selected). The QML `HistoryPanel` edits values through
`setFeatureParameter`, which pushes a `SetParameterCommand` in *keep-failed*
mode: an edit that breaks a later step is kept, the step is marked failed
with its user message, and undo restores the value. Base features cannot be
deleted or suppressed; sketches used by features cannot be deleted, and
neither can hidden bodies other bodies are built from (Delete on a shown one
hides it).

## Files (`io/`)

`.openshape` = ZIP: `document.json` (source of truth; construction axes and
planes in `datums`, loaded before sketches and bodies), `metadata.json`,
`imports/<step>.brep` (the geometry of Imported steps: source of truth,
also in recovery copies), `geometry/<body>.brep` (cache), optional
`thumbnail.png` (written on Save: `InteractionController::renderThumbnail`
draws the visible bodies' display meshes on the CPU — `interaction/Thumbnail`,
a z-buffered rasterizer with the viewport's lighting and edges, 2 x 2
samples per pixel, isometric and framed, independent of the current view,
the GPU and any window, so automated runs and iPadOS behave the same; the
UI encodes it as PNG. Measured: 18 ms for the 21-body, 1528-face model whose
full save takes 134 ms; `io::readProjectThumbnail` opens the ZIP directory
and reads only that entry, for the start screen). `documentFromJson` takes an `EntryReader` for the imports;
the loader checks each against the hash, validity and volume its step
recorded before any modeling sees it (the BRep text is read with stream
exceptions on: OCCT's reader looped forever on a cut-off text). Imported
geometry has a budget shared by importer, writer and loader
(`doc::kMaxImportedBodyBytes` per step, `doc::kMaxImportedGeometryBytes`
per project): `importBodies` refuses parts beyond it, `buildProjectArchive`
refuses to write more, and `loadProject` reads each `imports/` entry at
most once (an entry named by two steps is refused) and no more than the
budget in all. Versioned with a
migration table; newer versions are refused with a clear message. Readers
treat files as untrusted: size limits, entry-name validation (no traversal),
a JSON nesting limit (256), strict JSON schema checks (a wrong type is an
error, never a thrown exception; `loadProject` also catches any that slip
through), duplicate-UUID rejection; nothing is extracted to
disk. Saves are atomic (temp file + rename). See
[docs/FILE_FORMAT.md](docs/FILE_FORMAT.md). `saveProject` is three steps
(`serializeProject` reads the document on the GUI thread;
`buildProjectArchive` and `writeFileAtomically` only use strings), so the
slow parts could move to a worker thread.

**Recovery copies** (the owner's choice: the user's file changes only on
Save). `io/Recovery` (Qt-free) stores, per running app instance (a
*session*), `<session>.openshape` (a project file without the geometry
cache) and a JSON sidecar (original path, title, time, app version) in
`<AppLocalData>/recovery/`; it lists copies, finds orphans through a
caller-supplied "is this session alive?" check, adopts and removes them.
`ui/RecoverySession` answers that check with `QLockFile`s: each instance
holds `<session>.lock`; a lock whose process is gone is stale, and taking it
also stops a second instance from offering the same copy. `AppController`
watches `UndoStack::revision()` (bumped by push/undo/redo/clear) on every
`stateChanged`: while `dirty()`, a copy is written 3 s after the last edit,
at least every `recoveryInterval` (Preferences; 0 = off), and at once when
the app stops being the active one (`applicationStateChanged`: another
window, or the iPad home screen, after which iPadOS may end the app). Save, New,
Open, undo back to the saved state and "Don't Save" (closing the window
calls `discardUnsavedWork()`) remove it. **The rule at exit:** the copy is
deleted only when the user let go of the work. `endRecovery()` (on
`aboutToQuit`, and from the destructor for exits that skip it, such as
iPadOS unwinding out of `exec()`) keeps it when the document still has
unsaved changes that were not discarded: it brings the copy up to date and
sets `RecoverySession::setKeepCopy`, so the session's destructor releases
the lock but leaves the files, and the next start offers them like a
crashed run's. Any exit that does not go through the window's close
question (iPadOS ending the app, Windows logging off, `QCoreApplication::exit`)
therefore keeps the work. At startup (not in automated runs)
`checkForRecovery()` fills `recoveryItems`, which `RecoveryOverlay.qml`
shows; Restore opens the copy as an unsaved document (`UndoStack::setModified`)
with its original path and adopts the file as this session's copy (the copy
is moved; its sidecar is written anew from what the prompt showed, so a
sidecar another program holds cannot lose the original path).
Measured (bench_session): a copy of a 21-body, 1528-face model takes about
8-10 ms on the GUI thread (a full save with the geometry cache: 234 ms), so
no worker thread is used.

**Settings** (`ui/AppSettings`, QSettings): preferences (default unit for
new documents, sketch grid snapping, recovery interval, the hole allowance
for 3D printing: `InteractionController::setHoleAllowance` passes it to the
Hole tool and the counterbore / countersink presets, and an open tool
showing a preset follows at once; a typed diameter stays as typed), the view's
projection (`view/perspective`, set by the View buttons' toggle), recent files
(`io/RecentFiles`: most recent first; the menu shows the 10 newest that
exist, and a file that is gone never pushes an existing one out; the File
menu rereads the list as it opens, `refreshRecentFiles()`; with an app
folder, entries into its old location — iOS gives an updated app a new data
folder — follow it, `io::rebasedIntoFolder`, as does a recovery copy's
project path) and the
window's place (frame + client rectangle + maximized; restored by client
area and clamped to today's screens by `fitToScreens`). `main.cpp` points
QSettings at a temporary INI file (and recovery copies at a temporary
folder) for `--acceptance`, `--demo` and `--screenshot`, or at
`--data-dir`. `app/CrashLog` writes one log line on an unhandled exception
(Windows, with module + offset) or `std::terminate`.

**Import STEP** (File menu, Ctrl+I): `AppController::importStep` reads the
file (`geom::importStep`), `InteractionController::importBodies` adds one
body per solid (an `Imported` base step, unique names, "Imported 1" when
the file has none) as one `CompositeCommand` and fits the view; the message
says how many bodies came in and what was skipped. `importStepAsProject`
does the same into a new document (the current one stays if the file
cannot be read). Native file dialogs cannot be clicked by the acceptance
run: `AppController::setNextFileChoice` hands it the file, and
`window.chooseFile(dialog, accept)` runs the dialog's accept code with it.

**Opening in the background** (TD-164): opening a project, a sample or a
recovery copy, and reading a STEP file, run through
`AppController::runInBackground(label, name, thumbnail, work, done)`:
`work` on a `QThread` (8 MB stack), `done` back on the GUI thread through a
queued `finished`. A project's work is `LoadedProject::read`: `io::loadProject`
(bodies added in the order they use each other,
`addBodiesInDependencyOrder`, so a Combine whose tool body is listed later
does not fail first) and a `SceneCache` filled with its display meshes,
which `InteractionController::setDocument` adopts. While it runs
`loading` is true: `LoadingOverlay.qml` (z 129) takes input at once and
shows its card (preview, "Opening", the name, a sweeping bar) after
160 ms; `Main.qml`'s `modalOpen` holds the shortcuts. A second open waits
in `waitingJobs_`. The open functions return once started; `then`
callbacks (`openProjectThen`, `openProjectFile`, `importStepFile`) carry
the outcome to callers that need it (staged copies removed on failure,
Open Recent's list). The log says "opening <name> took N ms (in the
background)". The acceptance runner waits while `loading`, and
`AcceptanceRunner::waitForOpen` waits after an open called inside a step.

**Menus and icons** (TD-9): `AppMenu.qml` (a white card, hairline edge,
`RectangularShadow`, fading in; only opacity animates, so rows are where
the acceptance run clicks them), `AppMenuItem.qml` (a `LineIcon`, the
label as plain text, a muted `detail`, the shortcut text or a sub-menu
chevron, `destructive` in red) and `AppMenuSeparator.qml`. `LineIcon.qml`
holds the original icon set as 24-unit SVG paths, stroked by a
`QtQuick.Shapes` `Shape` with the curve renderer (sharp at any scale);
`ActionButton.iconName` (with `alignLeft` in the palette column) puts one
before a button's label. Colours and radii are `Theme.qml` tokens (card,
cardBorder, shadow, panelShadow, menuHighlight, iconColor, ...); `Panel`
draws a soft `RectangularShadow` beneath itself (`elevated`).

**Home** (the start screen, `HomeScreen.qml`, z 90: over the model and
its panels, under dialogs and the restore prompt): `AppController::homeVisible`
is set by `main.cpp` at launch without a file (never in automated runs; the
`home` demo scene shows it) and by File → Home; New, Open, opening a
recent project, importing as a project and restoring a recovery copy clear
it (Esc and Back return to the open document). `homeProjects` lists the
recent files with name, folder, date and a preview source, and on iPadOS
also the projects in the app's Documents folder (`io::homeProjects`). The
folder of a project in the app folder reads "OpenShape (Files app)" (or
"OpenShape → Sub (Files app)" below it), as the Files app shows it, not the
sandbox path (`io::homeFolderLabel`).
Previews come from `ui/ThumbnailProvider` (`image://thumbnail/<mtime>/<path>`,
loaded off the GUI thread with `io::readProjectThumbnail`; the time stamp
makes a re-saved project show its new preview). The path in the source is
base64url of its UTF-8 (`ui/ThumbnailSource`, Qt Core only, tested in
`test_uistate`): Qt hands a provider its id partly percent-decoded, which
broke percent-encoded paths outside ASCII. Cards are the tap
targets; ⋯, a long press or a right click open the card's menu:
Rename… (`renameProject`; the name is checked as it is typed,
`projectNameProblem` / `io::projectRenameProblem`; the recent list keeps
the entry's place, `io::withRenamedRecentFile`; the open project takes the
new path and title), Duplicate (`duplicateProject`: `io::duplicateProjectFile`
copies the file byte for byte as "Name copy" / "Name copy N", verified by
size, and puts it first in the recent list), "Remove from list"
(`removeRecentFile`, `io::withoutRecentFile`) and Delete… (`deleteProject`).
The name rules and file operations are Qt-free in `io/ProjectFiles`
(tests/test_project_files.cpp). Delete is offered (`deletable` in
`homeProjects`) for projects inside the app folder (`io::isInsideFolder`)
and, on the desktop, for recent projects; it moves the file to the system
trash through `AppController::TrashHandler` (`QFile::moveToTrash`: the
Recycle Bin; on iOS Qt calls NSFileManager `trashItemAtURL`, which moves a
file in Documents to `Documents/.Trash`, the Files app's Recently Deleted).
When the trash fails, a project in the app folder comes back as
"permanent" and Home asks again, saying it cannot be undone, before
`io::removeProjectFile`; any other project stays. The file must be gone
afterwards (the invariant checked). On Windows Qt stops the shell when an
item would be deleted instead of recycled (a drive without a Recycle Bin:
seen failing, file kept, on a subst drive), so the trash never deletes for
good there; and a handler that reports success without a place in the
trash (`trashedAt` empty) is reported as "deleted for good", never as
"moved". Renaming the open project with unsaved changes rewrites its
recovery copy at once, so the copy names the new file. Deleting the open
project replaces it with a new document and keeps Home; both cards close
when Home hides. The acceptance run's `homeprojects` scenario puts a
stand-in trash in (a temporary folder, then one that fails, then one that
removes without a trash place), so no run touches the Recycle Bin. The grid takes as many
columns as fit (two on a phone in portrait) and gets denser in short
windows (a phone in landscape). While Home is shown the keys for the model
(Undo, Redo, Ctrl+D, B, K, F, Delete) do nothing, and closing an overlay
over it (Help, About, Preferences, the unsaved question) gives the keys
back to Home (`focusViewUnlessPanel`).

**Messages** (`AppController::message`, the toast in `Main.qml`) are drawn
above everything, Home and the dialogs included (z 130; they take no
input), and wrap to the window's width (a phone). Every `Text` that shows
a string from a file (body, step and sketch names, sources, messages,
project names and folders, recent files) sets `textFormat: Text.PlainText`:
Qt's automatic format would render markup in a STEP product name as HTML
(and could load remote images).

**Dialogs are overlays** in the window, not native message boxes (touch-sized,
clickable by the acceptance run): `UnsavedOverlay` (Save / Don't Save /
Cancel before New, Open, Open Recent, Restore and closing),
`RecoveryOverlay`, `PreferencesOverlay`, `AboutOverlay` (with
`LicensesOverlay` above it), `HelpOverlay`.
While `UnsavedOverlay` or `RecoveryOverlay` is shown (`window.modalOpen`)
the window's shortcuts are disabled, as behind a native modal dialog, and
`UnsavedOverlay.ask()` ignores a second request: the pending action is the
one the user is being asked about.
Only file choosers stay native (`FileDialog`) — on the desktop. On iOS and
Android (`AppController::savesToAppFolder`: the app's Documents folder,
which the Files app shows; `--app-folder` on the desktop) there is no save
dialog: `SaveNameOverlay` asks for a name (`projectFileBaseName` makes it a
safe file name) and `saveInAppFolder` writes `<folder>/<name>.openshape`;
exports go to `<folder>/Exports/<title>.<ext>` (`exportToAppFolder`); Open
stays Qt's `FileDialog` (the system document picker there). After a menu or overlay
closes, `focusViewUnlessPanel()` gives the keys back to the view (Qt left
them on a hidden menu separator after the Open Recent sub-menu).

**Share sheet** (iOS; `ui/Share.h`): `AppController` holds a
`ShareHandler` (`setShareHandler`; `canShare`), at start
`platformShareHandler()`: on iOS `src/ui/ios/ShareSheet.mm` (Objective-C++,
ARC, compiled for iOS only; `enable_language(OBJCXX)` there) presents a
`UIActivityViewController` for the file from the window's view controller
(the `QWindow`'s `winId()` is its `UIView`), on the main thread, as a
popover at the anchor on an iPad; elsewhere it is empty. After an export
into the app folder `exportToAppFolder(format, anchor)` shares the file;
File → Share Project… (`window.shareProject()`: Save first, the name prompt
for a new project, then `shareProject(anchor)`) shares the project file.
The anchor is the File button's rectangle in window coordinates (= UIKit
points). The sheet's end comes back once (`ShareOutcome`): sent and closed
are logged, a failure becomes a message. The acceptance run puts a stub in;
`AcceptanceRunner` restores the platform's for each scenario.

**Unlimited projects** (the App Store purchase; `ui/Store.h`,
`ui/Purchase`, Qt Core, tested in `test_uistate` / `test_purchase.cpp`):
the free iOS app keeps `kFreeProjectCount` (1) project in the app folder;
an in-app purchase (product `<OPENSHAPE_BUNDLE_ID>.unlimited`,
`kUnlockProductId` in the generated `core/Version.h`) lifts the limit.
Like the share sheet, `AppController` is given a `ui::Store`
(`setStore`): at start `platformStore()`, on iOS `src/ui/ios/StoreKitStore.mm`
(Objective-C++, ARC, StoreKit 1: `SKProductsRequest` for the price,
`SKPaymentQueue` with a transaction observer added when the listener is
set, `restoreCompletedTransactions`, `finishTransaction` only after the
event reached the listener, `shouldAddStorePayment` → YES for purchases
started on the App Store page; every callback hops to the main thread),
null elsewhere: no store means no limit and no purchase UI. The store
reports `StoreEvent`s; `PurchaseFlow` turns them and the taps into the
sheet's state (loading, ready, buying, waiting for Ask to Buy, restoring,
failed, unavailable). The unlock is a QSettings flag on the device
(`store/unlimitedProjects`). Counting: `appFolderProjects` lists the app
folder's own `*.openshape` files (not Exports, Inbox, `.Trash`, hidden
files); `limitAllowsProject` lets one more in while fewer than the limit
are there besides the file being replaced. Gates: `newProject()` and
`importNewProject()` in Main.qml call `gateProject("new" / "import")`
before "Save changes?" and the file dialog; `saveInAppFolder` gates a new
name (`"save"`, its own file excluded); `duplicateProject`,
`importStepFrom(asProject)`, `openProject` (a copy brought in) and
`openIncomingFile` (`stagingAddsProject`, or a STEP file) gate in C++
before anything is copied. A refused action waits in `pendingProject_`:
once unlocked the sheet closes and C++ runs it again, or emits
`projectAllowed(action, argument)` for the window's (Main.qml redoes New,
Import or the name prompt's Save); Not now drops it. `PurchaseOverlay.qml`
is the sheet (z 128, over the name prompt); Home has a "Free version"
line (`projectLimited`), About a row with Unlock… and Restore purchase
(`storeAvailable`). `AcceptanceRunner` resets the store to none for each
scenario; the `purchase` scenario puts a stand-in in, the `store-iap`
scene (App Review's screenshot) a sample one.

**Files from other apps** (`ui/IncomingFiles`, Qt Core, tested in
`test_uistate`): `Info.plist` declares projects (Owner) and STEP files
(Alternate, imported type `org.iso.step`) in `CFBundleDocumentTypes`. Qt
6.11's iOS scene delegate turns `openURLContexts` into
`QWindowSystemInterface::handleFileOpenEvent` — after registering the URL
with its security-scoped file engine, which starts and stops the access
iOS granted around every `QFile` use — so a `QFileOpenEvent` reaches the
application object; `AppController::eventFilter` queues
`openIncomingFile(url)`. The file is staged at once through `QFile` only
(OpenCASCADE and the project reader open paths themselves, outside Qt's
engine): a project outside the app folder is copied into it (an identical
copy there is reused; another of the same name gets "Name 2"), a STEP file
into a scratch folder (`<temp>/openshape-incoming`, removed after the
import), and the system's copy in `Documents/Inbox` (Mail) is moved rather
than copied, an empty Inbox removed; a file inside the app folder is used
in place, and without an app folder (a Mac's Finder) every file is. Then,
with no unsaved changes, it opens (`openProjectFile`) or imports as a new
project (`importStepFile`); otherwise `incomingFileWaiting` makes Main.qml
ask "Save changes?" and continue with `openPendingIncomingFile()` (Cancel:
`dropPendingIncomingFile()`). A copy the staging made anew
(`StagedFile::created`, never one that was there already) is removed when
it is not used: the project cannot be opened (damaged, newer), the question
is cancelled, or another incoming file replaces the waiting one. The
document pickers' files take the same staging when there is an app folder
(`openProject`, `importStepFrom`): on iOS they lie outside the sandbox too.

## Testing

- GTest suites (`tests/`): core (units, UUID, math), geometry (measurable
  invariants: volumes, bounding boxes, face counts), document/commands/files,
  camera/picking/interaction including a **headless Milestone 0 script**;
  `test_uistate` (Qt Core, no window): settings, window placement,
  recovery sessions with real lock files, where files from other apps
  go (`ui/IncomingFiles`: copies, reuse, "Name 2", the Inbox, scratch
  copies, refusals) and the built-in license texts (`ui/Licenses`).
- Robustness suite (`test_robustness`): seeded random modeling sessions
  (`tests/StressHarness.h`: boxes, push/pull, fillets, chamfers, shells,
  sketches, extrusions, moves, rotations, mirrors, patterns, booleans,
  history edits, suppression, deletions; `tests/PortableRandom.h` makes a
  seed replay the same session with every standard library) checked for undo-all / redo-all,
  random undo/redo/edit interleavings and save/open equality (per body:
  volume, box, face count, history with parameters and status); a project
  file fuzzer (truncation, bit flips, broken JSON, wrong types, hostile
  numbers, broken references, unsafe entries: fail with a plain message or
  load a usable document); kernel crash regressions (`tests/data/`).
- `OpenShape --acceptance <dir>` (CTest `acceptance_gui`, label `gui`) drives
  the real application through Qt's platform input path — including clicking
  QML buttons found by `objectName` — and checks geometry after each step,
  saving screenshots. 147 checks, ~30 s (it moves the real mouse cursor):
  help card, the Milestone 0 script, save/open, exports, the Milestone 1
  bracket, a history edit, booleans through the Model panel and the action
  bar, Align, Rotate rings, Pattern, Mirror, two-/three-finger taps and the
  touch layout, the About box, trim/slot/fillet/offset in a sketch,
  symmetric and up-to-face extrusions, a fillet carried by a push, a hole
  resized by its diameter and deleted; `compact` (the window resized live to
  an iPhone's 402x874 and 874x402 with simulated safe areas: tool strip,
  Model panel, View menu, a box pushed by touch, Undo / Redo with their
  messages, a body row tapped twice, the sketch strip, then the iPhone
  Duo's outer display and a Split View half; the runner
  restores the run's window size for the next scenario); `duo` (the
  window resized live through the iPhone Duo's screens six times for each
  of a sketch with a width typed, a push/pull with a value typed, the
  keypad open, the Model panel open and Home: nothing lost, every control
  inside the safe area, the value box off the selection, the log line
  naming the size and insets); `chipplacement`
  (an edge on the left side of a box and a face, tapped or clicked at
  402x874 and 874x402 with the iPhone's safe areas, 1180x820 touch and
  1400x900: the chip is off the projected edge or face (with the margin),
  the arrow tip, the keep-clear rectangle and the controls, inside the safe
  area; on the phone it keeps its place while the arrow is dragged, its
  buttons work (Chamfer, Fillet, the edge's Select body, ✕, the field, ✓,
  and the face's Select body, out of sight until its row scrolls) and it
  docks below the top bar while the value is typed); `multiselect` (two
  boxes selected with real finger double-taps through Qt's touch path, at
  1180x820 and at 402x874 with the iPhone's safe areas: both selected,
  Union / Subtract / Intersect offered, Union applied (14000 mm³), a single
  tap adds a body, a double-tap takes one out; then the mouse's
  Shift+double-click); `numpad` (at 402x874
  with the iPhone's safe areas and at 1180x820, by touch: a box's top face
  and its value tapped, the numeric keypad instead of the system keyboard
  (the focused field takes no input method), keys of 44 pt and more,
  docked on the phone with the value box at the top and the face between
  them, beside the value box on the iPad and off the face, the value box
  and the controls; 1, 0, 0 tapped quickly previews nothing until ✓, which
  makes the box 100 mm high; a hardware keyboard types 25 + Enter into the
  open keypad's field; the Model panel's Box Height 30 from the keypad; a
  rectangle's live width 12 (the keypad's display names it), Next, height 8, ✓, then its width dimension 15, the
  keypad clear of the rectangle on the iPad; a second rectangle's width
  dimension tapped while it is drawn, then its live width: the keypad
  stays, 5 Next 5 ✓; a polygon's sides on the count keypad (no point,
  units or arithmetic), 8 Next 20 ✓: eight sides; `(12.5*8)/2+5-5` with
  the decimal point; on the iPad Rotate 45 with the ° key turns the block
  (20√2 across); at 874x402 the four-row keypad below the top row of
  controls); `appfolder`
  (saving by name and exporting as on an iPhone or iPad, into a temporary
  app folder; the export message keeps a name with "Click" in it in the
  touch layout); `share` (with a stub share sheet in the app-folder mode:
  Export STL / 3MF / STEP and File → Share Project… on a new, a changed
  and a saved project hand the sheet an existing, non-empty file with the
  right name and the File button's rectangle, also at iPhone size; closed
  says nothing, a failure is said; no Share Project and no gap on the
  desktop); `purchase` (a stand-in App Store and a temporary app folder:
  New allowed with no project, then the sheet with Not now; Unlock → the
  new project opens; Restore with nothing found, then found; a declined
  purchase; Ask to Buy approved later; the store unreachable (Unlock off);
  Duplicate, Import STEP, a project and a STEP file from another app and
  Save As under a new name all gated, the project's own name allowed;
  testers' two projects open and save; Delete → New allowed; About's
  Restore; the sheet by touch at iPhone, iPhone landscape, a small iPhone,
  iPad, Split View, the iPhone Duo's outer display and its Split View;
  the desktop without a store: no limit, no line, no About row);
  `openin` (real project and STEP files handed over through
  `QWindowSystemInterface::handleFileOpenEvent`, as Qt's iOS delegate does:
  "Save changes?" first, the project copied byte for byte into the app
  folder and opened, no second copy the next time, Mail's STEP file moved
  out of the Inbox and imported as a new project with its volumes, Cancel
  and Save with the name prompt, an unsupported file refused; the Open and
  Import STEP pickers with files from elsewhere; on the desktop a file
  opens where it is); `copies` (Mirror and Pattern clicked on a box off the
  origin: separate bodies without asking, the hint line and the toggle,
  then the original's top face pushed twice while the copies stay as they
  were); `alignorigin` (a hole's axis onto Z by the action and by clicking
  the Z line, a face onto XZ flipped, a rim onto the origin); `construct`
  (every way the Axis and Plane tools make one, clicked in the palette, the
  action bar and the view; Pattern around and Rotate about an axis through
  a hole, a sketch on an offset plane extruded, the plane's distance edited
  in the Model panel with the sketch and block following, Align onto a
  plane, Mirror across one, the palette's Sketch button on a selected plane,
  Hide / Show / Delete in the Model panel and Delete in the view); scenarios `recovery` (a real crash
  of a second OpenShape via `--simulate-crash`, the restore prompt, and a
  second OpenShape ended with unsaved work via `--simulate-quit`),
  `recent`, `preferences` and `files` (Import STEP from the File menu, Ctrl+I
  and Home, the saved thumbnail, Home's cards, menu, long press and
  buttons; then in a 402 x 874 window: Help over Home, a damaged file's
  message above Home, a long message wrapped, markup in a STEP name shown
  as text), `hole_allowance` (the 3D-printing allowance clicked and typed in
  Preferences, then a Hole tool preset drilled with it), `text` (the Text
  tool on a plate: typed words, size, depth, applied, edited in the Model
  panel, undone, saved and reopened, then cut in from the palette), `loft`
  (the palette's Loft explaining itself, a rectangle sketched on the
  ground, Plane → From XY 30, a circle sketched on it, the rectangle clicked
  and the circle Shift-clicked through the rectangle's extrusion arrow,
  Loft and Straight previewed with the loft's volume, Apply, the plane's
  distance edited in the Model panel with the loft following, Smooth
  chosen in the Model panel, undo; then a square on a block's top face
  lofted to one under the block: joined by itself, Cut / New body / Cut
  clicked with the preview's volume each time, the lower square
  Shift-clicked out and back in with Cut kept, Apply, Join in the Model
  panel, undo) and
  `userguide` (the help card's link to
  docs/USER_GUIDE.md is clicked; a `QDesktopServices` URL handler catches
  it, so no browser opens), `privacy` (About's link to docs/PRIVACY.md
  clicked the same way, in the desktop and the phone layout: the App Store
  wants the policy inside the app), `homefolder` (a project saved into the
  app folder shows on Home as in "OpenShape (Files app)", not at its path),
  `shading` and `perspective` (the viewport's
  look measured on the rendered window, see Rendering; perspective's Fit,
  wheel zoom, orbit pivot, picking, Top view and sketch plane, contact
  shadow). Scenarios start in perspective; a new window's projection is
  checked before the first. The whole run also passes at the CI Mac's
  1024x653 (`--size 1024x653`): clicks on model points that a panel or the
  value chip may cover in a small window pick a free point of the same edge
  (`uncoveredScreenPoint`). `clickItem` scrolls any Flickable around the
  item (both directions) to bring it on screen, and lays out freshly created
  buttons before clicking (a click once landed on the Delete button that
  still sat where Fillet was about to go): the whole scene twice, hidden
  items too, then the item's parents from the top down (the value chip's
  actions take their width from a hidden measuring row, and the chip is
  placed from its laid-out size). Before each step the runner
  waits until camera animations end and previews (computed on the worker)
  are shown; scenario `previews` drags on a 119-face tray and checks that
  no pointer move blocks the window for 50 ms, that Ctrl+Z and Enter work
  while a preview computes, that a refusal arrives from the worker, and a
  drag with 81 Model panel rows.
- `tools/bench/bench_session.cpp` (`-DOPENSHAPE_BUILD_TOOLS=ON`) times drag
  previews, tessellation, recompute and bounding boxes on a filleted part,
  and the GUI thread during a push/pull drag and while hovering in the
  Hole tool on the enclosure (previews on the GUI thread and on the worker);
  `scripts/dev/` has a Win32 input driver and a live log watcher (see
  BUILDING.md, "Developer tools").
- **App Store screenshots:** `src/app/StoreScenes.cpp` builds the App Store
  scenes (`--demo store-*`) through the interaction core, placing every
  click from the camera at the window's size, so one scene serves the
  iPhone and the iPad (a `Builder` frames the parts for a tall phone or a
  landscape iPad by panning and wheel-zooming). main.cpp's `--dpr` sets
  Qt's scale factor before `QGuiApplication` exists (screen scaling off) and
  `--store-screenshot` makes the window frameless at exactly `--size` (a
  framed Windows window is clamped to the desktop's height, 2142 of 2868
  pixels here); `QQuickWindow::grabWindow` reads the whole back buffer even
  where the window is off-screen; a store scene gives up (exit 4) if it has
  no picture after 3 minutes (a watchdog thread, so also when building the
  scene hangs the GUI thread). `scripts/dev/appstore_screenshots.sh` runs
  them one at a time (a single copy of the script; a signal closes the
  window in progress), renders into `build/` and replaces the pictures in
  `docs/` only once the whole set passes the check; docs/APP_STORE.md,
  section 3.

## Builds and releases

- **Version:** one number, `project(OpenShape VERSION x.y.z)` in the top-level
  `CMakeLists.txt`. `core/Version.h` is generated from it (`os::kAppVersion`,
  used by the app's `--version`, the About card, the log and project files'
  `metadata.json`); the macOS/iPad bundle and the Windows version resource
  take it from CMake too. `core/Version.h` also records what the build is
  made from, for the LGPL notice in About → Licenses: the release tag of
  App Store / public beta builds (`OPENSHAPE_RELEASE_TAG`, passed by
  `scripts/ios/build-app.sh` on tags) and the bundle build number
  (`OPENSHAPE_BUILD_NUMBER`, CI's run number on iOS). The git commit is in
  `core/SourceCommit.h`, which `src/core/SourceCommit.cmake` rewrites on
  every build (target `openshape_source_commit`; only when its text
  changes): `OPENSHAPE_SOURCE_COMMIT` if given, else git's HEAD when no
  tracked file is changed, else none ("a local build"), so a commit made
  after configuring never leaves an older id in the app
  (ctest `source_commit_script`). The notice names the iOS app's pinned
  library sources on iOS and the package's `THIRD_PARTY_LICENSES.txt` and
  release files on the desktop (`BuildInfo::iosApp`).
- **Licenses in the app:** `resources/licenses/` (`index.json`, `texts/`,
  generated by `scripts/licenses/licenses.py` from the source archives
  pinned in `scripts/ios/sources.txt` and `scripts/licenses/components.json`;
  `source-offer.txt` is hand-written) is a Qt resource of
  `openshape_uistate` on every platform; `ui/Licenses` (`LicenseCatalog`)
  reads it, `AppController::licenseEntries()` / `licenseText()` serve
  `LicensesOverlay.qml`. `licenses.py check` (ctest) ties the committed
  texts to the pins; the iOS build's license gate (`build-app.sh`,
  `licenses.py gate`) ties the linker's map of the app to them. See
  docs/LICENSING.md, "The iOS app and the App Store".
- **The Text tool's font:** `resources/fonts/` (Noto Sans Regular and Bold
  v2.013, SIL OFL 1.1; see its README, hashes in `THIRD_PARTY.md`; `*.ttf`
  are binary in `.gitattributes`) is embedded in the executable
  (`qt_add_resources` in `src/app/CMakeLists.txt`, checked at configure
  time); `AppController` registers the bytes with `geom::registerFont` at
  startup. A checkout without the files still builds and the tool says text
  is not available; `OPENSHAPE_TEXT_FONT` lets such a development build use
  another font file in its place. `scripts/package-windows.sh` ships `OFL.txt` as
  `NotoSans-OFL.txt` and the license gate compares it with the repository.
- **iOS archive** (`scripts/ios/build-app.sh`, `ipad.yml`): Release with
  debug information at the same optimization and `dwarf-with-dsym`
  (`CMAKE_XCODE_ATTRIBUTE_*` in the top-level `CMakeLists.txt` and on the
  `xcodebuild` line). Xcode's archive step left the dSYM of this
  CMake-generated project out (ipad.yml run 37; likely because CMake gives
  each target its own `CONFIGURATION_BUILD_DIR`), so the script copies the
  `OpenShape.app.dSYM` the build wrote into the archive; it fails when there is none, when its UUID is not the app binary's or
  when OpenShape's functions are not in it, and when `Info.plist` lacks the
  document types. `scripts/ios/testflight.sh` exports with
  `uploadSymbols` (and refuses an archive without dSYMs) and
  `testFlightInternalTestingOnly` false (the public beta). OpenCASCADE's
  static libraries (`build-deps.sh`, Release) have no debug information,
  nor may Qt's prebuilt ones: frames in them symbolicate to function names
  only (TD-70).
- **Windows resources:** `src/app/openshape.rc.in` (icon
  `resources/icons/openshape.ico`, made from the SVG by
  `scripts/windows/make-icon.py`, and VERSIONINFO) is configured and compiled
  by windres on Windows only (`enable_language(RC)` there). Warning flags
  apply to C++ sources only (`cmake/CompilerWarnings.cmake`).
- **Two OpenCASCADE builds on Windows:** the dev preset `msys2-ucrt64` and CI
  use MSYS2's package; the release preset `msys2-ucrt64-release`
  (`OPENSHAPE_OWN_OCCT=ON`) uses OpenShape's own build of the same version
  (`scripts/windows/build-occt.sh`: same source and MSYS2 patches, only the
  toolkits OpenShape links, no FFmpeg/FreeImage/TBB/VTK/Tcl/OpenGL), found in
  `$OPENSHAPE_OCCT_PREFIX` (default `%USERPROFILE%\opt\occt-7.9.3-openshape`).
  MSYS2's package links a GPL FFmpeg into the STEP translator's
  dependencies, so only the release build can be distributed.
- **Package → release files:** `scripts/package-windows.sh` (windeployqt plus
  one recursive `ntldd` scan of the entry points; generates
  THIRD_PARTY_LICENSES.txt with each library's license text and source
  location) → `scripts/windows/license-gate.sh` (traces every packaged file to
  OpenShape's build or texts, the own OCCT build or an MSYS2 package, and
  fails on GPL-licensed ones; mandatory for release builds) →
  `scripts/windows/make-installer.sh` (NSIS installer from
  `packaging/windows/openshape.nsi`, portable zip, SHA256SUMS.txt) →
  `scripts/windows/test-installer.ps1` (silent install, upgrade, uninstall,
  checks) and `scripts/windows/test-installer-dialogs.ps1` (the same through
  the dialogs, clicked by UI Automation; both only accept a test build of
  the setup, whose desktop shortcut goes to a test folder). `.github/workflows/release.yml` runs the whole chain and
  publishes tags `v*` as GitHub Releases.
- **Code signing** (docs/CODE_SIGNING.md): when its SignPath secret and
  variable exist, `release.yml` sends `OpenShape.exe` to SignPath after
  packaging and the installer after `make-installer.sh` (GitHub workflow
  artifacts; artifact configurations in `.signpath/artifact-configurations/`),
  and `scripts/windows/use-signed.sh` puts each signed file in place only if
  `scripts/windows/pe-signature.py` finds it byte-identical to the sent file
  apart from the signature and Windows accepts the signature (updating
  `SHA256SUMS.txt`). The release notes (`scripts/ci/install-notes.sh` from
  `packaging/windows/release-notes.md`) say whether a release is signed.
  Both scripts are also checked on every Release run and by ctest on
  Windows (`scripts/ci/test-install-notes.sh`, `pe-signature.py self-test`),
  since otherwise they would only run when a tag is published.

## Known architectural limits (tracked in docs/TECHNICAL_DEBT.md)

- Previews run on the preview worker; commits (the command's recompute),
  undo/redo and meshing of changed bodies still run on the GUI thread, and
  a running kernel call cannot be interrupted (TD-1).
- Only linear per-body history. Features may depend on sketches and (Combine)
  on other bodies; `Document::recomputeDependents` propagates changes
  transitively (a body that changed updates the bodies built on it in turn)
  and `dependsOn` prevents cycles.
- QRhi comes from `Qt6::GuiPrivate`: binaries are tied to the Qt version.
