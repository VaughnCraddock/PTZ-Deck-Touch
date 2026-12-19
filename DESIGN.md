# PTZ Deck Lite — Hardware Deck Design

Status: design package, prepared 2026-12-15 at Vaughn Craddock's
direction. Plans only. Nothing has been ordered and nothing has been
built. Prices live in the companion file, BOM.md. Research notes live
in the `research/` folder of this project.

Revision, later on 2026-12-15 (Vaughn, by voice): a second build
track was added. **Track A** is the full custom deck in §1–§11.
**Track B** is the cradle in §12: a ready-made key deck seated in a
printed cradle that adds our joystick, a D-pad menu, and a status
screen. §13 (pages) and §14 (app integration) cover both tracks.
Track A was not removed or reduced — the cradle is an additional
track, and the two share the app, the action vocabulary, and the
safety rules.

---

## What this is — the one-page summary for our AV volunteers

**It is a control box for the Kingdom Hall platform. It runs the
camera and the video switcher. It needs no computer.**

Picture a small wedge-shaped box that sits on the AV desk. The top
has fifteen square buttons in three rows of five. Every button has a
picture on it — CAMERA, MEDIA, CUT, a camera position name — and the
picture can change, because there is a small TV screen under the
buttons and each button shows its own piece of the screen. Beside
the buttons is a joystick, like the ones on a camera controller at a
TV studio.

Here is what it does on a meeting day:

1. Plug in one network cable. That cable gives it power and connects
   it to the hall network. There is nothing else to plug in and no
   computer to start.
2. The buttons light up with the pictures Vaughn loaded into it.
3. Press CAMERA and the camera view goes to the screens. Press MEDIA
   and the computer's picture goes to the screens. The button for
   whatever is on the screens right now glows red, and the one that
   is ready to go next glows green — the box asks the switcher, so
   the colors are always true.
4. Push the joystick and the camera moves. Push a little, it creeps.
   Push far, it sweeps. Twist the top of the stick and the camera
   zooms. Let go and it stops. The stick cannot leave the camera
   moving.
5. Some buttons pick WHAT the joystick drives. One button says the
   stick drives the stage camera. Another can say it drives a second
   camera, or the motorized mic stand. The chosen button stays lit,
   and a small colored light by the stick matches it, so you always
   know what the stick will move before you touch it. The stick also
   refuses to work for a moment after you switch, until it is back in
   the center — so a bump can never send the wrong thing moving.
6. Camera position buttons work the way they do today: one press and
   the camera goes to its saved position.

**What it is not:** it is not a computer, it has no accounts and no
passwords to type, and it stores nothing about anybody. If it ever
misbehaves, unplug the cable, count to five, and plug it back in. It
comes back with the same buttons it had.

**There is a second way to build it, and it may come first.**
Instead of making all fifteen buttons ourselves, we can buy a
small ready-made button box — six picture buttons and three knobs —
and print a plastic cradle that holds it. The cradle adds the parts
the little box does not have: the joystick, a small status screen
that tells you what is connected and what the joystick will move,
and a simple menu you walk with a D-pad — for jobs like turning
the brightness up, or restarting a camera that has frozen. The
cradle's six buttons need the hall computer running the app. In
the cradle's smarter build, its joystick, menu, and status screen
keep working with the computer off. The fifteen-button box above
is still the one that runs the whole room by itself. Vaughn will
choose which track gets built first; the full cradle design is
§12.

**Who sets it up:** Vaughn programs it at home with the PTZ Deck Lite
app on his computer — he chooses what every button does and what its
picture is. At the hall, nobody programs anything. You just use it.

---

## 1. Product summary

The hardware deck is a standalone control surface in the Stream Deck
class, built as a companion to the PTZ Deck Lite PC app:

- 15 keys in a 5×3 grid. One LCD panel sits behind the grid. Each key
  is a clear plunger that shows its slice of the panel. The keys are
  real moving keys with a real switch click — not a touchscreen.
- A 3-axis joystick gives simultaneous pan + tilt with twist zoom,
  proportional to how far the stick is pushed.
- The PTZ Deck Lite app is the programmer only. It writes the deck's
  configuration and key pictures to the device. After that, the app
  does not run and no PC is needed.
- The device itself talks to the hall gear over the network:
  PTZ cameras (VISCA over IP, PTZOptics-style HTTP, ONVIF), a
  Blackmagic ATEM switcher (its Ethernet protocol, with tally), and
  Sam Sabin's Arduino mic stand over a serial lead (FWD / REV / STOP,
  9600 baud).
- Connections: Ethernet with Power over Ethernet (one cable at the
  hall), Wi-Fi as the fallback, and USB-C to a computer — for
  programming, and so the deck can act as a USB keyboard and fire
  computer macros.
- The user assigns everything. No key, and no joystick function, does
  anything until the person who programs the deck says what it does.
  This is the same rule the app follows, and the hardware keeps it.

The design mirrors the app's behavior on purpose: same action names,
same VISCA speed ranges (pan 1–24, tilt 1–20, zoom 0–7), same ATEM
commands and tally colors, same stand commands, same preset
numbering rule (button preset 1 calls camera preset 0 on VISCA —
the ADKIDO rule the app already follows). A volunteer who knows the
app already knows this box.

### 1.1 Two tracks, one system

- **Track A — the full custom deck (§1–§11).** Every part is ours:
  the panel, the keys, the brain. It is the standalone appliance.
- **Track B — the cradle (§12).** A ready-made 6-key deck with
  knobs sits in a printed cradle. The cradle adds a joystick, a
  D-pad with a menu, a status screen, and the ports. It trades
  Track A's full standalone operation for a much shorter build:
  the key surface arrives assembled and tested.

Both tracks are programmed by the same app (§14), use the same
action names, the same target rules (§7), the same page system
(§13), and the same safety rules (§8). A hall could run either
one, and the operator's habits carry over.

## 2. Best-practice check — what already exists, what we adopt

Recorded per the standing rule for big builds. Sources were read
during the 2026-12-15 research run; full notes in `research/`.

**The architecture is proven — by Elgato.** A Stream Deck MK.2 is
itself one LCD panel behind clear keys, not fifteen screens: a
480×272 4.3-inch panel, a faceted lens over each key, and only the
center 72×72 pixels of each ~96×91 pixel cell used as the icon
(thinkdifferent.blog MK.2 review; iFixit guide 181054). We adopt
that geometry: guard bands around every key's picture (§4.1).

**The closest open-source match is Open Deck** (Josh R,
github.com/joshr120/open-deck): one display under clear acrylic
keys, with the press sensed by mouse switches at the key's
perimeter — nothing presses on the panel. We adopt perimeter
sensing as the primary key mechanism (§4.2). Two more lessons ride
along: the display size is a hard mechanical constraint that the
frame is designed around, and a printed grid-alignment test piece
verifies window-to-pixel alignment before final assembly (the PB
Deck project ships exactly such a test print).

**Wide keys need a mechanism, not a hope.** The Keybon project added
a cantilever pivot frame because wide display keys wobble and fail
to actuate when pressed off-center. Our plunger guide frame carries
the same job (§4.2).

**The glass-deck projects define the trade we are NOT making.**
FreeTouchDeck, Tessera, PB Deck, and the XDA CrowPanel build all put
an 800×480 touch panel under LVGL and call taps "keys." They prove
the ESP32-S3 + 800×480 + LVGL stack works — Tessera's experimental
build even targets the Waveshare ESP32-S3-Touch-LCD-7 — but their
authors state the trade plainly: "glass instead of real keys."
Vaughn's requirement is real key feel, so we take their display
stack and not their input method.

