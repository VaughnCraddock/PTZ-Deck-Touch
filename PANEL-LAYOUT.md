# Control Wing Layout — Screen Board + Joystick Module, LANDSCAPE WING, MODULE PORTRAIT

Vaughn's directions (2026-12-15, third revision of this layout
the same day): the wing stays **landscape** (wider than tall),
but the LONELY BINARY joystick module goes back to
**portrait** — stick on top, D-pad diamond below it — which
narrows the wing from 150 to ≈118 mm wide; and the whole
unit is **mirrored**: this wing sits on the body's **LEFT**,
with the slide-in deck channel on the right (CRADLE-DESIGN
§11A.6). The AITRIP screen board keeps its rotated-landscape
mounting on the other side of the wing.

Deliverables in this folder:

- `panel-layout.svg` — the to-scale drawing (1 unit = 1 mm,
  viewBox in mm; print it at 100% and it is a 1:1 template).
- `panel-layout.png` — the same drawing as a picture (copy also
  at `~/workspace/your_files/PTZ-Deck-Panel-Layout.png`).
- `body-view-mirrored.svg` — the whole body face to scale
  (this wing on the left + the empty deck channel on the
  right, bottoms aligned); rendered copy at
  `~/workspace/your_files/PTZ-Desk-Touch-body-mirrored-to-scale.png`.
  (The previous body view, `body-view-landscape.svg`, is
  superseded — wing on the right, module native landscape.)

**Where this fits:** this layout is the control-cluster face
of the cradle's **left** wing in CRADLE-DESIGN.md (§11A, as
amended by §11A.5 and §11A.6) — the screen lives in §3.3, the
joystick module in §3.4. The mirror answers QC5 the other way
from its assumed default: the joystick sits in the **left**
wing now (§11A.6). There is no separate panel part (§11A):
this drawing is the measurement reference for where the
wing's cutouts and bosses sit. Printed flat and standalone,
the same layout is the Phase 1 bench mockup: lay the real
boards behind the paper template first, then behind a
printed test face, before the cradle wing is finalized
around it.

## The wing face

| | |
|---|---|
| Face size | **117.9 wide × 95.0 tall mm** (≈118 × 95), corners rounded 4 mm |
| Face mounts (reference) | 4 × Ø3.4 holes for M3, at (6, 6), (111.9, 6), (6, 89), (111.9, 89) |
| Width arithmetic | 10 margin + 60 AITRIP (rotated) + 8 gap + 30.2 joystick module (portrait) + 9.7 margin = 117.9 |
| Height arithmetic | AITRIP: 13 margin + 69 (rotated) + 13 margin = 95; the module (62.3 tall in portrait) centers in the same height: 16.35 + 62.3 + 16.35 = 95 |
| Arrangement | AITRIP on the left, joystick module on the right; the module is adjacent to the shared wall (the wing's right edge is the body's split plane, §11A.6) |
| Face stock (bench mockup) | 3 mm PETG, printed flat (assumption — see must-measure 11) |

Coordinates below are face coordinates in mm: origin at the
face's top-left corner, x right, y down — the same axes as
the SVG. Face coordinates are wing-local; in the body, this
wing is the left section, so body x = face x.

## Dimensions used, and where they came from

| Dimension | Value | Source |
|---|---|---|
| AITRIP board outline | 69 × 60 mm (60 × 69 as rotated here) | Vaughn's listing photo (Amazon ASIN B0H8Y68C3B, $15 for 2 as listed by Vaughn) |
| Joystick module outline | 62.3 × 30.2 mm native (30.2 × 62.3 in the portrait mounting here) | Seller's dimensioned product photo (Amazon ASIN B0HFBXPGB3, Vaughn's pick, CRADLE-DESIGN §3.4) |
| Stick height / button height | 32.8 mm / 6.6 mm | Same dimensioned photo |
| Module feature centers (stick, diamond, small buttons, holes, header) | see position table | Measured off that photo: feature positions were located on the image and converted with a linear calibration against the printed 62.3 / 30.2 mm board size (both axes agreed at ≈0.0795 mm per image unit). Good to about ±1 mm — **provisional**. Originally measured in this same portrait arrangement; the landscape revision's native positions were the same measurements rotated, and this revision rotates them back |
| AITRIP feature positions (display glass + active area, EC11, KEY0, header, mounting holes) | see measured table below | **Photo-measured 2026-12-15** off Vaughn's top-down product photo (`drive-import/AITRIP-top-down.jpg` — actually an AVIF). Method: features located by visual grounding on the photo, converted with a per-axis linear calibration against the board edges at the listing's 69 × 60 mm (x: 0.0525 mm/px, y: 0.0528 mm/px — the two axes agree within 0.6%, so the photo is near-orthographic). Honest accuracy: about ±1 mm on centers, ±1.5 mm on sizes. Better than placeholders, but still photo-measured — calipers on the real board remain the final gate. The face positions here are those board measurements rotated 90° CW with the board |
| Brain board (electronics bay, §11A.6) | Waveshare ESP32-P4-POE-ETH class: board **78 × 21 mm** + stacked PoE module | Vaughn settled the brain as the ESP32-P4 class (2026-12-15); board size from Waveshare's outline data via retailer/spec listings read 2026-12-15 (electrokit, cnx-software, espkvm board tables all give 78 × 21 mm). Bay envelope in CRADLE-DESIGN §11A.6 |

