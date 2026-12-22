# FoldForm user guide

FoldForm is a direct-modeling CAD program for makers and 3D printing: you
shape a part by pushing and pulling its faces, rounding its edges and
sketching profiles to extrude, and you type exact sizes whenever you want
them. This guide describes FoldForm on Windows, iPhone and iPad (the iPhone
and iPad app is being tested through TestFlight). The same summary is in the
app: press `F1` or the **?** button.

The guide lives with the source code. The copy on GitHub's `main` branch
(the one the in-app card links to) follows the newest development version;
the copy that matches a release is in that release's source, under its tag
(listed on the [Releases page](https://github.com/SamuelAirs/openshape/releases)).
**File → About FoldForm** shows which version you have.

![A project box in FoldForm](images/hero.png)

## Contents

1. [Getting started](#getting-started)
2. [Navigating the view](#navigating-the-view)
3. [Selecting](#selecting)
4. [Modeling](#modeling)
5. [Bodies](#bodies)
6. [Sketching](#sketching)
7. [The Model panel](#the-model-panel)
8. [Measuring](#measuring)
9. [3D printing](#3d-printing)
10. [Files, recovery and preferences](#files-recovery-and-preferences)
11. [Keyboard shortcuts](#keyboard-shortcuts)
12. [Troubleshooting and bug reports](#troubleshooting-and-bug-reports)

---

## Getting started

### Install

1. Download `OpenShape-<version>-windows-x64-setup.exe` from the
   [Releases page](https://github.com/SamuelAirs/openshape/releases). There
   is also a `.zip`: extract it anywhere and run `OpenShape.exe` inside, no
   installation needed.
2. Run the installer. Each release's notes say whether it is code-signed;
   if it is not, Windows SmartScreen may say "Windows protected your PC":
   click **More info**, then **Run anyway**.
3. It installs for your user only, without administrator rights, into
   `%LOCALAPPDATA%\Programs\OpenShape`, adds it to the Start menu as *OpenShape*
   (and, if you tick the box on the last page, to the desktop) and opens
   `.openshape` files when you double-click them.

Installing a newer version over an older one replaces it. To remove
FoldForm, use *Settings → Apps → Installed apps* (listed as OpenShape); your projects and
settings stay.

### The screen

![The screen while pushing a face: tool palette, value box, Model panel, view buttons](images/pushpull.png)

On a desktop-sized window:

- **Top bar** (top left): the **File** menu, **Undo** and **Redo** (their
  tooltips name the step), and **?** for the help card.
- **Tool palette** (left): **Create** (Box, Sketch, Loft), **Modify**
  (Push/Pull, Fillet, Chamfer, Shell, Offset, Hole, Text, Move, Rotate,
  Mirror, Pattern, Align), **Combine** (Union, Subtract, Intersect) and
  **Construct** (Axis, Plane). When the window is short, the palette
  scrolls: a small arrow at its edge shows there is more that way.
- **Model panel** (right): everything you made, step by step. It appears
  once there is something in the document; **Hide** folds it away (**Show**
  brings it back; on a phone, **Close** slides it away). See
  [The Model panel](#the-model-panel).
- **Value box** (next to the arrow or ring you are dragging, never over
  what you selected, nor where you are moving, turning or copying it, the
  arrow or the spot you tapped; on a phone it sits
  below the top bar or above the hint, on the side away from the
  selection, and stays there while you drag; while you type a value it
  sits below the top bar, above the keyboard): the name of
  the value (Height, Radius, Diameter …), the value itself, **✓** to apply,
  **✕** to cancel, and below it the other things you can do with the
  current selection (for example Push/Pull, Shell, Sketch, Align, Delete
  face, Select body).
- **Selection and hint** (bottom left): what is selected (a face's area, an
  edge's length, a body's size) and a line saying what you can do next.
  When something cannot be done, the reason appears there or under the
  value box in red.
- **View buttons** (bottom right): **Fit**, **Iso**, **Top**, **Front**,
  **Right**, the projection (**Perspective**, the default, or
  **Orthographic**; click to switch, and FoldForm remembers your choice),
  **Pen** (in the touch layout) and the display unit (**mm** or
  **in**; click to switch). Above them, the **view cube** turns with the
  view (edges: X red, Y green, Z blue, up): click a face or a corner to look
  from there, drag it to orbit, also while a tool is active (see
  [Navigating the view](#navigating-the-view)).
- Short messages ("Saved", "Exported STL", or why something failed) appear
  at the bottom of the window for a few seconds.

When FoldForm starts without a file it shows [Home](#projects) with your
recent projects: click **New project** for an empty document. A new document
is empty: click **Box** (or press `B`) to start with a 20 mm cube, or press
`K` (or click **Sketch**, then **Top (XY) — ground**) to draw a profile on the
ground.

### How tools work

- **Select first, then act.** Click a face, an edge or a body, and the
  things you can do with it appear next to it. The first one is already
  active: click a flat face and you are pushing or pulling it; click an
  edge and you are rounding it.
- **Or pick a tool first.** A tool in the palette runs on what is selected
  if it fits; otherwise the hint line says what to select.
- **Drag or type.** Drag the arrow (or ring) and watch the preview, or just
  start typing a number: it goes straight into the value box. Press `Enter`
  or **✓** to apply, `Esc` or **✕** to cancel. Clicking somewhere else
  applies the pending value too, then selects what you clicked.
- **Previews never change your model.** Only an applied step does, and
  every applied step can be undone (`Ctrl+Z`) and changed later in the Model
  panel.

### Typing values

Lengths accept units and arithmetic everywhere: in the value box, in
sketch dimensions and in the Model panel. Without a unit they are in the
display unit (**mm** or **in**, bottom right); a unit you type always wins
(`20 cm` is 200 mm whatever the display unit). Angles are in degrees.

| You type | Means |
|---|---|
| `25` | 25 in the display unit |
| `25mm`, `2.5cm`, `2,5cm`, `0.1m`, `1in`, `1"`, `2ft`, `2'` | that length in any unit |
| `1' 2"`, `5 ft 6 in`, `1' 2` | feet and inches together (a number after feet is inches) |
| `1in - 2mm`, `0.1cm + 0.2mm` | units mixed: each number takes its own unit |
| `(10+5) cm` | a unit after parentheses applies to all of them |
| `20+5`, `(10+2)*3`, `100/4`, `6×7`, `84÷2`, `50−8` | the result (the keypad's `×` `÷` `−` signs work typed too) |
| `+5`, `-5` (in a size like Height) | 5 more or 5 less than now |
| `90`, `90deg`, `90 degrees`, `90°`, `1.5rad`, `45°*2` | an angle |

A leading `=` is allowed (`=20+5`). A length refuses an angle's unit
(`5 deg` on a width) and an angle a length's unit (`10 mm` on an angle):
the message says so and nothing changes; correct the value and apply it
again. The same for any value that is not a number (`12+`, `1/0`, `2 pin`).

A sketch dimension opens with the value its label shows (rounded to three
decimals). Applied without a change, the dimension keeps its exact value:
a 12 mm side shown as 0.472 in stays 12 mm (typing `0.472` makes it
exactly 0.472 in). Leaving a dimension's field by tapping or clicking
elsewhere applies the value typed (without a change it just closes); that
tap only closes the field, it does not also draw, select or move anything.
`Esc` closes the field without a change.

**The model waits until you have typed the whole value.** Typing `100` does
not show the model at 1 mm, then 10 mm, then 100 mm: the preview follows
once you pause (about 0.7 s), or at once when you confirm the value with
`Enter` or **✓**, `Tab` or **Next**, or by clicking or tapping somewhere
else. In the value box, `Esc` leaves the box and keeps what you typed (the
preview shows it); `Esc` again, or **✕**, cancels the step. While drawing
in a sketch, `Esc` drops the shape with the value typed for it. (Sketch values while drawing wait the
same way. Model panel values and sketch dimensions change only when you
confirm them.)

**On an iPhone or iPad**, tapping a value opens FoldForm's own keypad
instead of the system keyboard, so you never have to switch the keyboard
to numbers. It has the digits, the decimal point, minus, `+ − × ÷` and
parentheses, the units (**mm**, **cm**, **in**, or **°** for an angle),
**⌫** (backspace, which takes a whole unit at once), **C** (clear), **Next**
(on to the next value, such as a rectangle's height or a hole's Y) and
**✓** (apply). The keys are large enough for a finger or the Apple Pencil.
The value shown when the keypad opens is replaced by the first digit you
tap, but **×** and **÷** work on it: a height of 95, then **×** **2** and
**✓**, is 190.

- On an **iPhone** the keypad sits along the bottom and the value box moves
  to the top; the view shifts so that what you selected stays in sight
  between them.
  Held sideways, the keypad is wider and lower, in a bottom corner below
  the buttons along the top.
- On an **iPad** the keypad opens beside the value box, away from what you
  selected and from the other controls.
- The keypad also types a sketch's values: while drawing, tap a live
  size (the width, height, length or diameter) to type it: the keypad's
  display line says which one it types; tap a dimension's label to
  change it. And it types the numbers of a step in the Model panel.
- A **hardware keyboard** (an iPad keyboard case) still types into the
  value while the keypad is open. The Text tool's words use the system
  keyboard.
- Apple Pencil handwriting (Scribble) is not expected to work in
  FoldForm's fields (not yet tried on a device); tap the keypad's keys
  with the Pencil instead.

---

## Navigating the view

| | Mouse | Touch | Pen mode |
|---|---|---|---|
| Orbit | drag with the left or right button | drag one finger | one finger, also inside a sketch |
| Orbit while a tool is active | drag the view cube | drag the view cube | the view cube |
| Standard view | click a face or corner of the view cube | tap a face or corner of the view cube | the same |
| Pan | `Shift`+drag, or drag with the middle button | drag two fingers | two fingers |
| Zoom | mouse wheel (toward the pointer) | pinch | pinch |
| Undo / redo | `Ctrl+Z` / `Ctrl+Y` | tap with two / three fingers | two / three fingers |

- Orbiting turns around the point under the pointer, so what you look at
  stays in place. Zooming (wheel or pinch) heads for what is under the
  pointer.
- The view turns all the way round. Drag up or down past the top or the
  bottom view and it goes on over, as a part turned over in your hand
  does: the model comes down the other side upside down, and round again
  to where it began. There is no stop. The horizon stays level, and a
  sideways drag carries the model with your finger whichever way up it
  is. **Iso**, or a tap on the view cube, puts it the right way up.
- **Fit** (or `F`) shows everything; **Zoom to** (in a selected body's
  actions) shows that body.
- **Iso**, **Top**, **Front** and **Right** turn the view to the standard
  directions (Front looks along +Y, Right looks along −X); the grid is the
  ground (the XY plane, fading out towards its edge), Z points up. The
  light comes from above and turns with you as you orbit, staying over
  your left shoulder: tops are lighter than the sides and undersides
  darkest from every angle, two sides of a box seen at once get clearly
  different shades, and a body resting flat on the grid casts a soft
  shadow beneath it.
- The **view cube** (above the view buttons; under the **View** button on a
  phone) turns with the view. Its faces say which standard view they turn
  to (Top, Front, Right, Back, Left, Bottom) and its edges are colored like
  the axes (X red, Y green, Z blue). Click or tap a face to look at it
  head-on, or one of the small squares at a corner to look down that
  corner's diagonal (an isometric view; the front right top corner is the
  **Iso** view). A drag that starts on the cube orbits around the middle of
  the view, even while a sketch tool is drawing or an arrow is showing: on a
  phone, where one finger draws and two fingers pan and zoom, this is how
  you turn the model without leaving the tool.
- Dragging an arrow or a ring changes a value instead of turning the view.

**Touch layout.** The first time you touch the screen, FoldForm switches
to larger buttons and shows the **Pen** button. With a pen, the pen selects
and draws and your fingers only move the view, so a hand resting on the
screen does nothing; FoldForm turns this on when it first sees a pen, and
**Pen** switches it on or off. Nothing needs hovering, a right-click or a
modifier key: taps add to the selection (tap empty space to start over), a
double-tap selects a body (another double-tap adds the next one), and
every tool has a button. On an iPad the touch layout is on from the start.

**Apple Pencil.** The first Pencil tap turns pen mode on: the Pencil
selects and draws, fingers only move the view. A hand resting or sliding
on the screen while you draw, or touching down within half a second after
the Pencil lifts, is ignored (no drawing, no turning the view, no undo).
After that pause one finger orbits again, two fingers pan and zoom, and
two- and three-finger taps undo and redo. With the Pencil in use one
finger turns the view inside a sketch too (without a pen a finger draws
there, so its drag on empty space pans and the view cube turns the view);
**Face on** looks straight at the sketch again. The Pencil collects faces
and edges as a finger does, with a finer tip: an edge within 9 px, a face
otherwise, a second tap to take one out (also under its arrow), and two
quick taps on two faces add both. A finger tap on the model does
nothing in pen mode; FoldForm says so and how to turn **Pen** off to
select with a finger. On an iPad that supports Pencil hover, holding the
tip just above the screen highlights the face or edge under it and, in a
sketch, shows the point a tap would place (snapped). The magnifier that
appears beside a finger while you place a sketch point never shows for
the Pencil: its tip does not hide the point. Nothing needs pressure,
double-tap or squeeze.

**On a phone** (or any window narrower than about 600 px or lower than
about 500 px, such as an iPad in Split View), the tools move to a strip along the bottom that scrolls
sideways, the Model panel and the view buttons open from the **Model** and
**View** buttons, and nothing sits under the camera cutout or the home
indicator. The value box docks at the top or the bottom of the screen, on
the side away from what you selected, and moves to the top while you type
with the on-screen keyboard. While you draw a sketch, the live sizes show
beside your finger, not under it.

![The touch layout on a tablet-sized window](images/tablet.png)

![On a phone: rounding an edge, the value box docked away from it](images/phone.png)

---

## Selecting

| To select | Mouse | Touch |
|---|---|---|
| A face or an edge | click it (edges within a few pixels win) | tap it |
| More faces or edges | `Shift`+click (click again to remove one) | tap more (taps add) |
| A whole body | double-click it | double-tap it |
| A second body | `Shift`+double-click | double-tap it, or just tap it |
| A body out of several | `Shift`+double-click it | double-tap it (or tap it) |
| A sketch shape (profile) | click inside it | tap inside it |
| More shapes (of the same sketch, or on another plane for a [loft](#loft-a-solid-through-profiles-on-different-planes)) | `Shift`+click | tap more (taps add) |
| From the Model panel | click a body's row (`Shift` adds) | tap its row |
| Nothing | `Esc`, or click empty space | tap empty space |

- A selection is one kind at a time. A plain click with the mouse on an
  edge while faces are selected starts a new selection.
- **Collecting faces or edges** (a finger, a pen, or `Shift` with the
  mouse). Once a face is selected, taps collect faces: a tap near an edge,
  or right on it, takes the face under your finger and never the edge. To
  pick an edge after a face, tap empty space first (FoldForm says so when a
  tap lands right on an edge's line). Once an edge is selected, a tap
  takes the nearest edge within a finger's reach.
- **Several faces or edges are never lost to a stray tap.** They stay until
  you tap empty space or **Clear**: a tap just off the part, or on an open
  face while you collect edges, changes nothing and says how to go on.
- A tap on a selected face or edge takes it out, also where its arrow
  stands on it. A drag from the arrow still moves it.
- **Small faces.** A finger takes an edge within 20 px of it. On a face
  narrower than that reach from both sides (a letter's top, a pocket's
  wall, a chamfer), the middle half is the face's and the outer quarters
  are the edges'. Edges hidden behind a face are never picked.
- Two quick taps on two different faces add both. A double-tap on one
  spot selects the body.
- **Select body** (in the actions of a selected face or edge) selects the
  body it belongs to.
- `Ctrl`+click adds like `Shift`+click.
- **Two or more bodies on touch** (to combine them, say): double-tap one,
  then double-tap the next; each double-tap adds its body, and a double-tap
  on a selected body takes it out again. While bodies are selected a single
  tap on another body adds it too, and a tap on a selected one takes it out
  (tap empty space first to pick a face again). A tap beside the Move
  arrows, on another body, adds that body; right on an arrow it chooses the
  arrow. With two bodies selected, **Union**, **Subtract** and **Intersect**
  appear. The same works with a pen. In a tool that waits for a target
  (Mirror's plane, Align's target), a double-tap on a
  target picks it just as a tap does; it never applies the tool.

---

## Modeling

### Box

**Box** (or `B`) adds a 20 mm cube standing on the ground at the origin.
Push and pull its faces to give it any size.

### Push/Pull

Click a flat face: an arrow appears, and the value box shows the part's
size across that face to the parallel face behind it (**Height**, **Width**
or **Depth**, or **Thickness** for a slanted face; a thin blue line shows
what is measured).

- Drag the arrow, or type the new size and press `Enter`: `35` makes the
  part 35 mm tall.
- `+5` or `-5` makes it 5 mm bigger or smaller than it is now.
- If there is no parallel face behind it, the value is how far the face
  moves (**Distance**).
- Dragging snaps to round values that suit the zoom; hold `Alt` for free
  values.
- Pulling a face out adds material, pushing it in removes it (for example a
  pocket in the top of a block).
- Fillets and chamfers around the face keep their size and move with it
  when the walls they run along are straight; otherwise the face moves
  on its own.

### Fillet and chamfer

Click an edge (`Shift`+click more), then drag the arrow or type the radius
(**Fillet**) or the size (**Chamfer**) and press `Enter`. The arrow stands
straight out of the edge, away from the part: pull it out to round more.
Switch between the two with the buttons below the value box.

![Rounding an edge: the value box shows the radius](images/fillet.png)

When a size is too large for the edges, the preview says so in red and,
where it can, names a size that works ("Try 1.9 mm or less").

### Shell

Click the face to open, choose **Shell** and type the wall thickness; the
body becomes hollow with that wall, open at that face. `Shift`+click opens
more faces (with several faces selected, Shell is what you get).

### Offset a face, resize a hole

- **Holes and shafts:** click the round wall of a hole (or a shaft): the
  value box shows its **Diameter**. Type the new one, for example with
  clearance for printing, and press `Enter`.
- **Other faces:** select a face and click **Offset** in the tool palette:
  the face moves by the typed distance and its neighbours follow. When they
  cannot follow (for example next to a rounded edge), FoldForm says so
  instead of making a broken part.
- **A square hole, a slot, a pocket's walls: several faces at once.** Select
  the faces (tap them one after the other; turn the view to reach the ones
  on the far side, the selection stays; or hold a finger or the Pencil on
  one wall of a hole that was cut through, which takes all its walls and
  only that hole's, also where one cut made a grid of them). A thin wall
  seen at a slant is easy to miss with a tap: the face around it is taken
  instead, and moves with the others; the hold is the sure way. One Push/Pull
  arrow shows, on the face selected last. Drag it, or drag any of the
  selected faces, or type a distance: every face moves by that distance
  along its own direction, and the faces meet again at their corners. Pushed
  back into the part (a negative distance), the walls of a hole make it
  larger on every side and keep its corners square; pulled out they make it
  smaller. The same works on the outside of a part (two or more sides
  grown together). Faces that all face the same way move straight along it,
  as before (raised text pushed down engraves the face it stands on).

### Delete faces

Select the faces of a hole, a fillet, a chamfer or a boss and press
`Delete` (or click **Delete face**): the feature is removed and the
surrounding faces close the gap.

### Extrude and revolve (3D from a sketch)

Click inside a closed shape of a finished sketch (`Shift`+click adds more
shapes of the same sketch; on a touch screen every tap adds one). An arrow
appears where you clicked:

- Drag or type a distance and press `Enter`. On a touch screen you can also
  drag the selected shape itself: the arrow follows your finger (a drag
  anywhere else still turns the view).
- The value box says what the extrusion makes: **Height** (added to a
  body), **Cut depth** (cut out of a body) or **New body**. Its first
  buttons are **New body**, **Join** and **Cut**; the program picks one for
  you, and a click overrides it.
- **Cutting a pocket or a hole** (select a face, sketch the shape to cut
  out, select it, push it into the body): a sketch on a body's face joins
  the body when you pull out and cuts into it when you push in (or type a
  negative value, e.g. `-5`). **Cut** always goes into the body: with a
  positive value, clicking **Cut** turns it round, and a depth typed while
  **Cut** is chosen goes into the body; **Join** and **New body** turn an
  inward value outward. **Flip** turns the extrusion round. Once the
  extrude is a cut, a **Through all** button appears; it cuts through the
  whole body whatever its thickness. (A join that would not touch the body
  makes a new body, and a cut that would remove nothing does too. **Join**
  chosen and pushed into the body is refused: it would add nothing.)
- A sketch on the ground or on a construction plane makes a new body, or,
  pushed into a body, cuts it. One drawn on a body's face (say a
  construction plane on its top) and pulled away from it joins it; one that
  only touches a body's side stays a new body. **New body**, **Join** and
  **Cut** override that too.
- **Symmetric**: the value is the total thickness, half on each side of the
  sketch.
- **Up to face**: click a flat face parallel to the sketch; the extrusion
  ends there.
- **Draft**: click it and type an angle to taper the walls (positive
  narrows them away from the sketch, negative widens them); the button
  then shows the angle, and the arrow (or **Draft** again) goes back to the
  distance. The draft can be changed later in the Model panel.
- **Revolve** turns the shape around the sketch's own vertical or
  horizontal axis through its origin (**Axis: vertical** / **Axis:
  horizontal**); type the angle (`360` for a full turn).
- **Edit sketch** opens the sketch again.

### Loft (a solid through profiles on different planes)

A loft joins two or more closed shapes that lie on different planes into
one solid: a rectangle on the ground and a circle higher up make a
transition piece (a funnel, a hose adapter, a vase).

1. Sketch the first shape (on the ground, or on a face of a body).
2. Add a plane for the next one: **Plane** in the tools, then **From XY**
   (or click a face) and type how far away it is; with the plane selected,
   **Sketch** draws on it. Repeat for more shapes.
3. Click the first shape, then `Shift`+click the others in the order the
   loft should go through them (on a touch screen, just tap them one after
   the other). A shape on the same plane as the one before starts a new
   selection instead. The first shape's extrusion arrow may point up
   through the next shape: clicking there (without dragging) still picks
   the shape.
4. Click **Loft** (in the selection's actions, or in the tools on the
   left: with nothing suitable selected it says what to select). The loft
   appears at once.

- **Smooth** (the default) makes one smooth surface through all the
  shapes; **Straight** goes straight from each shape to the next, with a
  crease at each shape in between. With only two shapes both are the same.
- When one of the shapes is sketched on a body's face, the loft joins that
  body (**Join**); **New body** keeps it separate and **Cut** removes it
  from the body (a shape on a plane under the body's face makes a hole
  through it). If it would not touch the body, it becomes a new body by
  itself. With every shape on the ground or on planes, the loft is always
  a new body (no Join / Cut): use **Union** or **Subtract** afterwards.
- While the loft is shown, `Shift`+click (or tap) another shape to add it
  as the next one, or a chosen one to take it out again.
- Shapes may differ: a square can loft to a circle. Holes go through when
  every shape has the same number of them (a ring to a smaller ring makes
  a tube).
- Press `Enter` or click **Apply**. The Model panel lists the step
  ("2 profiles · Smooth · New body"); click it to switch between
  **Smooth** and **Straight** (and **Join** / **Cut**) later.
- The loft follows its sketches: edit a sketch, or change the plane's
  distance in the Model panel, and the loft is rebuilt.
- A loft is refused with a message when two shapes in a row lie in the
  same plane, when a shape is no longer closed, or when the result would
  cross through itself (try another order, or shapes further apart).

---

## Bodies

A body is one solid part. Double-click a body (or click its row in the
Model panel) to select it; its actions appear below the value box.

### Move and rotate

- **Move** (active when you select a body): drag one of the X, Y, Z arrows,
  or type a distance for the highlighted arrow (click an arrow to choose
  it).
- **Rotate**: drag one of the three rings (15° steps; hold `Alt` for 1°) or
  type an angle. To turn about something else, click a straight edge, a
  hole or a [construction axis](#construction-axes-and-planes) (one ring
  appears around it), or click a corner or a circle (the rings move there).
  **Center pivot** puts them back.

### Align

Select the face or edge of the body you want to move, click **Align**, then
click what to line it up with:

- **A face or edge of another body:** faces end up touching, edges in line,
  a hole on a shaft.
- **The origin:** click one of the X (red), Y (green) or Z (blue) axis
  lines drawn through the origin, or choose **X axis**, **Y axis**, **Z
  axis**, **XY plane**, **XZ plane**, **YZ plane** or **Origin** in the row of
  buttons above the hint (in the value box once a target is chosen). A
  hole's axis (select its rim or its wall) lands on the Z axis, a
  straight edge runs along X, a flat face lies on the XZ plane touching it
  from the side the body is on (**Flip** puts the body on the other side),
  and a circle's center or an edge's middle moves onto the origin (the body
  only moves, it does not turn). The body goes the shortest way: onto the
  nearest point of the axis or plane.
- **A [construction axis or plane](#construction-axes-and-planes):** click
  it in the view; it works like the origin's axes and planes.

**Flip** turns it around, the arrow or a typed value adds an offset along
the target, and **Onto ground** lays the selected face flat on the ground
(the build plate). `Enter` applies. Align is stored as a move: it does not
follow the target when that changes later.

### Mirror and pattern

![A linear pattern: three copies, 25 mm apart](images/pattern.png)

- **Mirror**: select a body, click **Mirror**, then click a flat face or a
  construction plane to mirror across, or choose **Across YZ**, **Across
  XZ** or **Across XY**.
  **Apply** (or `Enter`) adds the mirror image.
- **Pattern**: select a body, click **Pattern**. **Linear** repeats it in a
  row (**Along X/Y/Z**, or click an edge or a construction axis for the
  direction; the value is the spacing), **Circular** around an axis
  (**Around X/Y/Z**, or click a hole, a shaft or a construction axis; the
  value is the total angle, and 360° spaces the copies evenly). **+ copy**
  and **− copy** change how many (the number after × counts the original
  too).
- Copies that touch or overlap the original join it (a half part mirrored
  across its own face becomes one symmetric body). Copies that touch
  neither the original nor each other become **separate bodies**, each
  independent: changing or moving the original later changes no copy, and
  the other way round. The **Separate bodies** button shows which it will
  be; click it to switch. (Each copy of an imported STEP body stores its
  geometry again, and a project holds at most 512 MB of it: copies that
  would not fit stay joined, and Separate bodies says why.)

### Construction axes and planes

Reference geometry to model against: turn a body about an axis, repeat it
around one, mirror across a plane, align onto either, or sketch on a plane
that floats above a face. They are drawn in orange (an axis as a dashed
line, a plane as a see-through square with an outline), have their own rows
in the Model panel, and are saved with the project.

- **Axis** (in **Construct**): with **Through / along** (the starting
  mode), click a hole, a shaft or a circle (the axis goes through its
  middle) or a straight edge (along it). **Two points**:
  click two corners (an edge near its end) or circles (their centers).
  **Parallel to X / Y / Z**: click a corner or circle it goes through.
- **Plane**: with **Offset from face** (the starting mode), click a flat
  face, then drag the arrow or type the distance
  (negative goes the other way); **From XY / XZ / YZ** starts from an
  origin plane instead. **At angle**: click a straight edge, then type the
  angle to the face next to it (the one facing up; click another flat face
  along the edge to measure from that one): 0° is the face's own plane, 90°
  stands up across it. **Midway**: click two parallel flat faces.
- `Enter`, **Apply** or a click on empty space adds it; `Esc` goes back one
  pick. Something selected first (a hole's rim, an edge, a face, two
  parallel faces) is taken as the first pick.
- The new axis or plane is selected: **Sketch** puts a sketch on a plane
  (it moves with the plane), **Hide** and **Delete** are there too. Click
  one in the view to select it again.
- **Using them:** while Rotate, Pattern, Mirror or Align waits, click the
  axis or plane in the view. They use it where it is when you apply them.
- **They follow the part:** made from a face or edge, they move when an
  earlier step changes that face or edge (a plane 10 mm above the top of a
  box moves up when the box gets taller), and so do a sketch on the plane
  and what was extruded from it. Steps added after the axis or plane was
  made do not move it. If what it was made from is gone, its Model-panel row
  turns red and says why, and it stays where it was.
- **In the Model panel:** click the row to select it; an offset plane's
  distance and an angled plane's angle can be typed there; **Hide** /
  **Show** and **Delete**. A distance goes up to 1000 m either way, an
  angle from -180° to 180°.
- **Copies:** a separate copy of a body built on a plane made from that
  body (Duplicate, a separate Mirror or Pattern copy, a split piece) gets
  its own hidden copy of the plane, so changing the original never moves
  the copy. A plane made from another body or an origin plane is shared.

### Duplicate and split

- **Duplicate** (`Ctrl+D`, or in the body's Model-panel row) makes an
  independent copy in place and selects it with the Move arrows, ready to
  drag away.
- A body cut into separate pieces is marked in the Model panel; **Split
  into bodies** makes each piece its own, independent body (with a copy of
  the history it came from).

### Union, subtract, intersect

![Two bodies selected: Union, Subtract, Intersect](images/combine.png)

Select two or more bodies (double-click, then `Shift`+double-click; or in
the Model panel), then **Union** (join them), **Subtract** (cut the others
away from the body selected first) or **Intersect** (keep only what they
share). **Swap** exchanges which body is cut. Each is one step you can
undo.

### Deleting and hiding

Select a body and press `Delete` (or **Delete**). A body that other bodies
are built from (a subtracted tool body you showed again, or split pieces
and separate copies in projects saved by FoldForm 0.1) is hidden instead.
**Hide** and **Show** are in the body's Model-panel row. Hidden bodies are
not exported.

---

## Sketching

A sketch is a flat drawing on a plane; its closed shapes (profiles) become
3D with Extrude or Revolve.

### Starting a sketch

- **On the ground:** press `K`, or click **Sketch** and choose **Top (XY) — ground**.
  **Front (XZ)** and **Right (YZ)** are the upright origin planes.
- **On a face:** select a flat face, then press `K` or click **Sketch** (or
  **Sketch** below the value box). The sketch stays on that face when the
  part changes. With several faces selected (a stray tap adds one on a
  touch screen), the sketch goes on the flat face selected last.
- **On a construction plane:** select it (click it in the view or its
  Model-panel row), then press `K` or click **Sketch**. The sketch moves
  with the plane.
- **Adding to a sketch:** select one of its shapes and press `K`, or start a
  sketch on the plane it lies on: new lines then split its shapes.
- **Editing a sketch later:** double-click one of its shapes, double-click
  its row in the Model panel, or use **Edit sketch**.

The view turns to face the sketch; a sketch on a face or a construction
plane also zooms to that face or plane, so on a phone the grid and the
arrows snap in whole millimeters. At the top are the sketch's name,
**Finish sketch** and its status; the drawing tools are on the left.

![A sketch with dimensions and constraint glyphs](images/sketch.png)

### Drawing tools

| Tool | Key | How |
|---|---|---|
| Line | `L` | Click point after point; type a length. `Esc` or a right-click ends the line (on touch: tap the tool again); ending on the first point closes the shape. |
| Rectangle | `R` | Click one corner, then the opposite corner, or type width, `Tab`, height, `Enter`. You can also drag. |
| Center rectangle | `E` | Click the center, then a corner (or type width, `Tab`, height): it stays centered. |
| Polygon | `P` | Click the center, move to the middle of a side; type the size across flats (with an odd number of sides: the inner diameter, labelled inner Ø), `Tab` for the number of sides. `-` / `+` (or the **−** / **+** buttons) change the sides. |
| Circle | `C` | Click the center, then click for the size or type the diameter. |
| Arc | `A` | Click the start, the end, then where it bends (or type the radius). |
| Tangent arc | `G` | Click the free end of a line or arc, then where the arc ends (or type the radius); it continues from there until `Esc`. |
| Slot | `O` | Click both end centers, then move or type the width. |
| Select | `S` | Select points, lines and circles; drag them to move or resize them (see [Editing a sketch](#editing-a-sketch)). |
| Trim | `T` | Click the piece of a curve to cut away (it turns red first). |

- **Exact sizes while drawing:** just type; `Tab` moves to the next value
  (width → height), `Backspace` corrects, `Enter` applies.
- Points snap to other points, midpoints and the origin, and lines snap to
  horizontal and vertical (the constraint is added). Points away from other
  geometry snap to the grid, which follows the zoom (switch it off in
  **Preferences**).
- `Esc` stops the shape being drawn; a second `Esc` switches to Select; a
  third clears the selection.
- Letters only pick tools when nothing is being drawn (while drawing, they
  are units such as `in`).

### Editing a sketch

**Drag to change it.** With the **Select** tool (mouse, pen or finger; no
need to select first):

- **A line** moves with both its ends: pull a rectangle's side out and the
  rectangle grows (its corners stay square).
- **A circle's rim** changes its size; **its center** moves it. **An arc's
  rim** changes its radius; its center moves the whole arc.
- **Inside a closed shape** you clicked or tapped first (it is
  highlighted): the whole shape moves. Inside a shape that is not selected,
  a drag turns the view as anywhere else, so you can orbit even when a
  sketch fills the screen.
- **One of several selected items**: they all move together.
- **A point** moves on its own. Dropped on another point, a line, a circle
  or the middle of a line, it stays joined to it (the hint next to it says
  *Endpoint*, *On line*, *On circle* or *Midpoint* while you drag). A point
  already on a line or circle slides along it. It never snaps where one
  line would end up lying on another (the far end of the line next to it).

Dimensions and constraints always hold, so a drag moves only what they
leave free: a line with a length turns instead of stretching, a line from
a fixed point swings about it. Items that can still move are **blue**;
fully sized ones are **dark**. Dragging something that cannot move says
*Fully sized: change or remove a dimension to move it.* Each drag is one
step to undo (*Move line*, *Resize circle*, *Move shape*, …), and what was
selected stays selected.

**Type an exact size.** Select one line, circle or arc: its length,
diameter (Ø) or radius (R) shows in a dimmed label beside it, outside the
shape. Click or tap the label and type a value: that becomes its
dimension. On a rectangle's side this resizes the rectangle. A size that
other dimensions already set (the side opposite a typed width) shows no
label: change that dimension instead.

**A whole shape.** Double-click (double-tap) a curve to select everything
joined to it — a rectangle's four sides, a chain of lines — then drag it,
delete it, offset or mirror it.

**Extrude straight away.** Click or tap inside a closed shape: it is
highlighted and **Extrude** appears at the bottom (it stays selected when
you drag it). Extrude finishes the sketch and starts extruding that shape,
with the arrow where you tapped.

**Actions.** With curves or points selected (`Shift` or taps add), the
actions for them appear at the bottom:

- **Delete** (or the `Delete` key) removes them.
- **Construction** turns curves into construction geometry: shown, used for
  constraints, never part of a shape.
- **Fillet** (with corner points selected) rounds the corner; click the
  **R** label to change the radius.
- **Offset** (curves): move to the side to offset to, then click or type a
  distance.
- **Mirror** (curves): then click the line to mirror across (a construction
  line works well). The copies stay mirrored (a Symmetric constraint).
- **Pattern** (curves): **Linear**: click where the next copy goes (or type
  the spacing); **Circular**: click the center and type the total angle.
  `Tab` for the count, `-` / `+` (or the **−** / **+** buttons) change it;
  **Apply** or `Enter`.

### Constraints and dimensions

Select one or two items; the constraints that fit appear at the bottom:

| Selection | Constraints |
|---|---|
| Lines | Horizontal, Vertical; one line: Length |
| Two lines | Parallel, Perpendicular, Equal, Angle |
| A circle / an arc | Diameter / Radius |
| Two circles or arcs | Equal, Concentric, Tangent |
| A line and a circle or arc | Tangent |
| Two points | Coincident, Horizontal distance, Vertical distance |
| A point and a line | On line, Midpoint |
| A point and a circle or arc | On circle |

- **Dimensions** (lengths, Ø diameters, R radii, angles in °) are labels on
  the sketch. Click one to type a new value; the sketch follows.
- **Constraint glyphs** sit next to the geometry: H horizontal, V vertical,
  ∥ parallel, ⊥ perpendicular, = equal, T tangent, ◎ concentric,
  ● coincident, M midpoint, *on* on a line or circle, ↔ symmetric. With the
  Select tool, click a glyph to select that constraint and press `Delete`
  (or **Delete constraint**) to remove it.
- **Status** (under the sketch name, and in the Model panel): "Fully
  defined" (green) when nothing can move any more, otherwise how many
  degrees of freedom are left. Item by item, blue curves and points can
  still move and dark ones cannot. A change that would conflict with the
  existing constraints is refused with a message; nothing changes.

### Finishing

Click **Finish sketch**. Then click inside a closed shape to
[extrude or revolve](#extrude-and-revolve-3d-from-a-sketch) it (or, still
in the sketch, click inside the shape with Select and choose **Extrude**). Every
sketch step can be undone, also after finishing.

---

## The Model panel

![Hovering a step in the Model panel shows the geometry it made](images/history.png)

The Model panel lists your sketches, construction axes and planes, and
bodies, and under each body its steps in order (Box, Push/Pull, Fillet,
Shell, Extrude, Loft …) with their main values.

- **Hover a row** to see its geometry highlighted in the view.
- **Click a step** to open it: its values appear as fields; type a new value
  and press `Enter`, and the model is rebuilt with it (`Esc` leaves it).
  On an iPhone or iPad a number is typed on the keypad (tap **✓**; see
  [Typing values](#typing-values)).
  A choice is a row of buttons instead (a loft's **Smooth** / **Straight**).
  **Suppress** switches the step off without deleting it (**Restore**
  switches it back on); **Delete** removes it. The first step of a body
  cannot be suppressed or deleted.
- **Click a body** to select it (`Shift` adds another). Its row offers
  **Duplicate**, **Hide** / **Show** and **Delete**.
- **Sketches** show "Fully defined" or how many degrees of freedom (DOF)
  are left; open one with **Edit sketch** or a double-click. A sketch can be
  deleted when no step uses it.
- **Construction axes and planes** show what they are made from ("10.00 mm
  from a face", "Through a hole or shaft"). Clicking the row selects it; an
  offset or angle can be typed; **Hide** / **Show** and **Delete**.
- **Status dots:** green is fine, amber is a warning (for example a body in
  several pieces: **Split into bodies** appears), red failed, grey is
  suppressed or not computed.
- **When a step fails** after a change (for example a fillet that no longer
  fits), its row turns red and says why; the body shows the last good
  shape. Change the value, suppress or delete the step, or undo.

---

## Measuring

- **One flat face:** clicking it shows the size to the parallel face behind
  it in the value box (press `Esc` to leave it unchanged).
- **The selection line** (bottom left) shows a face's type and area, an
  edge's length (and radius for a circle), a body's overall size
  (W × D × H), or a sketch profile's area.
- **Two faces or edges** (`Shift`+click the second, on the same or another
  body): their distance and angle, or "Gap … · parallel" for two parallel
  faces.

### Measuring real things (Measure)

**Measure** turns the phone into a measuring tool whose numbers go straight
into the design. Open it with the ruler button in the top bar (or Measure on
Home); its instruments are tabs across the top, and what you measure shows
large at the side with **Keep**.

**Fold, Level and Camera are beta.** Their tabs carry a small **Beta**, and
a line in each says what that means: they are new and have had less testing
on real devices, so check an important measurement another way (a square, a
spirit level, a tape measure). The Ruler and Photo carry no mark.

- **Ruler**: a scale at true size along the screen's long side, right
  against the screen's edge. Lay a thing on the glass and drag the two jaws
  to its ends, or lay the phone beside something too long for it and read
  the ticks at the edge. On the iPhone Duo unfolded the scale runs along the
  top edge of the inner display (the tabs move to the bottom); the fold is
  marked on it, and if the phone isn't open flat when a length crosses the
  fold, the ruler says **Open flat**. **Circle**: drag the ring
  until it fits a coin, a washer or a cap; **Make sketch** draws that circle.
  iOS doesn't say how big its screens are, so FoldForm starts from its
  table of iPhones and iPads (the line under the ruler says "estimated"):
  tap **Check with a card** (a phone held sideways shows it as a small card
  icon), lay a playing card (a Bicycle or any other poker-size card, 63.5 ×
  88.9 mm) on the outline and stretch the outline until it matches the
  card's edges. The scale is kept for that screen (the iPhone Duo's two
  displays each get their own). On a small phone held
  upright (an iPhone SE, the iPhone Duo folded) the card's outline is
  longer than the screen has room for, and FoldForm says to turn the phone
  sideways (with the phone's rotation lock off, or the screen does not
  turn with it). On an iPad mini (5th generation) do this check before you
  trust the ruler: its estimated scale is about a quarter off until then.
- **Fold** (iPhone Duo; beta): the angle between the two halves. Rest the halves
  on two faces, inside a corner or over an edge, and keep still: the pill
  under the number fills for about a second, then turns green ("Held ·
  90.0°") and you feel a tap. The number now says **HELD**, so you can lift
  the phone to read it even when the screen faced the part; while it says
  **LIVE** it follows the hinge. Keep still at a new angle and the new
  reading replaces it; **Measure again** starts over. **Bend** is how far
  from flat (180° minus the angle). **Gap**: pinch a part between the two
  free edges; calibrate it once by pinching a playing card's short or long
  side. The reading shows how much one degree moves it.
- **Level** (beta): lying down, a bubble and the surface's slope; standing on an
  edge, the edge's angle from level. Any of the four edges will do, also
  with the phone's rotation locked: it reads from the edge nearest the
  ground, up to 45° either way ("right end up" or "left end up", as you
  face the screen with that edge at the bottom), so a slope steeper than
  45° reads from the next edge round (a 60° ramp reads 30°). **Keep as
  reference**, then lay the phone on a second surface the same way round:
  the angle between the two (if the screen turns between the two, the angle
  shown is wrong: keep the phone the same way up).
  Held like the fold: set it down, keep still, and it says HELD.
  **Calibrate** takes the motion sensors' small offset off, with no level
  surface needed: set the phone down on any steady surface and keep still,
  then turn it end for end in the same spot (tap **Turned**) and keep still
  again. It shows the offset it found and keeps it (lying down and standing
  on each edge apart); **Reset** forgets it. **Check** takes the same two
  readings and only says how far apart they are: a level that reads true
  gives the same size both ways round.
- **Photo**: photograph a flat thing with a playing card, a sheet of A4 or
  Letter paper, or any rectangle whose sides you type, lying flat beside it.
  FoldForm finds the reference's corners where it can; drag the four
  handles onto its corners (a magnifier shows the spot), then **Straighten**:
  the photo is redrawn as if seen from straight above, in millimeters.
  Then **Distance** (two ends), **Outline** (tap the corners, then the first
  one again: each side and the area) or **Circle** (three points on a rim:
  the diameter). **Make sketch** puts the outline or the circle on the
  ground plane at its real size, ready to extrude. Things lying on the
  reference's surface measure true; a card gives about half a millimeter
  over a hand's width, a sheet of paper better.
  - **Part height** (under the photo): the edges of a thick part stand
    above the paper, nearer the camera, and read larger: a part 25 mm thick
    photographed from 45 cm reads 6 % long across its top. Type how high
    above the paper the edges you measure are (the part's thickness for its
    top), and every reading, kept measurement and sketch is worked out at
    that height ("25 mm above the letter paper"). How high the phone was is
    worked out for you, from the paper's size in the photo and the lens the
    photo names, and shown beside the field ("phone 450 mm up"); a photo
    that does not say its lens shows no field (photos from FoldForm's camera
    and the iPhone's library do).
  - **Height** (beside Distance, Outline and Circle, where the photo names
    its lens): measures how tall a part is, no calipers. Tap where one of
    its upright sides meets the paper, then the top of that side: the top
    goes onto a dashed line (where a point straight above the first can
    show at all), and the height is read out. It becomes the Part height,
    so distances across the part's top read true at once. A photo taken at
    a slant (the side showing) gives the surest height; from straight above
    the sides hardly show.
  **Take photo** opens FoldForm's own camera. Hold the phone flat above the
  card: the yellow cross (straight down) meets the white one (the middle of
  the photo) and both turn green within 1° ("0.6° off"); a photo from
  straight above measures parts that stand above the card more truly. **2×**
  (or the telephoto, **3×** or **5×**) from further away helps too. From the
  second photo on, **Last photo** shows the one before faintly over the
  camera view: keep the card where it is, move the part, and line the card
  up with its ghost.
  - **Guides**: millimeter rulers run along the straightened photo's top
    and left (they follow zoom and pan); **Grid** under the photo lays
    10 mm lines over it (finer when zoomed in). A distance shows its angle
    to the card's edges while you place it (press, slide, lift: the
    magnifier follows) and on its label. Near 0° or 90° (within 1.5°) it
    snaps straight and turns green ("straight"); turn **Snap** off to place
    a slanted line close to straight.
  - **Several dimensions**: each distance, outline and circle stays on the
    photo, lettered A, B, C with its value, and listed under it. Tap one to
    select it (the readout shows it; **Use** takes it into a value box), tap
    it again to rename, keep or delete it. **Keep all** keeps them all,
    named after the view: "Top A", "Top Width".
  - **Views** (a top, a front and a side photo of one part): **+ View**
    keeps this photo with its dimensions and starts the next (Top, then
    Front, then Side). The strip beside the modes switches between them;
    tap the current one to rename it, choose its plane, go back to its
    corners or remove it. **Origin** under the photo: tap the point that
    should sit at the design's origin (the part's bottom-left corner, say).
    **Place views** puts every photo at its true size on its plane (Top on
    the ground, Front on the Front plane, Side on the Right plane), its
    origin point at the origin, and, if you like, each closed outline as a
    sketch on that plane, ready to extrude. The set lasts until FoldForm
    closes.
  - **Find outline** (in Outline) traces a flat part for you: lay it on plain
    paper of a contrasting colour (a dark part on white paper, a light one on
    dark paper), the playing card beside it on the same paper, and take the
    photo from straight above in soft light. FoldForm finds the part's edge
    and its holes, as straight sides, arcs and circles; drag any point to
    adjust it (the small points are the middles of arcs). The readout gives
    the width and height along the part's longest side, the area, each hole's
    diameter and each side; **Make sketch** draws it all on the ground plane
    at real size, holes included, so extruding it makes the part with its
    holes. A hard shadow next to a dark part can be taken for part of it: use
    light from above.
- **Camera** (iPhone and iPad with ARKit; beta): measure in the room through the
  camera. **Distance** (points in space), **Outline** (corners on one
  surface) or **Box** (three corners of a box's base, then its top). The
  result comes back to Measure: keep it, **Make sketch** or **Make box**.
  The camera is good to about a centimeter (better with LiDAR, on the Pro
  iPhones): for furniture and rooms, not for print tolerances.
- **Into a value box**: while a push/pull, a fillet, a rotation or another
  step shows its value box, the ruler button in it opens Measure for that
  value; **Use 42.3 mm** types the measurement into the box.
- **Kept measurements**: **Keep** saves a reading as "Length 3", "Angle 1"
  and so on, listed beside the instrument (chips along the bottom on a
  phone). Tap one to use it in the value box that asked, add it to the
  project, rename it or delete it. They stay on the device between projects.
- **Into the design, three ways** (the **?** beside the kept measurements
  shows them): straight into a value box (its ruler button, then **Use**);
  by name (a kept measurement's **Add to project**, then type its name in
  any value box, e.g. `length_1 - 2`, or tap its key on the keypad; a kept
  measurement in the project shows a green check); or as a shape (**Make
  sketch**, **Make box**, or a straightened photo placed in the design). A
  shape made in Measure opened from Home goes into the design that is open
  behind Home (a new untitled one when FoldForm has just started), and
  FoldForm shows you that design.
- **Measurements in the project**: the Model panel's **Measurements**
  (below the steps) are saved with the project, each under a name such as
  `shelf_depth`. Type the name in any value box, alone or in arithmetic:
  `shelf_depth - 2`, `2 * wall`, `corner_angle / 2` (a length's name in a
  length, an angle's in an angle; capitals don't matter). On a touch screen
  the keypad shows them as keys above its digits. **+ Measurement** at the
  top of the Model panel (**+** once there are some) adds one by hand (a
  name, Length or Angle, a value); tap one to rename it, give it a new
  value or delete it. The value is copied when you type it: changing a
  measurement later does not change what was already built with it.
- **Reference photos**: Photo → Straighten → **Place in design** puts the
  straightened photo on the ground at its real size (with several views,
  **Place views** puts each on its plane), under the model, to
  sketch over (on a computer also File → Add Reference Photo…). In the
  Model panel: its width, opacity, rotation, position and plane, Hide,
  Delete, and **Set scale** (two points a known distance apart, then type
  the distance).
- **File → Import STL…**: an STL mesh as a body (each closed piece one
  body). Not on the iPhone Duo yet: its file picker shows no files, and
  FoldForm takes only projects and STEP files shared from the Files app,
  so there the menu item says so. Import the STL in FoldForm on an iPad,
  another iPhone or the computer and send that project to the iPhone Duo; a
  part you have as a STEP file can be shared to it from the Files app (it
  opens as a new project).
- Everything stays on your device. While you measure, the photo and its
  straightened picture are in FoldForm's temporary folder. They go when
  you replace the photo or tap **New** (**Clear**, under the photo, only
  removes the dimensions); the photos of a set of views and the last one
  you took, for **Last photo**, stay until FoldForm closes. iOS also
  empties that folder on its own. A photo you place in a design becomes
  part of that project and is saved with it (and sent with it, if you
  share the project); FoldForm keeps no other copy of it. iOS asks once
  before FoldForm may use the camera. The [privacy policy](PRIVACY.md)
  says the rest.

---

## 3D printing

### Holes that fit

Printed holes often come out a little smaller than modeled, depending on
the printer. The screw sizes of the **Hole** tool, **Counterbore** and
**Countersink** therefore add a **hole allowance** of 0.2 mm to the
standard diameters (M3 close fit: 3.2 mm by ISO 273, drilled at 3.4 mm).
Change it in **File → Preferences… → Hole allowance for 3D printing**
(0 for the standard sizes, up to 1 mm); the **Tap** and heat-set insert
sizes already assume printed plastic and never get it. A diameter you type
is used exactly: click the hole's wall and type the diameter you need; the
Model panel keeps the value, so you can change it after a test print.

### Holes for screws

1. Click a flat face, then **Hole** (on the face's buttons, or in the
   Modify tools).
2. Click where each hole goes: clicks snap to the face's center and the
   middles of its straight edges, and line up with the holes placed so far.
3. Pick the screw size (**M2** … **M6**) and the fit: **Close fit** or
   **Normal fit** (ISO 273 clearance, plus the
   [hole allowance](#holes-that-fit)), or **Tap** (a tap drill, for a screw
   that cuts its own thread). Or click **Ø** and type a diameter.
4. **Through all** drills through the whole part; switch it off and click
   **Depth** to type a depth. **Counterbore** or **Countersink** adds a
   seat for the screw head.
5. For exact positions click **X** or **Y** (or press `Tab`) and type the
   distance from the face's corner; with two or more holes, **From last
   hole** measures from the hole placed before. Click a placed hole to make
   it the current one; **Remove hole** drops it.
6. Press `Enter` (or ✓): all the holes are one step in the Model panel
   (**Holes**, or **Hole** for a single one).

To add a seat to a hole that is already there, click its rim on the flat
face, then **Counterbore** or **Countersink**; pick **M2** … **M6** or type
the diameter. A counterbore's arrow into the hole sets its depth.

### Heat-set inserts

1. Make a small hole where the insert goes (a sketched circle, cut into the
   part).
2. Click the rim of the hole on the flat face (the circular edge).
3. Click **Heat-set insert** and choose the size: **M2**, **M2.5**, **M3**
   (the default), **M4** or **M5**. FoldForm drills the pilot hole for it:

   | Insert | Hole diameter | Depth |
   |---|---|---|
   | M2 | 3.2 mm | 4 mm |
   | M2.5 | 3.6 mm | 5 mm |
   | M3 | 4.0 mm | 6 mm |
   | M4 | 5.6 mm | 8.5 mm |
   | M5 | 6.4 mm | 10 mm |

4. Adjust the depth in the value box if needed and press `Enter`. The step
   appears as **Hole** in the Model panel, where diameter and depth can be
   changed later.

These are common rules of thumb, not a standard: check your inserts'
datasheet.

### Text: labels raised or cut in

1. Click a flat face, then **Text** (on the face's buttons, or in the
   Modify tools).
2. Type the words in the **Text** box (one line). They appear at the
   middle of the face in Noto Sans; click the face to move them (they snap
   to the middle and to the middles of the edges).
3. Drag the arrow out to raise the letters or in to cut them into the
   face, or click **Emboss** (raised) or **Deboss** (cut in); **Bold**
   switches to Noto Sans Bold. To type a number, click **Depth**, **Size**
   or **Angle** first (or press `Tab` in the Text box): anything typed
   elsewhere, digits included, goes to the words. **Size** is the height of
   the capital letters in mm; **Angle** turns the text, from -360° to 360°
   (or use **0°**, **90°**, **180°**, **270°**).
4. Press `Enter` (or ✓). The step appears as **Text** in the Model panel,
   where the words, size, depth and angle can be changed later; the text
   follows its face when earlier steps move it. The next time, **Text**
   starts with the same words and settings: `Enter` applies them again,
   typing replaces the words (also after clicking where they go), and a
   click elsewhere without changing anything just leaves the tool.
   `Backspace` erases a letter, `Ctrl`+`Backspace` a word; while the tool is
   open they never delete the face.

As a starting point for printing, try capitals of 5 mm or more and a depth
of 0.6–1 mm.

### Orientation

The ground (the grid, Z = 0) is the build plate. To lay a part on a
particular face, select that face, click **Align**, then **Onto ground**.

### Exporting for the slicer

**File → Export 3MF…** or **File → Export STL…** writes all visible bodies
(hidden ones are left out):

- **3MF** keeps each body as a separate named object, in millimeters.
- **STL** puts all visible bodies into one binary STL file, in millimeters
  (STL itself has no unit; slicers assume millimeters).

Exports are always in millimeters, also when the display unit is inches.
Curved surfaces are written as triangles that stay within 0.01 mm of the
exact shape. Keep the `.openshape` project too: the exported mesh cannot be
edited as a model.

**File → Export STEP…** writes the exact geometry (millimeters) for other
CAD programs.

On an **iPhone or iPad**, **File → Export STL**, **Export 3MF** and
**Export STEP** save the file into FoldForm's *Exports* folder and then
open the share sheet: pick the app of your printer or slicer (if it takes
STL or 3MF files), **AirDrop** it to
the computer next to the printer, **Save to Files** or send it by **Mail**.
On an iPad the share sheet opens next to the **File** button. Closing the
share sheet is fine: the file stays in *Exports* (see "Files on iPhone and
iPad" below).

---

## Files, recovery and preferences

### Projects

- **Home** shows your recent projects as cards with a preview of each (saved
  inside the project), with **New project**, **Open…** and **Import STEP…**.
  It appears when FoldForm starts without a file and from **File → Home**;
  `Esc` or **Back to …** (**Back** in a narrow window, such as a phone held
  upright) returns to the open document. Each card's **⋯** button
  (or a right-click or a long touch) offers:
  - **Rename…**: type the new name. A name another project in that folder
    has, an empty one and characters files cannot have (`/ \ : * ? " < > |`)
    are refused, with the reason under the name. Renaming the open project
    renames it in the title bar too, and Save writes the new file.
  - **Duplicate**: a copy next to it, named "*Name* copy" (then "copy 2",
    "copy 3", …), with its preview. It becomes the first card.
  - **Remove from list**: the card goes, the file stays where it is.
  - **Delete…** (for projects in FoldForm's folder on iPhone and iPad, and
    for recent projects on Windows): after a card that names the project,
    it goes to the **Recycle Bin** (Windows) or to **Recently Deleted** in
    the Files app (iPhone, iPad), where it can be put back. If it cannot go
    there, FoldForm asks again and says that deleting it cannot be undone;
    a project outside FoldForm's folder is then not deleted at all (on a
    USB stick or a network drive, which have no Recycle Bin, Delete… says
    so and leaves the file). Deleting the open project closes it (an empty
    document takes its place).
- **File → Import STEP…** (`Ctrl+I`) brings in parts from other CAD programs:
  each solid becomes a body you can push, pull, round and combine; inches
  and meters come in at the right size. The exact geometry is stored in your
  project, so it opens without the STEP file.
- **File → Save** (`Ctrl+S`) and **Save As…** (`Ctrl+Shift+S`) write an
  `.openshape` project: the full history, so sketches and steps stay
  editable when you open it again. A `•` before the name in the window
  title means there are unsaved changes.
- **File → Open…** (`Ctrl+O`), **New** (`Ctrl+N`), and **Open Recent** (the
  last projects that still exist; **Clear Recent** empties the list). After
  installing, double-clicking an `.openshape` file opens it too.
- Before New, Open or closing with unsaved changes, FoldForm asks: **Save**,
  **Don't Save** or **Cancel**.
- A project from a newer FoldForm version is refused with a message rather
  than opened wrongly.

### Files on iPhone and iPad

- There are no save dialogs: **Save** asks only for a name and puts the
  project into FoldForm's folder (in the Files app: *On My iPhone / iPad →
  FoldForm*). Home lists the projects in that folder (their cards say
  *FoldForm (Files app)*).
- **File → Export STL**, **Export 3MF** and **Export STEP** write straight
  into its *Exports* folder, then open the share sheet: a slicer app,
  AirDrop, Save to Files or Mail (closing it is fine: the file stays in
  *Exports*).
- **File → Share Project…** sends the project itself (the `.openshape`
  file, with its full history) by AirDrop, Mail or to the Files app. It
  saves first; a new project is asked for its name.
- **From other apps:** in the Files app, tap a project to open it in
  FoldForm, or use **Share → FoldForm** on a project or a STEP file (`.step`,
  `.stp`); in Mail, touch and hold an attachment and choose FoldForm. A
  project from elsewhere (iCloud Drive, another app, Mail) is **copied into
  FoldForm's folder** and opened; the original stays as it was, and your
  changes go into the copy (the same file opened again uses that copy; a
  different project with the same name becomes "Name 2"). A STEP file
  becomes a **new project**, as Home's **Import STEP…** does. If the open
  project has unsaved changes, FoldForm asks first (Cancel keeps your work
  and makes no copy). A project that cannot be opened (damaged, or from a
  newer FoldForm) is not kept in FoldForm's folder.
- **Open…** picks any project; one outside FoldForm's folder is copied in
  the same way. **Import STEP…** reads STEP files from anywhere (iCloud
  Drive, On My iPhone / iPad).

### Recovery after a crash

While a document has unsaved changes, FoldForm keeps a recovery copy in its
own folder, a few seconds after you stop editing and at least every minute
(adjustable in Preferences). Your own file changes only when you save. If
FoldForm closes unexpectedly, the next start shows "FoldForm closed
unexpectedly" with **Restore**, **Discard** and **Decide later**. A
restored document opens unsaved: save it to keep it. Choosing **Don't Save**
when closing discards the copy on purpose.

### Preferences

**File → Preferences…** (`Ctrl+,`); changes apply at once and are
remembered:

- **Units for new documents:** millimeters or inches (you can always type
  any unit, and the **mm**/**in** button switches the open document).
- **Sketches:** snap to the grid, or free.
- **Recovery copies:** off, 30 s, 1 min (default) or 5 min.
- **Hole allowance for 3D printing:** added to clearance holes and to
  counterbore and countersink seats (0.2 mm to start with; see
  [Holes that fit](#holes-that-fit)).

**File → About FoldForm** shows the version, the license, where the
source code is and the [privacy policy](PRIVACY.md) (FoldForm collects no
data about you). Its **Licenses** button lists FoldForm and every library
built into it, each with its full license text and where its source code
is. FoldForm is free software (Mozilla Public License 2.0); on iPhone and
iPad, "Your rights to the LGPL libraries" there explains how to rebuild the
app with modified versions of Qt, Open CASCADE or PlaneGCS and where to get
the exact source code of your version, free of charge. Help and contact
routes: [SUPPORT.md](SUPPORT.md).

### Where things are kept (Windows)

| What | Where |
|---|---|
| Your projects | wherever you save them |
| The program (installer) | `%LOCALAPPDATA%\Programs\OpenShape` |
| Log file | `%LOCALAPPDATA%\OpenShape\OpenShape\logs\openshape.log` (starts over at 4 MB) |
| Recovery copies | `%LOCALAPPDATA%\OpenShape\OpenShape\recovery\` |
| Settings (preferences, recent files, window position) | registry, `HKEY_CURRENT_USER\Software\OpenShape\OpenShape` |

Uninstalling keeps your projects, settings and the
`%LOCALAPPDATA%\OpenShape` folder.

---

## Keyboard shortcuts

Nothing needs the keyboard (every action has a button), but these save
time. Letters work when the 3D view has the keyboard focus (click in it).

**Everywhere**

| Keys | Action |
|---|---|
| `Ctrl+Z` | Undo |
| `Ctrl+Y` or `Ctrl+Shift+Z` | Redo |
| `Ctrl+N` / `Ctrl+O` | New / Open |
| `Ctrl+S` / `Ctrl+Shift+S` | Save / Save As |
| `Ctrl+I` | Import STEP |
| `Ctrl+,` | Preferences |
| `F1` | Help card (again, or `Esc`, closes it) |

**Modeling**

| Keys | Action |
|---|---|
| `B` | Add a 20 mm box |
| `K` | Sketch (on the selected flat face, construction plane or shape, otherwise on the ground) |
| `F` | Fit everything in the view |
| `Ctrl+D` | Duplicate the selected body |
| `0`–`9`, `.`, `+`, `-`, `(` | Start typing into the value box |
| `Enter` | Apply |
| `Esc` | Cancel; clear the selection |
| `Delete` or `Backspace` | Delete the selected faces (the gap closes), bodies, or construction axes and planes |
| `Shift`+click, `Ctrl`+click | Add to (or remove from) the selection |
| `Shift`+double-click | Add a body to the selection |
| `Shift`+drag | Pan |
| `Alt` while dragging | Arrows: no snapping; rings: 1° steps |

**Sketching**

| Keys | Action |
|---|---|
| `L` `R` `E` `P` `C` `A` `G` `O` | Line, Rectangle, Center rectangle, Polygon, Circle, Arc, Tangent arc, Slot |
| `S` / `T` | Select / Trim |
| `Tab` | Next value (e.g. width → height) |
| `Enter` | Apply the typed values |
| `Backspace` | Correct the typed value; with nothing typed, delete the selection |
| `-` / `+` | Fewer / more polygon sides or pattern copies |
| `Esc` | Stop the shape; again: Select tool; again: clear the selection |
| Right-click | End a line |
| `Delete` | Delete the selection (curves, points or a constraint) |

---

## Troubleshooting and bug reports

- **"Windows protected your PC" when installing:** Windows SmartScreen
  warns about programs it does not know yet: releases that are not
  code-signed (the release notes say whether a release is) and, now and
  then, a new signed one (the warning then names SignPath Foundation as the
  publisher). Click **More info**, then **Run anyway**.
- **The installer says OpenShape is running:** close FoldForm, then click
  **Retry**.
- **A tool does nothing:** read the hint line (bottom left) and the red text
  under the value box; they say what to select or why the step cannot be
  done, often with a value that works.
- **A step in the Model panel turned red:** an earlier change made it
  impossible (for example a fillet larger than the new edge). Open the step
  and change its value, suppress it, or undo.
- **FoldForm closed unexpectedly:** start it again and click **Restore**.
  After a crash, the last line of the log usually names where it happened:
  include the log in a bug report.
- **Something is slow:** start FoldForm with detailed timing in the log,
  from PowerShell:

  ```powershell
  $env:OPENSHAPE_LOG = 'debug'; & "$env:LOCALAPPDATA\Programs\OpenShape\OpenShape.exe"
  ```

### Reporting a bug

Open an issue at <https://github.com/SamuelAirs/openshape/issues> with:

1. the FoldForm version (**File → About FoldForm**) and your Windows
   version;
2. what you did, what you expected and what happened instead (a screenshot
   helps);
3. the log file, `%LOCALAPPDATA%\OpenShape\OpenShape\logs\openshape.log`
   (paste `%LOCALAPPDATA%\OpenShape\OpenShape\logs` into Explorer's address
   bar to find it);
4. if you can share it, the `.openshape` project: it contains the whole
   history, so the problem can be replayed.