**Display engineering facts that shape the design** (Espressif data
via displayengineer.com; Espressif's ESP32-S3-LCD-EV-Board BSP):
an 800×480 RGB565 frame is 768,000 bytes, so frame buffers live in
PSRAM; octal PSRAM at 80 MHz or faster is required; expect about
25 fps for full-screen updates at this resolution (we need far less —
key pictures change on presses, not continuously); Wi-Fi activity
plus flash writes can make an RGB picture drift sideways, and the
documented fix is the LCD driver's bounce-buffer mode plus
execute-in-place from PSRAM. Both are in the firmware plan (§6.2).

**The pin problem is the known hard part.** A 16-bit RGB panel takes
about 20 GPIO. The integrated display boards (Waveshare Touch-LCD
family, Elecrow CrowPanel, Sunton 8048 family) spend nearly every
pin on the panel — the CrowPanel 7 leaves about one free GPIO — and
none of them has Ethernet or PoE. The PoE boards spend their pins
elsewhere. No single board does panel + PoE + USB keyboard; §3 and
§5 are built around that fact instead of wishing it away.

**One hard rule from the board survey:** a USB keyboard must use the
chip's native USB. The classic ESP32 has no native USB at all, so
every classic-ESP32 PoE board (Olimex ESP32-POE family, WT32-ETH01,
LILYGO's ESP32 T-ETH boards) is disqualified no matter how good its
PoE is. The brain must be an ESP32-S3 (or S2/P4).

**Deliberate departures from what exists:**
- Open Deck is a 4-key ESP8266 toy for PC shortcuts; we need 15 keys,
  network protocols, and standalone operation. We adopt its sensing
  idea, not its scale or its host-dependent model.
- The Mirabox/Ajazz clones use per-key image protocols over USB to a
  host PC. Our deck is standalone and renders locally; nothing of
  their protocol is reused.
- Nobody in the surveyed projects does PoE + RGB panel + native USB
  on one brain. That combination is this design's own work, and §5
  treats it as the first thing to prove, not a detail.

## 3. Hardware architecture — chosen parts and runner-ups

### 3.1 Brain board — chosen: LILYGO T-ETH Elite

ESP32-S3R8 (dual-core 240 MHz, 16 MB flash, 8 MB octal PSRAM),
Wiznet W5500 Ethernet on board, IEEE 802.3af Class 0 PoE built in
(36–57 V in — one cable powers the deck), USB-C listed as USB OTG /
Native USB, a 40-pin Raspberry Pi-style GPIO header, and a microSD
(TF) slot on board. 50 × 67 × 17 mm. It is the only surveyed board
that offers S3 + Ethernet + active PoE + native USB + a real GPIO
header in one purchase (wiki.lilygo.cc T-ETH Elite page; retailer
listings read in research B).

- Runner-up: **Waveshare ESP32-S3-POE-ETH.** Native USB is confirmed
  by its pinout (GPIO19/20 wired to the USB-C). It loses on pins:
  W5500, camera interface, TF slot, and octal PSRAM consume most of
  its GPIO, so the 20-line RGB panel likely does not fit beside
  everything else this deck needs.
- Runner-up: **modular stack** — ESP32-S3-DevKitC-1-N16R8 + a W5500
  breakout + an 802.3af PoE splitter. Pins to spare, at the cost of
  three boards, hand wiring, and a splitter in the case. This is the
  standing fallback if the §5 pin worksheet fails on the Elite.
- Rejected: every classic-ESP32 PoE board (no native USB — §2), and
  every integrated display board as the brain (no Ethernet, no PoE,
  no spare pins — §2).

### 3.2 Ethernet and power — PoE first

- Ethernet comes from the brain's W5500 (SPI, hardware TCP/IP). It
  carries every control protocol in §6.4.
- Power is 802.3af PoE from the same cable. Budget: ESP32-S3 under
  load ≈ 1.5 W, panel + backlight ≈ 2–3 W, W5500 ≈ 0.6 W, joystick
  and switches negligible — roughly 5 W worst case, comfortably
  inside the 12.95 W an 802.3af port guarantees. Final numbers get
  measured in Phase 1.
- Wi-Fi (the S3's radio) runs at the same time as Ethernet, as
  the hot-standby path — §17.1 specifies the behavior. When the
  deck runs on Wi-Fi alone, power comes from USB-C.
- USB-C also powers the deck on the bench during development.

### 3.3 Display — chosen: 4.3-inch 800×480 RGB panel

Waveshare 4.3" capacitive touch LCD, 800×480, 40-pin FFC, RGB
interface (the bare panel in BOM.md; the touch layer is not used in
the standard build — see open question Q7). Why 4.3 inch:

- It is the size Elgato itself uses for a 5×3 deck (§2), and it
  makes each key cell about 18.7 mm — Stream Deck-size keys.
- 800×480 divides exactly: 160×160 pixels per key cell (§4.1).
- The 7-inch alternative makes 30.5 mm keys, and no off-the-shelf
  clear cap exists at that size; every key becomes a custom part,
  and the only 7-inch panels sold are married to integrated boards
  that break the brain choice. Bigger keys remain possible later as
  a second enclosure on the same electronics if the cell grid is
  kept in software (the frame is rendered from config, §6.3).

### 3.4 Keys — clear plungers over perimeter microswitches

Fifteen clear acrylic plungers slide in a printed guide grid. Each
plunger carries a side tab. The tab presses an Omron D2F-class
microswitch mounted on the switch carrier at the key's edge (the
Open Deck pattern, §2). A hard stop in the guide limits travel, so
a press can never reach the panel. Full detail in §4.2.

- Runner-up: clear DSA keycaps (Adafruit 5068) on fully transparent
  MX switches (Gateron KS-9 Clear class) in a frame PCB. Standard
  19.05 mm grid, familiar feel — but the switch body and stem sit
  between panel and eye, and the research found no MX part made for
  looking through. Phase 1 builds one row this way as the comparison
  (§9), because key feel is a judgment call only hands can make.

### 3.5 Joystick — APEM-pattern analog stick, two price tiers

One panel cutout, 41.28 mm — the APEM HF mounting standard — and
one analog interface (three ratiometric 0.5–4.5 V axes + handle
button) serve both tiers:

- Prototype tier: JH-D202X-R4 potentiometer stick. It proves the
  ADC code, the speed curves, and the feel of the layout for about
  $8. It is a potentiometer: it will wear and drift, and its
  listings confuse 2-axis and 3-axis variants, so the exact suffix
  matters and the twist axis gets verified on arrival.
- Finished tier: APEM HF52S10 — 3-axis Hall effect, analog output,
  IP67, rated in millions of cycles, designed for CCTV/PTZ work.
  $251.31 at DigiKey (BOM.md). Hall sensing does not wear, and the
  twist axis is a documented part of the part, not a listing hope.
- Rejected: game-controller thumbsticks. They are 2-axis only —
  there is no twist, so there is no zoom on the stick — and they are
  repair parts, not panel controls.

### 3.6 Storage — microSD + internal flash

The brain's TF slot takes a 32 GB microSD card. The card holds the
config bundle and the key-image tiles (§6.3). A small "last known
good" copy of the config also lives in internal flash, so a missing
or failed card never leaves the deck blank: it boots on the flash
copy and shows a status tile saying so.

### 3.7 Serial port for the mic stand

One UART (TX/RX/GND on a 3-pin JST inside the case, broken out to a
rear 3.5 mm or JST socket — connector choice in Phase 3) runs at
9600 8N1 to Sam Sabin's Arduino stand. The deck sends the same
FWD / REV / STOP lines the app sends today, including the speed-arg
variant (`FWD <speed>`) when the stand's config enables it. The
Arduino's port-open reboot behavior the app already handles (port
opens, ~2 s settle) is handled the same way here: the deck opens
the port at boot and keeps it open.

### 3.8 Enclosure — printed sloped wedge

A two-part PETG print: a sloped top shell carrying the key grid
frame, the panel, and the joystick; a base carrying the brain, the
switch carrier, and the rear sockets (RJ45 pass-through to the
brain, USB-C panel mount, stand serial socket). Heat-set M3 inserts
throughout, so the case opens with a screwdriver and closes again —
no glued seams on a device a hall may need serviced. Rough size in
§4.4.

### 3.9 Stand relay output — the alternate stand interface (option)

Some halls have a motorized podium or mic stand wired the old
way: three wires — a common and two direction lines — fed from
the stand's own transformer, with direction chosen by polarity.
For those halls, the deck can skip the Arduino entirely and
drive the lines through relays (Vaughn, 2026-12-15). This is an
**alternate** stand interface. The serial path in §3.7 (Sam's
build) stays. The config chooses which interface a hall uses
(§6.3, `stand.interface`).

- **The circuit.** Two DPDT relays (Omron G2R-2 class) wired as
  a polarity reverser. Relay A connects the transformer's output
  to the motor lines straight; relay B connects it reversed.
  Neither relay energized = no connection = stop. One relay
  energized = the motor runs one way; the other = the opposite
  way. Speed control on this interface is pulse/duty, the same
  emulation the serial path uses for the plain stand sketch —
  there is no speed line on a three-wire stand.
- **Hardware interlock, not just firmware.** Each relay's second
  pole sits in the other relay's coil path: relay A's coil can
  only receive power through relay B's normally-closed contact,
  and vice versa. If one relay is energized, the other's coil
  is physically disconnected. Both directions **cannot** be
  energized at once, even if the firmware, a short, or a stuck
  output tries. The firmware interlock (never set both outputs)
  is the second layer, not the only one.
- **Break-before-make.** Changeover contacts are
  break-before-make by construction — a relay lets go of one
  side before it touches the other. On top of that, firmware
  enforces a both-off dead time (100 ms) on every direction
  change, so the motor never sees a polarity slam.
- **Ratings — spec the class, verify the stand.** Contacts must
  be DC-rated at or above the stand transformer's secondary
  voltage and at least twice the motor's stall current. The
  G2R-2 class (5 A at 30 V DC) covers small stands (up to about
  2.5 A stall); above that, step up to a 10 A DPDT class (Omron
  LY2 class). The install step measures or reads the stand's
  transformer plate before the relay set is chosen. **This stage
  switches the stand's own low-voltage secondary only. It never
  touches mains.** The transformer's primary side is not ours
  to wire.
- **Fail-safe by nature.** Relays drop out when power dies, so
  a power loss stops the motor — the same dead-man shape as
  everything else in §8. Motion exists only while a direction
  is actively commanded; the §6.5 stream rules apply unchanged
  (the joystick and hold-to-move keys drive the relay outputs
  exactly as they drive the serial lines).
- **Connections.** A three-position terminal block on the rear
  face, labeled for the three wires, beside the serial socket.
  The two interfaces share the stand's place in the config and
  on the target list (§7) — to the operator, the stand is the
  stand, whichever way its hall wired it.
- Track B carries the same option: on a B2/B3 cradle, the brain
  drives the same relay carrier, and the terminal block sits on
  the cradle's rear face (§12.4).

## 4. Electrical and mechanical notes

### 4.1 Display geometry — the numbers that fix the grid

- Panel: 800×480 px. Grid: 5 columns × 3 rows. Cell: **160×160 px**,
  exactly square — the arithmetic is why 800×480 was specified.
- A 4.3-inch 800×480 panel's active area is about 93.7 × 56.2 mm, so
  one cell is about **18.7 × 18.7 mm**. Key pitch follows the panel,
  not the keyboard standard: 18.7 mm, both ways. (Confirm the exact
  active area from the chosen panel's datasheet in Phase 0 — panel
  revisions differ, and the frame is cut from this number.)
- Each key's picture uses the center **120×120 px** of its cell. The
  remaining 20 px on each side is a guard band, the same 75% rule
  Elgato uses (§2). The guard band is what the plunger walls and
  the guide frame hide, and it absorbs small alignment errors
  without clipping a picture.
- The app already renders key pictures for Stream Decks. For this
  deck it renders the same picture at 160×160 and the device crops
  the center 120×120 window's frame — rendering stays in the app,
  where the fonts and the uploaded pictures already live (§6.3).
- Brightness: panels in this class are rated around 345–400 cd/m²
  before the plunger. Clear acrylic loses some light and adds
  parallax at steep angles; how much is a Phase 1 measurement, not
  a guess (§9). The backlight is PWM-driven from firmware, with the
  brightness setting stored in config.

### 4.2 Key mechanism

- Plunger: clear acrylic, about 18×18 mm face, with a skirt that
  slides in the guide grid and a side tab at its lower edge.
- Switch: Omron D2F-class microswitch per key, pin-plunger type,
  mounted on the carrier PCB beside the key's cell, actuated by the
  tab. Fifteen switches, wired as direct lines into two 74HC165
  shift registers (3 GPIO total) — no diode matrix needed, and any
  number of keys can be down at once (matters for hold-to-move keys
  pressed in combination).
- Travel: about 1.2 mm to the switch click, hard stop at about
  1.8 mm. The panel face sits at least 1 mm below the plunger's
  lowest point. Nothing in the travel path touches the panel.
- Off-center presses: the guide grid's job is the Keybon lesson
  (§2) — the plunger is constrained to vertical travel by four
  guide walls, so an edge press still lands the tab on the switch.
  Print tolerances get proven with the alignment test piece first.
- Debounce: 5 ms in firmware, press and release both reported —
  hold-to-move actions need a true release event, exactly as the
  app's deck path provides today.

### 4.3 Joystick reading

- Three analog axes feed ESP32-S3 ADC1 channels (ADC1 only — ADC2
  is unusable while Wi-Fi runs). Firmware samples at 200 Hz,
  averages 4 samples, and applies: per-axis calibration (center and
  endpoints captured at programming time and stored in config),
  a center deadzone (default 8% of travel), and an exponential
  response curve so the first half of travel is fine control.
- Deflection maps to the app's VISCA speed ranges: pan 1–24,
  tilt 1–20, zoom 0–7. Zero deflection inside the deadzone sends
  nothing; crossing out of it starts motion; returning to it sends
  STOP. §6.5 has the command behavior.
- The APEM's dual-sensor variants are not used in v1; the single
  analog span (0.5–4.5 V on a 5 V rail, read through a divider into
  the 3.3 V ADC) is the design point for both stick tiers.

### 4.4 Enclosure — rough dimensions

- Key grid: 5 × 18.7 mm ≈ 94 mm wide, 3 × 18.7 mm ≈ 56 mm tall.
- Add the joystick zone on the right: 41.3 mm cutout plus grip
  clearance ≈ 70 mm. Add margins, a status edge below the grid,
  and case walls.
- **Rough top face: 215 × 135 mm. Rough height: 30 mm at the front
  lip, 55 mm at the back (sloped wedge).** These are planning
  numbers for the Phase 1 print, not a finished CAD claim.
- Rear face: RJ45 (to the brain), USB-C panel mount, stand serial
  socket, and a recessed reset/program button.
- The microSD slot must be reachable without opening the case —
  a slot in the rear face — because the SD card is one of the
  programming paths (§6.6).

### 4.5 Power and wiring cautions

- PoE powers everything from the one cable (§3.2). USB-C power is
  the bench/Wi-Fi fallback. Firmware must not care which rail it
  woke up on.
- **Do not feed splitter power into the same USB-C the PC is using.**
  If the modular fallback (§3.1) is ever built, its PoE splitter
  powers the brain through the 5 V pin, never through the data
  USB-C (research B, §14b catch).
- **Programming caution, from Olimex's documented warning on their
  non-isolated boards:** do not connect USB to a PC while PoE is
  live until the Elite's PoE isolation is confirmed from its
  schematic in Phase 0. Until then the rule is simple: unplug the
  Ethernet cable before USB programming, or program over the
  network (§6.6). The deck's own guide card will say so.

## 5. The pin budget — the first thing to prove

The T-ETH Elite advertises 28 usable GPIO. The deck's appetite:

| Need | GPIO |
|------|------|
| RGB panel: 16 data + PCLK + DE + HSYNC + VSYNC | 20 |
| Backlight PWM | 1 |
| Joystick: 3 ADC + 1 handle button | 4 |
| Key switches via 74HC165 chain (data, clock, latch) | 3 |
| Stand UART (TX, RX) | 2 |
| Target LED + status buzzer/LED | 2 |
| **Total** | **32** |

That is 4 pins over the advertised count, before strapping-pin and
PSRAM exclusions. The design's mitigation ladder, in order:

1. Put the slow lines on an I2C I/O expander (the backlight PWM via
   a PCA9685-class part if needed, target LED, buzzer, and the
   74HC165 can hang off expander pins too): frees 4–6 GPIO for
   2 shared I2C lines.
2. Share the SPI bus: the W5500 and the microSD already share SPI
   on the board; the 74HC165 chain can share those clock/data lines
   with its own latch line.
3. Drop VSYNC/HSYNC only if the chosen panel's datasheet allows
   DE-only mode — many 40-pin RGB panels do not. Do not assume it.

**Phase 0 deliverable:** a pin-by-pin worksheet against the Elite's
actual schematic, closing this table with named pins. If it does not
close, the modular fallback (§3.1) becomes the plan and this section
is rewritten. No other phase depends on the worksheet closing — but
no parts beyond Phase 1's display rig get ordered until it does.

## 6. Firmware architecture

### 6.1 Platform

ESP-IDF (not Arduino) on the ESP32-S3, for three reasons: the RGB
LCD driver's bounce-buffer mode (§2) is an ESP-IDF configuration;
the native USB stack (TinyUSB via ESP-IDF) must present a composite
device (§6.6); and the ATEM/VISCA timing wants real tasks, not a
loop. LVGL drives the panel, as in the surveyed projects (§2), with
partial draw buffers in internal SRAM and the frame in PSRAM.

Task split: display task (LVGL + frame composite), input task (key
scan + joystick sampling), network task (protocol clients), config
task (bundle load/save, programming endpoints). A hardware watchdog
watches the input and network tasks (§8).

### 6.2 Display pipeline

The panel shows one 800×480 frame, composed of fifteen 160×160
tiles. The device does not render text or icons: the app renders
each key's finished tile (§6.3) and the device blits tiles into the
frame. The only device-drawn screens are status screens (boot,
no config, network down, programming mode), drawn with a small
built-in font — they never appear during a meeting once a config
is loaded. Tally borders and the target highlight (§7) are drawn by
the device as colored frames over the tile edges, because they
change faster than tiles should be re-sent.

### 6.3 Config and image format — mirrors the app's settings

The app writes one **bundle**: a folder (on SD, or transferred as
one file) containing `deckcfg.json` plus one image file per key.

`deckcfg.json` deliberately mirrors the app's `settings.json`
vocabulary, so the app's exporter is a translation, not a redesign:

- `version` — bundle format version.
- `network` — hostname; Ethernet DHCP or static; Wi-Fi SSID/key
  (used only in Wi-Fi mode; stored on the device, never displayed).
- `cameras[]` — name; driver (`visca-ip`, `ptzoptics-http`,
  `onvif`); IP; port; VISCA address. Same fields the app keeps.
- `switcher` — enabled; IP (ATEM, UDP 9910).
- `stand` — enabled; `interface`: `serial` (§3.7) or `relay`
  (§3.9) — the programmer chooses per hall; baud and speed-arg
  on/off for the serial interface (mirrors the app's
  `serialDevice.speedArg`).
- `keys[15]` — label; colors; image file name; `action` in the
  app's exact action vocabulary: `preset-recall`, `preset-save`,
  `home`, `move-*`, `zoom-in/out`, `focus-in/out`, fine-nudge
  flags, `atem-program`, `atem-preview`, `atem-cut`, `atem-auto`,
  `serial-send` (stand), the new `target-select` (§7), and `none`.
  A key whose action is `none` does nothing — the user assigns
  everything, on this device exactly as in the app.
- `pages[]` — the named key layouts the device can swap between
  (§13). Each page carries its own `keys[]` set in the same
  vocabulary, plus an optional bound target. A bundle with no
  `pages` section is a single page — the format above is that
  case, unchanged.
- `joystick` — default target (or `none`); deadzone; curve;
  calibration values; handle-button action (default `none`).
- `display` — brightness.

Tiles are JPEG or PNG at 160×160, named `key00.jpg` … `key14.jpg`,
rendered by the app from the same label/symbol/color/uploaded-image
data it uses for Stream Deck keys. Tile bytes for 15 keys are
small (tens of KB), so a full reprogram is seconds, and the SD card
holds many alternate bundles (one per hall, if ever needed).

### 6.4 Protocol modules (on-device)

Each is a small client with the same semantics as the app's driver
of the same name:

- **VISCA over IP** — UDP to the camera (ADKIDO: port 52381,
  address 1), VISCA payload-type framing as in the app's
  `viscaip.go`; combined pan/tilt drive command for the joystick;
  preset recall/save with the app's numbering rule (§1).
- **PTZOptics HTTP** — the CGI commands the app's HTTP driver uses
  (`poscall`, `posset`, timed moves), over TCP/HTTP.
- **ONVIF** — SOAP PTZ: continuous move, stop, goto/save preset.
  The heaviest module (XML over HTTP, WS-Discovery). Scheduled
  last (Phase 4) so it cannot delay the VISCA/ATEM core; the hall
  camera does not need it.
- **ATEM** — UDP 9910 session handshake, then the same command
  records the app sends (`CPgI`/`CPvI` program/preview, `DCut`,
  `DAut`), with the session keepalive and reconnect behavior of
  the app's `atem.go`, and a tally listener that tracks Program and
  Preview inputs and repaints the affected key borders red/green
  live — including when someone switches from ATEM Software
  Control, because the deck follows the switcher's real state.
- **Stand serial** — §3.7. FWD/REV/STOP lines; pulse/duty speed
  emulation for the plain sketch, speed-arg lines when enabled —
  the same two strategies the app implements.
- **USB keyboard** — TinyUSB HID keyboard toward a PC. A key whose
  action is a macro action sends its stored keystroke sequence.
  This is the only module that talks to a computer, and it is
  one-way: the deck never takes orders from the PC over HID.

### 6.5 Joystick engine

- While the stick is outside the deadzone, the engine re-sends the
  current target's drive command about every 75 ms with speeds
  computed from live deflection — a stream of fresh commands, not
  one command and a hope. Returning inside the deadzone sends
  STOP once, immediately.
- Pan and tilt go in ONE combined VISCA drive command (the app's
  v2.3.0 dial limitation — one dial per axis, axes pausing each
  other — exists because dials are separate controls; the joystick
  is one control, and the protocol carries both axes at once).
- Twist maps to zoom speed 0–7 with the same curve.
- If the current target is the stand: Y deflection past 40% runs
  FWD (push away = raise) or REV; center sends STOP. X and twist
  are ignored for the stand. If the target is `none`, the stick
  does nothing at all.
- **Center-gate:** after any target change, after boot, and after
  any network reconnect, the engine stays disarmed until every
  axis has sat inside the deadzone for 200 ms. §7 explains why.

### 6.6 Programming flow — how the app writes the deck

Three paths, in the order they get built:

1. **microSD (Phase 3, first).** The app exports the bundle to a
   folder. Copy it to the card on any PC, insert the card, reboot
   or press the rear button. The deck imports a bundle whose
   version stamp is newer than the running one, keeps the old one
   as the fallback, and repaints. No driver, no cable, no app
   version coupling — the path that works at a hall with nothing
   installed.
2. **USB (Phase 3).** The deck enumerates as a composite device:
   HID keyboard + a CDC serial port. The app (a future "Send to
   hardware deck" action — app-side work, specified here as the
   interface, not built by this plan) sends the bundle over CDC
   with a simple framed protocol (length-prefixed chunks, CRC per
   chunk, whole-bundle checksum, atomic swap on success only).
   Observe the §4.5 PoE caution before plugging USB in.
3. **Network (Phase 4).** The deck runs a small HTTP server on the
   LAN. The app pushes the bundle to the deck's address. A per-deck
   pairing token from the current config authorizes the push, so a
   random device on the network cannot reprogram the deck. The
   token never appears on the panel.

A failed or partial transfer never replaces the running config:
the new bundle is staged, checksummed, and swapped in atomically,
or not at all.

### 6.7 Boot behavior

Power on → self-test (panel, SD, joystick center read) → send STOP
to every configured camera and the stand (a STOP to a still device
is harmless; a STOP to a device left moving by a crashed deck is
the fix) → load config (SD first, flash fallback) → bring up
Ethernet, fall back to Wi-Fi → connect ATEM, subscribe to tally →
paint keys → arm the joystick through the center-gate. Target at
boot is the config's default target, or none. Boot to usable
should be a few seconds; it gets measured in Phase 3.

## 7. Device selection — how the joystick's target works

The joystick is a shared control. The design rule, in Vaughn's
words: it must never silently drive the wrong device. The mechanism
has four parts, and all four are required, not options:

1. **Target keys.** Any key can be assigned the action
   `target-select` with a target: Camera 1, Camera 2, …, or the
   Stand. Pressing it makes that device the joystick's target.
   This is an ordinary key assignment in the app — the user decides
   which keys are target keys and where they sit, like every other
   assignment.
2. **Three signs, always agreeing.** The current target is shown
   three ways at once: the target key's tile gets a thick bright
   border drawn by the device; an RGB LED mounted beside the
   joystick glows in the same color as that key's tile background;
   and every other target key stays unlit. If the three ever
   disagree, the firmware treats the LED as truth-teller for the
   operator and the border as decoration — no: simpler and safer,
   both are drawn from the same single state variable in the same
   repaint, so they cannot disagree unless the panel itself has
   failed, in which case the LED still tells the truth.
3. **STOP, then switch, then center-gate.** On a target key press:
   the deck sends STOP to the old target first. Then it changes
   the target. Then the center-gate (§6.5) keeps the stick dead
   until it has rested in the center for 200 ms. A bump against
   the stick in the same moment as a switch therefore moves
   nothing: the old device was stopped, and the new one cannot
   start until the stick is provably centered and pushed again on
   purpose.
4. **Tap or hold to switch (config option).** Default is tap.
   Halls that want more protection can set target keys to require
   a 500 ms hold. The setting lives in the bundle (`joystick`
   section), chosen by whoever programs the deck.

Worked example, the standard hall layout: keys 1–2 are target keys
("STAGE CAM" with a red-brown tile, "STAND" with a grey tile).
Mid-meeting, the operator holds the stand key (or taps it), the
stage camera — if it was moving — is stopped, the LED by the stick
turns grey, the STAND tile gets the border. The operator pushes
the stick away from themselves; the stand rises. Centers the
stick; the stand stops. Taps STAGE CAM; the LED matches that tile;
the stick drives the camera again. At no point did any device move
that was not the lit one.

## 8. Safety behaviors

- **Dead-man is structural, not a feature.** Motion commands are a
  stream (§6.5). Anything that stops the stream — stick centered,
  key released, target switched, watchdog reset — stops the
  device. There is no "toggle motion on" state anywhere in the
  design, for the joystick or for hold-to-move keys.
- **Watchdog.** A hardware watchdog resets the deck if the input
  or network task stalls for more than about 250 ms. Boot then
  sends STOP everywhere (§6.7). A reset mid-move costs a second
  of dark keys, never a runaway camera.
- **Network loss.** Ethernet link-down is an interrupt: the deck
  sends STOP to the current target immediately on link loss if
  the stack is still able, and disarms the joystick until link
  returns and the center-gate passes again. On Wi-Fi the detection
  is slower (keepalive timeout); the deck never resumes motion on
  reconnect — the operator re-centers and pushes again.
- **Power loss mid-move — the honest limit.** If the deck loses
  power while a camera is moving, the camera keeps moving until
  something stops it: VISCA cameras do not time out on their own.
  The mitigations are the boot-time STOP (§6.7) when power
  returns, and PoE itself — a cable that is also the power cord
  does not get knocked out of a power strip. This limit is stated
  here because it is real; every control path that keeps the deck
  alive has a dead-man, and a dead deck cannot send one.
- **Config integrity.** Bundles are checksummed and swapped
  atomically (§6.6). A corrupt SD card boots the flash fallback
  (§3.6) and says so on a status tile. A deck with no valid config
  at all paints a single "No setup loaded — see the guide" screen
  and does nothing else. It never guesses.
- **No secrets on the panel.** Wi-Fi keys and the pairing token
  live in config on the device and are never drawn on the screen
  or printed in any status view.

## 9. Phased prototype plan

Each phase ends at a gate. A gate is a look-and-feel or behavior
judgment by Vaughn, not a compile.

**Phase 0 — paper (no parts ordered).**
Close the §5 pin worksheet against the T-ETH Elite schematic.
Confirm the chosen panel's exact active area and FFC pinout from
its datasheet. Confirm the Elite's PoE isolation (decides the
§4.5 rule's final wording). Gate: the pin plan closes, or the
modular fallback (§3.1) is adopted and §5 rewritten.

**Phase 1 — screen and keys (the look/feel proof).**
Bench rig: brain + panel on the bench supply (USB-C power), one
full 800×480 frame painted from fifteen test tiles. Print the
alignment test piece, then the key grid with five plungers and
microswitches (one full row), plus one row of the MX/clear-cap
comparison (§3.4). Measure: brightness through a plunger, parallax
at a seated operator's angle, key feel, off-center press
reliability (100 presses per key, corners included).
Gate: Vaughn judges the pictures readable and the keys good to
press. This gate decides 4.3-inch vs a re-plan, and
plunger-vs-MX — before the full grid is printed.

**Phase 2 — joystick drives the hall camera.**
Full key grid printed. Joystick (prototype tier) wired; VISCA-over-IP
module live; deck on wired Ethernet. Drive the ADKIDO 20X: combined
pan/tilt diagonals, proportional creep-to-sweep, twist zoom,
center-gate, STOP behavior, boot STOP. (Bench development can run
against a UDP listener first; the real camera is the gate.)
Gate: camera control feels like a camera controller, including
the creep at small deflections.

**Phase 3 — the whole room.**
ATEM module with live tally borders; stand serial with both speed
strategies; two cameras + target switching per §7; SD-bundle
programming end-to-end (export in the app by hand if the app's
exporter is not ready — the bundle format is the contract);
USB programming; enclosure v1 printed with rear sockets and SD
slot; PoE power from a real 802.3af switch; boot-time measurement.
Gate: a full mock meeting run on the bench — switch, move, zoom,
stand, switch back — with the PC off.

**Phase 4 — later, deliberately.**
ONVIF module; network programming with pairing token; Wi-Fi-mode
hardening (bounce-buffer/XIP settings proven under load); OTA
firmware update path (§16); the app's "Send to hardware deck" button
(app-side release). None of Phase 4 blocks a hall trial of the
Phase 3 deck.

## 10. Risks

1. **Pin budget does not close on the T-ETH Elite** (§5). The
   single most likely plan-changer. Mitigated by Phase 0 and the
   modular fallback, at the cost of a bigger, hand-wired case.
2. **Panel revisions.** Waveshare panels change controllers and
   FFC details between revisions (documented for the Sunton family
   in research A). Mitigation: buy the panel from a listing that
   names the controller, keep the datasheet with the project, and
   treat a panel swap as a Phase 1 repeat, not a drop-in.
3. **Brightness and parallax through the plungers** are unmeasured
   anywhere in the literature we found. If Phase 1 shows the
   pictures washed out, the fallbacks are a brighter panel, thinner
   plungers, or the MX/clear-cap row if it reads better. This is
   why Phase 1 is a gate and not a purchase order for fifteen of
   everything.
4. **The cheap joystick's twist axis may not exist as listed.**
   Sellers title the JH-D202X both ways. Mitigation: verify on
   arrival; the APEM cutout means the fix is a part swap, not a
   redesign. The finished deck does not ship on the pot stick.
5. **Wi-Fi + RGB display drift** (documented in §2). Ethernet-first
   design keeps Wi-Fi a fallback; the bounce-buffer/XIP settings
   are in the firmware plan from the start, not as a patch.
6. **ONVIF weight.** SOAP/XML on an ESP32 is the largest firmware
   chunk and the least needed (the hall camera is VISCA). It is
   Phase 4 so it can slip without hurting the deck.
7. **One-off device, one maintainer.** The deck is a bespoke build.
   If it fails at a hall, the fallback is the app on a PC, which
   the hall already knows. The deck must never become the only way
   to run the room — and by design it is not: it duplicates the
   app's surface, it does not replace it.
8. **PoE at the hall.** The deck assumes an 802.3af port or
   injector at the AV desk. Many halls have neither today. That is
   a small infrastructure note for the hall, priced outside this
   BOM (BOM.md, "Not included").

## 11. Open questions for Vaughn

Each is an either/or. Defaults in brackets are what the plan
assumes until answered.

- **Q1 — Panel size:** 4.3-inch with Stream Deck-size keys
  [assumed], or 7-inch with big 30 mm keys and a different
  (integrated-board) architecture?
- **Q2 — Joystick money:** prototype on the $8 potentiometer stick
  and upgrade to the $251 APEM Hall stick for the finished deck
  [assumed], or buy the APEM first and prototype on the real part?
- **Q3 — Brain:** T-ETH Elite single board [assumed, pending the
  Phase 0 worksheet], or the modular DevKit + W5500 + splitter
  stack with pins to spare and more wiring?
- **Q4 — Case shape:** sloped desktop wedge [assumed], or a flat
  panel that mounts upright in the AV desk / a rack tray?
- **Q5 — Target switching:** tap to switch [assumed], or hold
  500 ms to switch, as the shipped default? (It is a config option
  either way; this picks the default a new deck ships with.)
- **Q6 — Stand on the stick:** when the stand is the target, the
  stick's Y axis raises and lowers it [assumed], or should the
  stand stay keys-only and the stick refuse it as a target?
- **Q7 — Touch layer:** the panel ships with a touch layer we do
  not use. Leave it off [assumed], or enable tap-on-a-key-picture
  as a second way to "press" a key (handy for a frozen switch,
  one more thing to test)?
- **Q8 — Second build variant:** is a Wi-Fi-only, USB-C-powered
  version (no Ethernet/PoE) worth planning for halls without a
  network drop [not planned], or is Ethernet + PoE the only build?

**Track B notes on the questions above:** Q1, Q3, and Q7 are
Track A only — the cradle has no panel of ours to size or touch.
Q2 is answered for Track B: the cradle uses the $8 potentiometer
stick tier (its cutout is still the APEM standard, so the Hall
stick can drop in later). Q4 is answered for Track B: the cradle
is a sloped wedge by design. Q5 and Q6 apply to both tracks
unchanged.

**Track B questions (new with the cradle):**

- **QB1 — Cradle variant order:** build B1 (PC-hosted) first, then
  upgrade the same cradle to B2 (smart) [assumed], or start at B2?
  B3 (host cradle) is a bench spike either way, never the first
  build.
- **QB2 — The deck:** STREONOR S6 Mini [assumed, per the §12.1
  recommendation], or the VSDinside N4 Pro for registry-confirmed
  protocol and ten keys at twice the price?
- **QB3 — Status screen size:** 2.8-inch [assumed], or 2.4-inch
  for a slimmer front strip? Same controller family either way.
- **QB4 — Page follows target:** when a page is bound to a target,
  selecting the target brings its page [assumed], or keep pages
  and targets fully independent, switched only by hand? (§13.)
- **QB5 — PoE for the smart cradle:** add the PoE splitter so B2
  runs off one network cable at the hall [not in the base total],
  or power B2 from USB-C and save the money?
- **QB6 — Menu lock:** if the §15 menu-lock idea is built, should
  it ship locked-by-default during meetings [not assumed], or
  always start unlocked?
- **QB7 — Battery:** reserve the battery bay and connector in
  the enclosure, cell not fitted [assumed, per §17.3], fit the
  18650 from day one, or skip the battery provision entirely?

## 12. Track B — the cradle (ready-made deck + our electronics)

Vaughn's direction, 2026-12-15: buy the key surface ready-made,
print a cradle that holds it and all of our electronics in one
unit, and let the cradle supply what the little deck lacks — a
joystick, a D-pad with a menu, a status screen, and the ports.

### 12.1 The ready-made deck — the recommendation

Vaughn described the deck he saw: six picture keys and knobs,
about $50. Three candidates were compared (prices and sources in
BOM.md, Track B tables):

| Deck | Keys / knobs | Price | Protocol position |
|------|--------------|-------|-------------------|
| **STREONOR S6 Mini** | 6 LCD keys + 3 knobs + 3 scene keys | $49.99 | Family protocol; working open-source implementation exists (below) |
| AJAZZ AKP03 | 6 LCD keys + 3 knobs + 3 buttons | $43.19 | Mirabox-family confirmed (mirajazz / OpenDeck plugin) |
| VSDinside N4 Pro | 10 LCD keys + knobs + touch bar | ~$99 | Mirabox-family confirmed in the DeckBridge registry |

**Recommendation: the STREONOR S6 Mini.** It is the exact form
factor Vaughn described, at the $50 point, and the protocol
question below resolves in its favor. The N4 Pro is the pick if
Vaughn wants ten keys and a touch bar, or wants the deck the app
roadmap already targets first — at twice the price. The AKP03 is
the budget alternate in the same family; it saves about $7 and
carries weaker buyer ratings.

**The protocol question, stated precisely** (Vaughn challenged
the flat "unconfirmed" label, 2026-12-15, and he was right to):

1. **Input side — the risk is retired.** Deck Check (§14) learns
   key presses and knob turns by scanning. It works for
   essentially any USB HID deck, this one included. Presses and
   turns are not at risk.
2. **Output side — painting the key screens needs the deck's
   image-write protocol.** That cannot be learned from scanning.
   For the S6, though, the protocol is not a guess: the
   open-source EspUsbHost library ships a macro-pad example for
   this device family, and its author verified it on a real
   STREONOR S6 (USB ID 1500:3006) — brightness, clear, refresh,
   and a 64×64 JPEG painted on each of the six key screens
   (research E). The S6 speaks the family's vendor protocol, the
   same family as the Mirabox N3 and the AJAZZ AKP03, and a
   working implementation of that protocol is public. What
   remains is ordinary driver work in the app: write the driver
   against that reference and prove it on a real S6. The example
   also leaves the scene-key and knob report codes unpinned —
   which is exactly what Deck Check scanning is for.
3. **The fallback, if a hardware revision surprises us:** capture
   the USB traffic while the vendor's own app paints the keys,
   and reverse the image format from the capture. The worst case
   is extra reverse-engineering effort, not a dead deck — the
   buttons and knobs keep working through scanning while the
   pictures are sorted out.

**What would change the pick:** if the app-side driver work finds
a shipping S6 revision whose screens answer to nothing in the
family protocol and the capture fallback stalls, the N4 Pro
becomes the recommendation. The cradle pocket is parametric
(§12.7), so a deck swap costs a reprint of the top shell, not a
redesign.

### 12.2 The three cradle variants — and the standalone truth

The deck is a USB device. Its screens need a host. Who hosts it
decides everything about what the cradle can do alone:

- **B1 — PC-hosted.** One USB cable runs from the cradle to the
  PC. An internal hub splits it to the deck and to the cradle
  brain. The app drives the deck through its deck driver (§14).
  The cradle brain is a USB input/output device for the app:
  joystick, D-pad, and buttons go in; the app composes the status
  screen and sends it down. The menu runs on the brain but acts
  through the app. **Standalone truth: with the PC off, the whole
  unit is dark. Nothing works.** This is the simplest build, and
  the first one to make.
- **B2 — Smart cradle.** The cradle brain (an ESP32-S3 dev board
  plus a W5500 Ethernet module) runs the joystick, the D-pad, the
  menu, and the status screen itself, and speaks the §6.4
  protocols directly — VISCA, PTZOptics HTTP, ATEM, the stand —
  for the controls it owns. **The deck still plugs into the PC.**
  Its keys and knobs belong to the app, because the S3 cannot
  host the deck (§12.3). With the PC off: joystick camera
  control works, target switching works from the menu, the stand
  works, and the status screen shows live link and tally state
  from the brain's own sessions. The six deck keys are dark.
  Coordination rule: while the PC is connected, the app is the
  source of truth for target and page, and the brain follows it
  over USB. A target change made on the cradle is reported to
  the app. The two never disagree about what the stick drives —
  §7's rule applies across the seam. When the PC disconnects,
  the brain keeps the last target and page and runs on its own.
- **B3 — Host cradle (experimental).** Swap the brain for an
  ESP32-P4 board with a high-speed USB host port and PoE
  (Waveshare ESP32-P4-POE-ETH). The §12.1 evidence says this
  class of chip can host the S6 and paint its keys. If that
  ports cleanly, the cradle becomes fully standalone: deck keys,
  knobs, joystick, menu, and status, no PC at all, programmed by
  the app like a Track A deck. The caveats, plainly: the host
  support is one community library's example, marked "best
  effort" by its author; the scene-key and knob report codes
  were not pinned down in it; the P4 has no Wi-Fi of its own
  (Ethernet-first fits this design). B3 is a research spike with
  a gate (B-Phase 4), not a promised build. B2 remains the smart
  plan if the spike fails.

### 12.3 Why the S3 cannot host the deck

The deck's screen channel is a vendor HID interface with a
1024-byte interrupt OUT endpoint. The ESP32-S3's USB host is
full-speed only, and its interrupt OUT FIFO tops out at 512
bytes; the host stack refuses the interface. The ESP32-P4's
high-speed port has no such limit. This is a silicon fact, not a
software gap, and it is documented in the EspUsbHost support
table (research E). The pattern itself is proven elsewhere —
the ESPDeck project hosts real Elgato Stream Decks from an
ESP32-S3, because Elgato's protocol fits inside the S3's
limits. This family's screen channel does not. Any future claim
that an S3 can host these decks should be treated as wrong until
proven on hardware.

### 12.4 Cradle electronics

- Brain (B1/B2): ESP32-S3-DevKitC-1-N16R8 class board. B1 uses
  its USB device side only. B2 adds a W5500 module on SPI; the
  module mounts at the rear wall so its RJ45 jack is the rear
  Ethernet port.
- Brain (B3): Waveshare ESP32-P4-POE-ETH — Ethernet, PoE, and
  the high-speed USB host port on one board.
- USB hub (B1/B2): an Adafruit CH334F mini hub breakout inside
  the cradle, powered from the cradle's 5 V rail so the deck
  always gets full USB power. One downstream port feeds the
  deck, one feeds the brain, and the upstream port is the rear
  PC connection.
- Rear face: USB to the PC; RJ45 (B2/B3); USB-C power (B1/B2
  when not on PoE); the stand serial socket (B2/B3, same
  connector and behavior as §3.7). B2's PoE comes from an
  802.3af splitter feeding the brain's 5 V rail (BOM.md,
  optional line). B3's PoE is on its board.