Everything still marked PROVISIONAL (orange on the drawing)
is a placement that depends on a must-measure item below —
the joystick module's features and the stack heights. The
AITRIP features are drawn TEAL = photo-measured. The face
outline, the board outlines, the centering, and the gap are
design decisions, not measurements.

## AITRIP screen board — photo-measured values (2026-12-15)

Board coordinates: origin at the board's own top-left corner
(in its as-photographed, unrotated orientation), x right,
y down. Face coordinates come from the rotation in the next
section.

| Feature | Board coords (mm) | Size (mm) |
|---|---|---|
| Display glass / bezel outline | top-left (6.1, 3.6), center (24.5, 29.5) | 36.8 × 51.9 |
| Display active area (photo) | top-left (7.5, 4.9), center (24.5, 27.3) | ≈34.0 × 44.8 |
| EC11 knob center | (59.3, 19.5) | knob Ø ≈16.5 (16.2 × 16.9) |
| KEY0 plunger center | (58.9, 40.2) | body 12.6 × 13.4, top-left (52.2, 33.8) |
| 12-pin header row | along the board's **TOP edge**; hole centers y ≈1.1, first (GND) x 10.4, last (KO) x 39.3 | span 28.8 center-to-center (pitch ≈2.6 photo, 2.54 nominal) |
| Mounting holes ×4 | (2.6, 3.0), (66.2, 2.9), (2.7, 57.1), (66.1, 57.0) | Ø ≈2.8 |

Findings from the photo measurement:

- **The header is on the board's TOP edge** (as photographed),
  not the right or bottom edge. The 12 holes are silkscreened
  GND VDD SCL SDA RES DC CS BLK TRA TRB PSH KO along that
  edge, and the header strip ships loose (it floats above the
  board in the photo). This corrects an earlier chat claim
  that the pins ran down the right edge — in the top-down
  photo they do not. (After the 90° CW rotation below, that
  edge faces the joystick module — see the rotation table.)
- **Display orientation on the board is portrait** — the
  glass is 36.8 wide × 51.9 tall and the picture in the photo
  is upright. The glass extends ~5 mm below the active area
  (the FPC tail end), which is why the window is centered on
  the glass, not on the active area.
- **The photo's active area (≈34.0 × 44.8) reads larger than
  the computed 30.6 × 40.8** for a 240×320 2.0" panel — the
  product picture likely overstates the true pixel area. The
  window (48 × 33 as rotated) is sized off the glass outline
  with a ~1.9 mm lip per side; check it against the lit
  display at the paper-template step (must-measure 2).
- **Mounting holes are Ø ≈2.8** — snug for M3. Plan on M2.5
  screws (or drill out) for this board's standoffs; caliper
  confirms (must-measure list, panel level).

## Board orientations — the decisions and the reasoning

### AITRIP: rotated 90° clockwise (unchanged in this revision)

The board goes in **rotated 90° CW** (its as-photographed top
edge ends up on the right). Its footprint becomes 60 wide ×
69 tall, and every feature rotates with it — board coords
(bx, by) map to rotated coords (60 − by, bx); face coords add
the board's offset (10, 13).

