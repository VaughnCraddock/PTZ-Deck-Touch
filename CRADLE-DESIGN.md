# PTZ Deck Lite — Cradle Build Design (the secondary build)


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

Status: design package, prepared 2026-12-15 at Vaughn Craddock's
direction, as a standalone companion to DESIGN.md. DESIGN.md is the
full custom deck (fifteen keys we print ourselves). This file is the
OTHER build: buy a small ready-made macro deck, and print a cradle
that turns it into a full control station. Plans only. Nothing has
been ordered and nothing has been built. Prices for parts shared
with the first design are reused from BOM.md and the 2026-12-15
research run, and say so where they are reused.

> **Deck candidate corrected (2026-12-15):** the deck in Vaughn's
> screenshots is the **ActionRing Stream Controller Deck (N3
> Black)** — a VSDinside Stream Dock N3, Mirabox-family hardware,
> DeckBridge-registry tested — not the STREONOR S6 Mini named
> below. The ActionRing N3 is now the leading candidate at
> $42.49 (Vaughn's live Amazon listing price, read 2026-12-15;
> the secondary price tables behind the first draft of this
> note said $49.99), with stronger protocol evidence; the S6
> Mini is retained as the alternate. See research note
> `research/G-actionring.md`. Deck-specific mentions below were
> written against the S6 and carry over unless that note says
> otherwise.

> **Architecture ruling (Vaughn, 2026-12-15, later the same
> day): FULL STANDALONE is the design.** Everything connects
> to the ESP — the bought deck over USB host, the status
> screen over SPI, the joystick module analog — and the ESP
> connects to the network and controls everything (cameras,
> ATEM, stand). The brain is the **Waveshare
> ESP32-P4-WIFI6-POE-ETH** (SKU 32832), **locked by Vaughn
> later the same day** (§3.2; verified in research/O, P, Q).
> The PC app is
> **programmer-only** for this build (§7). The earlier
> variant framing (PC-hosted / smart cradle / host cradle)
> collapses into this one architecture; §2 keeps the short
> history. Sections §1–§14 were updated by the architecture
> pass the same day; §11A.6 already carries the mirrored
> body built around this brain.

---

## What this is — the one-page summary for our AV volunteers

**It is a printed tray that turns a small store-bought button deck
into the hall's camera control station.**

Picture a sloped tray on the AV desk. A small bought deck sits in a
pocket at the top of the tray — six square buttons with pictures on
them, and three knobs. That deck is a finished product; we buy it,
we do not build it. Everything around it in the tray is ours: a
small joystick, a D-pad with two buttons, and a little status
screen that tells you what the station is doing.

Here is what it does on a meeting day:

1. The tray plugs into the hall network with one cable.
   Power comes from a plain 5 V USB adapter, or from that
   same Ethernet cable where the hall provides PoE — the
   tray's brain board takes either (§4.2).
2. The joystick moves the camera. Push a little, it creeps. Push
   far, it sweeps. Let go and it stops.
3. The status screen always shows three things: which device the
   joystick will move (Camera 1, Camera 2, the mic stand), which
   page of buttons is showing, and whether everything is
   connected. You never have to guess.
4. The rotary knob walks a menu on the status screen (the
   D-pad buttons do the same job). The menu is where the
   housekeeping lives: pick the joystick's target, change
   button pages, set brightness, restart the camera or the tray
   itself if one of them ever needs it. Anything that could
   interrupt a meeting asks "are you sure?" first.
5. The six picture buttons and the knobs are run by the tray's
   own brain — the same brain that runs the joystick. Vaughn
   sets up what every button does in the PTZ Deck Lite app,
   at home; the app's only job at the hall is having
   programmed the tray beforehand.

**The honest limit, stated up front:** everything in this
tray — picture buttons included — runs with the computer
**off**. That is possible because the tray's brain hosts the
bought deck itself over USB, the way a computer would. The
evidence that an ESP32-P4 can do this is strong (an
open-source host library has run this exact deck family,
painting its key pictures — DESIGN.md §12.3), but it has not
yet been proven on our board and our deck: a gated bench
spike in Phase 1 (§12) must pass before the build is
committed around it, and this plan says so wherever it
matters. The camera and the switcher are never inside this
box; if the whole tray failed, the camera remote and the
switcher's own panel still run the meeting, exactly as they
do today.

**Who sets it up:** Vaughn programs it at home with the PTZ Deck
Lite app — button layouts, pages, camera addresses, all of it.
At the hall, nobody programs anything. You just use it.

---

## 1. Product summary

The cradle build has three layers:

- **The bought deck.** A ready-made macro deck in the ~$50 class:
  6 LCD keys with pictures, 3 rotary knobs, 3 scene keys. Named
  candidate: **STREONOR S6 Mini**, $49.99 at Amazon (SpecPicks
  price read, checked 2026-12-14; Newegg marketplace listings for
  the same unit ran $84–99.99 in the same run, so buy the Amazon
  listing, not a marketplace reseller). Confirmed-protocol
  alternate: **VSDinside N4 Pro** — 10 LCD keys, 4 knobs, touch
  bar, Mirabox software ecosystem — $99.99 at Amazon (price read
  via gooddealpicks' Amazon data, 2026-12-15), $119 at VSDinside's
  own store. §8 gives the recommendation logic.
- **The cradle.** A 3D-printed sloped tray that holds the deck in
  a fitted pocket and carries our electronics: a controller board
  with USB host + Ethernet, a cheap analog joystick, a D-pad and two
  menu buttons, a small status screen, and the rear ports (Ethernet,
  USB-C, stand lead, power).
- **The brain.** An ESP32-P4 board with Ethernet, PoE, and
  Wi-Fi — the Waveshare ESP32-P4-WIFI6-POE-ETH (SKU 32832),
  locked by Vaughn 2026-12-15 (§3.2). It hosts the bought deck
  over USB, runs the joystick, D-pad, menu, and status
  screen, and speaks to the cameras, the ATEM, and the stand
  directly over the network, with no computer involved. The
  P4 class is required, not chosen for speed: this deck
  family's 1024-byte USB interrupt endpoint exceeds what an
  ESP32-S3's full-speed host can do (DESIGN.md §12.3).

Everything the user assigns stays user-assigned, as in the app
and the first design: no key, knob, joystick function, or menu
shortcut does anything until the person who programs the station
says what it does.

## 2. The architecture — one design, standalone

**Vaughn's ruling (2026-12-15): the deck, the screen, and the
joystick all connect to the ESP; the ESP connects to the
network and controls everything.** There are no variants
anymore. The cradle is a standalone controller:

- The brain **hosts the bought deck over USB** — reads its
  keys, knobs, and buttons, and paints its key pictures —
  using the open-source EspUsbHost library on the ESP32-P4's
  high-speed host port (evidence and limits: DESIGN.md
  §12.3; the Phase 1 spike, §12, proves it on the real unit).
- The brain runs the joystick, D-pad, menu, and status
  screen, and drives the current target directly — VISCA
  over IP or PTZOptics HTTP to the cameras, serial or relay
  to the stand (§6) — and reads ATEM tally over the same UDP
  protocol the app uses.
- **The PC app is the programmer only** (§7): it lays out
  pages and pictures, writes the config bundle, and pushes
  config and firmware. Nothing at the hall needs a computer
  on, awake, or even present.
- Power is 5 V USB by preference, with PoE built into the
  brain board as the one-cable alternate (§4.2).

> **History, kept short.** This section used to offer
> variants: B1 PC-hosted (the app drives everything; PC off =
> station off), B2 smart cradle (an ESP32-S3 brain runs the
> joystick/menu/screen standalone, but the deck's keys still
> belonged to the PC, because the S3 cannot host this deck
> family), and B3 host cradle (the P4 hosting the deck,
> labeled experimental). Vaughn's ruling promotes B3's
> architecture to the whole design. B1 and B2 are retired,
> not fallback options: the failure this build exists for is
> "the computer is off, crashed, or updating," and only the
> host architecture covers the whole station in that moment.
> What survives from B2 unchanged: the menu, the page
> system, the safety rules, the firmware-update design — all
> of it was already written brain-first.

## 3. Hardware architecture

### 3.1 The bought deck

- **STREONOR S6 Mini** [assumed choice — open question QC1]:
  6 LCD keys, 3 knobs, 3 scene keys, USB. $49.99 (above). The 3
  scene keys matter: they are the natural page-switch keys (§5.3).
- **VSDinside N4 Pro** [alternate]: 10 LCD keys, 4 knobs, touch
  bar, and a built-in passive USB dock. ~$99.99–119. It is the
  pick if protocol certainty outranks price (§8), and its extra
  keys soften the 6-key limit — at twice the money and a bigger
  cradle pocket.
- Either deck drops into the same cradle concept. The pocket is
  cut to the chosen deck's measured footprint in Phase 1 (§11).

### 3.2 Brain board — Waveshare ESP32-P4-WIFI6-POE-ETH (LOCKED, Vaughn's pick, 2026-12-15)

The brain is **locked**: the **Waveshare ESP32-P4-WIFI6-POE-ETH**
(SKU 32832). Vaughn's decision, 2026-12-15 — "this is the
ESP32 I am gonna get" — made on the strength of
`research/O-wifi6-variant-check.md` and confirmed when the
Amazon listing he found (ASIN B0G2GRWQHT, $33.59 via the
UeeKKoo storefront) turned out to be this exact board
(`research/P-amazon-p4-c6-board.md`; $24.99 at Waveshare's
own store). Vaughn also supplied Waveshare's official
pin-definition and outline drawing, and its pinout matches
`research/Q-g469-hat-fit.md` position for position. This is
no longer a candidate or a variant choice: QP1 (§14) is
answered, and the base ESP32-P4-POE-ETH (SKU 32088) and the
ESP32-S3-POE-ETH are retired as cradle brains (short history
at the end of this section). The facts this design relies on:

- **Chip + radio:** ESP32-P4NRW32X — RISC-V dual-core up to
  360 MHz, **32 MB PSRAM stacked in the package**, **32 MB
  NOR flash onboard** — plus an **ESP32-C6 companion** on
  SDIO (ESP-Hosted) giving **Wi-Fi 6 and Bluetooth 5 (LE)**,
  with an external antenna on an IPEX lead (antenna in the
  box). The radio is what makes §4.1's Wi-Fi failover and
  §4.3's true untethered battery mode real on this build;
  the antenna needs a keepout in the printed case, away
  from the PoE section and metal (§11A.6).
- **USB host (the reason for this board):** the P4's native
  **USB 2.0 High-Speed OTG** port — the only ESP32-class
  host that clears this deck family's 1024-byte interrupt
  endpoint (the S3's full-speed host caps at 512 bytes;
  DESIGN.md §12.3) — breaking out on a **Type-A socket**,
  its VBUS fed through a **load switch rated 2 A
  continuous** (research/O). No adapter lead to make: the
  deck's cable plugs into the socket (§3.6), and the deck
  is powered whenever the cradle is (§4.2).
- **Ethernet + PoE:** the P4's internal EMAC + IP101 PHY,
  100 Mbps RJ45. PoE is **integrated** on this board — the
  802.3af isolation transformer is a ~11 mm block
  mid-board, not a plug-in module — delivering an isolated
  5 V to the board's rail (§4.2). Its output-current rating
  is unpublished — Phase 1 bench-checks the rail under the
  real load, the same discipline the S3 board's module got.
- **Power inputs:** the Type-C (5 V in — and it is the
  **programming/console port**, wired to a USB-to-UART
  bridge, not to the P4's native USB); PoE; **5 V on the
  2×20 header (pins 1 and 3)**; and a dedicated **2-pin
  5V/GND power connector** beside the header (visible in
  the outline drawing). The board can therefore be powered
  without occupying the Type-C at all (§4.2).
- **The header — a single 2×20 block, Pi-style:** 2.54 mm
  pitch in both directions, running along the board's
  55 mm edge, pins up, bringing out **28 programmable
  GPIOs**. Confirmed pinout (Waveshare's pin-definition
  drawing, supplied by Vaughn 2026-12-15; identical to
  research/Q's table): **pin 1 = 5 V** (the corner pin);
  **5 V at pins 1 and 3**; **3V3 at pins 2 and 18**;
  **grounds at pins 5, 10, 13, 19, 26, 29, 33, 40**.
  Everything else on the header is GPIO/UART/I2C per the
  drawing. Wire by this pinout, never by another board's:
  the base board's header numbering (research/N — pin 40
  VBUS, pin 39 VSYS) is a *different* pinout and does not
  carry over (research/Q's caution).
- **Outline and mounting:** **55.00 × 68.00 mm** (official
  outline drawing). The 2×20 header runs along the 55 mm
  edge; the **USB-A socket and RJ45 sit on the opposite
  edge**, with the TF (microSD) slot beside them; the LCD
  (MIPI-DSI) and CAM (MIPI-CSI) FPC connectors are on one
  side. Mounting holes per the drawing: **48.00 mm across,
  33.00 mm spacing** — the §11A.6 bay boss pattern is laid
  out from these figures and confirmed on the real board.
- **Storage:** onboard microSD (TF) slot, SDIO 3.0, for
  the config bundle and golden-image recovery (§3.8, §9.3).

Pin pressure is far lower here than in the first design:
there is no 20-line RGB panel. Of the 28 programmable GPIOs
on the 2×20 header, the appetite is: status screen SPI
about 5 lines, the joystick + D-pad module (§3.4) 3 ADC +
1 digital, the stand UART 2, the relay option 2, an EC11
if it is ever separate from the screen board 3 — roughly
16 lines against 28, with the ADC channels the stick and
ladder need. Two traps, recorded so they are not relearned:
on the P4 chip, GPIO 39–48 sit in a power domain that is
OFF after boot until firmware enables it (research/N —
check the specific pins the Phase 0 worksheet picks), and
no GPIO on this chip is 5 V tolerant. The Phase 0
worksheet from the first design is still good practice,
but this build is not the one that runs out of pins.

> **History.** The architecture pass earlier on 2026-12-15
> first specified the base ESP32-P4-POE-ETH (SKU 32088,
> research/N): the same P4, but no radio, an MX1.25 host
> connector with an unrated VBUS pin, and a plug-in PoE
> module. Research/O then checked the WIFI6 sibling and
> recommended it; Vaughn locked it the same day. The
> ESP32-S3-POE-ETH was the pre-P4 brain (the retired B2
> variant's board) and remains the first design's board
> (DESIGN.md); the bench/breakout research around it
> (research/H, I) applies to that build, not this one —
> and its Pico-row breakouts do not even fit this board's
> 2×20 block (§10.1).

### 3.3 Status screen — AITRIP 2.0-inch TFT + EC11 board (chosen 2026-12-15)

**The build's screen is the AITRIP 2.0-inch TFT LCD Display
with Rotary Encoder EC11** (Amazon ASIN B0H8Y68C3B, $15 for a
2-pack as listed by Vaughn, so ≈ $7.50 per unit) — Vaughn's
pick: it is the screen drawn in his layout and priced in §10
item 2. One board carries the 2.0-inch color TFT, the EC11
menu knob (turn to scroll, press to select), and the KEY0
button (Back). Board 69 × 60 mm, portrait on the faceplate,
M2.5 screws ×4 (photo-measured, PANEL-LAYOUT.md). Big enough
for a target name, a page name, connection state, and a menu
list in a font a volunteer can read at arm's length.

**Open verification item:** this board's display driver,
pinout, and logic levels are NOT yet verified. The Phase 1
bench check (§12) proves them before anything is printed
around the board; if the driver turns out to be something the
firmware cannot drive, the fallbacks below are already
documented.

- Fallback (known driver): Waveshare 2.4-inch LCD Module,
  240×320, ILI9341, 4-wire SPI, $14.95 (listing, Eckstein Shop,
  read 2026-12-15). Module 70.5 × 43.3 mm. SPI is the point:
  5 GPIO, no framebuffer in PSRAM, and LVGL or a simple text
  renderer both work. Needs a separate EC11 for the knob.
- Alternate: Adafruit 2.8-inch TFT breakout (ILI9341, SPI,
  $29.95, page-verified at adafruit.com:
  https://www.adafruit.com/product/1770). Bigger text, double the
  money. Open question QC4.

**Prototyping pick (Vaughn's find, 2026-12-15): the LONELY
BINARY TFT LCD Display Kit** — Amazon ASIN B0GR4HRVV2 (Vaughn's
listing; price not verified, so none is stated). One kit holds
six SPI TFT displays: 0.96-inch 160×80 (ST7735S), 1.8-inch
128×160 (ST7735S), 2.0-inch 240×320 (ST7789), 2.4-inch 240×320
(ST7789), 2.8-inch 240×320 (ST7789), and 3.5-inch 320×480
(ST7796) — all 3.3 V logic, display-only (no touch), on a
standard 15-pin FPC interface with pre-soldered connectors,
nine FPC cables and pin headers in the box. None of the
displays carries a microSD slot; that is fine, because the
brain board has its own (§3.8).

Why a kit: it contains both candidate sizes this design
debated — the 2.4-inch and the 2.8-inch (QC4) — so the size
is chosen by holding the real screens against the printed
cradle mockup in Phase 1, not from spec sheets. And the three
middle sizes (2.0, 2.4, 2.8) are all ST7789 at 240×320, so
one firmware driver serves all three: swapping size later is
a mounting change, not a firmware change. The SPI cost
(about 5 pins) is affordable here because the joystick
module's analog button ladder (§3.4) freed the pins a
discrete D-pad chain would have taken (§3.2).

**Text-only fallback:** the LONELY BINARY 1602 I2C character
display Vaughn found the same day stays documented as the
fallback status display — 2 pins, short text labels, no
graphics — if the TFT path ever disappoints.

**Menu-only ruling (Vaughn, 2026-12-15):** this screen never
shows camera video. Its whole job is status and the menu, so a
small, readable display is enough and no video path, decoder,
or preview stream belongs in the cradle design.

**Rotary menu control (Vaughn's direction, 2026-12-15):** an
EC11-style rotary encoder with push switch is the dedicated
menu control — turn to scroll, press to select — working
alongside the D-pad, so the joystick stays a camera control.
The knob ships on the chosen screen board: the AITRIP
2.0-inch TFT + EC11 board above (§3.3) combines the display,
the EC11 (with push switch), and the KEY0 Back button on one
board — Vaughn's pick, locked 2026-12-15. Its encoder wiring
and the display driver are part of the same Phase 1 bench
verification (§12). If a fallback screen without a knob is
ever used, a bare EC11 needs three GPIO (A, B, push) with
pull-ups and common to ground; the pin budget in §3.2 absorbs
that.

### 3.4 Joystick + D-pad — the chosen module (Vaughn's pick, 2026-12-15)

The cradle's joystick is a bought module, chosen by Vaughn:
the **LONELY BINARY Slim Joystick Module (TinkerBlock)** —
Amazon ASIN B0HFBXPGB3, $19.99 for a 3-pack, so about $6.67
per unit, and one pack covers the prototype, the build, and a
spare on the shelf. It sits in the cradle's right wing [QC5].

One small board carries the whole control cluster:

- an analog thumbstick — X and Y as analog voltages, 3.3 V —
  given the same treatment as the first design's prototype
  tier: 200 Hz sampling, per-axis calibration stored in
  config, 8% center deadzone, exponential curve, deflection
  mapped to the app's VISCA speed ranges (pan 1–24, tilt
  1–20), pan + tilt in one combined drive command;
- a digital center-press on the stick (its KEY pin) — one more
  assignable button; nothing is pre-assigned to it;
- four tactile buttons in a diamond — the menu D-pad (§3.5);
- two small buttons — the menu buttons (§3.5).

All six buttons read as an analog resistor ladder on ONE pin
(the board's BTNS line), so the whole cluster costs 3 ADC + 1
digital pin — GND, 3V3, BTNS, X, Y, KEY — and the 74HC165
shift-register chain the earlier draft planned for a discrete
D-pad is not needed at all (§3.2).

Size, for the wing: the board is 62.3 × 30.2 mm, with a
mounting hole in each corner; the stick stands 32.8 mm tall,
the buttons 6.6 mm; the board weighs 10.4 g. The wing gets a
recess sized to the board, clearance along its top edge for
the 6-pin header, and a hole for the stick to poke through
the sloped face.

There is no twist axis. Zoom stays off the stick — on an
assigned knob of the bought deck or a rocker — exactly as the
first design's D-pad variant already planned it
(DPAD-VARIANT.md). The stick is a potentiometer: it will wear
over years, and the config stores calibration, so a worn stick
gets re-centered in the menu, not replaced on a meeting day;
when it finally does wear out, the spare from the 3-pack swaps
in with four screws and a plug.

### 3.5 D-pad and menu buttons

The D-pad is the module's diamond (§3.4): four tactile buttons,
read off the one BTNS ladder pin — each button alone reads as
its own value, and two adjacent buttons together read as
another value, so diagonals decode in firmware; a printed
rocker cap over the diamond is a Phase 1 feel option. The
D-pad's first job is the menu (§5): up/down walk the list,
left/right change a value or go back, and the stick's
center-press (the KEY pin) selects. In run mode the diamond is
a second camera control with the speed-ramp technique from
DPAD-VARIANT.md — tap is a fine nudge, hold ramps from creep to
the programmer-set maximum over about a second, release stops.
The module's two small buttons sit beside the diamond: MENU
(enter/exit the menu) and a second button whose job the
programmer assigns (default: none — the no-auto-assign rule).
All of it rides the single BTNS pin: no shift-register chain,
no extra GPIO.

### 3.6 The deck's USB connection — straight into the brain

The deck plugs into the brain's USB host port. Nothing sits
between them: an internal lead runs from the board's Type-A
host socket (§3.2) through the shared wall's wire
channel (§11A.6) to the channel's cable well, ending in the
USB-C plug the deck's rear port takes (§11A.2's service
order: deck partway out, plug in, slide home). The lead
carries data and the deck's power together — host VBUS
comes off the cradle's 5 V rail through the socket's 2 A
load switch (§4.2), so the deck wakes when the cradle
wakes and sleeps when it sleeps.

**The CH334F hub is out of this build.** It existed to let
one PC cable serve the deck and the S3 brain (§2's retired
variants); under the host architecture there is no PC in the
deck's path at all, and the hub, its test gate, and the
powered-hub back-feed analysis that used to fill this
section are retired with it. §10 keeps the line for the
record, marked as no longer in the build.

**What still uses a PC USB connection: programming only.**
The board's Type-C is a UART console/flashing port (§3.2).
It is brought to the cradle's rear face (§11) for first-time
firmware flashing, recovery (§9.3), and the optional USB
config push (§7.3) — bench and service moments, never a
running requirement. (For the two-case integrated body,
§11A.7's port-access block supersedes the rear-face
arrangement: the Type-C stays inside the unit, on the
board's port edge, and is reached with the deck out.) In normal operation nothing plugs
into it, and power never depends on it (§4.2).

### 3.7 Stand interfaces — serial, and a relay option

Two ways to drive a motorized stand, chosen per hall in the
programmed config (§6.3). Never both at once.

- **Serial (Sam's stand):** a UART at 9600 8N1 sends the same
  FWD / REV / STOP lines the app sends today, including the
  speed-arg variant when the stand's config enables it. Rear
  socket on the cradle, same as the first design (§3.7 there).
- **Relay output stage (direct-wired stands):** §6.4. For halls
  whose stand has no Arduino — just a transformer and control
  lines.

### 3.8 Storage — microSD + internal flash

The brain's microSD slot takes the same 32 GB card as the first
design ($16.35, page-verified, reused from BOM.md). The card
holds the config bundle and the golden firmware image (§9.3).
A last-known-good config also lives in internal flash, so a
missing card never leaves the cradle blank.

## 4. Network and power — the three questions answered

### 4.1 Network: Ethernet — and the Wi-Fi question the P4 raises

The locked brain (§3.2) carries a radio: its ESP32-C6
companion provides Wi-Fi 6 (and Bluetooth 5 LE, which this
design does not use). Ethernet is still primary — all
control traffic prefers the wire — and the Wi-Fi exists
for the failover and out-of-band behavior below:

- **Ethernet is primary** whenever the link is up.
- **Wi-Fi, where it exists, is the standing backup, already
  connected.** If the Ethernet link drops, control traffic
  fails over to Wi-Fi, the status screen shows "On Wi-Fi
  backup," and the joystick re-arms through the center-gate
  (§6.2) before it can move anything — a network change
  never resumes a motion on its own. When the wire returns,
  the same re-arm rule applies.
- **Wi-Fi is also the out-of-band path** for programming a
  cradle whose Ethernet is unplugged (bench work, a hall
  with no drop yet).

That behavior is the design on the locked board, not an
aspiration: Ethernet primary, Wi-Fi standing backup, Wi-Fi
as the out-of-band path. (Earlier the same day this section
targeted the base P4 board, which has no radio at all, and
treated all of the above as conditional on the WIFI6
variant; Vaughn's board lock (§3.2) settled it — QP1 in
§14 is answered.)

### 4.2 Power: USB 5 V first, PoE built in (Vaughn's preference)

Vaughn's direction: the ESP should be powered by **USB 5 V,
preferably**. The locked board makes that easy, because it
has several power inputs and only one of them is a USB port
(verified in research/N, O, Q):

- **Type-C** — 5 V in. It is also the board's
  programming/console port (a USB-to-UART bridge lives
  behind it), which is exactly why it is NOT this design's
  power inlet: power and programming stay separate.
- **5 V on the 2×20 header** — pins 1 and 3 are 5 V in the
  board's pinout (§3.2), and a dedicated **2-pin 5V/GND
  power connector** sits beside the header for exactly
  this job. Feeding 5 V at either powers the board while
  occupying nothing.
- **PoE** — integrated on this board: IEEE 802.3af from
  the same RJ45 as the data, delivering an isolated 5 V
  to the same rail.

**The recommended scheme — one cradle 5 V rail:**

1. A plain **5 V USB adapter** (5 V / 2 A or better) feeds
   the cradle's 5 V rail at the rear of the unit.
2. The rail powers the **brain through its header 5 V
   pins (or the 2-pin power connector)**. The Type-C stays
   empty in normal running, free for programming and
   recovery at any moment (§3.6, §9.3).
3. The **deck is powered from the host port's VBUS**, which
   is this same rail (§3.6). No separate deck feed exists
   or is needed; the deck wakes and sleeps with the cradle.
4. **PoE is the built-in alternate, not an extra.** It is
   integrated on the board — nothing to fit. Where the
   hall's Ethernet drop provides 802.3af, it feeds the
   same rail and the unit runs on the one cable — data and
   power — with no adapter at all. Where it doesn't, the
   USB adapter does the job. If both are ever connected at
   once, that is a Phase 1 bench check, not an assumption
   (§12); firmware is not involved either way.

**Fallback:** power the board through its Type-C from the
same plain adapter. The port doubles as the power inlet
happily; the only cost is that programming then means
swapping that cable for a PC cable and accepting a reboot.

**The load the rail carries** (estimates; Phase 1 measures):
brain + Ethernet ≈ 1.5–2 W, status screen ≈ 0.4 W, the
bought deck up to ~2.5 W (DESIGN.md §12.4's estimate for
the family — the N3's real draw is a Phase 1 measurement),
relay coils ≈ 0.4 W when fitted. **Total ≈ 5 W, about 1 A
at 5 V** — inside a 5 V/2 A adapter's rating and inside the
12.95 W an 802.3af port guarantees at the device, on paper.
Two honest caveats: the board's PoE-derived 5 V
output-current rating is **unpublished** (Phase 1 runs the
full load off PoE alone and confirms the rail holds —
§12), and the deck's real draw is unmeasured — the Type-A
socket's VBUS load switch is rated 2 A continuous
(research/O), and the Phase 1 spike measures the deck
against it.

- The first design's splitter fallback is retired: PoE is
  integrated on this board, and its header feed covers any
  case the splitter used to.
- Not priced here, same as the first design: the hall needs
  an 802.3af switch port or injector at the AV desk **only
  if** the one-cable PoE option is wanted; the USB adapter
  path needs nothing from the hall but an outlet.

### 4.3 Battery backup: recommended, as a designed-in option

> **STATUS (Vaughn's ruling, 2026-12-15):** the battery is
> **Option 3** of the crew proposal — a fully specified build
> option, specified in this section. Options 1 and 2 are
> wired-power only (USB adapter / PoE) and carry no battery.
> Option 3 is this design, complete: charger/boost branch,
> priority power mux, protected 18650 and bay, on either
> cradle. (Sequence: at 10:45 Vaughn first ruled the battery
> out of the plan, held as a possible third option; at 10:46
> he superseded that — build it out in full as Option 3.)

**Why:** the cradle's worst power failure is not a blackout —
it is a kicked cable. PoE makes power and network the same
cable, so one kick kills both. A battery turns that into a
non-event: the cradle rides through, the status screen says
"On battery," and plugging the cable back in is the whole fix.

**Requirement — the battery is an optional drop-in
(Vaughn's ruling, 2026-12-15).** The charger / power-path
module is installed permanently. The cell is not. The cradle
must run fully from wired power (the §4.2 rail — USB adapter
or PoE-derived 5 V) with NO cell fitted, and dropping a cell into the
bay later must add seamless backup with no rewiring. That
makes a true load-sharing / power-path topology mandatory,
and it doubles as a test for every candidate module: if a
module cannot power the load from its input with the cell
removed, it fails this design — however good its ride-through
looks with a cell fitted.

**Architecture — wired direct, battery branch in parallel
(Vaughn's chosen resolution, 2026-12-15; verification in
research/K-powerpath-modules.md).** The earlier draft put a
charger/boost module in series with everything, and that
framing is superseded. Vaughn's scheme, in his words from the
call: the cradle normally runs on wired power; for
untethered use, you insert a battery and unplug; when wired
power returns, the battery recharges in place. Wired in full:

- The wired 5 V (the §4.2 rail — USB adapter feed, or the
  PoE-derived rail) feeds the system rail **directly** — never through the
  battery module — via input 1 of a priority power mux.
- The battery branch — an **18650 in a holder** plus a
  charger/boost module — feeds the same rail via input 2.
  The module's charge input taps the wired rail, so a fitted
  cell charges whenever the cradle is wired.
- The combining element is a **priority power mux, TI
  TPS2121 class**: wired input holds priority by logic, 5 µs
  switchover, back-to-back FETs block current between the
  sources in both directions, so neither source can ever
  back-feed the other (the §3.6 rule, enforced in hardware).

Why a mux and not a plain diode OR: the boost output is
5.2 V and the wired rail is 5.0 V, and in any voltage-compared
OR the higher voltage wins — the load would run off the
battery while wired power sits right there, cycling the cell
and defeating charge termination. The mux assigns priority to
the wired input regardless of the 0.2 V difference. Why the
branch must reach the rail only through the mux: Adafruit's
guide warns against applying a voltage to the PowerBoost's
output pin while it is disabled, so a hard-tied shared node is
out; behind the mux, the boost's output pin only ever sees its
own 5.2 V.

**The three states, verified:**

- **Wired, no cell:** the cradle runs from wired power. The
  battery branch is simply absent — and that sidesteps the
  fact that killed the series design: Adafruit's own docs say
  the PowerBoost "won't work without a battery" (product page
  and learn-guide FAQ, read 2026-12-15). In series that meant
  no cell, no power. In parallel it means nothing at all: the
  boost sits dead behind an unselected mux input, and the
  wired path never needed it.
- **Wired, cell fitted:** the cradle still runs from wired
  power (mux priority is logical), and the cell charges in
  place from the tapped rail.
- **Unplugged, cell fitted:** the mux switches to the battery
  branch in microseconds and the boost runs the whole unit —
  brain, controls, screen, **and the bought deck**, which
  rides the same rail now (§4.2). That is about 5 W against
  the branch's ~1 A at 5.2 V class rating: at the top of its
  envelope, not the comfortable margin the old ~2 W figure
  gave, and Phase 3 measures the real draw before this is
  promised. And because the locked brain has Wi-Fi (§4.1),
  unplugging the Ethernet cable does not strand the unit:
  control traffic fails over to Wi-Fi through the
  center-gate re-arm (§6.2), so on this board the battery
  is both a **ride-through** and a **true wireless
  operating mode**. Dropping a cell into an unplugged
  cradle is also how untethered mode starts: the boost
  comes up, the mux input goes valid, the system boots.

**Branch module — two verified choices.** (a) Adafruit
PowerBoost 1000 Charger ($19.95, page-verified, adafruit.com)
on a JST pigtail to the holder. (b) The load-sharing 18650
module class documented in research/J-18650-shield.md
(TP4056-type charger + FM5056 protection + MOSFET load
sharing; community-verified for no-dropout switchover and no
light-load cutoff). The protection spec differs between them
and must not be mixed up:

- **Safety floor.** A raw 18650 must **never** be connected
  directly to the 5 V rail, in either direction: rail-to-cell
  is uncontrolled charging past the cell's 4.2 V maximum (the
  overcharge/fire scenario), and cell-to-rail is an unboosted
  4.2-to-3.0 V sag with no discharge cutoff. The charger/boost
  module between holder and rail is mandatory — it is what
  makes the cell a 5 V source and a safely charged load.
- The **PowerBoost has no cell protection on the board** (no
  low-battery cutoff; its LBO flag at 3.2 V cannot be wired
  into an automatic shutoff, per Adafruit's guide). With this
  module, the cell must bring its own protection: a protected
  18650, or a 1S protection PCB wired in series in the holder
  path. Note protected 18650s run ~70 mm long vs ~65 mm —
  size the holder for the protected cell.
- The **J-class module carries its protection on-board**
  (FM5056: over-charge, over-discharge, over-current), so an
  unprotected flat-top cell is its intended fit.

**Fitting and removing the cell — the service rule.**
Inserting the cell is a service action: do it with the cradle
wired or switched off, never as a mid-meeting move. Two hard
rules: never remove the cell while running on battery (that
is an instant power cut, possibly mid-write to the brain's
microSD), and respect polarity — an 18650 drops into a plain
holder either way round, so the holder is marked +/− at build
time and the first fit is meter-checked before the module is
connected.

**Also rejected on this ruling: the low-cost 18650 battery
shield** (2-pack, Amazon; full evaluation in
research/J-18650-shield.md). It already failed this section
on ride-through behavior — multi-second output dropout when
input power drops, and a light-load auto-shutdown that needs
a button press to restart. It fails the drop-in ruling too,
more basically: its USB-C port is a charge-only INPUT, and
its 5 V output is boosted from the cell, so with no cell
fitted there is no system power at all. It is a battery
supply, not a power-path module, and no way of wiring it
makes the cell optional.

**Battery and runtime.** One 18650, roughly 9–13 Wh
depending on the cell. **Re-estimated under the host
architecture (2026-12-15):** the rail now carries the deck
too, so at the full ~5 W draw (§4.2), with boost losses,
expect roughly **2–2.5 hours** — far more than any
cable-accident ride-through needs, but no longer the
full-meeting untethered figure the old ~2 W estimate gave
(untethered running rides the locked board's Wi-Fi,
§4.1). (The flat 10 Ah LiPo pack from the earlier draft
remains usable on the same branch wiring via a JST pigtail,
at roughly 6 hours under the new draw, if a future build
ever wants the longer runtime instead of the swappable
cell.) Runtime figures are arithmetic from rated capacity
and the §4.2 draw estimate, not measurements — Phase 3
measures the real draw and corrects this section.

**Where it fits.** A bay in the cradle's base, under the deck
pocket: the 18650 holder, the branch module, and the small
mux board mount side by side, and a sliding or screwed cover
closes the bay from underneath. The cell swaps with no tools
beyond the cover screws when it ages out. The status screen
shows battery state (charging / on battery / low) as a
permanent corner icon, and "on battery" also appears in the
menu's Status page.

**Recommendation:** design the bay, the holder, and the mux
wiring into the first print, and treat the cell itself as the
drop-in option Vaughn ruled it (priced in §10 as an option
line, not in the base total). The open item this section
carried — the PowerBoost cannot be the only power path — is
**closed by the architecture above**: the wired path never
passes through the battery module, so the module's
battery-mandatory behavior never gets a vote. The cautions
that remain are the ones stated in this section: the branch
reaches the rail only through the mux, the charger is fed
from the cradle's 5 V rail (PoE-derived or USB) and never
wired so battery power can back-feed the PC's USB port, and
Phase 1 verifies the three states and the no-back-feed rule
with a meter before anything is plugged into a computer.

## 5. The menu system

The menu lives on the status screen. The D-pad walks it: up/down
move, right or center selects, left goes back. The MENU button
enters and exits from anywhere. While the menu is open, the
joystick and D-pad move nothing — menu mode and motion mode are
never live at the same time.

### 5.1 The status (home) screen

Not a menu — what the screen shows when nobody is in the menu:

- Current target, in words: "Joystick: Camera 1" (or Stand, or
  None).
- Current page name: "Page: Cameras."
- ATEM line: "On air: Camera 1 · Next: Media" (from live
  tally).
- Connection line: "Ethernet OK" / "Wi-Fi backup" / "No
  network," plus the battery icon (§4.3).
- Proposal (Quill's, marked as such): a meeting clock or
  countdown in the corner, and the ATEM's streaming/recording
  state on the ATEM line. Both are display-only; neither is in
  the base build's promises.

### 5.2 Menu items

The menu is a list the firmware builds from sections, so new
items are added as entries, not surgery. Items Vaughn has named:

- **Target** — pick what the joystick drives: Camera 1, Camera
  2, …, Stand, None. (§6.2's rules apply on every change.)
- **Page** — pick the button page (§5.3). Also shows which page
  is bound to the current target, if any.
- **Brightness** — two sliders: the bought deck's key-display
  brightness (the brain hosts the deck, so it applies
  immediately, always), and the status
  screen's own backlight (also immediate).
- **Camera** — Reboot camera (see below).
- **System** — Reboot controller (see below); Network (view IP
  address, mode, Wi-Fi state — view only); Firmware (§9);
  About (versions).
- **Proposal (Quill's):** a menu lock for meeting time — a
  long-press of MENU locks the menu behind a hold-to-unlock, so
  a volunteer's stray press cannot wander into System during a
  meeting. Marked as a proposal, not a commitment.

**Confirm-before-executing.** Any item that can interrupt
anything asks first, on its own screen: "Reboot Camera 1? The
picture will drop for about a minute. [Confirm] [Cancel]." The
default highlight is Cancel. This applies to:

- **Reboot camera.** Sends the current camera's reboot command
  — where the camera has one. Per-driver reality, stated
  plainly: PTZOptics-style HTTP cameras expose a reboot command
  (yes); ONVIF cameras have SystemReboot (yes); plain VISCA has
  no standard reboot command (no — for a VISCA-only camera like
  the hall's ADKIDO on its VISCA path, the menu item reads
  "Not supported by this camera" instead of pretending). If the
  camera is also reachable by ONVIF, the config can name ONVIF
  as its reboot path.
- **Reboot controller.** Restarts the cradle brain itself.
  Cameras and the ATEM are not touched — they never notice
  except that tally and the status screen pause for a few
  seconds. Confirm screen says so.

### 5.3 The page system

A **page** is one full layout for the bought deck: what each of
the 6 keys shows and does, and what the 3 knobs do. Pages are
how 6 keys cover a whole room:

- Example pages: **Cameras** (presets), **Switcher** (program /
  preview / cut / auto), **Stand & Audio**, **PC Macros**.
- **Switching pages on the device:** three ways, all live —
  the deck's 3 scene keys (on the S6) step through pages; the
  menu's Page item lists them by name; and a page can be
  **bound to a target**, so selecting Camera 2 loads Camera 2's
  page automatically. Manual and per-target pages coexist: the
  binding is a default, and a manual page change after it simply
  wins until the next target change.
- The status screen always names the current page (§5.1). A
  page change repaints the deck's keys — the brain paints
  them itself, immediately, computer or no computer.
- **Safety:** switching pages or targets sends STOP to whatever
  is moving first (§6.2). A page change can never leave a camera
  or the stand running.
- Pages live in the config bundle the app writes (§7). Page
  count is limited by the bundle, not the hardware — dozens of
  pages fit in the config's storage; the practical limit is a
  volunteer's memory, and the design suggests no more than the
  programmer can name clearly.

## 6. Device selection and motion safety

### 6.1 Targets

A target is anything the joystick (or the D-pad in run mode) can
drive: each configured camera, the stand, or None. Target keys
from the first design (§7 there) have their equivalent here:
any deck key on any page can be assigned the app's
`target-select` action, and the menu's Target item does the
same job without spending a key. The status screen is the
cradle's "third sign": where the first design uses a tile border
and an LED, the cradle always shows the target in words on its
own screen, in the largest line on the display.

### 6.2 The switching rules (adapted from DESIGN.md §7)

1. **STOP, then switch.** A target change sends STOP to the old
   target first, then changes the target.
2. **All-centered gate.** After any target change, after boot,
   after any network failover or reconnect, and after any page
   change: no motion until the joystick has sat inside its
   deadzone AND every D-pad direction has been released, all
   for 200 ms. A bump during a switch moves nothing.
3. **Dead-man is structural.** Motion is a stream of fresh
   commands (about every 75 ms), never a toggle. Center the
   stick, release the pad, switch anything, lose the network,
   lose power to the brain — the stream stops, and so does the
   device. The one honest limit from the first design carries
   over: a camera left moving by a total power loss keeps
   moving until something stops it; the mitigations are the
   boot-time STOP (§7.3), PoE, and the battery (§4.3), which
   between them make "the brain died mid-move" a very short
   list of accidents.

### 6.3 Stand control paths

The config names, per stand, one interface:

- `serial` — the Arduino path (§3.7): FWD / REV / STOP lines at
  9600 baud, speed-arg lines when enabled, pulse/duty emulation
  for the plain sketch — the same two strategies the app uses.
  When the stand is the joystick's target, stick Y past 40%
  runs FWD/REV; center sends STOP.
- `relay` — the direct-wired path (§6.4).

### 6.4 Relay output stage (option)

For a hall whose motorized stand has no Arduino: the stand is
wired with direct control lines — three wires (a common and two
direction lines) — and the stand's own transformer supplies the
motor power, with direction set by polarity. The cradle wires
into those lines through relays arranged as a **polarity
reverser**:

- Two SPDT relays cross-connect the transformer's two output
  leads to the motor lines. Relay A energized = up polarity.
  Relay B energized = down polarity. Neither energized = motor
  disconnected = stop. (Equivalently: one DPDT relay wired as a
  reverser plus a second relay as the run/stop gate — the build
  uses the two-SPDT module in the shopping list, wired so the
  contact arrangement itself does the interlock below.)
- **Hardware interlock, not just firmware:** each relay's coil
  circuit runs through the OTHER relay's normally-closed
  contact. If one direction is energized, the other's coil is
  physically disconnected — both directions cannot energize
  together even if the firmware, a shorted driver transistor,
  or a stuck output tries. The firmware interlock (never set
  both outputs; always pass through both-off) is the second
  layer, not the only one.
- **Break-before-make:** the firmware enforces a both-off dwell
  (about 250 ms) between directions, and relay contact timing
  is break-before-make by construction — the motor never sees
  a polarity slam.
- **Ratings:** relay contacts must be rated for the stand
  transformer's secondary voltage AND the motor's stall
  current, with margin — the shopping list's module class is
  10 A / 30 V DC contacts (SunFounder 2-channel module, §10),
  which fits the common 12–24 V stand transformers; the Phase 0
  step for any hall using this option is to read the stand's
  transformer label and confirm both numbers before wiring. If
  a stand's numbers exceed the module's rating, the answer is a
  properly rated relay, not hope.
- **Low-voltage side only.** The relays switch the
  transformer's low-voltage output side. This design never
  switches mains. The transformer's mains side is the hall's
  existing, untouched wiring.
- **Dead-man consistent:** relay coils are powered from the
  cradle. Power loss, watchdog reset, or a yanked cable drops
  both relays out, and the motor stops. There is no latching
  relay anywhere in this stage.
- **Connection:** a 3-position screw terminal block on the
  cradle's rear face, labeled COM / UP / DOWN, next to the
  serial socket. A hall uses one stand interface or the other,
  set in the programmed config (§6.3) — the unused interface is
  inert.

## 7. Software — how PTZ Deck Lite fits

Under the architecture ruling, the split of labor is clean:
**the cradle firmware runs the station; the app programs
it.** The app never drives the cradle's controls live, and
the cradle never needs the app running.

### 7.1 The brain hosts the bought deck

The deck's driver lives in the cradle firmware, on the
ESP32-P4's USB host port (EspUsbHost, §3.6). The protocol
truth, stated precisely:

- **Reading the deck is solved for this family.** The
  Mirabox-family input reports are documented by the
  open-source projects (DESIGN.md §12.3); keys, knobs, and
  the round buttons arrive as reports the firmware decodes.
- **Painting the key pictures uses the family's known
  image-write protocol** — the same protocol the app's
  v2.8.0 driver work targets for PC-connected decks,
  implemented here in the ESP firmware instead: 64×64 JPEG
  tiles for the N3 class, brightness, clear, refresh. The
  EspUsbHost macro-pad example has done exactly this on this
  deck family from an ESP32-P4 (DESIGN.md §12.3) — which is
  evidence, not proof: the Phase 1 spike (§12) re-proves it
  on our board and our deck before the build commits.
- **For a deck outside the family** (the S6 Mini, until a
  unit is in hand and identified), the fallback is the same
  as it ever was — USB-capture reverse engineering against
  the vendor software — except the capture now informs ESP
  firmware instead of an app driver. Real work, priced in
  effort in §8; not a dead end, and not free.
- Once hosted, the deck's keys and knobs are cradle inputs
  like any other: same action vocabulary, same pages
  (§5.3), same user-assigns-everything rule.

### 7.2 The app talks to the cradle — programming and status

The app reaches the cradle over the network (Ethernet, or
the §4.1 Wi-Fi path) or over
the Type-C console port (§3.6) at the bench:

- It **pushes config and firmware** (§7.3, §9).
- It **reads status back**: firmware version, current
  target/page, connection state, battery state — the same
  state the status screen shows, mirrored in the app for
  Vaughn's convenience while programming.
- It does **not** drive the cradle's controls, and the
  cradle does not report its joystick as a PC input. If a
  future need for PC macros from cradle controls ever
  appears, it is a new feature to design, not a behavior
  this build quietly has.

Nothing about the cradle's running behavior depends on the
app having been open that day — or ever, after programming.

### 7.3 The app is the programmer — and keeps everything it has

Vaughn's requirement, stated plainly: **PTZ Deck Lite serves as
the programming application for this hardware, and it keeps
every feature it has today.** The programming role is an added
mode, not a replacement:

- The app gains a hardware-programming view: pick the deck
  model and the cradle options (stand interface, relay
  fitted, battery present), lay out pages and key pictures with the
  same editor the app already has, set camera/ATEM/stand
  addresses, joystick calibration and defaults, menu options.
- It writes the **config bundle** — the same `deckcfg.json`
  vocabulary as the first design (DESIGN.md §6.3), extended
  with `pages[]`, `cradle` (stand interface, relay
  timings, options), and `menu` sections. Tiles are rendered by the app
  at the bought deck's key resolution.
- It sends the bundle to the cradle by network push, or by
  USB via the Type-C console port
  (staged, checksummed, atomic swap — the first design's §6.6
  rules), or exports it to the microSD card.
- Boot behavior on the cradle mirrors the first design: STOP
  to every configured device, load config (SD first, flash
  fallback), network up (Ethernet primary; Wi-Fi standing by
  as the §4.1 backup), tally
  subscribed, status screen painted, joystick gated until
  centered.

Nothing is removed: the app remains the live controller for
Elgato decks, the web remote, the ATEM and camera drivers —
the cradle is one more thing it programs. (Its own
PC-connected deck drivers, v2.8.0's Mirabox work included,
are a separate surface from the cradle's firmware driver —
same protocol knowledge, two implementations, §7.1.)

## 8. Which bought deck — the recommendation logic

- **S6 Mini ($49.99):** the price Vaughn named, the 6-key +
  3-knob + 3-scene-key layout the cradle is drawn around. Risk:
  its image-write protocol is unconfirmed until a unit is
  scanned. Worst case is the §7.1 reverse-engineering effort;
  the keys and knobs work from day one either way.
- **N4 Pro ($99.99–119):** Mirabox-family protocol confirmed,
  10 keys, 4 knobs, touch bar. The driver work is the known
  path. Costs about $50–70 more and needs a wider pocket.

Recommendation: **buy the S6 Mini first** [assumed — QC1]. The
cradle does not depend on the deck's pictures for its core job
(camera control lives on our joystick and brain), the scan
settles the input side immediately, and if the picture protocol
turns out to be a long reverse-engineering job, the N4 Pro is
the drop-in replacement in a reprinted pocket — the cradle's
electronics and firmware do not change. Spending the extra $50
up front buys certainty about the least critical layer.

## 9. Firmware updates — fast, and cannot brick the cradle

Vaughn's requirement: when something is wrong, fixing the
cradle's firmware must be really easy and really quick — and a
bad update must never leave a dead box at a hall.

### 9.1 The normal path (minutes, from the app)

1. In PTZ Deck Lite, open the hardware view and choose **Send
   firmware update**. Pick the cradle (by name on the network,
   or the USB-connected one) and the update file.
2. The app pushes the image to the cradle — over the network
   (Ethernet or Wi-Fi) or
   over USB via the Type-C console port, whichever reaches
   it. The status screen shows "Receiving update" with a
   progress bar.
3. The cradle writes the image to its **inactive partition**
   (dual-partition OTA, the ESP-IDF standard layout: two app
   slots, `ota_0` and `ota_1`). The running firmware is never
   touched during the write. The image's checksum and signature
   are verified before anything else happens; a corrupt or
   wrong-device image is rejected on the spot.
4. The cradle reboots into the new slot. The status screen
   shows the new version during a short self-test (network up,
   screen up, controls read, config loaded).
5. If the self-test passes, the new firmware marks itself
   valid and the job is done. Total elapsed time: a few
   minutes, most of it the transfer.

### 9.2 Automatic rollback

If the new firmware fails to boot, crashes in its first
moments, or fails the self-test, the bootloader returns to the
previous slot **by itself** — the ESP-IDF bootloader rollback
feature, enabled in this build. Nobody at the hall does
anything; the cradle comes back on the firmware it had, and
the status screen says "Update failed — running previous
version" so the story is visible instead of mysterious. The
rule this buys: **an update pushed in a hurry can waste five
minutes; it cannot brick the cradle.**

### 9.3 The no-network recovery path

If the cradle cannot be reached at all (network down, wrong
config, a hall with no infrastructure yet):

- **microSD:** the card carries a **golden image** — a
  known-good firmware file in a recovery folder, placed there
  when the cradle was programmed. Hold the rear button while
  powering on: the cradle boots its recovery loader, flashes
  the golden image, and restarts on known-good firmware.
- **USB:** the same recovery loader offers USB flashing from
  the app (or any computer with the image file), over the
  rear USB-C.
- Recovery restores firmware only. It never touches config
  (§9.4).

### 9.4 What an update never touches

Config, pages, key pictures, calibration, and network settings
live outside the firmware partitions (their own flash area and
the SD card, §3.8). An update — successful, rolled back, or
recovered — leaves the station programmed exactly as it was.
Nobody re-programs a cradle because its firmware changed.

### 9.5 From the cradle's own menu

Menu → System → Firmware shows the running version, the
previous version, and **Install update**, which looks for an
update file on the microSD card and runs the same
stage-verify-boot-rollback path as §9.1, with the standard
confirm screen first and progress on the status screen. This
is the path for a hall with no PC handy: Vaughn can hand a
volunteer a card and a one-line instruction.

### 9.6 The mid-meeting failure story

The cradle is a control surface. It is not in the video path
and not in the audio path. If it fails mid-meeting — any
failure, including a total one:

- The camera stays where it was, on the picture it was
  sending. The ATEM keeps the program it had. Nothing on the
  screens changes because a control box died.
- The crew falls back to the controls that exist today: the
  ATEM's own panel for switching, the camera's own remote for
  the camera, by hand for the stand. The cradle duplicates
  those controls; it never replaces them.
- A cradle reboot (menu, §5.2) costs a few seconds of the
  status screen and the joystick, and nothing else.
- The one motion caution is §6.2's honest limit: if the brain
  dies while a camera is mid-move on a streamed command, the
  stream stops with the brain — the camera stops when the
  commands stop, and the boot-time STOP covers the rest. The
  battery (§4.3) exists so the commonest "failure" — a kicked
  cable — never reaches this story at all.

## 10. What else we need — the shopping list

Everything besides the bought deck. Prices marked **reused**
were verified in the 2026-12-15 Track A research run (BOM.md);
prices marked with today's date were read in this run. ESTIMATE
means no price could be verified in either run.

| # | Part | What it is for | Specific product | Price | Source |
|---|------|----------------|------------------|-------|--------|
| 1 | Controller board | The cradle brain: ESP32-P4 + ESP32-C6 (Wi-Fi 6 / BT 5) + 100 Mbps Ethernet (internal EMAC) + USB HS host on a Type-A socket + integrated 802.3af PoE + microSD slot (§3.2) — **LOCKED, Vaughn's pick 2026-12-15** | Waveshare ESP32-P4-WIFI6-POE-ETH (SKU 32832) | $24.99 | Waveshare store listing, read 2026-12-15 (research/O); $33.59 on Amazon, ASIN B0G2GRWQHT, read 2026-12-15 (research/P) — specs verified in research/O/P/Q |
| 2 | Status screen + menu knob | Menu + status display, SPI, with the EC11 menu knob and KEY0 Back button on the same board (§3.3) | AITRIP 2.0" TFT LCD Display with Rotary Encoder EC11 (2-pack) | $7.50 per unit (2-pack $15) | listing — Amazon, ASIN B0H8Y68C3B, Vaughn's listing, read 2026-12-15. **Chosen 2026-12-15 (Vaughn's pick — it is the screen in his layout drawing and the proposal). Its display driver, pinout, and logic levels are NOT yet verified: the Phase 1 bench check (§12) is a gate, not a formality.** |
| 3 | Joystick + D-pad + menu buttons | Analog stick (pan/tilt), diamond D-pad, stick press, 2 small buttons — one board (§3.4) | LONELY BINARY Slim Joystick Module (TinkerBlock), sold as a 3-pack | $6.67 per unit (3-pack $19.99) | listing — Amazon, ASIN B0HFBXPGB3, Vaughn's listing, read 2026-12-15 |
| 4 | D-pad switches | — covered by item 3 — | The module's diamond buttons replace the discrete microswitches | $0 (was ~$7.95) | — |
| 5 | Menu buttons | — covered by item 3 — | The module's two small buttons replace the panel pushbuttons | $0 (was ~$3) | — |
| 6 | USB hub board | **NO LONGER IN THE BUILD** — it served the retired PC-hosted variants; under the host architecture the deck plugs straight into the brain (§3.6). Kept in this list for the record only | Adafruit CH334F Mini 4-Port USB Hub Breakout | $4.95 | page-verified — adafruit.com, read 2026-12-15: https://www.adafruit.com/product/5997 |
| 7 | USB-C panel mount | Brings USB to the cradle's rear face | SparkFun Panel Mount USB-C Extension Cable, 6 inch | $14.95 | page-verified — reused from BOM.md (SparkFun) |
| 8 | microSD card | Config bundles + golden firmware image | SanDisk Ultra 32GB microSDHC | $16.35 | page-verified — reused from BOM.md (Walmart) |
| 9 | Enclosure hardware | Heat-set inserts, screws, standoffs | M3 brass heat-set insert + screw assortment | ~$12 | **ESTIMATE** — reused from BOM.md |
| 10 | Enclosure plastic | The cradle itself, printed in-house | PETG filament, roughly 450 g | ~$10 | **ESTIMATE** — filament on hand, not a purchase |
| 11 | Wiring and small parts | Hookup wire, JST leads, headers, internal USB leads, terminal hardware | Assorted | ~$15 | **ESTIMATE** — reused from BOM.md |

**Cradle parts total (everything except the bought deck):
about $107** on the in-build basis — the hub (item 6) is out,
and the screen (item 2) is now the AITRIP board at $7.50
instead of the Waveshare module at $14.95 (screen fix,
2026-12-15). (Vaughn's chosen joystick module, item 3, covers
the old joystick, D-pad switch, and menu button lines —
$7.85 + $7.95 + $3 became one $6.67 line — pulling the earlier
$133 total down by about $12.)

**Brain price note (2026-12-15, board lock):** item 1 is
the locked ESP32-P4-WIFI6-POE-ETH at **$24.99**
(Waveshare's store, read 2026-12-15, research/O; $33.59
via Amazon, research/P — listing reads, not
checkout-verified prices). It replaces both the S3 board's
carried $25.99 and the base P4's $24.95 listing, at
effectively the same line price. The totals below are
re-worked on the current basis — locked board at $24.99,
hub out, AITRIP screen in (2026-12-15 screen fix) — the
cradle-excluding-deck figure lands at **roughly $107**,
and the with-ActionRing figure at roughly $150 (roughly
$116 / $159 if the board is bought via Amazon instead).
The crew proposal was re-run on these figures in its
2026-12-15 revision; nothing else in this table was
re-priced by this pass.

**The bought deck, for the totals below:**
ActionRing Stream Controller Deck (N3) — $42.49, Vaughn's live
Amazon listing price, read 2026-12-15 (secondary price tables
had quoted $49.99 for the same listing; the live listing wins —
see `research/G-actionring.md`). Alternates: STREONOR S6 Mini —
$49.99, listing (Amazon price via SpecPicks, checked 2026-12-14:
https://specpicks.com/product/B0GZV7CTCV; Newegg marketplace
listings for the same unit ran $84–99.99 in the same run — buy
the Amazon listing). VSDinside N4 Pro — $99.99,
listing (Amazon price via gooddealpicks, read 2026-12-15:
http://gooddealpicks.com/product/vsdinside-n4-pro-stream-controller-b0ft2hk1zs);
$119 at VSDinside's own store.

**Totals** (in-build basis: hub out, AITRIP screen in,
brain at $24.99 from Waveshare; add $8.60 if the brain is
bought via Amazon instead):

- **Cradle build, excluding the deck: about $107.**
- **Cradle build including the ActionRing N3: about $150.**
- **Cradle build including the N4 Pro instead: about $207.**

**Options, not in the totals above:**

| Option | Parts | Price | Source |
|--------|-------|-------|--------|
| Battery backup / wireless option (§4.3) | 18650 holder + protected 18650 cell + Adafruit PowerBoost 1000 Charger ($19.95, page-verified — adafruit.com, read 2026-12-15) as the branch module + TPS2121-class priority mux board | ~$35–45 ESTIMATE (only the PowerBoost is price-verified; holder, cell, and mux board not yet price-checked) | architecture verified 2026-12-15 — research/K-powerpath-modules.md |
| Relay stand stage (§6.4) | SunFounder 2-Channel DC 5V Relay Module with optocoupler ($6.79) + 3-position screw terminal block (~$2 ESTIMATE) | ~$9 | module: listing — Amazon price via robojax roundup, read 2026-12-15 |
| PoE splitter (retired — PoE is integrated on the locked board, §4.2; kept for the record) | UCTRONICS 802.3af splitter to 5 V | $29.66 | page-verified — reused from BOM.md (Newegg) |
| Bigger status screen (§3.3) | Adafruit 2.8" TFT breakout (ILI9341) instead of the AITRIP 2.0" | $29.95 (so +$22 over item 2) | page-verified — adafruit.com, read 2026-12-15 |

**Against the estimate from the call:** on the 2026-12-15 call,
Vaughn was given a rough $120–150 for this build. The researched
total is about $150 with the ActionRing N3 — the top of that
rough range. The figure was light on the
tail — it did not fully count the microSD card ($16.35), the
panel-mount USB cable ($14.95), or the
small-parts and enclosure lines (~$37 of estimates), and it
assumed a vaguer, cheaper controller than the researched board.
Two lines moved the other way: Vaughn's chosen joystick module
(§3.4) covers the stick, the D-pad, and the menu buttons for
$6.67, about $12 less than the three separate lines it
replaced; and the AITRIP screen board (§3.3) came in at $7.50
against the $14.95 module first priced, with the hub board
($4.95) leaving the build entirely under the host
architecture. The deck itself came in under the researched figure:
$42.49 on Vaughn's live Amazon listing, against the $49.99 the
secondary price tables had quoted. Trims that bring it down further, if
wanted: skip the SD card and lose the §9.3 recovery path (not
recommended — it is the cheap insurance in this design), or use
the shorter Adafruit USB-C panel mount from the Track A
research ($9.95) and save $5. The honest number with everything
that makes the design work is about $150.

**Not included in any total:** the hall's PoE switch port or
injector; Ethernet and USB-C cables; the camera, ATEM, and stand
the station controls.

### 10.1 Consumables & wiring — added 2026-12-15

Shopping-list audit (2026-12-15), answering "what else do we
need — wires?" Item 11 above is a single lump estimate
("hookup wire, JST leads, headers, internal USB leads,
terminal hardware, ~$15"); the specific working necessities
below appear in NO BOM line and are genuinely needed to go
from parts in boxes to a working cradle and bench. Prices are
marked "price not checked" unless a source in this project's
research notes supports one. For the record, the gauges the
build wants (inside item 11's lump, unspecified until now):
silicone stranded hookup wire, 24 AWG for signals (joystick,
screen SPI, button ladder), 20–22 AWG for the 5 V power runs
(brain feed, relay coils, battery power path).

| # | Item | Why it is needed | Rough quantity | Price |
|---|------|------------------|----------------|-------|
| W1 | Ferrules + ferrule crimper | Every screw terminal in this project — the relay stage's terminal block, the stand lead, any bench fanout — takes stranded wire properly only with a crimped ferrule; bare stranded wire under a screw frays and works loose in a unit that gets carried around | 1 assortment kit (0.5–1.5 mm², ~20–16 AWG) + 1 ratcheting ferrule crimper | price not checked |
| W2 | Dupont jumper leads | Bench bring-up (Phase 1/2) wires the brain, screen, and joystick module on headers before anything is landed on screw terminals | 1 set each male-to-male and male-to-female (a 3-ribbon assortment covers both) | price not checked |
| W3 | Solder + soldering consumables | Internal leads may need making up (the deck's USB-A-to-USB-C lead, §3.6; power runs; the relay stage), and bought modules' header pins occasionally need touching up | 1 spool 0.8 mm solder (60/40 or SAC305), flux, spare iron tips (iron itself assumed on hand) | price not checked |
| W4 | Heat shrink tubing | Insulates splices and the relay-stage joints, strain-relieves the stand lead and internal power runs | 1 assortment box (mixed diameters, incl. adhesive-lined for the rear leads) | price not checked |
| W5 | Short Ethernet patch cable | §10's totals explicitly exclude cables, but nothing — bench PoE test, Phase 2 camera driving, the hall install — happens without one | 2 × Cat5e/Cat6 patch leads, ~1–2 m (one bench, one hall) | price not checked |
| W6 | USB-C data cable (PC to cradle) | Item 7 is only a panel-mount extension socket; a real USB-C data cable from the PC to the cradle is excluded from the totals and required, plus a short one for bench flashing of the brain | 1–2 cables (1 m class) | price not checked |
| W7 | Bench PoE injector, 802.3af — CONDITIONAL, check first | The design excludes the PoE switch/injector from every total (§10, §4.2). The Phase 1 gate (§12) must prove the board's PoE-derived 5 V rail under load, which needs an 802.3af source on the bench. **Do not buy blind:** if a PoE port is already available at the bench or the hall desk, this line is $0. Needed only if no PoE port exists where testing happens | 0–1 injector | price not checked |
| W8 | M2.5 screw + standoff assortment | Item 9 covers M3 heat-set inserts and screws for the printed case. The screen module and the joystick module's corner holes (§3.4) are in the smaller-hardware class; the brain's own PoE kit brings its screws (research/H), the modules bring none | 1 small M2.5 assortment (screws, nuts, nylon standoffs) | price not checked |
| W9 | Foam pad sheet for the deck pocket | §11 specifies a foam pad under the bought deck (print tolerance + rattle); it appears in no BOM line | 1 sheet self-adhesive foam, cut to pocket size | price not checked |

**Breakout / terminal boards — the G469 outcome
(2026-12-15).** Landing the brain's 2×20 header on screw
terminals was evaluated for the locked board in
`research/Q-g469-hat-fit.md`, with this result: the
**Geekworm G469** Pi terminal HAT ($12) **fits** the
board's 2×20 block — this header is a genuine Pi-style
block, unlike the S3 board's separated Pico rows — but it
is **not adopted for the final unit**: its pre-applied Pi
labels are wrong in the dangerous places (none of its
eight "GND" terminals is a ground on this board, and its
"3V3" terminal carries 5 V; §3.2's pinout governs,
always). It is **bench-only**, and only with its sticker
covered by a Waveshare-accurate label set and every wire
placed by pin position. The Pico-row breakouts evaluated
for the S3 board (research/I: PiCowbell, Adafruit 5095,
DFRobot, Treedix, OSOYOO) **do not fit this board at
all** — that comparison is retired for this brain. In the
final unit, header wiring lands on the header directly
(Dupont/JST leads inside item 11's lump) unless a
label-free Pi-style terminal HAT is chosen at build time.

## 11. Cradle mechanical design

- **Form:** a sloped wedge tray, printed in PETG in two parts —
  a top shell and a base — with heat-set M3 inserts throughout,
  so it opens with a screwdriver. No glued seams.
- **Layout, left to right on the sloped top face:** the bought
  deck in its pocket at the upper left/center (its own tilt is
  preserved by the pocket floor); the status screen at the
  upper right, angled with the slope, readable at a glance; the
  joystick module (§3.4) low on the right, where a hand rests —
  the stick, the diamond D-pad, and the two small menu buttons
  all ride on that one board.
  The exact hand arrangement is open question QC5's neighbor —
  the print is cheap to redo, and Phase 1 includes a cardboard
  mock-up before plastic is committed.
- **The deck pocket:** a recess with a lip on three sides and an
  open rear edge for the deck's cable. The pocket is cut from
  the **measured** footprint of the deck unit in hand (Phase 1
  measures it; listing dimensions for these decks are package
  dimensions and are not trusted). A foam pad under the deck
  takes up print tolerance and kills rattle. The deck lifts out
  with a fingertip notch — it is a bought product with its own
  warranty, and the cradle never modifies it.
- **Cable routing:** all cables live inside the tray. The deck's
  USB lead runs a printed channel to the brain's host port
  (§3.6). The rear USB-C panel mount brings out the brain's
  Type-C console port (programming/recovery only, §3.6). Ethernet enters at
  the rear and runs straight to the brain. The stand lead
  (serial socket or relay terminals) is on the rear face.
  Nothing crosses the top face; nothing dangles.
- **Rear face, left to right:** RJ45 (to the brain), USB-C
  panel mount, stand serial socket, stand relay terminal block
  (when the option is fitted), recessed recovery button (§9.3),
  and the microSD slot, reachable without opening the case.
  (The two-case integrated body of §11A supersedes this
  rear face: §11A.7's port-access block puts every port
  inside the unit, and all cables enter through the deck
  case's rear opening.)
- **Battery bay (§4.3):** a compartment in the base under the
  deck pocket holding the 18650 holder, the branch module, and
  the mux board; cover screwed from underneath.
- **Rough size:** top face about **300 × 160 mm**; height about
  35 mm at the front lip, 70 mm at the back (the deck's own
  height sits inside that). These are planning numbers around
  the S6-class footprint; the N4 Pro pocket makes the tray
  about 40 mm wider. Final numbers come from the Phase 1
  measurements, not from listings.
- **Print approach:** PETG for toughness, printed in-house on
  Vaughn's printers. Top shell in one print if the bed allows,
  else split at the screen bezel line and joined with inserts.
  Print a pocket fit-test piece first (the PB Deck lesson from
  the first design's research) before the full shell.

## 11A. Integrated body — slide-in deck channel, slant compensation, enclosed control mounting

Vaughn's direction (2026-12-15), superseding the parts of §11
it names: **the cradle is ONE integrated printed body.** There
is no separate control panel piece. The bought deck slides
into the body; the AITRIP screen board and the LONELY BINARY
joystick module mount directly into the same body, in a
control wing whose face is part of the body itself; and the
print covers both boards' circuitry — no exposed PCB faces
out, down, or anywhere a hand or a desk can reach it.

What this supersedes: §11's deck "pocket with a lip on three
sides" (replaced by the slide-in channel, §11A.2) and any
reading of PANEL-LAYOUT.md as a separate part. **PANEL-LAYOUT.md
and `panel-layout.svg` are a measurement reference only** —
they fix where the display window, EC11 knob, KEY0 button,
stick, diamond buttons, small buttons, and header keepouts sit
relative to each other. Those positions transfer onto the
wing's face; there is no panel seam, no panel fasteners, and
no panel in the parts count.

### 11A.1 The body

One top shell carries everything on its faces: the control
wing (left, §11A.4), the deck channel (upper right, §11A.2),
and the rear ports (§11's rear-face list stands). A
base shell closes the underside. Heat-set M3 inserts
throughout; the body opens with a screwdriver, as §11 already
specifies. If the top shell must be split for print-bed size,
split it along a line that does not cross the wing face or the
channel, and join it with inserts — the control face stays one
continuous surface. (Left/right as amended by §11A.6,
2026-12-15: the wing and all electronics sit in the LEFT
half; the channel half holds nothing but the channel.)

### 11A.2 The slide-in channel (the deck)

The deck does not rest in a tray. It **slides into a channel**
and is serviced by sliding it back out — no tools, no screws,
nothing to undo.

- **Entry:** from the rear. The channel opens at the body's
  back face, above the rear ports. The deck goes in face-up,
  front edge first, and slides forward and down the channel
  floor (§11A.3) until it seats. Removal is the reverse: a
  firm pull from the rear, helped by a fingertip notch at the
  channel mouth. The deck's own wedge bracket is NOT used in
  the cradle — the channel floor provides the angle — so the
  bracket stays in the deck's box as its travel stand.
- **Guides:** a groove runs along each side wall of the
  channel, at the height of the deck's side edges, so the deck
  is captured top and bottom along both sides for its whole
  travel. It cannot lift, tilt, or rattle its way out sideways;
  the only direction it can move is along the channel.
  Clearance is about 0.5 mm per side over the deck's measured
  width — **PROVISIONAL:** published widths conflict (129 mm,
  geekshop spec table; 131 mm, Newegg overall), so the channel
  is cut from the real unit's measured width, never from a
  listing (§11's rule, unchanged).
- **Stop:** a fixed stop ledge at the channel's front (low)
  end. The deck's front edge lands on it; that landing is the
  deck's working position, and it sets the deck's face flush
  against the body's slope around the channel mouth.
- **Retention:** a light detent near the channel mouth — a
  shallow spring lip printed into one side wall (or a small
  detent bump in each groove) that the deck's rear edge clicks
  past in the last few millimetres of travel. Seated, the deck
  cannot slide back out on a bump, a tilted desk, or a cable
  tug; a deliberate pull overcomes the detent. No latch, no
  fastener, nothing for a volunteer to forget to close.
- **Cable path:** the deck's USB-C port is on its rear edge
  (a Companion user's note on this hardware: "tight fit in
  the angled holder due to rear USB exit" — research/G).
  The internal lead from the brain's host port (§3.6) reaches the channel
  mouth through a printed internal channel, with a **cable
  well** — a recess at the rear of the deck channel. Service
  order: pull the deck partway out, plug the lead in, slide
  the deck home; the slack loop folds into the well as it
  seats, and the detent click confirms it is home. Nothing
  crosses the top face; the cable never takes the deck's
  weight or holds it in. **PROVISIONAL:** the port's exact
  position on the rear edge is measured on the real unit in
  Phase 1, and the well is placed from that measurement.
- **Air:** the deck is a 5 V USB device and runs cool; the
  channel's open rear mouth is its air path. No vent holes in
  the channel floor (they would catch the deck's edges during
  the slide).

### 11A.3 Slant compensation

The deck's face must end at the angle its own bracket gives
it — that is the angle its key screens are readable at, and
the angle Vaughn asked the print to compensate for.

- **The angle: ≈38° from horizontal — PROVISIONAL.**
  Researched 2026-12-15 (research/L-n3-wedge-angle.md): no
  source publishes a degree figure, so the angle was measured
  off the manufacturer's profile image (long seam lines
  parallel to the face read 38.7–38.8° against the bracket's
  own base line; the large knob's machined cap, parallel to
  the face, reads 39.5°) and cross-checked against the
  published dimensions (body 78 mm deep × 22 mm thick;
  assembled height 68.4 mm implies a thin bracket lip, which
  fits the high 30s and rules out a shallow tilt). Honest
  range 35–41°. **A protractor on the real unit decides
  before the body is printed.**
- **The channel floor is a ramp at that angle.** The floor,
  the guide grooves, and the stop are all cut at the floor
  angle, so the deck slides along its own face angle and
  seats with its face at its natural viewing angle. The
  deck's thickness is constant, so no other compensation is
  needed: match the floor to the face angle and the whole
  deck sits exactly as it sits on its bracket.
- **The control wing's face is cut at the same slope,** so
  the status screen and the deck's keys sit in one sloped
  plane and read as one instrument. The PANEL-LAYOUT
  positions are measured along that face; transferring them
  from the flat reference drawing to the sloped face is a
  direct projection, no dimension changes.
- **Fit-test first:** before the full body, print a short
  channel test piece — floor angle, width, grooves, detent —
  and slide the real deck through it. This replaces §12
  Phase 1's pocket fit-test. If the measured angle is not
  38°, the test piece is reprinted at the measured angle and
  this section's figure is corrected to match.
- **Amended by §11A.7 (2026-12-15, later the same day):**
  the design angle is now **41°**, not 38° — Vaughn's own
  two profile photos measure 41.2° (the wedge he chose for
  the case) and 41.6–41.8° (the deck's face in his deck
  photo), so the case slope and the channel floor land on
  the same number and the deck's face sits flush. The
  fit-test piece is cut at 41°; the protractor gate above
  stands unchanged, and if the real deck measures at the
  low end of the ≈39–42° photo range, the floor is re-cut
  at the measured angle per this section's rule.
- **Superseded by §11A.7's 17:49 revision (2026-12-15,
  later still): the design angle is now 53°** — Vaughn
  steepened the slope by 12° with the front face's
  dimensions held and the floor extended ≈1 in at the
  back. The fit-test piece is cut at 53°, and this
  section's bracket-matching premise is overridden by
  that direction: the channel floor is 53° because
  Vaughn set it. The protractor gate stands.

### 11A.4 Enclosed mounting — screen board and joystick module

Both control boards mount **from inside the body**, behind
the wing face, and the body closes over their backs.

- **Mounting:** each board sits on printed bosses inside the
  wing, screwed from inside (M2.5/M3 per PANEL-LAYOUT's
  hardware notes), at the per-board boss heights that put its
  controls flush at the face — display face just behind the
  window, EC11 shaft through its hole with the knob in front,
  KEY0 under its opening, stick through its opening, diamond
  caps through theirs, the two small buttons under their
  printed plunger caps. Boss positions and every cutout come
  from PANEL-LAYOUT's position table; its must-measure list
  still gates the print.
- **Circuitry covered:** the boards' component sides and
  solder sides face into a closed internal cavity. The base
  shell closes that cavity from below and behind, so with the
  body assembled, no PCB is visible or touchable from any
  side — not from the face (only controls pass through it),
  not from underneath, not from the rear. Picking the unit
  up, flipping it over, or sliding it across a desk exposes
  nothing electronic. The brain and (if fitted) the
  battery branch live in the same enclosed interior.
- **Service:** open the base shell and both boards unscrew
  from their bosses with their leads attached or unplugged —
  the face cutouts stay in the top shell, and no board is
  ever pried out through its own cutout. The joystick module
  is the wear item (§3.4): the spare from its 3-pack swaps in
  the same way. The microSD slot and recovery button stay
  reachable from the rear face without opening the body (§11).
- **Vent:** the whole interior draws about 5 W (§4.2).
  **Updated by §11A.7's vent spec (2026-12-15):** passive
  vents in the sides and back in a chimney layout (intake
  low, exhaust high), generous open area, no fan in the
  build, plus a printed fan land as a provision only. The
  older "rear face and underside only" placement is
  superseded; the standing exclusions stand — never in
  the sloped faces, the wing face, or the channel. The
  battery bay (§4.3) keeps its own cover inside the same
  base.
- **Wiring:** both boards' leads run inside the cavity to the
  brain; the header keepouts from PANEL-LAYOUT apply inside
  the wing (no boss, screw, or rib in those rectangles, and
  room for each plug). One correction the arrival photos
  already support: measured properly off Vaughn's top-down
  photo (silkscreen pin labels GND…KO read directly, hole
  centers located), the AITRIP board's 12-pin header runs
  along its **top** edge — not the bottom edge the reference
  drawing first assumed, and not the right edge an early
  eyeball of the collage suggested. PANEL-LAYOUT has already
  been revised to the measured top-edge position (2026-12-15);
  the keepout sits there, with the plug-clearance question
  carried as a bench-check item. No internal lead crosses
  the deck channel or the slide path. **Amended by §11A.6
  (2026-12-15):** the deck's USB lead crosses between the
  two body halves through the shared wall's wire channel —
  below the channel floor, never across the slide path —
  and the joystick module now mounts in portrait, its
  header keepout facing that same wall (PANEL-LAYOUT,
  mirrored revision).

### 11A.5 Amendment (2026-12-15) — landscape wing + print-size constraint

Two of Vaughn's directions later the same day amend the
sections above:

**The control wing is LANDSCAPE.** The to-scale body view
made the portrait stack's cost plain: the wing face from
PANEL-LAYOUT's first revision (95 wide × 150.3 tall) stands
72.3 mm past the top of the deck's 78 mm face when their
bottoms align. The wing is now **150 wide × 95 tall**, and
the wing extends only **17 mm** past the deck top. The
boards sit side by side on the wing face:

- **AITRIP screen board on the left, rotated 90°
  clockwise.** Its footprint is 60 × 69; the display reads
  landscape (window 48 × 33 — the firmware rotates the TFT
  image; the screen stays menu/status only, §3.3); the EC11
  sits below the screen's right corner and KEY0 below its
  left. The board's 12-pin header — on the board's own top
  edge, §11A.4 — lands along the board's right edge after
  the rotation: the wing-internal edge, facing the joystick
  module across the inter-board gap, where its keepout and
  plug room live. §11A.4's wiring note stands in board
  terms; PANEL-LAYOUT carries the rotated positions.
- **Joystick module on the right, in its NATIVE
  orientation** — stick at its left end, button diamond at
  its right, its 6-pin header along its top edge. Native
  means the D-pad mapping is the board's own: **UP=U8,
  DOWN=U5, LEFT=U7, RIGHT=U6**. The portrait remap
  (UP=U7 · DN=U6 · L=U5 · R=U8) recorded in PANEL-LAYOUT's
  first revision is superseded and applies nowhere; the
  firmware's BTNS decode table (§3.5) takes the native
  mapping.

§11A.3's slope rule is unchanged: the wing face is still
cut at the channel's ≈38° PROVISIONAL slope, and the
landscape positions are measured along that face and
project from the flat reference exactly as before. Overall
body, face view with bottoms aligned: **≈290 mm wide ×
95 mm tall** (channel section ≈140 + wing section ≈150
sharing one wall), ≈112 mm deep at the base — provisional,
like the channel width it is built from.

**The body prints in pieces that fit Vaughn's smaller
printer.** Design plate: the Bambu A1 mini, **180 × 180 ×
180 mm** (Vaughn's Flashforge Adventurer 5M, 220 mm, is
the larger fallback and is NOT the design target). At
≈290 mm wide the integrated body of §11A.1 cannot print
whole on either plate, so the shell split is **required,
not conditional** — this supersedes §11A.1's "if the top
shell must be split" wording. The split plane is the
natural seam: the shared wall between the deck channel
and the control wing. The top shell splits there into a
channel section and a wing section; the base shell splits
on the same plane into two halves. The split crosses
neither the wing face nor the channel, so §11A.1's
one-continuous-control-face rule holds, and the pieces
join with the heat-set inserts and screws §11 already
specifies — the assembled body still opens with a
screwdriver, and the deck still slides out of its channel
without disturbing the split.

| Piece | Bounding box ≈ (W × D × H, mm) | Plate footprint |
|---|---|---|
| Top shell — channel section | 140 × 92 × 60 | ≈140 × 92 |
| Top shell — wing section | 156 × 100 × 85 | ≈156 × 100 |
| Base shell — channel half | 142 × 112 × 20 | ≈142 × 112 |
| Base shell — wing half | 156 × 112 × 20 | **≈156 × 112 — largest piece** |

**Largest piece footprint: ≈156 × 112 mm** (base shell,
wing half); the largest single dimension anywhere is
156 mm. Every piece fits the 180 mm plate with room to
spare and no piece needs the 220 plate; if a later
revision grows a piece past 180, it gets flagged in
PANEL-LAYOUT's print-size section explicitly instead of
silently moving to the bigger printer. Bounding boxes are
provisional planning envelopes (face dimensions plus wall
allowances), fixed at CAD time from the measured deck
(§11A.2) and the protractor-checked slope (§11A.3).
PANEL-LAYOUT.md and `panel-layout.svg` have been redrawn
to the landscape wing (still a measurement reference per
§11A's preamble, not a part), and the redrawn to-scale
body view is `body-view-landscape.svg` in the project
folder.

**Superseded in part by §11A.6 (2026-12-15, later the same
day):** the module's native orientation and native D-pad
mapping above, the wing-on-the-right body arrangement, the
≈290 mm overall width, and this section's piece table.
The landscape wing itself, the AITRIP rotation, the
required shell split on the shared-wall plane, and the
180 mm plate constraint all stand.

### 11A.6 Amendment (2026-12-15) — mirrored body, portrait module, shared-wall joinery, ESP32-P4 brain

Three more of Vaughn's directions, plus his architecture
decision, all later the same day. They amend §11A.1,
§11A.4, and §11A.5 as noted; everything else in §11A stands.

**The unit is mirrored: wing and ALL electronics on the
LEFT, the channel alone on the RIGHT.** The control wing —
screen board, joystick module, brain, and (if fitted)
the battery branch — is the body's left section. The right
section contains nothing but the slide-in deck channel
(§11A.2), its cable well, and the deck's USB lead
pass-through. This answers open question QC5 (§14) the
other way from its assumed default: the joystick sits in
the left wing. Within the wing, the board order is
unchanged — AITRIP left, joystick module right, adjacent
to the shared wall — because a physical board cannot be
mirrored; only the wing and channel swap sides, so every
position in PANEL-LAYOUT's rotated AITRIP table carries
over untouched. Overall body, face view with bottoms
aligned: **≈258 mm wide × 95 mm tall** (wing section ≈118
+ channel section ≈140 sharing one wall), ≈112 mm deep at
the base — provisional, like the channel width it is built
from. The redrawn to-scale body view is
`body-view-mirrored.svg` in the project folder (rendered
copy in the Library as
`PTZ-Desk-Touch-body-mirrored-to-scale.png`); it
supersedes `body-view-landscape.svg`.

**The joystick module returns to portrait — stick up,
D-pad down — to narrow the wing.** Inside the landscape
wing the module mounts rotated 90° CW from its native
orientation, exactly as in PANEL-LAYOUT's first revision:
footprint 30.2 wide × 62.3 tall, stick at the top, the
button diamond below it, the two small buttons as a
vertical pair on its left side (plunger slots 5 × 6
again), and its 6-pin header along its right edge — the
edge facing the shared wall. The wing face narrows from
150 to **117.9 mm wide × 95 tall**, and now stands only
17 mm past the deck top, as before. With the portrait
mounting, the **portrait D-pad mapping applies again:
UP=U7, DOWN=U6, LEFT=U5, RIGHT=U8** — §11A.5's native
mapping (UP=U8 · DN=U5 · L=U7 · R=U6) is superseded and
applies nowhere; the firmware's BTNS decode table (§3.5)
takes the portrait mapping. The module's header keepout
(local x 26.2–38.2, y 24–38; face x 104.2–116.2,
y 40.4–54.4) extends 8 mm past the board outline toward
the shared wall and ends ~1.7 mm short of the wing's right
edge: no boss, rib, or wall thickening sits in that strip,
and the wire channel below is placed at the wall's rear,
clear of this plug zone at the wall's face end
(PANEL-LAYOUT must-measure 8 confirms the clearance). The
module's leads stay inside the wing cavity — the brain is
in the same half — so nothing of the module's crosses the
split.

**Superseded in part by §11A.7 (2026-12-15, later the
same day):** the wire channel and the insert-lug bolt
spec in this joinery block are replaced by the mostly
open shared wall — a ≈25.4 mm (1 in) inner brim around
the joint carrying through-bolts with nuts, reached from
inside both cases. The dowel-registration principle, the
bolt-clamps rule, and the no-straddle layout rule below
all stand; only their placement and hardware moved into
the brim.

**Shared-wall joinery — dowels register, bolts clamp, a
wire channel passes through.** Vaughn's specification for
the split plane between the halves (the same plane
§11A.5 established; the top shell splits there and the
base shell splits on the same plane):

- **Alignment dowels:** 3 printed dowel pins on the wing
  half's mating face — Ø6 mm, protruding 10 mm, with a
  small chamfer and a flat underside for printability —
  engaging matching Ø6.5 mm holes, 11 mm deep, in the
  channel half's mating face. Placement spreads the
  triangle that kills rotation: one near the top-front of
  the wall, one near the top-rear, one near the
  bottom-middle. The halves register on the dowels first;
  no bolt is asked to locate anything. PROVISIONAL: pin
  and hole sizes and exact positions are fixed at CAD
  time; if integral pins print poorly in the shell's
  orientation, loose printed pins in holes on both sides
  are the fallback, same sizes.
- **Bolts:** 4 × M3 on the §11 heat-set insert hardware —
  inserts seated in lugs on the channel half's side of the
  wall, screws driven from inside the wing half's cavity
  through clearance holes, so no screw head shows on any
  outer face. Two upper (front and rear), two lower (front
  and rear), each clear of the dowels and the wire channel
  by at least ~6 mm of wall material (PROVISIONAL). The
  assembled body still opens with a screwdriver — from the
  base shell, as §11A.1 specifies — and the deck still
  slides out of its channel without disturbing the split.
- **Wire channel:** one generous rectangular passage
  through the shared wall, **≈40 mm front-to-back × 15 mm
  tall** (PROVISIONAL), corners rounded (R3), placed in
  the wall's rear-center and **below the deck channel's
  floor line**, so it never opens into the slide path and
  never touches the floor, grooves, stop, or detent — all
  of which live wholly in the channel half, as
  research/M's layout rule requires. It is clear of all
  three dowels and all four bolts, and clear of the
  module's header-plug zone at the wall's face end. No
  board boss or rib on either side may straddle the seam
  (research/M's rule stands).

**Electronics bay — in the wing (left) half, sized for
the locked board.** The brain is locked (Vaughn's pick,
2026-12-15; §3.2): the **Waveshare ESP32-P4-WIFI6-POE-ETH
(SKU 32832)**. Everything connects to the ESP — the bought
deck over USB host, the status screen, the joystick
module — and the ESP controls everything over the
network. The electronics bay is the wing half's interior
cavity, behind and below the wing face: brain board, the
§6.4 relay option, and the §4.3 battery branch if fitted.
Sizing from the real board (Waveshare's official outline
drawing, supplied by Vaughn 2026-12-15): the board is
**68.00 mm long × 55.00 mm wide**; the 2×20 header runs
along its 55 mm edge, pins up; the USB-A socket and RJ45
(~15 mm and ~13.5 mm tall) stand on the opposite edge; the
PoE isolation transformer (~11 mm block) sits mid-board;
the TF slot is at the connector edge. Mounting holes per
the drawing — **48.00 mm across, 33.00 mm spacing** — so
the boss pattern is laid out from the drawing and
confirmed on the real board (PANEL-LAYOUT must-measure
12). Clear envelope reserved in the bay: **≈85 mm long ×
65 mm wide × 40 mm tall** (planning envelope) — the board
plus connector-edge room (the Ethernet lead leaving for
the rear port; the deck's USB lead arriving through the
wire channel to the Type-A socket), header-side wiring
room, and stack height with margin. Still to confirm on
the physical board before the bay is cut: the total stack
height including the PoE transformer block and any fanout
fitted on the header, the header pin length against plug
depth, the boss pattern against the real holes, and the
C6 antenna's placement and keepout (away from the PoE
section and metal, §3.2). This supersedes the earlier
provisional envelope (≈95 × 60 × 40, built around a
mis-measured 78 × 21 board figure) and §11A.4's old
framing of the S3 board as the cradle's brain: the S3
remains the first design's board (DESIGN.md), not this
one's. **Dependency, resolved (2026-12-15):** the
architecture pass has landed — §3.2 (the locked P4-WIFI6
board), §3.6 (the hub is out of the build; the deck plugs
straight into the brain's Type-A host socket), §4 (the
power scheme), and §7 (the app as programmer-only) now
describe the locked architecture throughout; this section
sized only the bay and the cable path and changed no
electrical specification.

**Cable path (mirrored body).** The deck's USB-C is on its
rear edge (§11A.2). Service order is unchanged — deck
partway out, plug the lead in, slide it home, slack
folding into the cable well at the rear of the channel.
From the well, the lead runs rearward and down inside the
channel half's rear cavity, below the channel floor,
through the **wire channel in the shared wall** (superseded by §11A.7: the lead now crosses through the open center of the shared wall, dressed along its bottom brim), and into
the wing half's bay, where it plugs into the brain's USB
host port. The lead never crosses the slide path, never
takes the deck's weight, and never holds it in (§11A.2's
rules stand). With the deck brain-hosted, the §3.6 hub is
gone from the build entirely; its one-cable-to-the-PC role
is replaced by nothing — the only PC connection left is
the brain's Type-C console port on the rear face, for
programming and recovery (§3.6).

**Print pieces, recomputed for the narrowed, mirrored
body** (same 180 mm A1 mini plate constraint as §11A.5):

| Piece | Bounding box ≈ (W × D × H, mm) | Plate footprint |
|---|---|---|
| Top shell — wing section | 124 × 100 × 85 | ≈124 × 100 |
| Top shell — channel section | 140 × 92 × 60 | ≈140 × 92 |
| Base shell — wing half | 124 × 112 × 20 | ≈124 × 112 |
| Base shell — channel half | 142 × 112 × 20 | **≈142 × 112 — largest piece** |

**Largest piece footprint: ≈142 × 112 mm** (base shell,
channel half); the largest single dimension anywhere is
now 142 mm (the narrowed wing pieces are ≈124). Every
piece fits the 180 mm plate with ~38 mm or more to spare
on its longest axis and no piece needs the 220 plate;
§11A.5's flagging rule for any future piece past 180
stands. Bounding boxes remain provisional planning
envelopes, fixed at CAD time from the measured deck
(§11A.2) and the protractor-checked slope (§11A.3).
PANEL-LAYOUT.md and `panel-layout.svg` have been redrawn
to the narrowed wing with the module in portrait (still a
measurement reference per §11A's preamble, not a part).

### 11A.7 Amendment (2026-12-15) — Vaughn's wedge case profile; the shared wall mostly open

Two more of Vaughn's directions, later the same day.

**First: the case's side profile is the plain solid wedge
silhouette of his second photo** — a solid wedge, no cutout
— scaled to his surface measurements from his v4 layout
(each case 150 mm wide, overall height ≈114 mm, deck
space 140 mm, faceplate 135 mm). His first photo — the
deck on its own triangular stand, in profile — is the
measurement cross-check. His sentence trailed off at
"accommodate the"; this section proceeds on the reading
**accommodate the deck and the electronics inside**, and
states that assumption here.

**Second: where the two cases attach, the shared wall is
mostly open.** An inner brim (flange) of about 1 inch
(25.4 mm) runs around the inside of the joint; the bolts
attach through that brim; everything inside the brim is
one large open passage between the two cases. Bolt-and-nut
access is from inside the unit — through the macro
controller's cavity on the left (the slide channel, deck
removed) and through the electronics void on the right.
**This supersedes §11A.6's ~40 × 15 mm wire channel and
its insert-lug bolt spec** (both marked superseded in
place); the deck's USB cable now passes through the open
center. Case widths follow his v4 layout — 150 mm per
case, ≈300 mm joined — superseding §11A.6's ≈258 mm
overall width; the profile below is per case.

**Revision (2026-12-15, 17:49 EST) — floor extended
back ≈1 in, slope steepened to 53°, front face held.
This revision supersedes the 41° / 114 × ≈158 profile
specified in the rest of this section; that material is
kept below as history.**

Vaughn's direction, three parts: (1) extend the floor
back by about 1 inch (≈25.4 mm), to give the electrics
more space; (2) increase the slope by 12° — 41° →
**53° from horizontal**; (3) **the front surface
dimensions must be maintained.**

**The constraint reading (primary, implemented).** The
front surface is the sloped face — 150 mm wide ×
≈171 mm long, the face the deck's channel and the
controller case's faceplate mount on. Holding its
length at ≈171 mm while steepening to 53°: the face's
rise grows to 171 × sin 53° ≈ **136.6 mm** and its run
shrinks to 171 × cos 53° ≈ **102.9 mm**. The floor
extension adds ≈25.4 mm of floor at the back, behind
the electronics bay. Honest results: **overall height
≈138 mm** (was 114) and **overall depth ≈140 mm** (was
≈158 — the toe pulls in ≈25 mm as the run shrinks
while the back gains 25.4 mm; net −18 mm). The case is
taller, and its floor is longer at the back; it is not
deeper overall.

**The rejected reading (kept so Vaughn can flip it).**
If "front surface dimensions" meant the front-VIEW
outline — 150 mm wide × 114 mm tall held — the slope
at 53° would run 114 / sin 53° ≈ 143 mm long: the face
itself would lose ≈28 mm of length, and the deck's
channel and the faceplate would mount on a smaller
face. That changes the front surface, which the
constraint as read forbids; not implemented. One word
from Vaughn flips the profile to this reading — the
shape and the fit logic carry over.

**Revision (2026-12-15, ~18:05 EST) — the profile is
a TRIANGLE: straight slope, straight back, flat
floor. This revision supersedes the curved back
everywhere it appears below.**

Vaughn's correction, on seeing the case renders: the
case is "basically a triangle shape. The front, the
top part where the control surface is, would be
rectangle. Only the side profile would you see it as
a triangle." And on the electronics-case render: with
a curved top, the front cover would never fit the
opening — there would be a massive hole at the top.
The photo-measured curved back and rounded apex
(measured and kept below as history) are
**superseded by his stated intent**: in side profile
the case is a clean triangle — one straight sloped
face at 53°, one straight back, one flat floor (the
17:49 revision's ≈25.4 mm floor extension at the back
stands). No curve wraps over the top, so nothing about
the face is curved: **the sloped face is a flat
rectangular panel, 150 mm wide × ≈171 mm along the
slope, and the faceplate is that rectangle**, sealing
flat against the case's flat screw-down flange around
a matching rectangular opening (the flange note
below).

**Case profile spec (triangle revision).** Per case;
both cases share this profile. Origin at the
bottom-back corner (the 17:49 floor extension stands —
the corner sits ≈25.4 mm behind the original 41°
profile's corner). Verified by direct computation:
a 171 mm face at 53° gives rise 171 × sin 53°
≈ 136.6 mm and run 171 × cos 53° ≈ 102.9 mm; with
the apex set at (37, 137) the face measures ≈171 mm
at ≈53° and the back runs ≈142 mm, leaning ≈15°
from vertical.

| Point | (x, y) mm | Note |
|---|---|---|
| Bottom-back corner | (0, 0) | the floor's back end; small blend r ≈ 6 at CAD |
| Back, mid-height | (15, 57) | on the straight back line |
| Back, upper | (28, 103) | on the straight back line |
| Apex | (37, 137) | the triangle's top corner; small rounding r ≈ 3–4 at CAD; overall height ≈138 over it |
| Slope, one-third | (71, 91) | on the 53° slope line |
| Slope, two-thirds | (106, 46) | on the 53° slope line |
| Toe | (140, 0) | r ≈ 3 |

- Slope: straight at **53°**; slope face **≈171 mm
  long — held** (unchanged from the 17:49 revision).
- Back: **one straight line** from the apex to the
  bottom-back corner, ≈142 mm long, leaning ≈15°
  from vertical. No shoulder, no curve, no top flat.
- Floor: flat, ≈140 mm, the 17:49 extension included.
- Overall per case: **≈138 tall × ≈140 deep × 150
  wide**; ≈300 mm wide joined — unchanged overall.

**What the triangle changes:**

- **Shared-wall opening — recomputed.** The 1-inch
  brim now follows the triangle's perimeter (floor,
  straight back, slope); the 6 × M3 bolts and 3 × Ø6
  dowels stand in the same pattern (positions fixed
  at CAD). Insetting the triangle 25.4 mm
  perpendicular on all three sides, the clear opening
  is the inner triangle: **≈56 mm front-to-back at
  its base × ≈80 mm to its top corner (≈(48, 80))**,
  clear area ≈**1,500 mm²** (was ≈2,200 mm² under
  the curved back; still ≈2.5× the old wire channel's
  600 mm²). The passage is smaller because the
  straight back stands where the curve bulged away;
  the deck's USB lead and the bolt-and-nut access
  still pass through it — the Phase 1 fit work
  confirms hands and plugs, as before.
- **Deck fit — the back corner gets tight; the seat
  moves.** The deck's back-top corner stood ≈8 mm
  inside the curved back. Against the straight back,
  the old 20 mm mouth margin leaves only ≈**2 mm** —
  too tight to print against. The seating rule
  therefore moves: **top-rear corner ≈28 mm
  down-slope from the apex**, restoring ≈**8–9 mm**
  of corner clearance. The rest carries over: room
  under the deck is ample (the slab's inner front
  corner rides ≈39 mm above the floor against the
  26 mm the slab and channel floor need), the dials
  still protrude ≈17 mm outward into open air, and
  the cable well is now the wedge between the deck's
  rear end and the straight back, widening downward
  to the floor — the lead drops through it as before.
  The fit-test piece is still cut at 53°; the
  protractor and calipers gates stand.
- **Electronics bay — the slanted back trims the
  rear-top corner.** At floor level nothing changes:
  the board keeps its placement and its ≈8 mm rear
  margin at the floor. But the straight back leans
  ≈15°, so it crosses the bay's rear-edge line (8 mm
  off the back corner) at ≈30 mm of height: the
  stack's tall parts near the rear edge must stay
  below that line, or forward of it. On the real
  board the tall parts (header plugs, the PoE
  transformer block) sit mid-board and toward the
  header edge, not at the rear edge — the Phase 1
  board-in-case check confirms against the real
  board, and the ≈44 mm clear over the stack under
  the (unchanged) slope stands.
- **Faceplate flange — a flat ring around a
  rectangle.** The controller case's opening is a
  rectangle in the flat sloped face; the printed
  screw-down flange is flat and rings that rectangle;
  the removed faceplate is the same rectangle and
  seals against it edge for edge — no gap at the top,
  which is exactly the failure the curved renders
  showed.
- **Vents and fan land — unchanged.** The chimney
  spec stands; the high exhaust rows now sit on the
  upper part of the straight back face (one flat
  slanted face, ≈142 mm long). The empty 40 × 40 fan
  land stays on the inside of the back wall's lower
  run, where the 17:49 revision placed it.
- **Print pieces — unchanged.** Top shell face-down
  150 × ≈171 on the AD5M; base shell 150 × ≈140 on
  either printer; no dimension over 180 mm. The
  triangle is, if anything, the easier print: every
  face is flat.

**Case profile spec (53° revision).** Per case; both
cases share this profile. Origin at the bottom-back
corner — the corner itself moved ≈25.4 mm back with
the floor, and the coordinates below are from the new
corner. The back curve keeps its measured character
(near-vertical lower half, convex shoulder, rounded
apex), translated back with the floor and extended
along its ≈25° lean to meet the new apex. The drawing
(`case-profile.svg` / `.png`) is redrawn to this
profile. **[Superseded by the triangle revision
above: the back is one straight line from apex to
floor. The triangle spec replaces this table's
back and apex rows, the deck's back-corner
clearance, and the shared-wall opening figures;
the rest of this spec stands.]**

| Point | (x, y) mm | Note |
|---|---|---|
| Bottom-back corner | (0, 0) | blend r ≈ 6; ≈25.4 mm behind the superseded profile's corner |
| Back, mid-height | (3, 57) | measured curve, unchanged |
| Back shoulder | (11, 86) | interpolated on the measured curve |
| Back shoulder, upper | (21, 103) | interpolated on the measured curve |
| Back, extended | (29, 120) | the curve extended along its ≈25° lean |
| Apex | (37, 137) | rounded r ≈ 4; overall height ≈138 over the rounding |
| Slope, one-third | (71, 91) | on the 53° slope line |
| Slope, two-thirds | (105, 46) | on the 53° slope line |
| Toe | (140, 0) | r ≈ 3 |

- Slope: straight at **53°**; slope face **≈171 mm
  long — held** from the superseded profile.
- Overall per case: **≈138 tall × ≈140 deep × 150
  wide**; ≈300 mm wide joined.
- **§11A.3's bracket-matching premise is overridden
  by this direction:** the channel floor is 53°
  because Vaughn set it, not because it matches the
  deck's bracket (≈41.7°). The fit-test piece is now
  cut at **53°**; the protractor gate still runs, but
  it verifies the print against 53°.

**What the electrics gain (controller case).** The
floor the electrics bolt to extends the full ≈25.4 mm
further back, so the ESP32-P4-WIFI6 board's mounting
zone (68 × 55 mm; §11A.6's bay envelope ≈85 × 65 × 40,
unchanged in size) shifts back by the whole inch: the
board's rear edge keeps its ≈8 mm margin from the back
curve, and at the board's front edge the slope now
stands ≈**84 mm** above the floor (was ≈73), leaving
≈**44 mm clear over a 40 mm stack** (was ≈32). Stated
honestly: the floor run with ≥45 mm of headroom
measures ≈104 mm, about the same as the superseded
profile's ≈105 — the gain is rear room and headroom
where the bay lives, not total depth (which fell
≈18 mm, above).

**Deck fit, re-checked at 53°.** Same seating rule
(top-rear corner 20 mm down-slope from the apex; slab
78 mm along the slope × 22 mm thick; dials ≈17 mm
proud):

- Perpendicular room under the slope at the deck's
  front (lower) edge: ≈**35 mm** against 26 mm needed
  (22 slab + ≈4 channel floor) — **fits, ≈9 mm spare**
  (was ≈10).
- The deck's back-top corner sits ≈**8 mm** inside
  the back curve (was ≈10), so the rear channel mouth
  still opens through the shoulder behind it, and the
  cable well below the deck's rear edge is taller
  than before. **Fits.**
- The dials still protrude ≈17 mm **outward** through
  the mouth into open air; protrusion costs no
  interior room, unchanged.
- **Consequence, stated:** the deck's face now sits
  at 53°, ≈11° steeper — more upright — than the
  ≈41.7° its own bracket gives it. That is the
  directed trade for the taller case; the Phase 1
  cardboard mock-up is where Vaughn judges the angle
  in the hands.
- The calipers gates stand unchanged (deck width
  129 vs 131, thickness, dial protrusion, rear USB-C
  position).

**Faceplate and controls — unchanged.** The front
face kept its dimensions, so the faceplate (135 mm
per his layout), the PANEL-LAYOUT positions, and
§11A.4's mounting carry over without change; the
boards behind the faceplate gain the headroom above.

**Shared wall — brim, opening, joinery re-checked.**
The 1-inch (25.4 mm) brim, the 6 × M3 through-bolts,
and the 3 × Ø6 dowels stand, in the same layout
pattern (positions shift with the profile; fixed at
CAD). The clear opening, recomputed by the same
25.4 mm inset: ≈**62 mm front-to-back at its base ×
≈66 mm tall at the back edge** (was ≈65 × ≈51), its
top corner at ≈(39, 91), clear area ≈**2,200 mm²**
(was ≈1,800) — the taller back gives the passage
more height, and the merged apex band still takes
the apex bolt. The vent spec below stands unchanged
(≥2,000 mm², chimney layout); the taller back face
gives the high exhaust rows more room. The **fan
land relocates with the floor**: it now sits on the
inside of the back wall's lower run in the extended
rear section, behind the board's rearmost placement,
still aimed across the board and still shipping
empty; if the board is bolted at its rearmost, the
land rides the back wall above the board's rear
edge — final spot at CAD, constraints as below.

**Print pieces, recomputed for the 53° profile** (per
case; top shell + base shell, the center split being
the case joint itself):

| Piece | Plate footprint ≈ | Fit |
|---|---|---|
| Top shell (face-down) | 150 wide × ≈171 (slope length, held) | AD5M (220) comfortable; A1 mini (180) ~4 mm/side — no brim room; print top shells on the AD5M |
| Base shell | 150 × ≈140 | both printers — A1 mini margin now ~20 mm/side (was ~11) |

Print-orientation Z heights stay inside both
printers: the top shell face-down stands ≈140 mm
(the profile depth), the base shell is the shallow
bottom closure, and no dimension anywhere exceeds
180 mm — the A1 mini's plate and Z limits both hold;
only the top shell's plate margin still argues for
the AD5M.

**What was measured, and how.** Both of Vaughn's photos
were measured by visual grounding — points located on the
silhouette edges and lines, converted with each image's
real pixel dimensions (both ≈1038 × 778) so angles are
aspect-corrected, and checked for collinearity and against
each photo's own base line. Photo measurement carries
±2–3° and ±1–2 mm of honest error; nothing here replaces
the calipers and protractor gates already in §11A.2–3.

**History note (2026-12-15, ~18:05): the curved-back
reading of Image 2 below is superseded by Vaughn's
stated intent — the case profile is a triangle (the
triangle revision at the head of this section). The
curve belonged to the photographed object; the
measurements below stand as photo readings, not as
the case spec.**

*Image 2 — the wedge Vaughn wants for the case:*

- **Slope: one straight line at 41.2° from horizontal.**
  Three located points on the edge (top, one-third,
  two-thirds) are collinear within a pixel — no curve, no
  second segment.
- **Bottom: flat**, level in the photo (−0.3°).
- **Back: not vertical, and not straight — a convex
  curve.** The lower half runs within ~3° of vertical; the
  upper half leans ~25° from vertical into a rounded apex.
  There is no top flat. At mid-height the back sits ~10%
  of the height behind the straight apex-to-base chord.
- **Toe: pointed**, with a small rounding (r ≈ 0.02 of
  height).
- **Height : depth = 1 : 1.385.**
- Normalized profile (unit = height; origin at the
  bottom-back corner; x toward the toe, y up): bottom-back
  (0, 0); back at mid-height (0.026, 0.50); apex
  (0.259, 0.99); slope at one-third (0.630, 0.669); slope
  at two-thirds (1.008, 0.338); toe (1.385, 0.007).
  Corner rounding, as fractions of height: apex r ≈ 0.03,
  bottom-back blend r ≈ 0.05, toe r ≈ 0.02.

*Image 1 — the deck on its own stand:*

- **Face slope: 41.6° raw, 41.8° measured against the
  stand's own base line** in the same photo. (Research/L
  read 38.7–38.8° off a different, square
  manufacturer-family photo; see the angle note below.)
- **Large dial protrusion: ≈17 mm proud of the face
  plane** — the cap corner's perpendicular distance from
  the face line, at the photo's scale (assembled height
  68.4 mm); ≈0.25 × the assembled height. Honest photo
  range 15–19 mm. Dial stations along the face: large
  dial centered ≈40% of the face run from the top, small
  dial ≈67%.
- **Total side-profile footprint: height : depth =
  1 : 1.26 in the photo**; the published assembled
  dimensions (68.4 × 80.2 mm) give 1 : 1.17. The photo
  reads ~7% deep (mild perspective); the published
  numbers govern the deck itself.

**The angle: 41° was the design target — it superseded
§11A.3's ≈38° provisional, and is itself superseded
by the 17:49 revision above (53°).** Vaughn's two photos,
measured independently, agree: the wedge he chose for the
case reads 41.2°, and the deck's face in his own deck
photo reads 41.6–41.8°. The wedge is a stand-profile
shape, so its slope and the deck's face land on the same
number: in a 41° channel the deck's face sits flush with
the case slope, no step at the mouth. Research/L's 38.7°
stands as the low reading; the honest range across all
photos is now ≈39–42°. **The protractor gate stands
unchanged** (§11A.3, as amended): the fit-test piece is
cut at 41°, and if the real deck measures at the low end,
the channel floor is re-cut at the measured angle. Note
the deck is a rigid slab — it takes the channel's angle;
the check is about the viewing angle, not a mechanical
fit, so nothing about the fit checks below depends on
which end of the range the protractor lands on.

**The "≈20% larger" reading (assumption, stated).**
Vaughn: the case takes the pictured wedge's profile,
"only about 20 percent larger (matching the surface
measurements from before)." Taken as: **the shape comes
from the wedge photo; the size is anchored to his surface
measurements** (150 mm case width, ≈114 mm overall
height) — his parenthetical names the measurements as the
anchor. So the case is *not* 20% larger than the deck
assembly: against the deck on its stand (68.4 tall ×
80.2 deep), the case at 114 × ≈158 is ≈67% taller and
≈97% deeper, because the solid wedge is proportionally
much deeper than the deck's open triangular stand
(1.385 vs 1.17 depth-to-height). The alternative reading
— +20% on the deck's own profile — would give ≈82 tall ×
≈114 deep at the wedge's ratio, strikingly close to
§11A.6's earlier ≈112 mm depth estimate; but his layout's
own height marks (114 outer) support the 114 anchor, and
the 114 anchor is also the one that leaves room for the
rear channel mouth and cable well (at ≈82 tall the deck
seats with only a few millimetres to spare under the
apex). The profile drawing scales straight down if he
rules otherwise; the shape and the fit logic are
unchanged. **Flagged for his word.**

**Case profile spec (at the 114 mm anchor) —
superseded by the 17:49 revision above; kept as
history.** Per case;
both cases share this profile. Origin at the
bottom-back corner of the profile; x toward the toe,
y up. The drawing is `case-profile.svg` /
`case-profile.png` in the project folder (Library copy:
`PTZ-Deck-Touch-case-profile.png`), 1 unit = 1 mm.

| Point | (x, y) mm | Note |
|---|---|---|
| Bottom-back corner | (0, 0) | blend r ≈ 6 into the back curve |
| Back, mid-height | (3, 57) | measured; back within ~3° of vertical below this |
| Back shoulder | (11, 86) | interpolated on the measured curve |
| Back shoulder, upper | (21, 103) | interpolated on the measured curve |
| Apex | (30, 113) | rounded r ≈ 4; overall height 114 over the rounding |
| Slope, one-third | (72, 76) | measured on the slope line |
| Slope, two-thirds | (115, 39) | measured on the slope line |
| Toe | (158, 0) | r ≈ 3 |

- Slope: straight at 41° (measured 41.2°); slope face
  ≈171 mm long.
- Overall per case: **114 tall × ≈158 deep × 150 wide**;
  ≈300 mm wide joined.
- **CONFLICT, flagged:** the derived depth ≈158 mm
  replaces §11A.6's ≈112 mm planning estimate (+46 mm).
  The §11A.6 print-piece table is superseded in part —
  recomputed pieces below.

**Print pieces, recomputed for the wedge profile**
(per case; top shell + base shell, the center split
now being the case joint itself) — **superseded by
the 17:49 revision's table above:**

| Piece | Plate footprint ≈ | Fit |
|---|---|---|
| Top shell (face-down) | 150 wide × ≈171 (slope length) | AD5M (220) comfortable; A1 mini (180) fits the long axis with only ~4 mm/side — no brim room; print top shells on the AD5M |
| Base shell | 150 × 158 | both printers (11 mm/side on the A1 mini) |

**Interior fit checks (at the 114 anchor) —
superseded by the 17:49 revision's re-checks above.**

- **Deck case — the deck in its channel, without its own
  stand** (§11A.2's standing approach: the case provides
  the angle; the bracket stays in the deck's box). Deck
  face on the 41° slope, top-rear corner 20 mm down-slope
  from the apex (mouth margin in the shoulder); slab
  78 mm along the slope × 22 mm thick. Perpendicular
  room under the slope at the deck's front (lower) edge:
  ≈36 mm against 26 mm needed (22 slab + ≈4 channel
  floor) — **fits, ≈10 mm spare.** The deck's back-top
  corner sits ≈10 mm inside the back shoulder, so the
  rear channel mouth (§11A.2) opens through the shoulder
  behind it. The dials protrude ≈17 mm **outward**
  through the channel mouth into open air — exactly as
  they stand proud on the deck's own bracket; nothing in
  the case covers them, and protrusion costs no interior
  room. **Verdict: FITS.**
- **Controller case — faceplate + brain stack.** The
  faceplate lies on the same slope (135 mm per his
  layout); behind it, the ESP32-P4-WIFI6 board
  floor-bolted in the electronics void (§11A.6's bay:
  68 × 55 mm, stack ≈33–40 mm with header plugs), placed
  in the rear two-thirds of the case (front-back
  x ≈ 8–76 mm in profile coordinates): the slope surface
  stands ≈72 mm above the floor at the board's front
  corner, leaving ≈32 mm clear over a 40 mm stack.
  **Verdict: FITS.** The wedge's thin toe third
  (x ≳ 120 mm) holds nothing but the cable pass.
- **Still needs the real deck's calipers before the
  channel is cut** (unchanged gates, collected):
  the deck's width (the 129 vs 131 mm conflict in
  §11A.2 stands), its thickness and dial protrusion
  (photo says 22 / ≈17 mm), the rear USB-C port's exact
  position, and the protractor check on the face angle
  (target now 41°).

**The shared wall, mostly open (Vaughn's direction;
supersedes §11A.6's wire channel and insert-lug bolts).**

- **Construction.** Where the two cases meet, each half
  ends in an **inner brim**: a flange band ≈25.4 mm
  (1 in) wide that follows the inside perimeter of the
  wedge profile — along the bottom, up the back,
  and under the slope. (The back is the triangle
  revision's straight back; this text originally read
  "up the back curve.") The two brims meet face to face at
  the joint. Everything inside the brim is open: one
  wedge-shaped passage connects the deck case's channel
  cavity and the controller case's electronics void. The
  brim is the wall's own material — solid band, open
  middle — not a protruding flange, so the deck's side
  clearances in its channel are unchanged.
- **Clear opening** (computed from the profile above,
  inset 25.4 mm on all sides): **≈65 mm front-to-back at
  its base × ≈51 mm tall at the back edge**, wedge-shaped,
  its top corner at ≈(33, 76) in profile coordinates.
  **Recomputed by the 17:49 revision above: ≈62 × ≈66,
  top corner ≈(39, 91), area ≈2,200 mm². Recomputed
  again by the triangle revision above: ≈56 × ≈80,
  top corner ≈(48, 80), area ≈1,500 mm².**
  Near the apex the wedge is thinner than two brims, so
  the back and slope brims merge into one solid band —
  that band takes the apex bolt (below). Clear area
  ≈1,800 mm², about 3× the old wire channel's 600 mm².
  PROVISIONAL: the exact outline is fixed at CAD time
  from the final profile. The opening is drawn (dotted)
  on `case-profile.svg` / `.png`.
- **Joinery, reconciled into the brim** (§11A.6's
  dowels-register / bolts-clamp principle stands; the
  hardware and placement are new; all sizes PROVISIONAL,
  fixed at CAD):
  - **Bolts: 6 × M3 through-bolts** with washers and
    nuts — not insert lugs, because both sides of every
    bolt are reachable from inside (access below). Two
    in the bottom brim (front-back thirds — superseded
    by the port-access block below: the bottom pair moves
    outboard of the lowered brim span), two in the
    slope brim (thirds along the slope), one in the back
    brim at mid-height, one in the merged apex band.
    Convention: heads on the controller-case side, nuts
    on the deck-case side.
  - **Dowels: 3 × Ø6 printed pins** (Ø6.5 holes),
    interleaved between the bolts — bottom brim center
    (superseded by the port-access block below: that
    dowel moves to the back brim, below its bolt),
    slope brim center, back brim above its bolt. The
    triangle still kills rotation; the halves register on
    the dowels before any bolt is asked to clamp.
  - A 25.4 mm band carries an M3 hole (Ø3.4) or a Ø6.5
    dowel hole with ≥8 mm of land on each side — both
    fit the brim with room. At CAD time, keep the deck
    channel's floor and groove terminations clear of the
    bolt and dowel positions in the slope brim.
  - §11A.6's layout rule stands untouched: no board,
    boss, or rib straddles the seam, and the slide path
    (floor, grooves, stop, detent) lives wholly in the
    deck case.
- **Cable pass.** The deck's USB lead crosses through
  the open center — no dedicated channel. Dress it along
  the bottom brim — its lowered span, per the
  port-access block below — so it stays clear of the
  deck's slide path and leaves the passage usable; §11A.6's cable-path
  paragraph is amended in place (its service order —
  deck partway out, plug the lead in, slide it home,
  slack in the cable well — stands).
- **Assembly and service (bolt-and-nut access from
  inside, per Vaughn).**
  1. Joining: no cables need routing first — the opening
     is large enough to dress them after. Stand the
     controller case; offer the deck case up; the three
     dowels register the halves.
  2. Reach the nuts through the deck case's channel with
     the **deck slid out** (the channel cavity is the
     left access), and the bolt heads through the
     controller case's electronics void (faceplate
     removed / base opened — the right access). Fit all
     six bolts loosely, then snug them in a star pattern,
     checking the face seam as you go.
  3. Service is the reverse: deck slides out first
     (opens the left access), faceplate comes off (opens
     the right void), center bolts out, halves part. The
     boards stay mounted — screen and joystick module on
     the faceplate, brain on the floor — throughout, and
     nothing about the joint touches the slide path, so
     the deck slides freely with the unit assembled.
- **Faceplate screw-down flange (Vaughn, 2026-12-15
  18:01).** The controller case's front opening is NOT
  a clean empty hole. The case print carries a printed
  screw-down flange just inside the opening: a lip/flange
  ring with boss material and heat-set insert seats at
  the corners and edges, exactly where the faceplate's
  bolts land. The faceplate screws down INTO this
  flange; the flange and its bosses are part of the case
  print, not part of the plate. With the plate removed,
  the opening shows this flange ring and its screw
  points around the open interior. Under the triangle
  revision (~18:05) the opening is a plain rectangle
  in the flat sloped face, the flange ring is flat,
  and the faceplate is that same rectangle — plate
  and opening match edge for edge, with no gap at
  the top.
- **What the open wall changes elsewhere.** The two
  cavities share air: the channel's rear-mouth air path
  (§11A.2) and the electronics void breathe together, and
  the vent spec below moves that air through both cases.
  Each base shell carries its own share of the bottom
  brim, and the base shells still split on the joint
  plane (§11A.5's rule).

- **Cooling — passive vents, chimney layout (Vaughn's
  direction, 2026-12-15, following Quill's advice). No
  fan in the build.** The interior draws ≈5 W (§4.2);
  the vents below are the whole cooling system in the
  shipping configuration.
  - **Placement — a chimney, not holes at random.**
    INTAKE low: rows of slots along the bottom of both
    outer side (end) walls and/or along the underside
    edge of the base. EXHAUST high: rows of slots high
    on the back face (the tall face of the wedge
    profile) and in the upper part of the outer side
    walls. Air enters low, rises across the ESP32-P4
    board and the deck's rear, and leaves high. **No
    mid-height-only vents** — a vent that is neither low
    intake nor high exhaust short-circuits the chimney,
    slipping air in and out at one level without sweeping
    the boards. The shared-wall side of each case gets no
    vents (it is internal and mostly open anyway, above).
  - **Open area — generous, a stated target.** Long slot
    rows, not pinholes: **≥2,000 mm² total open vent
    area, split roughly evenly — ≥1,000 mm² intake (low)
    and ≥1,000 mm² exhaust (high).** Reference geometry:
    a 3.5 × 25 mm slot is ≈85 mm², so each zone is about
    a dozen such slots (e.g., two rows of six per case
    side, mirrored on the back for exhaust). PROVISIONAL:
    exact slot size, count, and row layout are fixed at
    CAD; the open-area target is the requirement, the
    slot geometry is how it is met.
  - **Exclusions (standing rules, unchanged).** No vents
    in either sloped face (the deck channel's face or the
    faceplate's face), none in the slide path, and none
    through the shared wall's brim band — the joint's
    structure is not perforated. Side-wall slots keep
    clear of the faceplate bolts and the center-joint
    bolt/dowel positions.
  - **Fan provision — in the print only.** Inside the
    controller case, near the rear wall, the print
    carries a **flat 40 × 40 mm mounting land with the
    standard 40 mm fan screw-hole pattern (32 × 32 mm
    hole spacing; hole size fixed at CAD for the chosen
    screws)**, aimed across the ESP board toward the
    exhaust slots. **It ships empty**: no fan, no fan
    wiring, no firmware fan support in the standard
    build. It exists so that if the Phase 3 thermal check
    (§12, as amended below) ever says the passive vents
    are not enough, a 40 mm fan bolts in without
    reprinting the case. Placement constraints: clear of
    the §11A.6 electronics-bay envelope and the board
    stack, clear of the brim band and the open passage,
    and not blocking the low-to-high airflow path.
  - **Thermal gate.** The Phase 3 mock meeting (§12)
    runs with the vents as the shipping configuration —
    no fan fitted — and ends with an internal-temperature
    check: the firmware reads the ESP32-P4's internal
    temperature sensor and the number is recorded in the
    build notes. That sensor reads the chip die, not the
    case air; the gate is that the mock meeting completes
    with the readout comfortably below the chip's rated
    maximum. If the number ever comes back ugly, the
    remedy is the fan land above — a bolt-in, not a
    reprint.

**Port access — every port inside the unit, the board's
port edge facing the shared wall (Vaughn's direction,
2026-12-15 18:04).** Vaughn's scheme: the board's USB
and Ethernet ports sit in the same area of the board,
so mount the board with that port edge facing the macro
controller case; the ports stay inside the joined unit;
cables enter through an opening in the back of the deck
case, cross the shared opening, and plug in with the
deck slid out — and if the brim around the opening
needs lowering to give the plugs clearance, lower it.
Nothing plugs into this unit from outside. This block
fixes the board's orientation, the plug clearances,
the brim lowering, and the rear opening for the
two-case body. It supersedes §3.6's and §11's rear-face
port arrangement (rear RJ45, panel-mount Type-C, rear
microSD) for this body — both carry pointers here — and
§11A.6's bay note that the Ethernet lead leaves for a
rear port. It also moves every other rear-face fitting
the earlier sections describe for this body inside:
§6.4's stand terminal block and serial socket (the
block now sits inside the controller case beside the
relay module, and the stand's wires reach it through
the shared opening) and §11A.6's rear-face Type-C. All figures are computed against the
triangle profile above (straight 53° slope, straight
back leaning ≈15° off vertical, floor ≈140 with its
≈25.4 extension); where a figure differs from the
curved-back numbers earlier in this section, the
change is stated.

- **Orientation — port edge LEFT.** The board lies
  flat on the controller case's floor bosses with its
  68 mm axis running left–right. The connector edge —
  RJ45, USB-A host socket, microSD slot, and the USB-C
  console port, all on the one edge (§3.2) — faces
  LEFT, toward the shared wall and the deck case. The
  2×20 header edge faces RIGHT, toward the controller
  case's outer wall. The MIPI FPC edge faces the toe;
  both FPC connectors are unused in this build. All
  cabling converges at the shared opening: the deck's
  USB lead, the Ethernet cable, the power lead, and
  the stand lead when fitted all cross there, and the
  microSD slot rides the same edge, so card swaps use
  the same deck-out access as the ports.
- **Position in the bay.** The port face stands
  ≈64 mm from the shared wall's inner face — the
  header edge sits ≈12 mm off the right inner wall
  (elbow room for the harness rising off the header
  plugs), the board takes 68, and the rest is plug
  working space. Front-to-back, the board's rear edge
  sits at x ≈32 and its front edge at x ≈87: the
  board moved forward off the back wall, because the
  port row must face the opening (next bullet), not
  because the back demands it. The rear margin is
  ≈32 mm at the floor and ≈21 mm at the 30 mm stack
  top — the straight back's lean, which cost ≈7 mm of
  margin at stack height against the curved back's
  ≈8 mm placement, is more than repaid. The ≈32 mm
  strip of extended floor behind the board is the
  service strip: the power lead's dress and the C6
  antenna keepout live there, clear of the PoE
  section. The §11A.6 bay envelope (≈85 × 65 × 40)
  still contains board and stack; the fan land rides
  the slanted back wall above the board's rear edge,
  as the 17:49 note allowed — final spot at CAD.
- **The port row faces the opening.** At plug height
  (y ≈12–30, below) the clear opening spans
  x ≈30–99 at its base and x ≈32–93 at y = 20. The
  board's connectors spread along its edge at
  x ≈37–82 — every port faces open passage, none
  faces brim or back wall. This alignment, not the
  rear margin, is what fixes the board's front-to-back
  position.
- **What the header facing right means for the
  faceplate wiring.** Every signal harness — screen
  SPI, the joystick module's analog trio and KEY, the
  EC11 lines — lands on the header from above and
  rises along the right side of the void to the
  faceplate's rear. The joystick module sits on the
  faceplate beside the shared wall (PANEL-LAYOUT), so
  its harness crosses the void over the board, where
  the headroom over the stack is ≈60 mm — and still
  never enters the opening. **No harness crosses the
  shared opening; the opening is a pure cable pass.**
  The analog trio (X, Y, BTNS) keeps its separation
  from the relay and power runs (build guide §9.3).
- **Clearance check — plugs against the space.**
  Straight-line room from the port face to the shared
  wall's inner face: **≈64 mm**, with the opening and
  the whole deck-case cavity beyond it for the bend.
  Plug figures are the standard exposed lengths
  (plug body + boot or strain relief, measured from
  the socket face) for each connector family:
  - **RJ45 plug with boot: ≈40–45 mm exposed;**
    Cat5e/6 minimum bend radius ≈25 mm. The boot
    clears the wall plane with ≈20 mm to spare before
    any bend is forced, and the bend completes inside
    the deck case's floor cavity. **Passes** — and it
    is the tightest of the three, for the latch
    reason below.
  - **USB-A plug** (the deck lead's end; any bench
    lead likewise): **≈25–30 mm exposed. Passes**,
    ≈35 mm to spare.
  - **USB-C plug** (console; bench and service only):
    **≈18–22 mm exposed. Passes**, ≈40 mm to spare.
  - **No connector fails, and none needs a right-angle
    or special lead** — the shopping list gains no
    line from this check. One comfort recommendation,
    not a requirement: make the hall's Ethernet run a
    slim, short-boot patch lead. The boot is the
    stiffest thing in the crossing, and a short boot
    makes the latch easier to work. The shopping
    list's patch-cable line (W5) already covers it.
- **Hand access, deck out.** The plug band sits
  ≈12–30 mm off the floor (board on its bosses; RJ45
  centerline ≈17 mm; the USB-A socket is the tallest
  at ≈25 mm). At that height the opening spans
  ≈61 mm front-to-back and rises ≈50 mm above the
  band before the slope inset closes it: two fingers
  and a plug pass together, and a fingertip reaches
  the RJ45 latch from above. USB-A and USB-C are
  push-and-pull, no latch — easy. **The RJ45 is the
  pinch point**: latch plus stiff boot, workable
  through the opening, and the reason for the
  short-boot recommendation. The Phase 1 cardboard
  mock-up gains one check from this block: plug and
  unplug all three connectors through the opening, by
  hand, before the case is printed.
- **Deck seated — the cables coexist with the deck.**
  The dressed cable band tops out at ≈30 mm off the
  floor (the RJ45 boot is the tallest thing in it).
  The seated deck's underside is ≈56 mm off the floor
  at x = 65 and falls to its lowest point, ≈43 mm, at
  its front-lower corner (x ≈75). Tightest clearance
  ≈**13 mm**, at that corner, with the cables dressed
  flat along the floor as the procedure below
  specifies. The deck's own lead drops from its rear
  port into the cable well and joins the same low
  band; the well and the slide path are never
  entered. **Fits.**
- **The bottom brim, lowered for the plugs (Vaughn's
  allowance, applied).** The bottom brim's top edge
  drops from 25.4 mm to **12 mm** over the cable span
  — front-to-back x ≈33–89, the full width of the
  opening's base — with ramps back to full height at
  both ends. The plugs live at that height, so the
  cables cross at their natural line instead of
  climbing ≈13 mm over a full-height brim and bending
  down again — a climb the RJ45's ≈30 mm of stiff boot
  would not make gracefully. The lowered band is
  still brim — no vents through it, each base shell
  carries its own lowered share — and it carries **no
  holes**:
  - The **two bottom bolts move outboard** into the
    full-height segments — one toward the back
    (x ≈15), one toward the toe (x ≈105) — keeping
    the ≥8 mm of land a 25.4 band gives an M3 hole.
    This supersedes the joinery bullet's "front-back
    thirds" for the bottom pair; the slope pair, the
    back bolt, and the apex bolt stand as placed.
  - The **bottom dowel moves to the back brim**,
    below its bolt: a 12 mm band cannot carry a
    Ø6.5 hole with ≥8 mm of land (it needs 22.5 mm).
    The back brim then carries its bolt with a dowel
    above it and a dowel below it; with the slope
    brim's center dowel, the three dowels still form
    a triangle and still kill rotation. This
    supersedes "bottom brim center" in the joinery
    bullet.
- **Clear opening, recomputed with the lowering.**
  Against the triangle profile the unlowered opening
  was ≈56 mm at its base × ≈80 at its top corner,
  ≈1,500 mm² (the straight back had cost the curved
  profile's ≈2,200). With the sill lowered: base
  ≈**70 mm wide at the lowered level** (x ≈30–99 at
  y = 12), top corner still ≈(48, 80), tallest extent
  ≈**68 mm** measured from the lowered sill, clear
  area ≈**2,350 mm²** — the lowering gives back
  roughly what the straight back took. PROVISIONAL as
  before; the exact outline is fixed at CAD. The
  case-profile drawing gains a text callout for the
  rear opening below.
- **The deck case's rear cable opening (new).** One
  opening in the back of the LEFT (deck) case — the
  unit's only cable entry. **≈70 mm wide (left–right,
  centered on the case width) × ≈35 mm tall along the
  back face**, its lower edge ≈10 mm above the floor
  line, so its band (y ≈10–43) brackets the plug band
  (y ≈12–30): a cable fed through it runs almost
  straight — in through the back, across the deck
  case's floor cavity, through the shared opening, to
  the board. It passes, one cable at a time, an RJ45
  plug with boot (the largest thing that ever goes
  through it), a USB-A plug, a USB-C plug, and the
  power pair. CAD checks, noted here: keep its lower
  edge above the base shell's seam line, and clear of
  the Option 3 battery bay's rear edge in the deck
  case's base. A snap-in blanking cover or a brush
  grommet strip is an **option, not a requirement** —
  the opening sits behind the unit on the desk either
  way.
- **The connection procedure (the service order this
  scheme creates; build guide §9.4 follows it).**
  1. Slide the deck out of its channel. Set it aside.
  2. Feed the cables through the deck case's rear
     opening: the Ethernet cable; on the adapter
     scheme the power lead too (on PoE there is no
     power lead — the Ethernet cable is the power);
     and the stand lead, when one is fitted.
  3. Reach through the deck case and the shared
     opening. Plug the Ethernet plug into the board's
     RJ45. Plug the deck lead's USB-A end into the
     host socket; its USB-C end waits in the cable
     well.
  4. Dress the power lead along the floor, through
     the service strip behind the board, and land it
     at the 2-pin power connector beside the header
     (§4.2; build guide §6.3). The internal run is
     ≈250–300 mm; the extended rear floor is where
     it lives.
  5. Dress every cable flat along the floor, through
     the lowered brim span. Nothing rises into the
     slide path.
  6. Slide the deck partway in, plug its USB-C in,
     slide it home (§11A.6's order, unchanged).
  Programming and recovery use the same access: deck
  out, a plain USB-C data cable through the opening
  into the console port. No panel mount, no rear
  socket, nothing to unplug outside the unit.
- **Consequence noted, not redesigned here.** The
  external-deck window assumed a cable could reach
  the Type-A socket from the controller case's side.
  Under this orientation the socket faces away from
  that window, deep inside the unit; an external
  deck's cable now enters by the same rear opening
  and plugs in by the same deck-out procedure.
  Whether the window survives as a plain cable entry
  is Vaughn's call at CAD time.

## 12. Build sequence for this build

Each phase ends at a look, feel, or behavior judgment by Vaughn.

**Phase 0 — paper.** Confirm the S6 Mini's identity on arrival:
USB IDs, and run it under its vendor software once, so the
§7.1 capture work has a reference. Read the transformer label
of any stand the relay option would drive (§6.4). Confirm the
cradle's pin list against the brain (expected easy, §3.2).
Gate: the deck is identified, or the N4 Pro decision (QC1) is
revisited with facts.

**Phase 1 — bench and fit.** Brain on the bench: status screen
alive with the home screen, D-pad and buttons walking a dummy
menu, joystick read and calibrated. **THE GATE — the
deck-hosting spike:** EspUsbHost on the real P4 board driving
the real bought deck — enumerate it, read every key, knob,
and button, paint a test picture on a key, set its
brightness, and measure the deck's real current draw on the
host rail (§4.2). If the spike fails, the build stops here
and the architecture is revisited with facts — nothing is
printed around an unproven host link. Confirm the board's
PoE-derived 5 V rail holds under the real full load (brain +
screen + hosted deck, ≈5 W) — its output-current rating is
unpublished (§3.2). Measure
the deck; print the pocket fit-test; cardboard mock-up of the
top-face layout. Verify the battery power-path wiring with a
meter (no back-feed to the console-port side, §4.3) if the option is
fitted. Gate: the spike passes, the layout feels right in the hands, and the deck
pocket fits the real deck.

**Phase 2 — the brain drives the camera.** VISCA-over-IP from
the cradle: joystick drives the ADKIDO — diagonals, creep to
sweep, zoom on an assigned deck knob, center-gate, STOP rules, target switching
between two cameras from the menu. PTZOptics HTTP path for the
second driver. Menu v1 with Target, Page (display side),
Brightness (status screen), Camera/System status pages.
Gate: camera control from the cradle, PC off, feels like a
camera controller.

**Phase 3 — the whole station.** ATEM module with tally on the
status screen; stand control both ways (serial to Sam's stand;
relay stage bench-tested into a transformer-and-motor load
before it ever touches a hall stand); pages end-to-end (the app
programs pages, the scene keys and menu switch them, STOP-on-
switch proven); the app as programmer over USB and network;
firmware update path proven including a **deliberately bad
update** (rollback must catch it) and an SD golden-image
recovery; battery ride-through test (pull the cable mid-move:
nothing resets, nothing runs away); enclosure v1 printed with
rear ports and battery bay. Gate: a full mock meeting on the
bench, no PC involved at all — **ending with the §11A.7
thermal check: the mock meeting runs on the passive vents
alone (the shipping configuration, no fan fitted), the
firmware reads the ESP32-P4's internal temperature sensor at
the end, and the readout is recorded in the build notes.**

**Phase 4 — later, deliberately.** The deck picture work if
the chosen deck needed the §7.1 reverse-engineering path (it
can proceed in parallel from Phase 1 — it gates the deck's
pictures, not the cradle); menu-lock proposal if Vaughn adopts it; meeting
timer proposal; Wi-Fi-mode hardening (§4.1).

## 13. Risks specific to this build

1. **The S6 Mini's picture protocol.** Covered in §7.1 and §8:
   inputs are certain, pictures may cost reverse-engineering
   effort. The cradle's core (joystick, menu, status) does not
   depend on it.
2. **The bought deck is a consumer product.** It can be
   discontinued, revised silently, or arrive as a different
   revision. Mitigation: the cradle depends on it only as "6
   keys + knobs in a pocket"; a replacement deck costs a
   reprinted pocket and a new input-map check, not a redesign.
3. **One brain, one owner.** The cradle brain owns control,
   always; the app only programs it (§7). The old two-brains
   risk (app and cradle both able to drive the camera) is
   designed out — there is no handover to test, because the
   app never drives. What remains to test in Phase 3 is the
   boring version: a config push landing mid-meeting must
   not disturb a running station (the staged atomic swap,
   §7.3, exists for exactly this).
4. **Battery is a consumable.** A lithium pack in a warm case
   ages in years, not decades. The bay makes it a screwdriver
   swap, and the status screen's battery icon makes a weak
   pack visible before it matters. If QC3 goes the other way,
   the bay prints empty and the option stays open.
5. **The deck-host library is community code.** EspUsbHost
   is an open-source library, not an Espressif product; the
   whole standalone design stands on it. Mitigations: the
   Phase 1 spike proves it on our exact board + deck before
   anything is built around it (§12); the firmware pins the
   library version it was proven with; and the fallback if
   it ever becomes unmaintainable is the family's documented
   protocol re-implemented directly — work, not a redesign,
   because the protocol facts (§7.1) are already ours.

## 14. Open questions for Vaughn

Each is an either/or. Defaults in brackets are what the plan
assumes until answered.

- **QC1 — Which deck:** STREONOR S6 Mini at $49.99 [assumed],
  or VSDinside N4 Pro at ~$99.99 for the confirmed Mirabox
  protocol, 10 keys, and a touch bar? (§8)
- **QC2 — Variant:** ANSWERED (Vaughn's ruling, 2026-12-15):
  full standalone host architecture — the ESP hosts the deck
  and controls everything; the app is programmer-only (§2).
  No variant choice remains.
- **QP1 — Wi-Fi or not:** ANSWERED (Vaughn's pick,
  2026-12-15): the **ESP32-P4-WIFI6-POE-ETH** (SKU 32832)
  is the brain — Wi-Fi failover and the true untethered
  battery mode are in the design (§3.2, §4.1, §4.3). The
  base board is retired as a candidate; no board choice
  remains.
- **QC3 — Battery:** design the bay in and fit the battery on
  day one (~$35–45 option) [assumed], fit it later, or skip
  the battery entirely? (§4.3) (Ruled 2026-12-15: the battery
  must be an optional drop-in — module permanent, cell
  fittable later with no rewiring. Architecture settled the
  same day: wired power feeds the load directly and the
  18650 branch joins through a priority mux, §4.3. What
  remains open here is only day-one fit vs later fit.)
- **QC4 — Status screen:** SETTLED 2026-12-15 — the AITRIP
  2.0-inch TFT + EC11 board (§3.3), Vaughn's pick, subject to
  its Phase 1 driver verification. The earlier paper choice
  (2.4-inch at $14.95, or 2.8-inch at $29.95 for bigger text)
  survives as the documented fallback/alternate. (The LONELY
  BINARY prototyping kit in §3.3 contains both sizes, so the
  fallback size can still be settled by holding the real
  screens against the Phase 1 mockup.)
- **QC5 — Joystick side:** right side of the tray [assumed], or
  left (for a left-handed operator, or to sit beside a right-
  handed ATEM panel)?
- **QC6 — Relay stage:** include the relay option in the first
  build [not assumed — only a hall with a direct-wired stand
  needs it], or design the terminal space in and fit relays
  when a hall asks? (§6.4)
- **QC7 — Page switching default:** scene keys as the primary
  page switch [assumed on the S6], or menu-only page changes
  (scene keys left for the programmer to assign)? (§5.3)
- **QC8 — Menu lock:** adopt the meeting-time menu lock
  proposal [not assumed], or leave the menu always open?
  (§5.2)

**Verification items, not decisions** (flagged by the
architecture pass, 2026-12-15; all close at the Phase 1
bench, none needs Vaughn's ruling): the board's
PoE-derived 5 V output-current rating is unpublished —
the rail is proven under the full load instead (§4.2);
the deck's real power draw is unmeasured — the ~2.5 W
figure is the family estimate (§4.2); the Type-A host
socket's VBUS load switch is rated 2 A continuous
(research/O) — the spike measures the deck's real draw
against it; and deck hosting itself is proven by the
Phase 1 spike, not by this document (§12).

## Sources

Shared research: the 2026-12-15 Track A run — DESIGN.md, BOM.md,
DPAD-VARIANT.md, and `research/` in this project folder (board
survey, joystick and key hardware, verified prices). Prices read
in this run (2026-12-15): STREONOR S6 Mini — SpecPicks (Amazon
price, checked 2026-12-14) and Newegg marketplace listings;
VSDinside N4 Pro — gooddealpicks (Amazon data), VSDinside store,
Mirabox store; Waveshare 2.4-inch LCD Module — Eckstein Shop;
Adafruit CH334F hub breakout, PowerBoost 1000 Charger, 10,050
mAh pack, and 2.8-inch TFT breakout — adafruit.com; SunFounder
2-channel relay module — Amazon price via robojax roundup.
Every price in §10 names its source inline. Board and power
facts for the P4 architecture: `research/N-esp32p4-board-power.md`
(Waveshare product page, docs, FAQ, and official schematic,
read 2026-12-15). The locked WIFI6 board:
`research/O-wifi6-variant-check.md` (Waveshare docs, CNX,
Companion Dock teardown), `research/P-amazon-p4-c6-board.md`
(the Amazon listing Vaughn found is this board), and
`research/Q-g469-hat-fit.md` (header geometry and pinout,
confirmed against the pin-definition drawing Vaughn
supplied 2026-12-15).