- Power budget is an estimate to verify at build time: the deck
  draws up to about 2.5 W over USB; brain, status screen, and
  stick about 3 W. A PC USB port or a small 5 V USB-C supply
  covers B1. B2 on Ethernet still needs its own 5 V unless the
  PoE splitter option is taken.

### 12.5 The status screen — what it shows

A 2.8-inch 320×240 SPI color LCD (ILI9341 module; its touch
layer is not used) driven by the cradle brain. The D-pad steps
through status pages when the menu is closed:

- **HOME** — the current target, in large type; the current page
  name; a clock.
- **LINKS** — one line per connection: each camera (name, OK or
  DOWN), the ATEM, the stand, the PC (B1/B2), and the network
  (address, Ethernet or Wi-Fi).
- **SWITCHER** — the ATEM's Program input in red and Preview
  input in green, by name. In B2/B3 this comes from the brain's
  own ATEM session; in B1 the app feeds it.
- **CAMERA** — the targeted camera's state as far as its driver
  knows it: moving or stopped, last preset recalled.

Rules: the status screen never shows a secret (§8's rule carries
over). If a data source is absent, the page says so — "PC not
connected" — instead of guessing. In B1 the app composes the
pages and the brain only draws them. In B2/B3 the brain composes
them from its own sessions.