| Feature | Face coords (mm) | Size (mm) |
|---|---|---|
| Display glass outline | x 14.5–66.4, y 19.1–55.9, center (40.5, 37.5) | 51.9 × 36.8 (landscape) |
| Display active area | x 20.3–65.1, y 20.5–54.5, center (42.7, 37.5) | ≈44.8 × 34.0 |
| Display window cutout | center (40.5, 37.5) | **48 × 33** |
| EC11 knob center | (50.5, 72.3) | cutout Ø20, knob Ø ≈16.5 |
| KEY0 plunger center | (29.8, 71.9) | opening Ø9; body 13.4 × 12.6 at x 22.8–36.2, y 65.2–77.8 |
| 12-pin header row | along the board's **right edge** (face coords): holes at x 68.9, y 23.4 (GND) → 52.3 (KO) | span 28.8 |
| Header keepout | x 65–70, y 20.4–55.3 (behind the face) | 5 mm strip on the board's right edge |
| Mounting holes ×4 | (12.9, 15.7), (67.0, 15.6), (13.0, 79.1), (67.1, 79.2) | Ø ≈2.8 |

Why rotate it, and why clockwise:

- **The menu screen reads landscape.** Upright, the window
  would be 33 wide × 48 tall — portrait lines about 33 mm
  wide for menu text. Rotated, the window is 48 × 33: fewer,
  longer lines, which is how the menu in CRADLE-DESIGN §3.3
  is written. The display is a bare SPI TFT the brain drives,
  so orientation is a firmware rotation setting, not a
  hardware constraint — the image is drawn landscape and
  reads left-to-right as normal. (The glass's FPC tail,
  ~5 mm past the active area, lands on the left side of the
  rotated glass; cosmetic only.)
- **The controls land in reach.** After the CW rotation the
  EC11 — the menu dial, the control the operator turns most
  — sits below the screen at (50.5, 72.3), with KEY0 below
  the screen's other corner at (29.8, 71.9): screen on top,
  its two controls underneath it, nothing hidden behind the
  knob hand. (The CCW rotation would put both controls along
  the top and the screen below them — the screen is the
  thing read most, so it keeps the top.)
- **The header keepout stays workable.** The header row
  lands on the board's right edge — the wing-internal edge,
  facing the joystick module across the 8 mm inter-board
  gap. The keepout (a 5 mm strip on the board, behind the
  face) and the plug's room sit in that internal zone, away
  from the wing's outer edges and away from the shared wall
  on the wing's right. No boss, screw, or rib goes in the
  strip; the internal leads drop from the plug into the body
  cavity (§11A.4). Straight vs right-angle header is still
  decided at must-measure 4.

### Joystick module: portrait again — stick up, D-pad down

The module goes back to the **portrait mounting of this
file's first revision**: the board rotated 90° CW from its
native landscape photo, so the stick sits at the **top** of
the module and the button diamond **below** it. Its
footprint is 30.2 wide × 62.3 tall — that swap is what
narrows the wing from 150 to 117.9 mm. Native coords (x, y)
map to portrait coords (30.2 − y, x); face coords add the
module's offset (78, 16.35).

**Portrait D-pad mapping (restored 2026-12-15):**

| Direction | Button |
|---|---|
| UP | **U7** |
| DOWN | **U6** |
| LEFT | **U5** |
| RIGHT | **U8** |

This **supersedes the native-landscape mapping** (UP=U8 ·
DN=U5 · L=U7 · R=U6) recorded in the landscape revision of
this file, which belonged to the un-rotated mounting and no
longer applies. The portrait mapping is the original photo
measurement's own: rotating the native centers 90° CW puts
U7 at the diamond's top (module-local (15.4, 44.5)), U6 at
its bottom (15.5, 57.4), U5 at its left (9.0, 50.7), and U8
at its right (21.6, 51.1). All six buttons ride the one BTNS
ladder pin and are decoded in firmware (CRADLE-DESIGN §3.5),
so the mapping is a firmware table — but the table must be
the portrait one now.

Module-local feature positions (origin at the module's own
top-left **in the portrait mounting**; face coords add the
offset (78, 16.35)):

