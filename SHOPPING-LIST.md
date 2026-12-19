# PTZ Deck Touch — Definitive Shopping List

Reconciled 2026-12-15 against CRADLE-DESIGN.md §10 + §10.1
(as updated for the locked brain) and research notes O, P, Q.
This list supersedes the shopping tables inside the design
document for buying purposes. The design document remains
the record of why each part is there.

Price status key:

- **Page-verified** — the price was read on the seller's own
  product page.
- **Listing** — the price was read on a marketplace listing
  or a price roundup. It is not checkout-verified.
- **Estimate** — no verified price exists yet. Treat the
  number as a planning figure.
- **Not checked** — the item is needed, but nobody has
  priced it yet.

---

## A. Required to build — Option 2 configuration (ActionRing N3 deck)

### A1. Main parts

| # | Item | Qty | Price | Status | Where the design uses it |
|---|------|-----|-------|--------|--------------------------|
| 1 | Waveshare ESP32-P4-WIFI6-POE-ETH (SKU 32832) — the brain | 1 | $24.99 at Waveshare's store; $33.59 on Amazon (ASIN B0G2GRWQHT) | Listing (both reads, 2026-12-15; research/O, P) | §3.2. Hosts the deck on its Type-A USB socket. Runs the screen, joystick, menu. Ethernet + integrated PoE + Wi-Fi 6. **Chosen — Vaughn's purchase.** |
| 2 | ActionRing Stream Controller Deck (N3 Black) — the bought deck | 1 | $42.49 | Listing (Vaughn's live Amazon read, 2026-12-15; research/G) | §3.1. The 6 LCD keys, 3 knobs, 3 round buttons. Slides into the channel. Plugs into the brain's USB host socket. |
| 3 | AITRIP 2.0" TFT LCD Display with Rotary Encoder EC11, 2-pack — status screen + menu knob | 1 unit (from a 2-pack) | $15 for the 2-pack (≈ $7.50 per unit) | Listing (Amazon ASIN B0H8Y68C3B, Vaughn's listing, read 2026-12-15) | §3.3. Menu and status display on the faceplate, portrait; the board's EC11 knob is the menu control (turn to scroll, press to select) and its KEY0 button is Back. Menu/status only — never camera video. **Chosen 2026-12-15 (Vaughn's pick). Its display driver is still unverified — the Phase 1 bench check settles it; the Waveshare 2.4" module remains the documented fallback.** |
| 4 | LONELY BINARY Slim Joystick Module (TinkerBlock), 3-pack — joystick + D-pad + menu buttons | 1 pack (3 units: prototype, build, spare) | $19.99 for the pack ($6.67 per unit) | Listing (Amazon ASIN B0HFBXPGB3, Vaughn's listing, read 2026-12-15) | §3.4. Analog stick, diamond D-pad, stick press, 2 small buttons — one board. Covers the old separate D-pad switch and menu button lines at $0. |
| 5 | SparkFun Panel Mount USB-C Extension Cable, 6 inch | 1 | $14.95 | Page-verified (SparkFun, via BOM.md) | §3.6, §11. Brings the brain's Type-C console/programming port to the rear face. |
| 6 | SanDisk Ultra 32 GB microSDHC card | 1 | $16.35 | Page-verified (Walmart, via BOM.md) | §3.8. Holds the config bundle and the golden firmware image in the brain's card slot. |
| 7 | M3 brass heat-set insert + screw assortment | 1 set | ~$12 | Estimate | §10 item 9, §11A. Case joinery: faceplate bolts, shared-wall bolts, shell assembly. |
| 8 | PETG filament, roughly 450 g | 1 | ~$10 | Estimate (filament on hand — not a purchase) | §11, §11A. The printed body: two halves, faceplate, channel fit-test piece. |
| 9 | Wiring and small parts lump — hookup wire, JST leads, pin headers, internal USB lead, terminal hardware | 1 lot | ~$15 | Estimate | §10 item 11. Wire gauges inside this lump: 24 AWG silicone stranded for signals; 20–22 AWG for the 5 V power runs. |

**Out of the build — do not buy for this design:**

- The Adafruit CH334F USB hub board ($4.95 in §10 item 6) is
  **out**. The deck plugs straight into the brain (§3.6).
  The §10 line stays for the record only.
- The Pico-row breakout boards from the S3-board research
  (PiCowbell, Treedix, OSOYOO, Adafruit 5095, DFRobot) do
  **not fit** the locked board's 2×20 header block. Do not
  buy them for this build (§10.1, research/Q).

### A2. Required consumables (§10.1, W-items) — needed, not yet priced

These items appear in no BOM total. Each one is genuinely
needed to go from parts in boxes to a working unit. None
has a checked price, so none is inside the §A3 subtotal.

| # | Item | Qty | Price | Why it is needed |
|---|------|-----|-------|------------------|
| W1 | Ferrule assortment (0.5–1.5 mm²) + ratcheting ferrule crimper | 1 kit + 1 tool | Not checked | Every screw terminal (relay stage, stand lead, bench fanout) takes stranded wire properly only with a crimped ferrule. |
| W3 | Solder + consumables — 0.8 mm solder spool, flux, spare iron tips | 1 set | Not checked | Making up internal leads (deck USB lead, power runs, relay stage) and touching up module header pins. The iron itself is assumed on hand (§D). |
| W4 | Heat shrink tubing assortment (incl. adhesive-lined) | 1 box | Not checked | Insulates splices and relay joints. Strain-relieves the stand lead and internal power runs. |
| W5 | Short Ethernet patch cables, Cat5e/Cat6, ~1–2 m | 2 | Not checked | One for the bench, one for the hall. Nothing — bench test, camera driving, install — happens without one. |
| W6 | USB-C data cables, 1 m class | 1–2 | Not checked | Item 5 in §A1 is only a panel socket. A real cable connects the PC to the cradle for programming; a short one serves bench flashing. |
| W8 | M2.5 screw + standoff assortment (screws, nuts, nylon standoffs) | 1 set | Not checked | The screen board and the joystick module mount with M2.5-class hardware. §A1 item 7 covers M3 only. The modules bring no screws. |
| W9 | Self-adhesive foam pad sheet | 1 sheet | Not checked | §11 specifies a foam pad under the bought deck in its channel (print tolerance + rattle). Cut to size at build time. |

### A3. Required subtotal — Option 2

Counted on the §10 basis: the joystick module at its
per-unit $6.67, filament and estimates as listed, the
§A2 consumables excluded (unpriced).

| Configuration | Brain via Waveshare ($24.99) | Brain via Amazon ($33.59) |
|---------------|-------------------------------|----------------------------|
| Cradle parts, deck excluded | **≈ $107** | **≈ $116** |
| Cradle + ActionRing N3 ($42.49) | **≈ $150** | **≈ $159** |

Checkout reality, stated once: the joystick module is sold
only as a 3-pack at $19.99. The first checkout therefore
runs $13.32 higher than the per-unit figures above —
**≈ $163** all-in for Option 2 with the brain from
Waveshare (≈ $172 via Amazon). The pack also covers the
prototype and a spare, so later builds do not pay it again.
(The AITRIP screen is likewise sold as a 2-pack at $15;
the per-unit figure above already counts one unit of it,
so a first checkout paying for both packs runs ≈ $7.50
higher again — the second board is the spare.)

Screen note (resolved 2026-12-15): item 3 is now the
AITRIP 2.0" TFT + EC11 board in both this list and §10 —
Vaughn's pick, the screen in his layout drawing and the
proposal. It replaces the Waveshare 2.4" module priced
here before and brings the menu knob with it, which also
closes NEW find #2 below. Its display driver is still
unverified; the Phase 1 bench check settles it, and the
Waveshare module stays documented as the fallback (§3.3).

---

## B. Option-dependent

### B1. Option 1 — big-deck swap

| Item | Qty | Price | Status | Note |
|------|-----|-------|--------|------|
| VSDinside N4 Pro Stream Controller (10 LCD keys, 4 knobs, touch bar) — replaces the ActionRing N3 | 1 | $99.99 | Listing (Amazon price via gooddealpicks, read 2026-12-15); $119 at VSDinside's own store | §3.1, §8. Same build, wider channel pocket. |

**Delta over Option 2: +$57.50.**
Option 1 totals: **≈ $207** (brain via Waveshare) /
**≈ $216** (brain via Amazon).

### B2. Option 3 — battery package (adds to Option 2)

The full package from §4.3: charger/boost branch +
TPS2121-class priority mux + protected cell, on the
parallel architecture. Wired power feeds the rail directly;
the battery branch joins only through the mux.

| Item | Qty | Price | Status |
|------|-----|-------|--------|
| Adafruit PowerBoost 1000 Charger — the charger/boost branch module | 1 | $19.95 | Page-verified (adafruit.com, read 2026-12-15) |
| Protected 18650 cell (protected cells run ~70 mm — size the holder for it) | 1 | Not checked | Part of the package estimate below |
| 18650 holder, sized for the protected cell | 1 | Not checked | Part of the package estimate below |
| TPS2121-class priority power mux board | 1 | Not checked | Part of the package estimate below |
| **Package total** | | **~$35–45** | **Estimate** — only the PowerBoost price is verified (research/K) |

**Delta over Option 2: +~$35–45.**
Option 3 totals: **≈ $185–195** (brain via Waveshare) /
**≈ $194–204** (brain via Amazon). Runtime on one cell:
roughly 2–2.5 hours at the full ~5 W draw (§4.3). Never
remove the cell while running on battery. A raw cell never
connects to the 5 V rail directly — the charger/boost
module between holder and rail is mandatory.

### B3. Relay stage — for halls with a direct-wired stand (§6.4)

| Item | Qty | Price | Status |
|------|-----|-------|--------|
| SunFounder 2-Channel DC 5V Relay Module with optocoupler | 1 | $6.79 | Listing (Amazon price via robojax roundup, read 2026-12-15) |
| 3-position screw terminal block (COM / UP / DOWN) | 1 | ~$2 | Estimate |
| **Module build total** | | **≈ $9–10** | |

The discrete build (2× Omron G2R-2 relays + sockets +
terminals, DESIGN.md) runs to **≈ $26**. Either way: the
relays switch the stand transformer's low-voltage side
only, never mains. Read the stand's transformer label and
confirm contact ratings before wiring (§6.4). A hall uses
the relay stage or Sam's serial path — never both (§6.3).

### B4. Bench PoE injector — CONDITIONAL (W7)

| Item | Qty | Price | Condition |
|------|-----|-------|-----------|
| 802.3af PoE injector | 0–1 | Not checked | Buy **only** if no PoE port is available at the bench or the hall desk. The Phase 1 gate must prove the board's PoE-derived 5 V rail under the real ~5 W load (§12). If a PoE port already exists where testing happens, this line is $0. Do not buy blind. |

### B5. Bigger status screen — optional swap (§3.3)

| Item | Price | Status | Note |
|------|-------|--------|------|
| Adafruit 2.8" TFT breakout (ILI9341, SPI) — replaces §A1 item 3 | $29.95 | Page-verified (adafruit.com, read 2026-12-15) | +$22 over the AITRIP board. Bigger text. QC4 in the design is settled on the AITRIP; this stays as the bigger-text alternate. Needs a separate EC11 for the menu knob. |

---

## C. Bench / development — optional

| Item | Qty | Price | Status | Note |
|------|-----|-------|--------|------|
| Geekworm G469 GPIO terminal block breakout | 1 | $12 | Listing (geekworm.com, research/Q) | **Bench-only, for this board only.** It fits the brain's 2×20 block. Its printed Pi labels are wrong in dangerous places — no "GND" terminal is ground, and its "3V3" terminal carries 5 V. Cover the sticker with a Waveshare-accurate label set and wire strictly by pin position (§3.2 pinout). **Never fit it in the final unit wearing its Pi labels.** |
| Dupont jumper leads — male-to-male and male-to-female sets (W2) | 1 set each | Not checked | Bench bring-up (Phase 1/2): wire brain, screen, and joystick module on headers before landing anything on terminals. |
| Spare microSD card (SanDisk Ultra 32 GB) | 1 | $16.35 | Page-verified (Walmart, via BOM.md) | Second config/update carrier and a ready spare for the golden image. The first card is §A1 item 6. |

---

## D. Assumed on hand — flagged, not priced

Do not buy these for the build. Each one must exist on the
bench before its phase starts.

- **Soldering iron** — W3 buys its consumables only.
- **Multimeter** — Phase 1 says "verify with a meter":
  the PoE rail under load, the no-back-feed checks, the
  first battery fit.
- **Calipers** — the channel width (published deck widths
  conflict: 129 vs 131 mm), both boards' screw holes, and
  every must-measure item gate printing on caliper checks.
- **Protractor** — the deck wedge angle (~38° provisional)
  gets a protractor check on the real unit before the
  channel is cut.
- **3D printer** — both Vaughn's printers take every piece:
  the AD5M (220 mm plate) is recommended for the shells;
  the A1 mini (180 mm plate) takes them too and suits the
  fit-test piece and small parts. **Nozzle note: the A1
  mini currently wears its 0.2 mm nozzle. The shells want
  a 0.4 mm nozzle — swap before printing them. The 0.2 mm
  nozzle is ideal for the channel fit-test piece and the
  plunger caps.**

---

## Not in any total

- The hall's PoE switch port (only the §B4 bench injector
  is listed, and only conditionally).
- The 5 V USB adapter — see the NEW find below.
- The camera, ATEM, and stand the station controls.

---

## NEW finds — gaps this reconciliation surfaced

These are **not** established BOM lines. They are flagged
here for a decision, not silently added.

1. **NEW — the 5 V USB power adapter has no BOM line.**
   §4.2's recommended power scheme runs the cradle from a
   plain 5 V USB adapter (5 V / 2 A or better) feeding the
   rail at the rear. No section of §10 or §10.1 lists that
   adapter as a purchasable item. If one is not already on
   the bench, the build needs one. Price not checked.
2. **RESOLVED 2026-12-15 — the discrete EC11 line.**
   This find flagged that the Waveshare-screen path had no
   EC11 line for the menu knob Vaughn directed. The screen
   fix settles it: the build's screen is now the AITRIP
   board (§A1 item 3), whose EC11 knob and KEY0 button are
   on the board itself. A separate EC11 is needed only if
   a fallback screen is ever substituted (§B5).