### 12.6 The menu — a feature hub, not a settings corner

Vaughn's direction: the menu is where features live, and it must
be open-ended — new features join the list without a redesign.

- **Entry and exit.** A MENU button opens it; BACK walks out.
  Navigation is the D-pad: up/down moves, right or center-press
  enters, left goes back. Two hard buttons (MENU, BACK) sit
  beside the 5-way switch whose center press is OK.
- **Motion lockout.** Opening the menu sends STOP to the current
  target first. While the menu is open, the joystick is disarmed
  and hold-to-move keys are ignored — menu time is never motion
  time. Closing the menu re-arms the stick only after it has
  rested centered for 200 ms (the §6.5 center-gate, reused).
- **The v1 menu map:**
  - **Target ▸** — the configured targets, current one marked.
    Picking one runs the §7 sequence: STOP, switch, center-gate.
  - **Page ▸** — the configured pages (§13), current one marked.
  - **Brightness ▸** — two sliders. *Deck keys:* a protocol
    command — the family protocol takes a brightness level, the
    same command the §12.1 example drives on the S6. In B1 and
    B2 the app sends it (the app owns the deck); in B2 with no
    PC connected, the item reads "needs the PC." In B3 the
    cradle sends it directly. *Status screen:* the cradle's own
    backlight — always local, always available. Both values are
    stored in config and survive reboots.
  - **Maintenance ▸** — every entry here asks first (below):
    - **Reboot Camera** — acts on the current target camera, and
      the screen names the camera and the method before anything
      fires. What each driver gets: PTZOptics-style HTTP — the
      camera's reboot command, a real feature of that protocol
      family. ONVIF — SystemReboot, part of the standard. VISCA
      over IP — **VISCA has no standard reboot command.** The
      item reads "not available for this camera" for a VISCA
      camera; rebooting one means its own web page, which is
      outside this device. Confirm screen: "Reboot STAGE CAM?
      It will be dark for about a minute." OK fires, BACK
      cancels. After firing, the LINKS page shows the camera
      DOWN, then OK when it answers again.
    - **Reboot Controller** — reboots the cradle's own control
      circuitry (in B1, it resets the cradle input board and the
      app session re-syncs). Confirm screen first. The reboot
      runs the §6.7 boot behavior: STOP to everything, and the
      center-gate before the stick arms.
    - **Reboot Deck** (B3 only) — power-cycles the hosted deck's
      USB port. In B1/B2 the deck belongs to the PC, so the item
      does not appear.
  - **About ▸** — firmware version (§16), config name and
    version, and the deck's model and USB ID as detected.