| Feature | Module-local (mm) | Face coords (mm) |
|---|---|---|
| Stick center | (16.0, 12.2) | (94.0, 28.6) |
| Diamond UP = U7 | (15.4, 44.5) | (93.4, 60.9) |
| Diamond LEFT = U5 | (9.0, 50.7) | (87.0, 67.1) |
| Diamond RIGHT = U8 | (21.6, 51.1) | (99.6, 67.5) |
| Diamond DOWN = U6 | (15.5, 57.4) | (93.5, 73.8) |
| Small buttons (vertical pair) | (8.1, 29.7), (8.2, 36.1) | (86.1, 46.1), (86.2, 52.5) |
| Header keepout | x 26.2–38.2, y 24–38 (right edge; extends 8 mm past the outline) | x 104.2–116.2, y 40.4–54.4 |
| Mounting holes ×4 | (3.7, 2.5), (27.0, 2.5), (3.7, 59.5), (27.0, 59.5) | (81.7, 18.9), (105.0, 18.9), (81.7, 75.9), (105.0, 75.9) |

Notes on the portrait mounting:

- **The two small buttons form a vertical pair** on the
  module's left side, between the stick and the diamond
  (local x ≈8, y 29.7 and 36.1). Their plunger slots rotate
  with the board: **5 wide × 6 tall mm** in this mounting.
- **The 6-pin header lands on the module's right edge** —
  which in the mirrored body is the edge facing the shared
  wall. The keepout extends 8 mm past the board outline to
  face x 116.2, just 1.7 mm short of the wing's right edge:
  no boss, rib, or wall thickening may sit in that strip,
  and the shared wall's wire channel (§11A.6) is placed at
  the wall's rear, clear of this plug zone at the wall's
  face end. The module's leads stay inside the wing cavity
  (the brain is in the same half); nothing of the module's
  crosses the split.
- Which of the small-button pair is U11 and which is U10 is
  not unambiguously bound to a center by the photo
  measurement — it rides along with must-measure 5/9 like
  the rest of the module's provisional geometry.

## Layout decisions

1. **Landscape wing, boards side by side** (Vaughn,
   2026-12-15). Wing height 95 vs the deck face's 78: with
   bottoms aligned in the body, the wing extends only
   **17 mm** past the deck's top (the portrait stack put it
   72.3 mm past). Retained from the landscape revision.
2. **AITRIP rotated 90° CW** — landscape screen, controls
   under the screen, header on the wing-internal edge.
   Reasoning in the orientation section above. Unchanged in
   this revision.
3. **Joystick module back to portrait** (Vaughn, 2026-12-15,
   this revision) — stick up, D-pad down, specifically to
   narrow the wing: 150 → 117.9 mm. The **portrait D-pad
   mapping (UP=U7 · DN=U6 · L=U5 · R=U8)** applies again;
   the landscape revision's native mapping is superseded.
4. **The unit is mirrored** (Vaughn, 2026-12-15, this
   revision): the control wing — with **all** the
   electronics — is the body's **left** section; the slide-in
   deck channel is the **right** section and contains
   nothing but the channel, its cable well, and the deck's
   USB lead pass-through. Within the wing the board order is
   unchanged (AITRIP left, module right): a physical board
   cannot be mirrored, only the wing/channel sides swap, so
   every rotated position above carries over untouched. The
   module ends up adjacent to the shared wall, its header
   keepout facing it (see the portrait notes). Full body
   treatment in CRADLE-DESIGN §11A.6.
5. **Shared-wall joinery** (Vaughn, 2026-12-15, this
   revision): the split between the body halves registers on
   **3 printed dowel pins** (wing half) into matching holes
   (channel half), clamps with **4 M3 bolts** on heat-set
   inserts, and carries a **≈40 × 15 mm wire channel**
   through the wall for the deck's USB lead and any
   cross-half wiring. Full spec in CRADLE-DESIGN §11A.6.
6. **Brain settled: ESP32-P4 class** (Vaughn, 2026-12-15,
   this revision): everything — the deck via USB host, the
   screen, the joystick — connects to the ESP, and the ESP
   controls everything over the network. The electronics bay
   in the wing half is sized for the **Waveshare
   ESP32-P4-POE-ETH class** board (78 × 21 mm + its stacked
   PoE module). This closes the S3-vs-P4 question the
   landscape revision left open. Bay spec in §11A.6; the
   power/architecture sections (§3.6, §4) are updated by a
   separate pass — this file sizes nothing electrical.
