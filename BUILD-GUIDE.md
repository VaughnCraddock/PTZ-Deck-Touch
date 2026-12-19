# PTZ Deck Touch - Build Guide


> **V2 GEOMETRY SYNC (2026-12-16, at Vaughn's direction): Sam's V2
> CAD is now the canonical case geometry.** Where any section below
> conflicts with this note, this note and the V2 files win. The old
> text is kept as design history. Do not print bodies from the old
> dimensions.
>
> - Source files: `vaughn-cad-v2/` (build.py, STL files, Readme.txt).
> - Editable SolidCraft rebuild: `solidcraft-v2/` - Deck-body,
>   Deck-panel, Controls-body, Controls-panel, one component model
>   for each part that must fit, and
>   Assembly-PTZ-Deck-Touch-V2.solidcraft. Each design has STEP and
>   STL files beside it. Clearance report:
>   `solidcraft-v2/CLEARANCES.md`.
> - Each body is 150 x 140 x 137.05 mm. Each panel is 150 x 144 x
>   3 mm. The assembled unit is 300 mm wide x 140 mm deep x 137.1 mm
>   high. The face slope is 53 degrees. The rear face leans about
>   15 degrees from vertical.
> - The shared-wall joint is a four-point M4 x 0.7 joint. Hex nuts
>   sit in the deck case. Screws and washers feed from the controls
>   case. This replaces the old 6 x M3 through-bolts and 3 dowel
>   pins. The M4 stack was checked in the model: washer 0.8 mm +
>   grip 7.0 mm + nut 3.2 mm on a 12 mm screw leaves 1.0 mm past
>   the nut.
> - The cable passage has a 70 mm wide lower path, 12 to 36 mm
>   above the floor, with a short ear that carries the upper front
>   screw. Route thick plugs below the ear. The rear cable opening
>   is 70 x 34 mm.
> - Interference checks on the SolidCraft exports measured 0.0 for
>   panel-to-body, body-to-body, the joint test solids, deck-to-
>   panel, stick-throw cone-to-panel, and the ESP plug keep-out
>   through the passage. The deck opening is 141 x 96 mm for a
>   nominal 140 x 95 mm deck: 0.5 mm per side.
> - The ESP port edge sits 11 mm from the shared-wall inner face.
>   Plugs cannot be pushed in with the board bolted down. Pre-route
>   and plug the cables first, then seat the board.
>
> **Open conflicts. Sam's numbers were kept. Nothing was silently
> changed. Settle these with calipers on real parts before you
> print bodies:**
>
> 1. Deck size: Sam modeled 140 x 95 x 18 mm. The retailer spec is
>    129 x 78 x 22 mm. If the retailer spec is right, the opening
>    is about 12 x 18 mm oversized and the seat is 4 mm too
>    shallow.
> 2. ESP board: Sam's template is 65 x 55 mm with floor holes on a
>    33 x 48 mm pattern. The real Waveshare board is 55 x 68 mm.
>    The floor holes match the real board in neither orientation.
> 3. Screen board mounts: Sam used 55 x 65.5 mm. The photo measure
>    is about 54.1 x 63.5 mm. The LCD window only works with the
>    board turned to landscape.
> 4. Joystick opening: the 16 mm opening clears only if the stick
>    pivot is about 8.6 mm or less behind the panel face. Pivot
>    depth and throw angle are not measured yet.
> 5. Small holes: EC11 hole 15.5 mm against a 16.5 mm knob, KEY0
>    hole 8 mm against a 9 mm spec, diamond button holes 5 mm
>    against 10 mm caps.
>
> Print order stays: Sample-head and Sample-nut first, then the
> Check-Deck, Check-Controls, and Check-ESP gauges against real
> hardware, then the bodies. Use PETG.

Detailed construction instructions and the complete pin-to-pin
wiring reference for the PTZ Deck Touch control station.

Status: build document, prepared 2026-12-15. The design record
is CRADLE-DESIGN.md in this folder. This guide tells you how to
build the unit the design describes. Nothing has been built
yet. Read the whole guide once before you start.

Procedure sections use short sentences. Do one action per
step. Do the steps in order. Do not skip a gate step.

Words marked PROVISIONAL are not final. A provisional number
comes from a photo measurement or a listing. The real part in
your hand overrules a provisional number every time.

---

## 1. What you are building

You are building a standalone camera control station in a
3D-printed two-case body.

- The left case is the Macro Controller Case. A bought macro
  deck slides into a channel in this case.
- The right case is the Controller Unit Case. A faceplate
  bolts to the front of this case. The screen board and the
  joystick module mount on the faceplate. The brain board
  bolts to the floor of this case, behind the faceplate.
- The two cases bolt together at the center. A channel in the
  center wall carries the deck cable from the left case to
  the brain.
- The brain hosts the deck over USB. The brain reads the
  screen board, the knob, and the joystick module. The brain
  controls the cameras, the switcher, and the stand over the
  network. No computer runs during a meeting. The computer
  only programs the unit.

### 1.1 The locked parts list (short)

| Part | What it is | Source in the design |
|---|---|---|
| Brain | Waveshare ESP32-P4-WIFI6-POE-ETH, SKU 32832 | CRADLE-DESIGN section 3.2, LOCKED |
| Bought deck | ActionRing Stream Controller Deck (N3 Black) | section 3.1 |
| Screen board | AITRIP 2.0 inch TFT LCD with Rotary Encoder EC11, from a 2-pack | section 3.3 |
| Joystick module | LONELY BINARY Slim Joystick Module (TinkerBlock), from a 3-pack | section 3.4 |
| Console access | No part fitted. The brain Type-C stays inside the unit (section 9.4) | section 3.6, CRADLE-DESIGN section 11A.7 |
| microSD card | SanDisk Ultra 32 GB microSDHC | section 3.8 |
| Case hardware | M3 brass heat-set insert and screw assortment | SHOPPING-LIST A1 |
| Small hardware | M2.5 screw and standoff assortment | SHOPPING-LIST A2, item W8 |
| Plastic | PETG filament, roughly 450 g | section 11A |
| Wire and small parts | Hookup wire, leads, headers, terminals | SHOPPING-LIST A1, item 9 |

Options, fitted only when the build calls for them:

| Option | Parts | Source |
|---|---|---|
| Battery (Option 3) | Adafruit PowerBoost 1000 Charger, protected 18650 cell, holder sized for the protected cell, TPS2121-class priority mux board | section 4.3 |
| Relay stand stage | SunFounder 2-Channel DC 5V Relay Module with optocoupler, 3-position screw terminal block | section 6.4 |
| Bench breakout | Geekworm G469 terminal HAT - bench only, never fitted in the unit, relabeled | research/Q |

The full priced list is SHOPPING-LIST.md in this folder.

### 1.2 What this build does not have

- No target-color RGB LED. The first design (DESIGN.md) puts
  an RGB LED beside its joystick. This build does not. The
  status screen shows the current target in words. That
  screen line does the LED's job (CRADLE-DESIGN section 6.1).
- No USB hub. The deck plugs straight into the brain
  (section 3.6).
- No separate panel piece. The faceplate is a part. The
  faceplate carries the two control boards. The faceplate
  bolts into the right case.
- No terminal HAT in the finished unit. The Geekworm G469
  is a bench tool only. Final wiring is crimped leads
  landed on the brain header pins (section 6).
- No panel-mount USB-C. The brain Type-C stays inside the
  unit. Reach it with the deck out (section 9.4). The
  SparkFun panel extension from earlier drafts is not
  bought and not fitted.

---

## 2. Tools and consumables

Have these on the bench before you start.

Tools:

- Soldering iron, with a fine tip.
- Multimeter.
- Calipers.
- Protractor.
- Ferrule crimper, ratcheting type.
- Pin crimper for 2.54 mm crimp terminals (SN-28B class).
- Wire cutters and wire strippers.
- Small screwdrivers, Phillips and flat.
- A computer for programming and for the bench tests.

Consumables:

- Solder, 0.8 mm.
- Flux and spare iron tips.
- Ferrule assortment, 0.5 to 1.5 mm2.
- Heat shrink tubing assortment, with adhesive-lined pieces.
- Silicone stranded hookup wire, 24 AWG, for signal wires.
- Silicone stranded hookup wire, 20 to 22 AWG, for 5 V power
  wires.
- Dupont jumper leads, male-to-male and male-to-female sets.
  Bench work only.
- Crimp pins and housings, 2.54 mm Dupont type, for the
  final build's leads.
- Ethernet patch cables, about 1 to 2 m, two pieces.
- USB-C data cables, 1 m class, one or two pieces.
- Self-adhesive foam pad sheet.
- Painter's tape and a marker, for wire labels.

Wire gauge rule for the whole build:

- Signal wires: 24 AWG.
- 5 V power wires: 20 to 22 AWG.
- Battery branch wires: 20 to 22 AWG.

---

## 3. Safety notes

Read this section before you touch power.

### 3.1 Battery rules (Option 3)

These rules come from the design record (section 4.3 and
research/K). They are not optional.

- Never connect a raw 18650 cell directly to the 5 V rail.
  Do not do it in either direction.
- Rail to cell is uncontrolled charging. The rail pushes the
  cell past its 4.2 V maximum. That is the fire case.
- Cell to rail is an unboosted sag. The cell gives 4.2 V down
  to about 3.0 V. The system needs a true 5 V. The cell also
  gets no discharge cutoff on a direct tie.
- Always fit the charger and boost module between the holder
  and the rail. The module is mandatory. It sets the charge
  voltage. It sets the charge current. It boosts the cell to
  a true 5 V.
- Never remove the cell while the unit runs on battery. A
  removal is an instant power cut. The cut can land in the
  middle of a microSD write.
- Fit the cell only with the unit wired or switched off.
  Fitting the cell is a service action. It is not a
  mid-meeting move.
- Mark the holder + and - at build time. A plain holder takes
  the cell either way round. Meter-check the first fit before
  you connect the module.
- The PowerBoost 1000 Charger has no cell protection on the
  board. Use a protected 18650 cell with this module. A
  protected cell runs about 70 mm long. Size the holder for
  the protected cell.
- The battery branch reaches the system rail only through
  the priority mux. Never tie the boost output straight to
  the rail. Never share a plain node between the boost output
  and the wired rail.

### 3.2 Relay stage rules

- Switch the low-voltage secondary side of the stand
  transformer only. Never switch mains. The mains side of
  the stand transformer is the hall's existing wiring. Do
  not touch it.
- Read the stand transformer label before you wire the
  stage. Confirm the secondary voltage. Confirm the motor
  stall current. The relay contacts must be rated above
  both numbers.
- Fit ferrules on every stranded wire that lands in a screw
  terminal.

### 3.3 Power discipline

- Use one wired power source at a time during the bench
  build: the USB adapter feed, or PoE. The design allows
  both at once on this board. Prove each one alone first.
- Connect no power until a wiring table tells you to.
- Meter every rail before you connect a board to it.
- No pin on the brain is 5 V tolerant. Never put 5 V on a
  brain GPIO pin. The joystick module and the screen board
  are 3.3 V devices. Feed them 3.3 V only.
- The stand serial link carries a trap. A 5 V stand
  controller can send a 5 V TX line. Do not connect a 5 V TX
  line to a brain pin. Section 6.5 covers this.

### 3.4 Print and handling safety

- PETG prints hot. Let every piece cool on the plate before
  you handle it.
- Support the deck channel piece by its walls when you test
  fit the deck. Do not force the deck. A firm slide is
  right. A forced slide cracks the print.

---

## 4. Print the parts

Print in PETG. Print the fit-test piece first. Print the
shells face-down. The face-down orientation keeps the sloped
face smooth and keeps the slope off the overhang.

Nozzle rule:

- The shells want a 0.4 mm nozzle.
- The Bambu A1 mini currently wears a 0.2 mm nozzle. Swap to
  0.4 mm before you print the shells.
- Keep the 0.2 mm nozzle for the channel fit-test piece and
  the small plunger caps. Its detail suits those parts.
- The Adventurer 5M also prints every piece. Print the top
  shells on the 5M. Their footprint is 150 by 171 mm. That
  size leaves no brim room on the A1 mini plate.

### 4.1 Step 1 - Print the channel fit-test piece FIRST

Do this step before you print any shell.

1. Measure the wedge angle on the real deck with the
   protractor.
2. Record the angle. The design value is 53 degrees.
   Vaughn set that value on 2026-12-15. It supersedes the
   earlier 38 and 41 degree values. The value is still
   PROVISIONAL. Your measurement overrules it.
3. Measure the deck width with the calipers. Published
   widths conflict, 129 mm against 131 mm. That conflict is
   PROVISIONAL data. Your measurement overrules it.
4. Set the channel width from your measured deck width. Add
   about 0.5 mm clearance per side.
5. Print the short channel test piece. Include the floor at
   your measured angle. Include both guide grooves. Include
   the stop ledge. Include the detent lip.
6. Slide the real deck through the test piece.
7. Check the fit. The deck must slide with a firm push. The
   deck must not rattle. The detent must click at the end of
   travel.
8. Fix the print and reprint if the fit is wrong. Do not
   print the shells until this piece passes.

### 4.2 Step 2 - Print the body pieces

The body prints in four pieces, plus the faceplate, plus the
Option 3 battery cover when fitted. All sizes below are
PROVISIONAL planning envelopes. CAD fixes the final sizes
from the measured deck and the measured angle.

| Piece | Approximate size, W by D by H, mm | Orientation |
|---|---|---|
| Top shell, channel section (left case) | 140 by 92 by 60 | Face-down |
| Top shell, wing section (right case) | 124 by 100 by 85 | Face-down |
| Base shell, channel half | 142 by 112 by 20 | Floor-down |
| Base shell, wing half | 124 by 112 by 20 | Floor-down |
| Faceplate | About 135 wide, per Vaughn's layout drawing | Face-down |
| Battery bay cover (Option 3) | About 100 by 80 | Flat |

Print rules:

1. Print the top shells face-down.
2. Print the base shells floor-down.
3. Print one piece at a time on the A1 mini. Center each
   piece on the plate.
4. Fit the foam pad inside the deck channel after printing.
   Cut the pad to the channel floor size.
5. Press the M3 heat-set inserts into their lugs while the
   pieces are on the bench. The shared wall takes 4 inserts
   on the channel half. The faceplate bosses take their
   inserts. The base shells take theirs.
6. Print 3 dowel pins if the CAD model uses loose pins. The
   dowel spec is in section 9.2.

### 4.3 Step 3 - Print the paper template and check the boards

1. Print panel-layout.svg at 100 percent on paper. The file
   is in this project folder.
2. Lay the screen board on the paper. Use the rotated
   position from PANEL-LAYOUT.md.
3. Lay the joystick module on the paper. Use the portrait
   position from PANEL-LAYOUT.md.
4. Check every feature against the printout. Check the
   display window. Check the knob position. Check the stick
   position. Check every screw hole.
5. Fix the drawing from your caliper readings if a feature
   is off. The photo-measured positions are good to about
   plus or minus 1 mm. They are PROVISIONAL until this check
   passes.

---

## 5. Prepare the boards

### 5.1 The brain board

The brain is the Waveshare ESP32-P4-WIFI6-POE-ETH, SKU
32832. Board outline: 55.00 by 68.00 mm. The 2 by 20 header
runs along the 55 mm edge. The USB Type-A socket and the
RJ45 sit on the opposite edge. The microSD slot sits beside
them. Mounting holes: 48.00 mm across, 33.00 mm spacing, per
the maker's outline drawing. Confirm the hole pattern on the
real board with calipers before you cut the case bosses.

1. Inspect the board. Find pin 1 on the header. Pin 1 is the
   corner pin at the left end of the header, marked 1 on the
   silk. Pin 1 is 5 V.
2. Check the header. The header must sit straight and fully
   seated. Touch up a bent pin now, not later.
3. Fit the C6 antenna on its IPEX lead. Place the antenna
   away from the PoE section of the board. Keep it away from
   metal. The case design holds an antenna keepout zone for
   it.
4. Format the microSD card as FAT32.
5. Insert the card into the board's microSD slot. Push it
   until it clicks.

### 5.2 The screen board - AITRIP 2.0 inch TFT with EC11

Board outline: 69 by 60 mm. Mounting holes: 4, diameter
about 2.8 mm, at board corners (2.6, 3.0), (66.2, 2.9),
(2.7, 57.1), (66.1, 57.0) in board coordinates. The hole
pattern spacing is 63.6 mm across by 54.1 mm down. Plan M2.5
screws for this board. These positions are photo-measured.
They are PROVISIONAL until your calipers confirm them.

The board carries a 12-pin header along its top edge. The
header strip ships loose in the box.

1. Solder the 12-pin header strip to the board. Solder it
   straight. The pins point up from the component side, the
   way the product photo shows the strip.
2. Read the silkscreen beside the header. The photo record
   reads the pin names in this order from one end: GND, VDD,
   SCL, SDA, RES, DC, CS, BLK, TRA, TRB, PSH, KO. Confirm
   every name against the real board. Section 6.4 is
   PROVISIONAL until you do.
3. Do not power this board yet. Its display driver is
   unverified. Section 7 proves the board on the bench
   before the case is printed around it.

### 5.3 The joystick module

The module is the LONELY BINARY Slim Joystick Module. Board
outline: 62.3 by 30.2 mm native. Mounted in portrait in this
build: 30.2 wide by 62.3 tall. Mounting holes: 4, one per
corner. In portrait-local coordinates the holes sit at
(3.7, 2.5), (27.0, 2.5), (3.7, 59.5), (27.0, 59.5). The hole
pattern spacing is 23.3 mm across by 57.0 mm down. The hole
diameter is PROVISIONAL, assumed 3.2 mm. Plan M3 screws.
Confirm the diameter with calipers.

The module has a 6-pin header. The pin names on the module
are GND, 3V3, BTNS, X, Y, KEY.

1. Check the 6-pin header. Solder it if it ships loose.
2. Read the silkscreen. Confirm the pin order on the real
   module before you wire it.
3. Fit the module in its portrait orientation for every
   check in this guide. Stick at the top. Diamond below the
   stick. The two small buttons form a vertical pair on the
   left side.

### 5.4 The relay module (option)

The relay stage uses the SunFounder 2-Channel DC 5V Relay
Module. It has a 4-pin control header: VCC, GND, IN1, IN2.
It has two contact terminal sets. Each set has COM, NO, NC.

1. Inspect the module. Find the VCC, GND, IN1, IN2 labels.
2. Find the COM, NO, NC labels on both contact sets.
3. Do not wire the module yet. Section 6.6 gives the wiring.
   Section 7 tests it into a load before it touches a stand.

---

## 6. Pin reference and pin-to-pin wiring

Wire the bench build first. Section 7 tests the bench build.
Land the same wires in the case in sections 8 and 9. The
pin assignments do not change between the bench and the
case. The wire hardware does change:

- Bench: Dupont jumper leads on the header pins. The
  Geekworm G469 terminal HAT may carry the bench wiring.
  The HAT stays on the bench. Relabel the HAT before use
  (research/Q). Never wire by its printed Pi labels.
- Final build: no jumpers and no HAT. Make each lead from
  hookup wire. Crimp a pin on each end. Seat the pins in
  the matching housings. Plug the housings directly onto
  the brain header pins. Cut each lead to its fitted
  length. Label each lead at both ends. A finished lead
  must not pull out, shake loose, or need a jumper to
  reach.

### 6.1 The brain header - all 40 pins

This table comes from the maker's pin-definition drawing,
supplied by Vaughn on 2026-12-15, and it matches research/Q
position for position. Wire by this table. Never wire by
another board's pinout. The base ESP32-P4-POE-ETH board
(SKU 32088) has a different header pinout. Its pin numbers
do not carry over to this board.

Pin 1 is the corner pin. Pin 1 is 5 V. The odd pins run down
one row. The even pins run down the other row.

| Pin | Signal | Pin | Signal |
|---|---|---|---|
| 1 | 5V | 2 | 3V3 |
| 3 | 5V | 4 | GPIO7 (SDA) |
| 5 | GND | 6 | GPIO8 (SCL) |
| 7 | GPIO37 (TXD) | 8 | GPIO23 |
| 9 | GPIO38 (RXD) | 10 | GND |
| 11 | GPIO22 | 12 | GPIO21 |
| 13 | GND | 14 | GPIO20 |
| 15 | GPIO5 | 16 | GPIO6 |
| 17 | GPIO4 | 18 | 3V3 |
| 19 | GND | 20 | GPIO3 |
| 21 | GPIO1 | 22 | GPIO2 |
| 23 | GPIO36 | 24 | GPIO0 |
| 25 | GPIO32 | 26 | GND |
| 27 | GPIO25 | 28 | GPIO24 |
| 29 | GND | 30 | GPIO33 |
| 31 | GPIO54 | 32 | GPIO26 |
| 33 | GND | 34 | GPIO48 |
| 35 | GPIO46 | 36 | GPIO53 |
| 37 | GPIO27 | 38 | GPIO47 |
| 39 | GPIO45 | 40 | GND |

Power facts from the table:

- 5 V lives at pins 1 and 3 only.
- 3V3 lives at pins 2 and 18 only.
- Ground lives at pins 5, 10, 13, 19, 26, 29, 33, 40.
- A dedicated 2-pin 5V/GND power connector sits beside the
  header. Section 6.2 uses it as the main power inlet.

Reserved pins:

- Pins 7 and 9 (GPIO37 TXD, GPIO38 RXD) belong to the
  console UART. The Type-C port talks through them. Do not
  reassign them. The stand UART uses other pins (section
  6.5). The ESP32 routes a UART to any pins, so this costs
  nothing.
- GPIO39 to GPIO48 sit in a power domain that is off after
  boot until the firmware enables it. This build assigns
  nothing in that range. Pins 34 (GPIO48), 35 (GPIO46), and
  38 (GPIO47) stay spare on purpose.

### 6.2 Pin assignments chosen for this build

Analog inputs need ADC pins. The ESP32-P4 ADC map, verified
against Espressif's ESP-IDF documentation on 2026-12-15:
ADC1 channels 0 to 7 sit on GPIO16 to GPIO23. ADC2 channels
0 to 5 sit on GPIO49 to GPIO54. On this board's header, the
ADC-capable pins are GPIO20, GPIO21, GPIO22, GPIO23 (ADC1)
and GPIO53, GPIO54 (ADC2). The joystick takes three ADC1
pins. The screen, knob, stand, and relay take digital pins.

| Function | Brain pin | Brain GPIO | Why this pin |
|---|---|---|---|
| Joystick X | 14 | GPIO20 | ADC1 channel 4 |
| Joystick Y | 12 | GPIO21 | ADC1 channel 5 |
| Joystick BTNS ladder | 11 | GPIO22 | ADC1 channel 6 |
| Joystick KEY (stick press) | 15 | GPIO5 | Digital input |
| Screen SCL (SPI clock) | 16 | GPIO6 | Digital output |
| Screen SDA (SPI data) | 17 | GPIO4 | Digital output |
| Screen RES | 20 | GPIO3 | Digital output |
| Screen DC | 22 | GPIO2 | Digital output |
| Screen CS | 21 | GPIO1 | Digital output |
| Screen BLK (backlight) | 23 | GPIO36 | Digital output |
| Knob TRA (EC11 A) | 25 | GPIO32 | Digital input |
| Knob TRB (EC11 B) | 32 | GPIO26 | Digital input |
| Knob PSH (EC11 press) | 30 | GPIO33 | Digital input |
| KEY0 (KO, Back button) | 31 | GPIO54 | Digital input |
| Stand UART TX | 27 | GPIO25 | UART output |
| Stand UART RX | 28 | GPIO24 | UART input |
| Relay IN1 (gate) | 37 | GPIO27 | Digital output |
| Relay IN2 (direction) | 36 | GPIO53 | Digital output |

Every digital input above uses the brain's internal pull-up.
The firmware enables the pull-ups. No external pull-up
resistors are needed for the knob, the buttons, or the stick
press.

### 6.3 Power-in wiring

Pick one wired source for the bench build. Prove it. The
case build lands the same feed.

Option A - USB adapter feed (the preferred scheme):

| From | To | Wire |
|---|---|---|
| 5 V USB adapter, 5 V / 2 A or better; its lead enters at the left case rear opening (section 9.4) | Cradle 5 V rail point | 20 to 22 AWG |
| Cradle 5 V rail point | Brain 2-pin power connector, 5V pin | 20 to 22 AWG |
| Cradle ground rail point | Brain 2-pin power connector, GND pin | 20 to 22 AWG |

- The adapter feeds the rail. The rail feeds the brain at
  its 2-pin power connector. The Type-C port stays empty.
  The Type-C stays free for programming at any moment.
- Alternate inlet: feed the brain at header pin 1 (5 V) and
  header pin 5 (GND) instead of the 2-pin connector. Use one
  inlet, not both.
- The deck takes its power from the brain's Type-A host
  socket. No separate deck feed exists. Do not add one.

Option B - PoE feed:

| From | To | Wire |
|---|---|---|
| Hall or bench Ethernet cable, 802.3af PoE | Brain RJ45 socket | Patch cable |

- PoE is integrated on this board. Fit nothing. The same
  RJ45 carries data and power.
- Prove the PoE rail under load in section 7. The maker's
  PoE output rating is unpublished. The bench test is the
  proof.

### 6.4 Brain to screen board (AITRIP) - PROVISIONAL

This table is PROVISIONAL. The board's display driver is
unverified. The pin names below come from the board
silkscreen as read in the product photo (PANEL-LAYOUT.md).
The order below follows that photo reading: GND at one end
of the header, KO at the other end.

Bench rule for this table: confirm every pin name against
the silkscreen on the real board before you apply power.
Section 7 has a verify step for this table. Do not power the
screen board until that step passes. If the real silkscreen
order differs from this table, wire by the real silkscreen
and correct this table.

The board's header carries four groups: the display SPI
(SCL, SDA, RES, DC, CS, BLK), the knob (TRA, TRB, PSH), the
Back button (KO), and power (VDD, GND).

| From - screen board pin | To - brain header pin | Brain GPIO | Wire |
|---|---|---|---|
| GND | Pin 5, GND | - | 24 AWG |
| VDD | Pin 2, 3V3 | - | 24 AWG |
| SCL (SPI clock) | Pin 16 | GPIO6 | 24 AWG |
| SDA (SPI data out) | Pin 17 | GPIO4 | 24 AWG |
| RES (display reset) | Pin 20 | GPIO3 | 24 AWG |
| DC (data/command) | Pin 22 | GPIO2 | 24 AWG |
| CS (chip select) | Pin 21 | GPIO1 | 24 AWG |
| BLK (backlight) | Pin 23 | GPIO36 | 24 AWG |
| TRA (knob A) | Pin 25 | GPIO32 | 24 AWG |
| TRB (knob B) | Pin 32 | GPIO26 | 24 AWG |
| PSH (knob press) | Pin 30 | GPIO33 | 24 AWG |
| KO (KEY0, Back) | Pin 31 | GPIO54 | 24 AWG |

Notes:

- SDA on this board is the SPI data line. It is not an I2C
  bus. The display takes data one way, brain to board.
- VDD is 3.3 V. Feed it from pin 2 (3V3). Never feed this
  board 5 V.
- The knob and the Back button switch to ground on the
  board. The brain side uses internal pull-ups (section
  6.2). Wire no pull-up resistors.
- In the case, the board mounts rotated per PANEL-LAYOUT.md
  or per Vaughn's layout drawing. The wiring does not change
  with the rotation. Only the header's physical edge changes.

### 6.5 Brain to joystick module

The module header has 6 pins: GND, 3V3, BTNS, X, Y, KEY.
Confirm the order on the real module silkscreen before you
wire it.

| From - module pin | To - brain header pin | Brain GPIO | Wire |
|---|---|---|---|
| GND | Pin 10, GND | - | 24 AWG |
| 3V3 | Pin 18, 3V3 | - | 24 AWG |
| X (stick X axis) | Pin 14 | GPIO20, ADC1 ch 4 | 24 AWG |
| Y (stick Y axis) | Pin 12 | GPIO21, ADC1 ch 5 | 24 AWG |
| BTNS (button ladder) | Pin 11 | GPIO22, ADC1 ch 6 | 24 AWG |
| KEY (stick press) | Pin 15 | GPIO5 | 24 AWG |

Notes:

- Feed the module 3.3 V from pin 18. The stick pots and the
  button ladder run at 3.3 V. Their outputs then stay inside
  the ADC range.
- X, Y, and BTNS are analog. Keep these three wires away
  from the relay wires in the case. Route them with the
  screen wires, not with the power wires.
- All six module buttons ride the BTNS ladder: the four
  diamond buttons and the two small buttons. The firmware
  decodes each button from its ladder voltage. The portrait
  D-pad mapping is: UP = U7, DOWN = U6, LEFT = U5,
  RIGHT = U8 (PANEL-LAYOUT.md).
- KEY is the stick center press. It is a plain digital
  switch to ground. The brain side uses its internal
  pull-up.

### 6.6 Brain to stand - serial path

Use this path for Sam's Arduino stand. Use section 6.7 for a
direct-wired stand. Never use both paths on one stand. The
programmed config names one path per stand.

The link runs at 9600 baud, 8N1. It sends the lines FWD,
REV, and STOP. It sends the speed-arg form (for example
FWD 120) when the stand config enables it.

| From | To | Wire |
|---|---|---|
| Brain header pin 27, GPIO25, TX | Stand controller RX pin | 24 AWG |
| Brain header pin 28, GPIO24, RX | Stand controller TX pin | 24 AWG, see the level warning |
| Brain header pin 13, GND | Stand controller GND | 24 AWG |

Level warning:

- The brain's pins are 3.3 V logic. They are not 5 V
  tolerant.
- Brain TX at 3.3 V into the stand controller RX is fine.
  A 5 V Arduino reads 3.3 V as high.
- Stand controller TX can be a 5 V line. Do not land a 5 V
  TX line on brain pin 28. The commands are one-way in
  practice. Leave the RX wire off if the stand controller
  sends 5 V. Or fit a resistor divider on that wire: 1 k
  ohm in series and 2 k ohm to ground at the brain end.
  Confirm the stand's TX level with the meter in section 7
  before you connect this wire.
- In the case build, the stand lead lands on the same
  three brain pins. It leaves the unit through the left
  case rear opening (section 9.4). Fit no rear socket.

### 6.7 Brain to relay stage (option) - direct-wired stand

Fit this stage only for a hall whose stand has direct
control lines and no Arduino. Read section 3.2 again before
you wire it. Read the stand transformer label first.

How the stage works:

- Relay channel 1 is the gate. Gate off means stop. The
  motor gets no feed.
- Relay channel 2 is the direction selector. It routes the
  gated feed to one direction line or the other.
- One feed node feeds one selector. The selector touches one
  direction line at a time. Both direction lines can never
  take power together. The contact arrangement itself is the
  interlock.
- The selector contacts are break-before-make. The firmware
  adds a both-off dwell of about 250 ms at every direction
  change. The firmware never sets both outputs in a pattern
  that feeds a direction line while the gate changes.
- Power loss drops both relays out. The motor stops. No
  relay in this stage latches.

Control wiring, brain to relay module:

| From | To | Wire |
|---|---|---|
| Brain header pin 37, GPIO27 | Relay module IN1 (gate) | 24 AWG |
| Brain header pin 36, GPIO53 | Relay module IN2 (direction) | 24 AWG |
| Cradle 5 V rail point | Relay module VCC | 20 to 22 AWG |
| Cradle ground rail point | Relay module GND | 20 to 22 AWG |

Contact wiring, relay module to the stand terminals:

A 3-position screw terminal block sits inside the right
case, beside the relay module. The positions are labeled
COM, UP, DOWN. The stand's three wires land there: its
common, its up line, its down line. The wires leave the
unit through the shared opening and the left case rear
opening (section 9.4). The stand transformer stays on the
stand side. Its low-voltage output leads are T1 and T2 in
this table.

| From | To |
|---|---|
| Stand transformer lead T1 | Relay channel 1, COM contact |
| Relay channel 1, NO contact | Feed node F (a joined wire point) |
| Relay channel 1, NC contact | No connection. Cap the terminal. |
| Feed node F | Relay channel 2, COM contact |
| Relay channel 2, NO contact | Terminal block UP position |
| Relay channel 2, NC contact | Terminal block DOWN position |
| Stand transformer lead T2 | Terminal block COM position |
| Terminal block COM position | Stand common wire |
| Terminal block UP position | Stand up wire |
| Terminal block DOWN position | Stand down wire |

Behavior check against this table:

- Gate off (IN1 low): channel 1 rests on NC. Node F gets
  nothing. The stand stops.
- Gate on, direction off (IN2 low): channel 2 rests on NC.
  Node F reaches the DOWN position. The stand runs down.
- Gate on, direction on (IN2 high): channel 2 switches to
  NO. Node F reaches the UP position. The stand runs up.
- Fit a ferrule on every wire in this table. Tighten every
  screw. Tug every wire once.

### 6.8 Brain to deck

No pin table exists for this link. It is a USB cable.

| From | To | Lead |
|---|---|---|
| Brain USB Type-A host socket | Deck rear USB-C port | Internal USB lead, Type-A plug to USB-C plug |

- Route the lead through the shared wall's open center in
  the case build. Dress it along the lowered bottom brim
  (section 9.4).
- The lead carries the deck's data and the deck's power.
  Host VBUS comes off the cradle 5 V rail through the
  socket's 2 A load switch.
- Service order at the case: pull the deck partway out of
  its channel. Plug the lead in. Slide the deck home. The
  slack loop folds into the cable well.

### 6.9 Brain to network and to the computer

| Link | From | To |
|---|---|---|
| Ethernet | Brain RJ45 socket | The shared opening and the left case rear opening, then the hall or bench switch |
| Programming | Brain USB Type-C port | The computer's USB-C data cable, plugged in with the deck out (section 9.4). No panel mount |

- Ethernet is the primary control path. Wi-Fi is the
  standing backup. The C6 antenna placement from section
  5.1 gives the backup its range.
- The Type-C port stays inside the unit, on the board's
  port edge. It is for programming and recovery only.
  Nothing in normal running uses it.

---

## 7. Bench tests - Phase 1 gate

Build the bench version first. Wire sections 6.3 to 6.6 on
the open bench. Use Dupont leads on the headers. Bench
only: section 9 replaces every jumper with a crimped lead.
Print nothing for the case until every test in this section
passes. This section is the Phase 1 gate from the design
(section 12 of CRADLE-DESIGN.md).

### 7.1 Test 1 - Prove the rail

1. Connect the chosen power source only. Use section 6.3.
2. Connect nothing else yet.
3. Meter the cradle rail point. Read 5.0 V, plus or minus
   0.25 V.
4. Meter brain header pin 2 against pin 5. Read 3.3 V.
5. Stop if a reading is wrong. Fix the feed. Do not continue
   on a bad rail.
6. Repeat steps 1 to 5 on PoE alone if the build will use
   PoE. Unplug the adapter first. Feed the board from the
   RJ45 only. The rail must hold at the same readings.

### 7.2 Test 2 - Verify the screen board pins

Do this test before the screen board takes power in the
build.

1. Read the silkscreen beside the screen board's 12-pin
   header.
2. Compare the names, in order, against section 6.4. The
   photo record reads: GND, VDD, SCL, SDA, RES, DC, CS,
   BLK, TRA, TRB, PSH, KO.
3. Correct section 6.4 in this guide if the real order
   differs. Wire by the real silkscreen.
4. Meter the board's VDD pin against its GND pin with the
   board unpowered. A dead short means stop. Do not power a
   shorted board.
5. Connect the screen wiring per section 6.4.
6. Power the bench build.
7. Confirm the display lights. Confirm the firmware paints
   the status home screen on it.
8. Confirm the display driver works: the screen shows text
   with no mirroring, no color swap, no tearing. This step
   settles the board's unverified driver. If the driver
   cannot be made to work, stop. Use the documented fallback
   screen from CRADLE-DESIGN section 3.3. Do not print the
   case around an unproven screen.
9. Turn the knob. Confirm the menu highlight moves. Press
   the knob. Confirm the menu selects. Press KEY0. Confirm
   the menu goes back.
10. Hold the paper template from section 4.3 over the lit
    display. Confirm the 48 by 33 mm window shows the whole
    active area. The window size is PROVISIONAL until this
    step passes.

### 7.3 Test 3 - The deck-hosting spike

This is the gate the whole build stands on.

1. Plug the deck into the brain's Type-A host socket. Use
   the internal USB lead from section 6.8.
2. Power the bench build.
3. Confirm the brain enumerates the deck. The firmware log
   names the deck.
4. Press every deck key. Confirm the brain reads every key.
5. Turn every deck knob. Confirm the brain reads every knob.
6. Press every round button. Confirm the brain reads them.
7. Paint a test picture on one key from the firmware.
   Confirm the picture appears.
8. Set the deck brightness from the firmware. Confirm the
   keys change brightness.
9. Meter the deck's current draw on the host rail. Record
   the number. The family estimate is about 2.5 W. The
   socket's load switch is rated 2 A. The real draw must sit
   well under the switch rating.
10. Stop the whole build if this test fails. Do not print
    the case around an unproven host link. The design record
    (section 12 of CRADLE-DESIGN.md) says the same.

### 7.4 Test 4 - Joystick calibration readouts

1. Connect the joystick module per section 6.5.
2. Open the firmware's calibration readout.
3. Read X at rest. Read Y at rest. Read BTNS at rest. Record
   the three numbers.
4. Push the stick fully left. Record X. Push fully right.
   Record X. Push fully up. Record Y. Push fully down.
   Record Y.
5. Confirm each axis sweeps a wide range with no dead spots
   and no jumps.
6. Press each diamond button alone. Record the BTNS value
   for each. Press each small button alone. Record its
   value.
7. Confirm all six buttons read as six distinct BTNS values.
8. Press two adjacent diamond buttons together. Confirm the
   pair reads as its own value. That value is the diagonal.
9. Press the stick center (KEY). Confirm the digital input
   changes state.
10. Store the calibration in the config. The firmware sets
    an 8 percent center deadzone from these readings.

### 7.5 Test 5 - Menu and screen check

1. Open the menu with the MENU button.
2. Walk the full menu with the knob. Walk it again with the
   D-pad.
3. Confirm the status screen shows the target line, the
   page line, and the connection line.
4. Open a confirm screen, for example Reboot Controller.
   Confirm the default highlight is Cancel.
5. Exit the menu. Confirm the joystick stays dead until it
   sits centered for 200 ms. That is the center-gate rule.

### 7.6 Test 6 - PoE rail under the full load

Skip this test only if the build will never use PoE.

1. Unplug the USB adapter feed.
2. Feed the bench build from PoE alone.
3. Run the screen, the hosted deck, and the brain together.
4. Meter the rail for five minutes. The rail must hold at
   5.0 V, plus or minus 0.25 V, the whole time.
5. Stop if the rail sags. The build then runs on the USB
   adapter feed. Record the result in the project notes.

### 7.7 Test 7 - Camera drive test on the bench network

1. Connect the brain to the bench network by Ethernet.
2. Connect the ADKIDO camera to the same network.
3. Set the camera as the joystick target in the menu.
4. Push the stick a little. Confirm the camera creeps.
5. Push the stick far. Confirm the camera sweeps.
6. Push diagonally. Confirm the camera pans and tilts
   together.
7. Center the stick. Confirm the camera stops.
8. Switch the target to None in the menu. Push the stick.
   Confirm nothing moves.
9. Switch the target back to the camera. Keep the stick
   pushed off-center during the switch. Confirm the camera
   does not move until the stick returns to center. That is
   the center-gate rule on a target change.
10. Assign zoom to a deck knob in the config. Turn the
    knob. Confirm the camera zooms.

### 7.8 Test 8 - Relay stage into a load (option)

Do this test only if the relay stage is fitted. Test into a
bench load. Never test first on a hall stand.

1. Wire the relay stage per section 6.7. Use a bench
   transformer and a small motor or lamp load in place of
   the stand.
2. Confirm gate off gives stop.
3. Confirm gate on with direction off runs the load one
   way.
4. Confirm gate on with direction on runs the load the
   other way.
5. Reverse the direction while the load runs. Confirm the
   firmware drops the gate for about 250 ms before the new
   direction starts.
6. Pull the power mid-run. Confirm both relays drop out and
   the load stops.

---

## 8. Assemble the faceplate

The faceplate carries the screen board and the joystick
module. Build the faceplate as a sub-assembly on the bench.
Test it. Bolt it into the case after.

Positions and hole patterns below come from PANEL-LAYOUT.md.
The photo-measured positions are PROVISIONAL until the
section 4.3 paper check passes.

### 8.1 Faceplate cutouts

Cut or print these openings in the faceplate. Sizes are for
the control, at the face.

| Control | Opening | Notes |
|---|---|---|
| Display window | 48 by 33 mm, PROVISIONAL | Sized off the display glass outline, 51.9 by 36.8 mm, with about 1.9 mm of lip per side |
| EC11 knob | 20 mm diameter hole | The knob measures about 16.5 mm diameter. The knob passes through the hole at assembly |
| KEY0 button | 9 mm diameter opening | Finger access, or a printed plunger cap |
| Stick | 26 mm diameter opening, PROVISIONAL | Must clear the stick tilt throw at the face plane. Confirm per PANEL-LAYOUT must-measure 7 |
| Diamond buttons, 4 | 10 mm diameter openings | At the portrait diamond positions |
| Small buttons, 2 | Slots 5 wide by 6 tall mm | Two printed plunger caps ride in these slots |

### 8.2 Mount the screen board

1. Stand the faceplate face-down on a soft cloth.
2. Lay the screen board behind its window. Use the
   orientation from Vaughn's layout drawing: board in
   portrait, display at the top, knob and KEY0 below the
   display.
3. Align the board's 4 mounting holes with the faceplate
   bosses. Hole pattern: 63.6 mm across by 54.1 mm down.
   Holes are about 2.8 mm diameter.
4. Fit one M2.5 screw per hole. Drive each screw into its
   boss.
5. Set the boss height so the display face sits about 0.5
   to 1 mm behind the faceplate face.
6. Check the knob shaft. The shaft must pass through its
   20 mm hole. Fit the knob on the shaft from the front.
7. Check KEY0. The plunger must sit under its 9 mm opening.
8. Plug the screen lead onto the board's 12-pin header.
   Confirm pin 1 of the plug aligns with the GND end of the
   header.

### 8.3 Mount the joystick module

1. Lay the module behind its openings. Use the portrait
   orientation. Stick at the top. Diamond below the stick.
   Small buttons as a vertical pair on the left.
2. Align the module's 4 mounting holes with the faceplate
   bosses. Hole pattern in portrait: 23.3 mm across by
   57.0 mm down.
3. Fit one M3 screw per hole. The hole diameter is
   PROVISIONAL, assumed 3.2 mm. Drill out a tight hole to
   size. Do not force a screw.
4. Set the boss height so the stick base sits about 6 mm
   behind the faceplate face. The stick shaft and cap pass
   through the 26 mm opening.
5. Check the stick throw. Tilt the stick to each stop.
   The stick must not touch the opening edge.
6. Fit the two printed plunger caps into the small-button
   slots. Press each cap. Confirm the switch under it
   clicks.
7. Plug the module lead onto the module's 6-pin header.
   Confirm the plug's GND wire aligns with the module's GND
   pin.

### 8.4 Faceplate positions, for the CAD check

Face coordinates below are from PANEL-LAYOUT.md. Origin is
the wing face top-left. X goes right. Y goes down. Use them
to check the CAD model of the faceplate. The joystick
positions are PROVISIONAL photo measurements.

| Feature | Face position, mm | Size |
|---|---|---|
| Display window center | (40.5, 37.5) | 48 by 33 |
| EC11 knob center | (50.5, 72.3) | 20 mm hole |
| KEY0 center | (29.8, 71.9) | 9 mm opening |
| Screen board standoffs | (12.9, 15.7), (67.0, 15.6), (13.0, 79.1), (67.1, 79.2) | M2.5 |
| Stick center | (94.0, 28.6) | 26 mm opening |
| Diamond UP (U7) | (93.4, 60.9) | 10 mm opening |
| Diamond LEFT (U5) | (87.0, 67.1) | 10 mm opening |
| Diamond RIGHT (U8) | (99.6, 67.5) | 10 mm opening |
| Diamond DOWN (U6) | (93.5, 73.8) | 10 mm opening |
| Small button slots | (86.1, 46.1), (86.2, 52.5) | 5 by 6 each |
| Module standoffs | (81.7, 18.9), (105.0, 18.9), (81.7, 75.9), (105.0, 75.9) | M3 |

Header keepouts. Keep bosses, ribs, and screws out of these
zones:

- Screen board header zone: face x 65 to 70, y 20.4 to 55.3,
  behind the face, in the rotated mounting.
- Module header zone: face x 104.2 to 116.2, y 40.4 to 54.4,
  behind the face. The zone extends 8 mm past the module
  outline toward the case split.

### 8.5 Test the faceplate sub-assembly

1. Connect the faceplate leads to the brain on the bench.
2. Power the bench build.
3. Repeat test 7.2 steps 7 to 9 through the faceplate.
4. Repeat test 7.4 steps 3 to 9 through the faceplate.
5. Fix any stiff control now. The case makes access harder.

---

## 9. Assemble the case

Assemble the case in this order: brain into the right case,
halves together, faceplate in, deck in last.

Case dimensions from Vaughn's layout drawing and the
2026-12-15 case revision: each case is about 150 mm wide.
The deck space inside the left case is about 140 mm. The
faceplate is about 135 mm wide. Each case stands about
138 mm tall. The body depth is about 140 mm at the base.
The slope is 53 degrees. The side profile is a
triangle: the slope and the back are both straight
lines, the floor is flat, and the back is not curved
(Vaughn's correction, 2026-12-15). The sloped face
keeps its size, about 171 mm long. The floor extends about 25 mm further
back than the earlier profile. The earlier figures,
114 mm tall and 158 mm deep at a 41 degree slope, are
superseded. These sizes are PROVISIONAL planning figures.
The section 4 fit-test and the measured deck govern the
final print.

### 9.1 Fit the brain in the right case

1. Set the right case base shell on the bench, open side up.
2. Lay the brain board on the case floor. Use the maker's
   mounting hole pattern: 48.00 mm across, 33.00 mm
   spacing. Confirm the pattern against the real board
   first.
3. Fit one screw per mounting hole. Bolt the board to the
   floor bosses. The board must sit flat and firm.
4. Point the board's port edge at the shared wall. The
   RJ45, the Type-A socket, the microSD slot, and the
   Type-C port face left, into the shared opening. Point
   the header edge at the right case's outer wall. No port
   lines up with a case opening. Every port stays inside
   the unit (CRADLE-DESIGN section 11A.7).
5. Check the board position. The port face stands about
   64 mm from the shared wall. The board's rear edge sits
   about 32 mm from the back corner. Its front edge sits
   about 87 mm from the back corner.
6. Place the C6 antenna in its keepout zone. Use the
   service strip behind the board. Fix it with a foam pad.
   Keep it clear of the PoE section and of every screw.
7. Fit the relay module beside the brain if the option is
   fitted. Screw it down. Keep its contact terminals clear
   of the board.
8. Fit the battery bay parts now if Option 3 is fitted.
   Section 11 gives that wiring. Fit the holder, the branch
   module, and the mux board in the base. Fit no cell yet.

### 9.2 Join the two halves

The shared wall is mostly open (CRADLE-DESIGN section
11A.7). A brim about 25.4 mm wide runs around the inside
of the joint. The center is one open passage. Dowels
register the halves. Bolts clamp them. The bottom brim
drops to 12 mm across the cable span. That lowered span
is the cable crossing (section 9.4).

Dowel spec, PROVISIONAL: 3 printed pins, 6 mm diameter,
10 mm protrusion, with a small chamfer. Matching holes:
6.5 mm diameter, 11 mm deep. Placement: one at the center
of the slope brim, one on the back brim above its bolt,
one on the back brim below its bolt. The bottom brim
carries no dowel. Its lowered span has no room for one.

Bolt spec: 6 M3 through-bolts with washers and nuts. No
inserts. Heads sit on the right case side. Nuts sit on
the left case side. Placement: two in the slope brim, one
in the back brim, one in the apex band, two in the bottom
brim. The two bottom bolts sit outside the lowered span,
one toward the back, one toward the toe. Keep at least
8 mm of brim material around every hole.

Join steps:

1. Stand the right case on the bench.
2. Offer the left case up to it. Seat the 3 dowels into
   their holes first. The halves must register on the
   dowels.
3. Fit all 6 bolts loosely. Reach the bolt heads through
   the right case void. Reach the nuts through the left
   case channel. The deck is out. The faceplate is off.
4. Snug the bolts in a star pattern. Check the face seam
   as you go. The seam must close with no gap.
5. Close the base shells. Fit their screws.

Route no cables before the join. The opening is large
enough to dress every cable after it (section 9.4).

### 9.3 Bolt the faceplate in

1. Land the faceplate leads on the brain header. Use
   crimped leads only. No jumper leads. No terminal HAT.
   Use the tables in sections 6.4 and 6.5. Check each
   label against its pin. Route the analog wires (X, Y,
   BTNS) away from the relay wires and the power wires.
2. Lower the faceplate into the right case. The boards face
   into the case void. The controls face out.
3. Fit the 4 corner bolts. One bolt sits near each corner
   of the plate, about 10 mm in from the sides. Tighten them
   evenly.
4. Check every control from the front. Turn the knob. Press
   KEY0. Move the stick. Press each diamond button. Press
   each plunger cap.
5. Check the display window. The full active area must show
   through the window.

### 9.4 Connect the cables

Connect the cables after the faceplate is in. The deck is
still out. Every cable enters through the rear opening of
the left case. Every plug lands inside the unit. The
design source is CRADLE-DESIGN section 11A.7.

1. Feed the Ethernet cable through the rear opening of
   the left case.
2. Feed the power lead through the same opening. Skip
   this step on a PoE build. PoE sends the power on the
   Ethernet cable.
3. Feed the stand lead through the same opening if the
   build uses one.
4. Reach through the left case and the shared opening.
   Plug the Ethernet plug into the brain RJ45 socket.
   Push it in until the latch clicks.
5. Place the deck lead. Put its USB-C end in the left
   case's cable well. Plug its Type-A end into the brain
   host socket.
6. Dress the power lead along the floor. Run it behind
   the brain in the rear service strip. Land it at the
   rail point and the brain 2-pin power connector
   (section 6.3).
7. Land the stand wiring if fitted. Serial path: land
   the stand lead on the brain pins per section 6.6.
   Relay path: land the relay stage per section 6.7.
   The stand lead leaves through the rear opening with
   the other cables.
8. Dress every cable flat along the floor. Cross the
   shared wall inside the lowered brim span. Keep every
   cable out of the slide path.
9. Tug each plug gently. Each plug must stay seated.

For programming or recovery: slide the deck out. Plug a
plain USB-C data cable into the brain Type-C port through
the shared opening. Unplug it when the work is done.

### 9.5 Slide the deck in

1. Pull the deck lead's USB-C end out of the cable well.
2. Hold the deck at the channel mouth, face up, front edge
   first.
3. Slide the deck partway in. Stop with the rear edge still
   reachable.
4. Plug the USB-C lead into the deck's rear port.
5. Slide the deck home. The slack loop folds into the cable
   well as it seats.
6. Feel for the detent click. The click confirms the deck
   is home.
7. Tug the deck gently. It must not slide back.

### 9.6 Check the external-deck path

A hall that already owns a macro deck can plug that deck
into the brain. Its cable enters through the rear opening
of the left case, like every other cable. It plugs into
the brain Type-A host socket by the section 9.4 procedure.
The two decks then work side by side. One deck uses the
host socket at a time.

1. Slide the slide-in deck out.
2. Feed the external deck's cable through the rear
   opening.
3. Plug it into the brain Type-A host socket.
4. Confirm the cable dresses flat along the floor with no
   strain. The jacket must not chafe on the opening's
   edge.

---

## 10. First power-up and the mock-meeting test

Do this test with the computer off. The whole point of the
unit is that it runs alone.

### 10.1 First power-up

1. Connect the Ethernet cable.
2. Connect the chosen power source.
3. Watch the status screen. The home screen must appear.
   It shows the target line, the page line, and the
   connection line.
4. Read the connection line. It must read Ethernet OK.
5. Read the target line. It must read None at first boot,
   unless the config sets a boot target.
6. Confirm the deck lights up. Confirm its keys show the
   first page.
7. Send STOP to every configured device. The firmware does
   this at boot. Confirm no device moves at boot.

### 10.2 The full mock meeting

Run this test end to end. Use the real camera and the real
switcher where possible.

1. Pick Camera 1 as the target in the menu.
2. Drive the camera with the stick. Creep, sweep, and a
   diagonal.
3. Center the stick. Confirm the camera stops.
4. Recall a preset from a deck key. Confirm the camera moves
   to the preset.
5. Turn the zoom knob on the deck. Confirm the zoom moves.
6. Switch the page with a scene key. Confirm the deck
   repaints. Confirm the status screen names the new page.
7. Cut on the switcher from a deck key. Confirm the tally
   line on the status screen follows the switcher.
8. Drive the stand from the stick with the stand as target.
   Confirm the center-gate blocks motion until the stick
   centers after the target change.
9. Open the menu. Confirm the stick moves nothing while the
   menu is open.
10. Pull the Ethernet cable. Confirm the screen shows the
    Wi-Fi backup line. Confirm the stick stays dead until
    it centers. Reconnect the cable.
11. Pull the power mid-move if the battery option is
    fitted. Confirm nothing resets and nothing runs away.
    Reconnect the power.
12. Reboot the controller from the menu. Confirm the
    confirm screen appears first. Confirm the unit comes
    back on the same page and target state the design
    specifies.
13. Power the unit off. Power it on. Confirm it boots to
    the home screen with the computer still off.

The build is done when every step passes. Record the
results in the project notes.

---

## 11. Option 3 - battery wiring, pin to pin

Fit this section only for the battery build. Read section
3.1 again before you start. The safety floor in that
section governs every wire in this section.

### 11.1 The architecture in one paragraph

Wired power feeds the system rail directly. It never passes
through the battery module. The battery branch - holder,
cell, and charger/boost module - joins the same rail through
a priority power mux. The mux gives the wired input priority
by logic. The boost output is 5.2 V and the wired rail is
5.0 V, so a plain diode OR would pick the battery every
time. The mux exists to stop that. Its back-to-back FETs
also block current between the sources in both directions.
Switchover takes about 5 microseconds.

### 11.2 Parts and their connections

Branch module in this build: the Adafruit PowerBoost 1000
Charger. Its battery input is a JST connector on the board.
Its charge input is its USB port and its USB/VS pins. Its
output is its 5 V output pins, marked + and - on the board
silk. Confirm every pin label on the real board silk before
you wire it.

Mux in this build: a TPS2121-class priority mux board. Its
terminals are IN1, IN2, OUT, and the priority control
(PR1 on the TI part). Confirm the terminal labels on the
real carrier board before you wire it. Carriers differ.

### 11.3 The wiring table

| From | To | Wire |
|---|---|---|
| 18650 holder, + terminal | 1S protection PCB input +, if a separate PCB is fitted | 20 to 22 AWG |
| 1S protection PCB output + | PowerBoost battery JST, + lead | 20 to 22 AWG |
| 18650 holder, - terminal | 1S protection PCB input -, if fitted | 20 to 22 AWG |
| 1S protection PCB output - | PowerBoost battery JST, - lead | 20 to 22 AWG |
| Cradle wired 5 V rail point | PowerBoost charge input, USB/VS pin | 20 to 22 AWG |
| Cradle ground rail point | PowerBoost GND | 20 to 22 AWG |
| PowerBoost 5 V output + | Mux IN2 | 20 to 22 AWG |
| PowerBoost output - (GND) | Cradle ground rail point | 20 to 22 AWG |
| Cradle wired 5 V rail point | Mux IN1 | 20 to 22 AWG |
| Mux OUT | System rail point (the point that feeds the brain) | 20 to 22 AWG |
| Mux GND | Cradle ground rail point | 20 to 22 AWG |
| Mux PR1 divider or jumper | Set per the mux board instructions | Signal wire |

Cell rules for this table:

- A protected 18650 carries its protection on the cell. With
  a protected cell, wire the holder straight to the JST
  leads. Skip the separate PCB rows.
- An unprotected cell needs the 1S protection PCB in the
  holder path. Fit the PCB rows.
- Never mix the two specs up. The PowerBoost board itself
  has no cell protection.

Priority setup:

1. Set the mux priority so IN1 wins. IN1 is the wired input.
   Follow the mux carrier's instructions for its PR1 pin.
   The wired input must hold priority even though IN2 sits
   0.2 V higher.
2. Set the mux current limit to about 1 to 2 A if the
   carrier exposes it. The unit draws about 1 A at 5 V.

### 11.4 Fit and test the battery branch

1. Fit the holder in the battery bay. Mark + and - on the
   holder with the marker. Make the marks big.
2. Fit the branch module and the mux board in the bay.
   Screw both down.
3. Wire per section 11.3. Fit no cell yet.
4. Power the unit from wired power. Confirm it runs with no
   cell fitted. This is the drop-in rule. The wired path
   never needed the branch.
5. Meter mux IN2. It must sit at 0 V with no cell. Meter the
   boost output pin. Rail voltage must not appear on it.
   The mux blocks the rail from the boost output. This is
   the no-back-feed check.
6. Power the unit off. Fit the cell. Meter-check the holder
   polarity first.
7. Power the unit from wired power. Confirm the branch
   module's charge light shows charging.
8. Unplug the wired power. Confirm the unit keeps running.
   Confirm the status screen shows the battery state.
9. Time the run if you want the real runtime. The design
   estimate is about 2 to 2.5 hours at the full draw. That
   figure is arithmetic, not a measurement.
10. Plug the wired power back in. Confirm the unit switches
    back to wired power and the cell charges.
11. Close the battery bay cover. Fit its screws.
12. Never remove the cell while the unit runs on battery.
    Repeat that rule to anyone who services the unit.

---

## 12. Troubleshooting quick table

| Symptom | First checks |
|---|---|
| Nothing powers up | Meter the rail (test 7.1). Check the 2-pin power connector seating. Check the adapter rating, 2 A or better. Try PoE alone. |
| Brain runs, deck is dark | Reseat the deck lead at both ends. Check the detent click (section 9.5). Meter the host rail draw (test 7.3). The deck takes power only from the host socket. |
| Deck keys read, no pictures | The picture protocol path is unproven for this deck until test 7.3 step 7 passes. Check the firmware's deck driver selection. |
| Screen is dark | Check VDD at the screen board, 3.3 V at pin 2 of the brain header. Check BLK at brain pin 23. Reseat the 12-pin plug. |
| Screen shows garbage or mirrored text | The display driver or rotation setting is wrong. This is the unverified-driver case (test 7.2 step 8). Set the driver the bench test proved. |
| Knob scrolls the wrong way | Swap TRA and TRB in the config, or swap the two wires at brain pins 25 and 32. |
| KEY0 does nothing | Check the wire at brain pin 31. Check the plug alignment at the GND end of the screen header. |
| Stick drives the wrong axis | X and Y are swapped. Swap the wires at brain pins 14 and 12, or swap them in the config. |
| Stick drifts at rest | Rerun the calibration (test 7.4). Check the module's 3V3 feed at brain pin 18. A worn stick takes the spare from the 3-pack. |
| One diamond button reads as another | The BTNS ladder values are off. Rerecord the six values (test 7.4 steps 6 to 8). Check the portrait mapping: UP = U7, DOWN = U6, LEFT = U5, RIGHT = U8. |
| Camera does not move | Read the connection line on the status screen. Check the target. The target may be None. Check the center-gate: center the stick for 200 ms. Check the camera address in the config. |
| Camera moves after a target switch without a fresh push | Center-gate fault. Update the firmware. Do not use the unit for a meeting until it passes test 7.7 step 9. |
| Stand does not move on serial | Check the config: the stand path must read serial. Check TX at brain pin 27. Check the baud rate, 9600. Check whether the RX wire carries 5 V (section 6.6 warning). |
| Stand runs the wrong way on relays | Swap the UP and DOWN wires at the rear terminal block. Do not swap the transformer leads. |
| Stand does not stop | Gate fault. Check IN1 at brain pin 37. Pull power. The relays must drop out. Do not use the stage until the gate passes test 7.8. |
| Unit reboots when the deck is used | The rail is sagging under the deck draw. Meter the rail during test 7.3. Use a stronger adapter. Check the PoE result in test 7.6. |
| Wi-Fi backup never engages | Check the antenna placement (section 5.1). Check the Wi-Fi settings in the config. Ethernet must be down before the backup engages. |
| Battery build dies at unplug | Check the mux priority setup (section 11.3). Check the cell charge. Meter mux IN2 with the cell fitted. |
| Battery build runs the cell down while wired | The mux priority is wrong. The boost is winning over the wired input. Reset the PR1 setup per section 11.3. |
| Update failed message on the screen | No action is needed. The unit rolled back to the previous firmware by itself. Re-send the update from the app when ready. |
| Unit is unreachable after a bad config | Hold the rear recovery button at power-on. The unit loads the golden image from the microSD card. Re-push the config from the app. |

---

## Sources and open items

Design and measurement sources for this guide:

- CRADLE-DESIGN.md - the design record for this build.
- PANEL-LAYOUT.md - the measured board positions, the hole
  patterns, and the must-measure list.
- SHOPPING-LIST.md - the priced parts list.
- research/Q-g469-hat-fit.md - the brain header geometry and
  the 40-pin table in section 6.1.
- research/O and research/P - the locked brain board's
  verified facts.
- research/K-powerpath-modules.md - the battery architecture,
  the mux, and the safety floor in sections 3.1 and 11.
- research/J-18650-shield.md - the rejected battery shield
  and its cell rules.
- Espressif ESP-IDF documentation for the ESP32-P4, ADC
  chapter and GPIO chapter, read 2026-12-15 - the ADC pin
  map in section 6.2 (ADC1 on GPIO16 to GPIO23, ADC2 on
  GPIO49 to GPIO54).

Open items this guide does not hide:

- The screen board's display driver is unverified. Test 7.2
  settles it on the bench.
- The screen board's header pin order in section 6.4 is
  PROVISIONAL. It comes from a photo reading of the
  silkscreen. The bench verify step governs.
- The wedge angle (53 degrees), the channel width,
  the case sizes, the dowel sizes, and the
  stack heights are PROVISIONAL. The real deck and the real
  boards overrule them at the section 4 checks.
- The joystick module's hole diameter (assumed 3.2 mm) and
  its feature positions are PROVISIONAL photo measurements.
- The brain's PoE output rating is unpublished. Test 7.6 is
  the proof.
- The deck's real current draw is unmeasured. Test 7.3 is
  the proof.