- **Confirm rule.** Any menu action that changes the room —
  reboots today, anything like them later — shows a confirm
  screen naming exactly what will happen. One press never fires
  a maintenance action.
- **Open-ended by construction.** The menu is a data list in
  firmware: each entry is a label, a kind, and a handler.
  Adding a feature is adding a row, never a redesign. Example
  future entries — EXAMPLES, not commitments: "All cameras
  home," "Meeting timer," "Menu lock," "Stream start/stop"
  (all also in §15).

### 12.7 Mechanical design

- **Layout.** Top face, left to right: the ready deck in its
  pocket; the joystick to its right, in the same APEM-standard
  41.28 mm cutout as Track A (§3.5) — the cradle ships with the
  cheap stick tier, and the Hall stick can drop into the same
  hole later. A raised strip across the front edge carries the
  status screen, tilted up about 15 degrees. The D-pad and the
  MENU/BACK buttons sit at the front-right, under the stick
  hand's thumb reach.
- **Deck pocket — measure first.** The pocket, its retaining
  lips, and its cable notch are dimensions in the print file,
  taken from the purchased deck with calipers at build time.
  The S6's published dimensions were not verified in research;
  nothing gets cut from a listing. The fit is friction plus two
  printed lips — no foam, no glue, and the deck lifts out for
  service.