7. **Both headers get keepout zones behind the face** (pink
   on the drawing): no standoffs, screws, or bosses in those
   rectangles, and room for each plug. The AITRIP's keepout
   is the 5 mm strip along its rotated right edge, facing
   the inter-board gap. The module's keepout runs along its
   right (shared-wall) edge in portrait and extends 8 mm
   past the board outline — in the body that zone is inside
   the wing cavity against the shared wall, and no wall rib
   or boss may cross it.
8. **Boards mount behind the face on printed standoff
   bosses** with M3 heat-set inserts (the BOM's existing
   enclosure hardware, CRADLE-DESIGN §10 item 9) — in the
   body, the bosses are part of the wing (§11A.4). Boss
   positions are drawn at each board's corner holes. The two
   boards will likely need different boss heights so their
   controls land flush together — must-measure 10.

## Flush-mount approach, control by control

- **Display:** rectangular window cutout, **48 × 33 mm**,
  centered on the photo-measured (rotated) glass outline
  (51.9 × 36.8) — about 1.9 mm of lip per side hides the
  glass edge. The board sits on standoffs sized to put the
  display face about 0.5–1 mm behind the face.
- **EC11 dial:** Ø20 mm round cutout at the photo-measured
  (rotated) center. The encoder body stays behind the face,
  the shaft passes through, the knob rides in front. The
  knob itself photo-measures Ø ≈16.5, so Ø20 clears it with
  ~1.75 mm to spare all round (the knob can pass through the
  cutout for assembly).
- **KEY0 button:** Ø9 mm opening over the photo-measured
  (rotated) plunger center — finger access, or a printed
  plunger cap if the button sits too deep. The button body
  (13.4 × 12.6 as rotated) is drawn dashed for reference.
- **Stick:** Ø26 mm round opening. The stick base stays
  behind the face; shaft and cap pass through. With the
  board about 6 mm behind the face, the opening has to clear
  the stick's tilt throw at that height — must-measure 7.
- **Diamond buttons (×4):** Ø10 mm openings at the portrait
  positions; the buttons' own caps (6.6 mm tall) poke
  through and sit near-flush. The printed rocker-cap option
  from CRADLE-DESIGN §3.5 stays a Phase 1 feel decision — it
  would replace these four openings with one larger diamond
  opening.
- **Small buttons U11/U10:** these are low SMD tactile
  switches (~3–4 mm tall); they cannot reach the face on the
  same board spacing as the diamond buttons. In portrait
  orientation their slots are **5 wide × 6 tall mm** (the
  landscape revision's 6 × 5 rotated back with the board),
  and the print job includes two small plunger caps that
  ride in the slots and press the switches.

## Position table (face coordinates, mm)

| Feature | Position | Size |
|---|---|---|
| AITRIP board outline (rotated) | x 10–70, y 13–82 | 60 × 69 |
| Display glass outline (photo-meas, rotated) | x 14.5–66.4, y 19.1–55.9 | 51.9 × 36.8 |
| Display active area (photo-meas, rotated) | x 20.3–65.1, y 20.5–54.5 | ≈44.8 × 34.0 |
| Display window cutout | center (40.5, 37.5) | 48 × 33 |
| EC11 knob cutout (photo-meas, rotated) | center (50.5, 72.3) | Ø20 (knob Ø ≈16.5) |
| KEY0 opening (photo-meas, rotated) | center (29.8, 71.9) | Ø9 (body 13.4 × 12.6) |
| AITRIP header keepout (photo-meas, rotated) | x 65–70, y 20.4–55.3 (right edge) | behind face |
| AITRIP standoffs (photo-meas, rotated) | (12.9, 15.7), (67.0, 15.6), (13.0, 79.1), (67.1, 79.2) | Ø2.8 |
| Joystick module outline (portrait) | x 78–108.2, y 16.35–78.65 | 30.2 × 62.3 |
| Stick opening (prov.) | center (94.0, 28.6) | Ø26 |
| Diamond UP = U7 (prov.) | (93.4, 60.9) | Ø10 |
| Diamond LEFT = U5 (prov.) | (87.0, 67.1) | Ø10 |
| Diamond RIGHT = U8 (prov.) | (99.6, 67.5) | Ø10 |
| Diamond DOWN = U6 (prov.) | (93.5, 73.8) | Ø10 |
| Small-button slots (prov.) | centers (86.1, 46.1), (86.2, 52.5) | 5 × 6 each |
| Module header keepout (prov.) | x 104.2–116.2, y 40.4–54.4 (right edge, toward shared wall) | behind face |
| Module standoffs (prov.) | (81.7, 18.9), (105.0, 18.9), (81.7, 75.9), (105.0, 75.9) | Ø3.2 |
| Face mounts | (6, 6), (111.9, 6), (6, 89), (111.9, 89) | Ø3.4 |

## Print-size constraint — the body prints in pieces

Vaughn's constraint (2026-12-15): **every printed piece
fits the smaller of his two printers — the Bambu A1 mini's
180 × 180 × 180 mm plate** (the Flashforge Adventurer 5M's
220 mm plate is the larger fallback, not the design target).
The combined body is now **≈258 mm wide** (wing section
≈118 + channel section ≈140, sharing one wall), ≈95 tall at
the face and ≈112 deep at the base — still past any single
plate — so the body is **designed to print in four pieces**,
split at the natural seam: the shared wall between the
control wing (left) and the deck channel (right). The top
shell splits there; the base shell splits on the same plane.
The split crosses neither the wing face nor the channel
(§11A.1's rule), and the pieces join on the §11A.6 joinery —
dowel pins register the halves, M3 bolts on heat-set
inserts clamp them, and a wire channel passes through the
wall. Full treatment in CRADLE-DESIGN §11A.6.

| Piece | Bounding box ≈ (W × D × H, mm) | Plate footprint | Fits 180 × 180? |
|---|---|---|---|
| Top shell — wing section | 124 × 100 × 85 | ≈124 × 100 | yes |
| Top shell — channel section | 140 × 92 × 60 | ≈140 × 92 | yes |
| Base shell — wing half | 124 × 112 × 20 | ≈124 × 112 | yes |
| Base shell — channel half | 142 × 112 × 20 | **≈142 × 112 — largest piece** | yes |

**Largest piece footprint: ≈142 × 112 mm** (base shell,
channel half); largest single dimension 142 mm (the channel
pieces' width — the narrowed wing pieces are ≈124). Every
piece clears the 180 mm plate with at least ~38 mm to spare
on its longest axis, and every height is far under the
180 mm Z limit. **No piece needs the 220 plate** — if a
future revision grows a piece past 180, that piece is
flagged here explicitly rather than assumed onto the bigger
printer. All bounding boxes are provisional planning
envelopes (face dimensions + wall allowances); they are
fixed at CAD time from the measured deck (§11A.2) and the
protractor-checked slope (§11A.3). This wing face itself
(117.9 × 95) is one face of the wing top-shell piece and
fits the plate on its own — the flat bench-mockup print of
this layout is a single-plate job.

## MUST-MEASURE list — before this face is printed

What the photos cannot give. The AITRIP board's in-plane
geometry dropped off this list on 2026-12-15 (photo-measured,
above); what remains for it is heights, the header's
clearance, and one lit-display check.

**AITRIP screen board** (positions photo-measured; heights
and clearances unknown):

1. Display stack height — board face to display face — which
   sets that board's standoff height. Also board thickness.
2. Display window vs the lit display: power the board, hold
   the paper template over it, and confirm the **48 × 33**
   window (sized off the rotated glass outline) shows the
   whole active area — the photo's active-area reading
   (≈44.8 × 34.0 as rotated) disagrees with the computed
   40.8 × 30.6, and only the lit display settles which is
   true. Confirm at the same time that the firmware's
   landscape rotation renders the menu upright in the
   rotated mounting.
3. EC11: shaft diameter and length, knob height, and whether
   a knob is included (center and knob Ø ≈16.5 are
   photo-measured).
4. Header: connector height behind/above the board and the
   plug's clearance in its rotated position — the row now
   runs along the board's right edge, facing the inter-board
   gap (8 mm) and the module beyond it; straight vs
   right-angle header is decided here, with the plug's room
   taken from the gap and the cavity, never from the
   module's keepout. KEY0 button height rides along with
   this check.

**LONELY BINARY joystick module** (photo-measured, ±~1 mm):

5. All feature centers **in the portrait mounting**: stick
   center, the four diamond centers and their pitch (photo
   says ~12.8 mm), the two small-button centers — and which
   of the pair is U11 vs U10. Confirm against the drawing's
   position table and the portrait D-pad mapping (UP=U7 ·
   DN=U6 · L=U5 · R=U8).
6. Mounting holes: centers and hole diameter (photo insets
   measure ≈2.5–3.7 mm; drawing assumes Ø3.2).
7. Stick: base footprint, and the tilt throw measured at the
   face plane (~6 mm above the board) — this fixes the stick
   opening diameter (drawing: Ø26).
8. Header in portrait orientation: the 6-pin row runs along
   the module's **right** long edge (the shared-wall side);
   confirm its position along that edge and the plug's
   clearance behind the face (drawing keepout: local
   x 26.2–38.2, y 24–38, extending 8 mm past the board
   outline toward the shared wall). Confirm the plug and its
   leads clear the shared wall itself — the wall's wire
   channel (§11A.6) is placed at the wall's rear, away from
   this zone, and the two must not meet.
9. Button caps: diamond cap diameter (openings assume
   ≤9 mm) and the small buttons' body size (slots assume
   ≤5.5 × 4.5 mm) and height, which sizes the plunger caps.

**Face / body level:**

10. Standoff/boss height for EACH board, so the display
    face, the knob shaft, the stick, and the button caps
    all land flush at the same face — measure both boards'
    stack heights and set the bosses per board. (The
    AITRIP's Ø ≈2.8 holes also settle its screw size here —
    M2.5 planned.)
11. Face thickness: 3 mm assumed. Check it against the EC11
    shaft length and the stick's neck before committing.
12. Brain board (ESP32-P4 class, §11A.6): with the
    Waveshare ESP32-P4-POE-ETH (or its class equivalent) in
    hand, confirm the board's 78 × 21 mm outline, the PoE
    module's stacked height and footprint, and the USB host
    port's position against the §11A.6 electronics-bay
    envelope (≈95 × 60 × 40 mm clear, PROVISIONAL) — the
    bay's boss pattern is cut from the real board at CAD
    time.

**First step when the boards are in hand:** print
`panel-layout.svg` at 100% on paper, lay both boards on it
— the AITRIP rotated, the module in portrait, stick up —
and check every feature against the printout. Fix the
drawing from the calipers, then print plastic.

## Decision log

- **2026-12-15 (first revision):** portrait stack — screen
  board on top, joystick module below it rotated 90° CW
  into portrait (stick up, diamond down), face 95 × 150.3.
  Portrait D-pad mapping recorded: UP=U7 · DN=U6 · L=U5 ·
  R=U8. AITRIP photo-measurement landed the same day (header
  on the board's top edge; display portrait on the board;
  window 33 × 48).
- **2026-12-15 (landscape revision):** Vaughn reoriented
  the wing to landscape after seeing the to-scale body view
  (the portrait wing stood 72.3 mm past the deck's top).
  Face 150 × 95; boards side by side; AITRIP rotated 90° CW
  (landscape screen, window 48 × 33, header on the
  wing-internal edge); joystick module in its **native**
  orientation with the **native D-pad mapping UP=U8 ·
  DN=U5 · L=U7 · R=U6** — the portrait remap superseded.
  Wing extends 17 mm past the deck top (bottoms aligned).
  Print-size constraint recorded the same day: four-piece
  body, every piece inside the A1 mini's 180 mm plate,
  largest piece ≈156 × 112 mm.
- **2026-12-15 (mirrored revision — this file):** three of
  Vaughn's directions plus an architecture decision, all
  the same day. (1) The joystick module returns to
  **portrait** (stick up, D-pad down) inside the landscape
  wing, to narrow it: face 150 → **117.9 × 95**; the
  **portrait D-pad mapping UP=U7 · DN=U6 · L=U5 · R=U8**
  applies again and the landscape revision's native mapping
  is superseded. (2) The unit is **mirrored**: control wing
  + all electronics on the **left**, slide-in channel alone
  on the **right**; QC5's assumed right-side joystick is
  answered the other way. (3) The shared wall gets Vaughn's
  joinery: **3 dowel pins + 4 M3 bolts + a ≈40 × 15 mm wire
  channel** (spec in CRADLE-DESIGN §11A.6). (4) The brain is
  **settled as the ESP32-P4 class** — the open S3-vs-P4
  question is closed; the electronics bay is sized for the
  Waveshare ESP32-P4-POE-ETH class board (78 × 21 mm + PoE
  stack), and the deck, screen, and joystick all connect to
  the ESP, which controls everything over the network.
  Combined unit now ≈258 wide × 95 tall; largest print
  piece is now the channel base half, ≈142 × 112 mm.