- **Cable bay.** Every cable lives in a bay under the pocket:
  deck USB to the hub, brain USB to the hub, hub to the rear
  port, the stand lead to its socket. No cable crosses the top
  face.
- **Print approach.** Two-part PETG print, like Track A: a top
  shell and a base, heat-set M3 inserts, opens with a
  screwdriver. The top shell is deck-specific (the pocket); the
  base is shared. A different deck later means reprinting the
  top shell only.
- **Rough size.** Planning numbers only, until the deck is
  measured: top face about 240 × 150 mm; about 35 mm tall at
  the front lip, 60 mm at the back — the same wedge idea as
  Track A, a little wider.

### 12.8 Track B phases

Each phase ends at a gate, as in §9.

**B-Phase 1 — Deck Check on the real deck.** The chosen deck
plugged into the PC, nothing else bought. Deck Check captures
its inputs; the app's driver prototype paints its keys with the
vendor app closed. Gate: our software paints the keys and reads
the presses and knobs.

**B-Phase 2 — B1 cradle.** Print cradle v1. Hub, brain as the
app's USB input device, joystick, D-pad, status screen. The app
reads the cradle controls and feeds the status pages. Gate: a
mock meeting — deck keys, stick, and menu all working through
the app.

**B-Phase 3 — B2 smart upgrade.** The W5500 and the protocol
modules land on the brain (reusing Track A's firmware work
where it exists). Standalone stick, menu, and status with the
PC off; app-and-cradle state sync while it is on. Gate: PC-off
camera and stand control from the cradle.

**B-Phase 4 — B3 spike (experimental).** The P4 board on the
bench. Port the EspUsbHost macro-pad example; test hosting the
S6 end to end — paint, presses, knobs. Gate: it works on the
bench, or B3 is parked and B2 stays the smart track. No cradle
redesign rides on B3: it is a brain swap in the same base.

## 13. Pages — many layouts for the keys (both tracks)

One layout is not enough for a whole room. A **page** is a named
layout: the full key set — pictures and actions — for one job.
Cameras page, ATEM page, Stand page, Macros page. The programmer
builds the pages in the app (§14). The bundle carries them
(§6.3). The device swaps the whole grid by swapping pages.

**How pages switch on the device:**

1. **A page key.** Any key can be assigned the action
   `page-select` — next page, previous page, or one named page.
   Same user-assigns rule as target keys (§7). On Track B's
   6-key deck, one of the S6's three scene keys is the natural
   page key. On Track A, a corner key is the usual choice.
2. **The menu.** Track B: Menu ▸ Page (§12.6). Track A has no
   menu; its page switching is page keys plus the automatic
   binding below.
3. **Automatically, per target.** A page may be **bound** to a
   target. Selecting that target brings its page with it. This
   is the per-target key pages idea (§15) as a mechanism.

**How pages and targets coexist.** They are independent state.
The target says what the joystick drives. The page says what
the keys show. The binding is one-way and optional: target →
page. A manual page change never changes the target, and it
sticks until the next target change. Selecting a target with no
bound page leaves the page alone. Open question QB4 picks the
shipped default.

**How the current page is shown.** Track B: the status screen's
HOME page always names the current page, beside the target.
Track A: the panel's status edge (§3.8) carries the page name,
and a page key's tile can show it too. The key pictures
themselves are the third sign — a page you can see is a page
you are on.

**Storage does not limit pages.** A Track A tile is a 160×160
JPEG, tens of KB; fifteen keys stay well under 1 MB per page,
and the 32 GB card holds thousands of pages. Track B's deck
tiles are 64×64, a few KB each. The bundle format caps a config
at 16 pages — a format constant chosen so a menu list stays
navigable, not a hardware limit.

**Safety: a page change never leaves motion running.** Changing
pages sends STOP first: any hold-to-move action running from a
key stops, because that key may not exist on the new page. The
new page paints, and keys take fresh presses only — a finger
still holding a key through the change does nothing until it
releases and presses again. The joystick is not stopped by a
page change alone; its target did not change. When a page
change arrives as part of a target change, the §7 sequence runs
once and covers both: STOP, switch, center-gate.

## 14. App integration — how PTZ Deck Lite fits the hardware

The hardware and the app are one system with three joints:

**(a) The app gains a driver for the ready-made deck.** This is
the Mirabox-family driver and Deck Check work already on the
app's roadmap. Deck Check learns a deck's inputs by scanning
(press each key, turn each knob, the app records what arrives);
the driver paints the keys using the family's image protocol
(§12.1). With that driver, the cradle's deck is a first-class
surface in the app, exactly as a Stream Deck is today — and the
same driver serves a bare deck with no cradle at all.

**(b) The app talks to the cradle controller.** In B1, the
cradle brain is a USB device to the app: joystick axes, D-pad,
and buttons arrive as inputs, handled by the same assignment
machinery as the app's other surfaces — the user assigns what
the stick and the pad do; the app sends status pages, menu
results, and brightness values back down the link. In B2, the
same link also carries state sync (target and page truth,
§12.2) and the brain's own settings (network, calibration). In
B3, the app programs the cradle brain the way it programs a
Track A deck (§6.6).

**(c) The app is the programmer — an added mode, nothing
removed.** PTZ Deck Lite gains a programming mode for the
hardware, both tracks: lay out pages and keys, assign actions
and targets, render the key tiles, and write the bundle — to a
microSD card, over USB, or over the network (§6.6). Stated
plainly, because Vaughn asked for it plainly: **the programming
role is an added mode. Every current feature of the app — live
control of cameras, the ATEM, decks, dials, the numpad, the web
remote — stays, unchanged.** A hall that never buys hardware
never sees a difference.

**App-side work this implies** (a future app version's scope —
listed here, not built by this plan):

- The deck driver and Deck Check (already roadmapped).
- The cradle USB link protocol, and joystick-surface support in
  the app's input handling.
- A pages editor: multi-layout editing of the button grid.
- Tile rendering at the hardware's sizes (160×160 for Track A;
  64×64 for the S6 class).
- The bundle exporter, plus "Send to deck" over USB and
  network.
- Brightness and reboot actions surfaced in the app, so B1/B2
  menu requests have something to act through.
- Firmware-update push during programming sessions (§16).

## 15. Feature ideas (proposals, not commitments)

Ideas raised by Vaughn and by this design on 2026-12-15. Each
is a proposal. None is promised. Each would be picked, or not,
on its own merits.

- **Meeting countdown / clock on the status screen.** A large
  clock, plus a countdown the operator sets from the menu.
  Helps talks stay on time.
- **Per-target key pages.** Selecting a target brings the key
  layout built for that device. The mechanism is designed in
  §13; the idea here is making it the default behavior.
- **ATEM streaming / recording status on the status screen.**
  When the switcher reports stream or record state, show it on
  the SWITCHER page, so the operator sees it without the PC.
- **One-press "All cameras home."** An assignable key action
  and a menu entry that sends every camera to its home preset —
  the safety move when something looks wrong.
- **App-pushed firmware updates during programming sessions.**
  The app carries the new firmware with it and offers the update
  while it is already connected to program the deck. (The
  update mechanism itself is a requirement, designed in §16;
  the idea is the app-carried delivery.)
- **Menu lock during meetings.** Hold MENU for two seconds to
  unlock the menu, so volunteers cannot wander into Maintenance
  mid-service. The lock re-engages on a timeout. (Open question
  QB6 picks the default if this is built.)

## 16. Firmware updates — easy, quick, and hard to brick

A design requirement (Vaughn, 2026-12-15), for both tracks:
when a problem needs a firmware fix, getting the fix onto the
device must be the easiest part of the day.

- **Two delivery paths, both from the app.** The app — in its
  programmer role (§14) — pushes firmware to the device over
  the network, or over USB when the device is cabled to the PC.
  There is no separate updater tool to find, and no file
  hunting: the app carries the firmware, shows the version it
  is about to install, and asks once.
- **Dual-partition OTA with automatic rollback.** The ESP32
  flash holds two firmware slots. An update writes the
  *inactive* slot; the running firmware is never overwritten.
  On the next boot, the new image must pass its self-check —
  panel up, inputs answering, network stack alive — and mark
  itself valid. If it fails to boot, crashes early, or fails
  the self-check, the bootloader returns to the previous image
  **on its own**. An update cannot brick the unit; the worst
  case is the old firmware still running and the app reporting
  that the update did not take.
- **Recovery with no network.** The same dual-slot image can be
  loaded from a microSD card (insert the card, hold the rear
  button at power-on) or over USB from the app. A card with a
  known-good image is part of the hall kit, next to the spare
  config card (§3.6). A device that cannot reach the network
  can always be brought back.
- **The volunteer flow.** (1) Plug in the network cable or the
  USB cable. (2) In the app, choose "Update firmware" and
  confirm. (3) Watch the device's screen: it shows the update
  arriving, then "Restarting," then its normal keys. (4) Done.
  Config and layouts are not touched — firmware and config live
  in separate places (§6.3), so an update never costs a
  reprogram. If step 3 ends on the old keys with an "update did
  not take" note in the app, the device is still safe to run
  the meeting on.
- **Version visibility.** The running firmware version shows on
  the Track B status screen's About page (§12.6), on Track A's
  boot screen, and in the app whenever the device is connected.
  A troubleshooter can always answer "what is it running?"
  without opening the case.

## 17. Power and network questions (Vaughn, 2026-12-15)

### 17.1 Wi-Fi and Ethernet at the same time

Both interfaces stay up. Ethernet is the primary path. Wi-Fi is
a hot standby, associated and authenticated before it is ever
needed. The behavior:

- Every control session (VISCA, ATEM, stand) runs over Ethernet
  while the link is up. Wi-Fi carries only its own association
  keepalives — near-zero traffic in normal operation.
- If the Ethernet link drops, §8's rule fires first: STOP to the
  current target, stick disarmed. Sessions then re-establish
  over Wi-Fi. Motion never resumes on its own — the operator
  re-centers and pushes again, on whichever path is live.
- The deck answers on both interfaces (an address on each;
  programming pushes and the §6.6 network path accept either).
  The app finds the deck by name on both.
- **Power cost:** the S3's Wi-Fi radio adds roughly 0.5–1 W in
  bursts while associated. The §3.2 budget absorbs it; the
  Phase 1 measurements confirm.
- **The drift interaction:** §2 documents that Wi-Fi activity
  plus flash writes can make the RGB picture drift. Standby
  Wi-Fi keeps the radio mostly quiet, which lowers the risk —
  it does not remove it. The bounce-buffer and XIP settings
  stay mandatory in the firmware plan (§6.1) either way, and
  Ethernet carrying the real traffic is itself part of the
  mitigation.

### 17.2 PoE — confirmed: the Elite's PoE powers the whole deck

Yes. The T-ETH Elite's built-in 802.3af PoE (Class 0, 36–57 V
in) feeds the board's 5 V rail, and everything in the deck runs
from that rail — brain, panel, and backlight included. The
budget (§3.2): brain + Ethernet ≈ 1.5 W, panel + backlight
≈ 2–3 W, joystick, switches, and standby Wi-Fi ≈ 0.5 W —
**about 5 W worst case against the 12.95 W an 802.3af port
guarantees at the device.** Headroom is better than 2×, and
Phase 1 measures the real numbers. No second power supply is
needed or wanted at the hall. USB-C power remains the bench and
Wi-Fi-only fallback (§4.5's caution applies when both are
connected).

The hall-side requirement, restated: the AV desk needs one
802.3af PoE port — a PoE switch or a midspan injector. Many
halls have neither today. That is hall infrastructure, priced
outside this BOM (BOM.md, "Not included"), and it is risk 8 in
§10.

### 17.3 Battery backup — evaluated

**Board support exists.** LILYGO's own T-ETH Elite quick-start
ships an AXP2101 power-management example that reads battery
voltage, and retailer specs list a JST PH 2.0 battery connector
with 500 mA-class charging (research F). So the Elite has a
battery input and a charger-class PMU; no separate charger
module is required for the brain. Two things are NOT yet
proven, and both are Phase 0/1 verification items: that the
battery path can carry the full ~5 W deck load (panel backlight
included) continuously, and the exact charge behavior. The
500 mA-class charge rate means a refill takes hours — fine for
backup duty, useless for daily cycling.

**Runtime estimate** (an estimate, from the §3.2 draw): one
18650 cell, 3.7 V at about 3.2 Ah ≈ 11.8 Wh, gives roughly
10 Wh usable after conversion losses. At 5 W worst case that
is about **2 hours**; at a typical 3.5 W, about **2.5–3 hours**.
The backlight is the main load, so firmware on battery dims
the panel to a set level and the status edge shows ON BATTERY.
Against the actual job — ride through a kicked cable or a
power blip, which lasts seconds to minutes — even a cell half
this size is generous.

**Fit:** an 18650 in a holder (about 65 × 18 mm) or a flat
pouch cell lies in the base bay beside the brain, inside the
§4.4 wedge dimensions. No enclosure change.

**Recommendation: design the provision now; do not populate
the cell in the first build.** Reserve the bay, wire the JST
connector, and design the firmware behavior (dim on battery,
ON BATTERY indication, no change to the motion rules) from the
start. Reasons: (1) a kicked PoE cable kills Ethernet data
too — battery alone buys a lit screen, not control; battery
**plus** the §17.1 Wi-Fi failover is the real ride-through
feature, and the pair should be proven together. (2) A lithium
cell in a hall appliance carries standing duties — a yearly
check, an eventual replacement, no storage in a hot car — that
version 1 does not need. (3) The one unproven electrical fact
(battery path at full deck load) is a Phase 1 measurement;
the provision costs almost nothing now and keeps the option
open without betting the first build on it. Open question QB7
(§11) records the choice.

## Sources

Research run 2026-12-15; full notes in `research/`. Principal
sources: Elgato MK.2 construction — thinkdifferent.blog review and
iFixit guide 181054 (ifixit.com). Open Deck — kbd.news, Hackaday,
github.com/joshr120/open-deck. Keybon cantilever — hackster.io.
PB Deck alignment test — makerworld.com. ESP32-S3 RGB engineering —
displayengineer.com (Espressif data), Espressif ESP32-S3-LCD-EV-Board
BSP (components.espressif.com), atomic14.com board notes.
Glass-deck projects — github.com/catorendal-a11y/tessera-deck,
github.com/DustinWatts/FreeTouchDeck, xda-developers.com.
Board survey — wiki.lilygo.cc (T-ETH Elite, T-ETH Lite),
docs.waveshare.com (ESP32-S3-ETH), espboards.dev pin analyses,
Olimex ESP32-POE user manual (mouser.com), guition.com (RGB pin
cost). Joysticks — APEM HF datasheet (componentsearchengine.com),
DigiKey listings, uelectronics.com JH-D202X datasheet PDF.
Prices and their sources: BOM.md.
Track B additions (2026-12-15 revision; full notes in
`research/E-trackb-cradle.md`): EspUsbHost macro-pad support and
the ESP32 host limits — github.com/tanakamasayuki/EspUsbHost and
its PlatformIO registry page (registry.platformio.org), including
the STREONOR S6 (1500:3006) verification and the 512-byte
full-speed OUT limit. ESPDeck precedent — tmproductions.com.
AKP03 family support and pricing — linuxano.com deck guide,
tradingdeskgear.com roundup. S6 pricing — evidelo.com and
specpicks.com Amazon price tracking. Waveshare ESP32-P4-POE-ETH —
ecksteinshop.com listing. Status display, hub, and D-pad parts —
shillehtek.com, adafruit.com (CH334F hub breakout, product 5997),
digikey.com navigation-switch listings (Alps Alpine SKRH).
