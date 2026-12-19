# PTZ Deck Lite Hardware Deck — Bill of Materials

Prices researched 2026-12-15. Every price names its source. A price marked
**page-verified** was read on the retailer's own product page during the
research run. A price marked **listing** was read in a retailer roundup,
marketplace listing, or distributor table. A price marked **ESTIMATE** could
not be verified in this run and is a planning guess only. Stock notes are as
read on 2026-12-15 and will move.

## Recommended build (prototype joystick, PoE, 4.3-inch panel)

| # | Part | What it is for | Specific product | Price | Source |
|---|------|----------------|------------------|-------|--------|
| 1 | Brain board | ESP32-S3 + W5500 Ethernet + built-in 802.3af PoE + native USB-C + microSD slot, all on one board | LILYGO T-ETH Elite (ESP32-S3R8, 16 MB flash, 8 MB PSRAM) | $25.99 | listing — Amazon price as shown in retailer roundups read this run: https://www.itechguides.com/lilygos-t-eth-elite-offers-expansive-connectivity-for-espressif-esp32-s3-projects/ (LILYGO direct listed $23.04 but sold out when checked) |
| 2 | Display panel | 4.3-inch 800×480 RGB panel behind the key grid (touch layer unused in the standard build) | Waveshare 4.3" Capacitive Touch LCD, 800×480, 40-pin FFC | $32.69 | page-verified — RobotShop (listed BackOrder): https://www.robotshop.com/products/waveshare-43-capacitive-touch-lcd-800x480 |
| 3 | Key switches ×17 | One microswitch per key (15) plus 2 spares; keys press these at their edge, never the panel | Omron D2F-series subminiature microswitch (D2F-01F class), pin plunger | ~$1.59 each, ~$27 for 17 | listing — distributor price table read this run: https://www.omo-ic.com/chip/4f/d2f-omron.html (genuine D2F parts run about $1–3 each at US distributors) |
| 4 | Key plungers | Clear caps that slide in the printed grid and show the screen; custom-cut for the panel's ~18.7 mm cell pitch | Clear acrylic sheet, 3 mm, cut into 15 plungers (laser-cut or CNC) | ~$10 | **ESTIMATE** — no sheet price verified this run |
| 5 | Joystick (prototype) | 3-axis stick for pan/tilt/twist-zoom; panel cutout is cut to the APEM 41.28 mm standard so the Hall stick drops in later | JH-D202X-R4 joystick potentiometer, 10K, 3-axis with handle button | $7.85 | listing — mirror retailer page read this run: https://www.laserse.com/p/jh-d202x-r2-r4-5k-electric-joystick-potentiometer-2d-monitor-keyboard-ball-controller-for-photographic-film-accessories-tool/ (Amazon price could not be verified; this is a POTENTIOMETER stick — prototype only) |
| 6 | microSD card | Holds config bundles and key-image tiles | SanDisk Ultra 32GB microSDHC | $16.35 | page-verified via Walmart product read: https://www.walmart.com/ip/667529096 |
| 7 | USB-C panel mount | Brings the brain's USB-C to the back of the case for programming and PC macros | SparkFun Panel Mount USB-C Extension Cable, 6 inch (CAB-15455) | $14.95 | page-verified — SparkFun: https://www.sparkfun.com/panel-mount-usb-c-extension-cable-6.html |
| 8 | Enclosure hardware | Heat-set inserts, screws, standoffs for the printed case | M3 brass heat-set insert + screw assortment | ~$12 | **ESTIMATE** — Amazon listings showed no readable price this run; commodity part |
| 9 | Enclosure plastic | Sloped wedge case + key grid frame, printed in-house | PETG filament, roughly 350 g of a spool | ~$8 | **ESTIMATE** — priced from filament on hand, not a purchase |
| 10 | Wiring and small parts | Hookup wire, JST leads, pin headers, a carrier/perf board for the switch loom | Assorted | ~$15 | **ESTIMATE** |

**Recommended build total: about $168** (about $130 in page-verified or
listing prices, plus about $38 of marked estimates).

Note for Vaughn: this is above the $60–120 guess from the first
conversation. The research is what moved it — real microswitches, a real
panel-mount cable, the SD card, and the small-parts tail add up. The
trims in the variants below are where the money comes back out.

## The joystick decision (the one big-ticket fork)

| Option | Product | Price | Source |
|--------|---------|-------|--------|
| Prototype (in the total above) | JH-D202X-R4 potentiometer stick | $7.85 listing | LaserSE link in the table above |
| **Recommended for the finished deck** | APEM HF52S10 — 3-axis analog Hall effect, 0.5–4.5 V output, panel mount, IP67, 2 pushbuttons | **$251.31** page-verified | DigiKey: https://www.digikey.com/en/products/detail/apem-inc/HF52S10/5210481 |
| Same class, alternate brand | Ruffy HE2, 3-axis analog Hall | $276.56 listing | DigiKey category listing read this run |
| Same class, fingertip USB | HFX33R10 (CH Products core) | $300.30 page-verified | Socoje: https://www.socoje.com/hfx33r10-3-axis-fingertip-hall-effect-joystick-10066 |

Swapping the APEM into the recommended build: **total about $411**.
The panel cutout and the analog wiring are identical for both sticks.
The design deliberately prototypes on the $8 stick and keeps the APEM
as a drop-in upgrade. Do not budget a "cheap Hall stick" — the research
found none that could be verified; the $17-class sticks (e.g. JH-D300X-R2,
$17.31 + $8.09 postage on eBay, page-verified) are potentiometers too.

## Variants for the other big-ticket items

### Brain / network

| Option | Product | Price | Source | Trade |
|--------|---------|-------|--------|-------|
| Recommended | LILYGO T-ETH Elite (above) | $25.99 listing | itechguides link above | One board does brain + Ethernet + PoE + SD. Pin budget for the RGB panel is tight — see DESIGN.md §5 |
| Runner-up | Waveshare ESP32-S3-POE-ETH (S3 + W5500 + PoE module, native USB confirmed) | $20.99 | **search-result figure only** — the opened page (esp32s.com) showed a $16.99–$24.99 variant range without breaking out the PoE price: https://esp32s.com/product/esp32-s3-eth-camera-development-board-poe-rj45-ov2640-ov5640-port-w5500-micro-sd-compatible-with-raspberry-pi-pico-size/ | Cheaper, but its pins are mostly spent on camera + TF + PSRAM; the RGB panel likely does not fit |
| Base board only | Waveshare ESP32-S3-ETH (no PoE module) | $18.91 page-verified | RobotShop: https://www.robotshop.com/products/waveshare-esp32-s3-eth-development-board-10-100m-ethernet-wi-fi-bluetooth-pre-soldered-headers | Needs the PoE module or a splitter for one-cable power |
| Modular fallback | ESP32-S3-DevKitC-1-N16R8 ($13.24, Mouser, out of stock at read: https://www.mouser.com/en/ProductDetail/Espressif-Systems/ESP32-S3-DevKitC-1-N16R8 ) + DIYables W5500 module ($14.99 page-verified: https://diyables.io/products/w5500-ethernet-module ) + UCTRONICS 802.3af splitter to 5 V ($29.66 page-verified, Newegg: https://www.newegg.com/p/0XP-06X3-00038 ) | **$57.89 for the set** | as listed per part | Pins to spare for the panel; three boards and hand wiring; power the brain from its 5 V pin, NOT from the USB-C the PC uses (see DESIGN.md §4.5) |
| Disqualified | Olimex ESP32-POE-ISO ($27.98, DigiKey, out of stock) and every other classic-ESP32 PoE board | — | — | Classic ESP32 has no native USB, so it can never be the USB keyboard. Excluded on that ground alone |

### Display

| Option | Product | Price | Source | Trade |
|--------|---------|-------|--------|-------|
| Recommended | Waveshare 4.3" 800×480 bare panel (above) | $32.69 page-verified | RobotShop link above | Stream Deck-size keys (~18.7 mm cells); the brain drives it directly |
| Bigger keys | Waveshare ESP32-S3-Touch-LCD-7 (7" 800×480, integrated S3) | $36.99 | listing — hackshop.dev price checked Dec 2026: https://www.hackshop.dev/displays (street band $32–40 per atomic14) | ~30.5 mm chunky keys; but it is an integrated board — its S3's pins are spent on the panel, so Ethernet/keys/joystick need expanders, and it has no PoE. A 7-inch build is a different architecture, not a panel swap |
| Middle size | Elecrow CrowPanel 5.0" integrated (800×480) | $48.62 page-verified | RobotShop: https://www.robotshop.com/products/elecrow-crowpanel-50-hmi-esp32-display-800x480-rgb-tft-lcd-touchscreen-w-case | ~21.6 mm keys; same integrated-board caveat as the 7-inch |
| Integrated 4.3 (cheaper build) | Waveshare ESP32-S3-Touch-LCD-4.3 (board + panel + TF slot) | $32.99 page-verified | PiShop.us: https://www.pishop.us/product/esp32-s3-4-3inch-display-development-board/ | Replaces items 1+2 for display duty, but then Ethernet, PoE, keys, and joystick all compete for its few expansion pins. See the cheaper variant below |

### Keys

| Option | Product | Price | Source | Trade |
|--------|---------|-------|--------|-------|
| Recommended | Clear acrylic plungers + Omron D2F microswitches at the key edge (items 3+4) | ~$37 for the set | as above | Nothing presses on the panel; the Open Deck pattern (DESIGN.md §2) |
| Alternate | Clear DSA keycaps, Adafruit 5068, $6.95 per 12-pack (two packs = $13.90, page-verified: https://www.adafruit.com/product/5068 ) on fully transparent MX switches, Gateron KS-9 Clear $4.50 per 10 (Momokai, page-verified: https://momokai.com/products/gateron-ks-9-switches ) | ~$23 for caps + switches | as listed | Standard 19.05 mm grid and a familiar key feel, but switch bodies and stems sit between the screen and the eye; expect a dimmer, partly blocked centre. Kept as the Phase 1 comparison build |
| Not used | Relegendable paper-label caps (Adafruit 5039, $4.95/10) | — | https://www.adafruit.com/product/5039 | The paper label and opaque base block the screen. Wrong mechanism for this deck |

## Cheaper variant (whole build)

Integrated 4.3-inch board ($32.99) + JH-D202X stick ($7.85) + D2F
switches (~$27) + acrylic (~$10 ESTIMATE) + microSD ($16.35) + panel
mount cable ($14.95) + hardware/plastic/wiring (~$35 ESTIMATE) ≈
**about $144**, and it gives up PoE (USB-C power only) and still owes
an answer for Ethernet and key wiring on a pin-poor board. The honest
saving over the recommended build is small. The recommended build is
recommended because it is the one that meets every requirement at
once, not because it is the cheapest pile of parts.

## Track B — cradle build (DESIGN.md §12)

Priced for the **B2 smart cradle** (the recommended Track B
variant). Prices researched in the original run and in the
2026-12-15 revision run; each names its source. Items carried
over from the Track A research say so.

| # | Part | What it is for | Specific product | Price | Source |
|---|------|----------------|------------------|-------|--------|
| 1 | Ready-made deck | The key surface: 6 LCD keys + 3 knobs + 3 scene keys, assembled and tested | STREONOR S6 Mini (USB 1500:3006) | $49.99 | listing — Amazon price per two price trackers checked 2026-12-13/14: https://www.evidelo.com/capture-cards/streonor-s6-mini-stream-controller/ and https://specpicks.com/product/B0GZV7CTCV (Newegg marketplace listings run $84–99.99; Amazon is the planning price) |
| 2 | Cradle brain | Runs the joystick, D-pad, menu, and status screen; speaks the control protocols in B2 | ESP32-S3-DevKitC-1-N16R8 | $13.24 | listing — Mouser, from the Track A research (out of stock at that read; a commodity board, any N16R8-class S3 dev board serves) |
| 3 | Ethernet module | Wired network for the B2 brain; its RJ45 is the cradle's rear port | DIYables W5500 Ethernet module | $14.99 | page-verified — Track A research: https://diyables.io/products/w5500-ethernet-module |
| 4 | Status display | 2.8-inch SPI color LCD for the status pages and menu (touch layer unused; microSD slot on its back) | Generic 2.8" ILI9341 module, 240×320, SPI | $10.99 | listing — ShillehTek, in stock, read in the revision run: https://shillehtek.com/products/2-8-spi-tft-lcd-touch-screen-module-240x320-ili9341-for-arduino |
| 5 | Joystick | Pan/tilt/twist for the cradle; same APEM-standard cutout as Track A | JH-D202X-R4 potentiometer stick | $7.85 | listing — Track A research (LaserSE link in the Track A table) |
| 6 | D-pad | Menu navigation: 4-way + center select in one switch; a printed cross cap sits on it | Alps Alpine SKRH-series 5-way navigation switch | $3.22 | listing — DigiKey category page, in stock, read in the revision run (Adafruit's thru-hole 5-way switch lists at $1.95 on the same page) |
| 7 | USB hub | One rear USB connection splits to the deck and the brain inside the cradle | Adafruit CH334F Mini 4-Port USB Hub Breakout (5997) | $4.95 | page-verified — Adafruit: https://www.adafruit.com/product/5997 |
| 8 | Menu buttons + wiring | MENU and BACK tact buttons, hookup wire, headers, carrier/perf board | Assorted | ~$10 | **ESTIMATE** |
| 9 | Enclosure hardware | Heat-set inserts, screws, standoffs | M3 assortment | ~$10 | **ESTIMATE** |
| 10 | Enclosure plastic | Cradle top shell (deck pocket) + base, printed in-house | PETG, roughly 300 g | ~$8 | **ESTIMATE** — filament on hand |
| 11 | Internal USB leads | Short cables: hub to deck, hub to brain, rear port | Assorted short USB leads | ~$6 | **ESTIMATE** |

**Track B (B2) total: about $139** (about $105 in page-verified or
listing prices, plus about $34 of marked estimates).

### Track B variants

| Variant | Change from the B2 table | Total |
|---------|---------------------------|-------|
| **B1 (PC-hosted)** | Drop the W5500 module (item 3) — the PC provides the network; the brain is USB-only | **about $124** |
| **B3 (host cradle, experimental)** | Replace items 2+3 ($28.23) with a Waveshare ESP32-P4-POE-ETH board — ESP32-P4 + 100 Mbps Ethernet + PoE + high-speed USB host on one board, $24.95 listing (ecksteinshop.com, read in the revision run: https://ecksteinshop.com/us/Waveshare-ESP32-P4-POE-ETH-Development-Board-with-POE-without-KIT-with-100-Mbps-RJ45-Ethernet-32088/WS32088 ) | **about $136**, PoE included |
| B2 + PoE | Add the UCTRONICS 802.3af splitter from the Track A variants ($29.66 page-verified) so the cradle runs off one network cable | **about $169** |

### Track B alternate parts

| Swap | Product | Price | Source |
|------|---------|-------|--------|
| Cheaper deck, confirmed family | AJAZZ AKP03 (6 LCD keys + 3 knobs + 3 buttons) | $43.19 | listing — Amazon, checked 2026-12-14 per tradingdeskgear.com roundup: https://tradingdeskgear.com/best-stream-deck-macro-pad-for-trading/ (3.5★ from ~30 ratings — a riskier buy) |
| Bigger deck, registry-confirmed | VSDinside N4 Pro (10 keys + knobs + touch bar) | ~$99 | listing — project research 2026-12-13 (Amazon read via the homelab fetch); Mirabox-family confirmed in the DeckBridge registry |
| Documented status display | Adafruit 2.4" ILI9341 breakout (2478) | $29.95 | page-verified — Adafruit: https://www.adafruit.com/product/2478 (out of stock when checked in the revision run) |

### Track totals, side by side

| Build | Total |
|-------|-------|
| Track A, recommended (potentiometer stick) | about $168 |
| Track A, with the APEM Hall stick | about $411 |
| **Track B, B1 (PC-hosted cradle)** | **about $124** |
| **Track B, B2 (smart cradle)** | **about $139** |
| Track B, B3 (host cradle, experimental) | about $136 |

Track B's saving over Track A is real but modest in parts. Its
bigger saving is fabrication: the key surface arrives assembled,
so Track A's Phase 1 look-and-feel risk (panel, plungers, fifteen
switches) does not exist on this track.

## Stand relay option (both tracks, DESIGN.md §3.9)

An option, not in any total above. Fits a Track A deck or a
B2/B3 cradle whose hall has a three-wire transformer-fed stand.

| Part | Specific product | Price | Source |
|------|------------------|-------|--------|
| Relays ×2 | Omron G2R-2 DPDT (2 Form C), DC coil — 5 A at 30 V DC contact class | $6.30 each, $12.60 for two | listing — DigiKey, G2R-2 DC24, in stock, read in the revision run: https://www.digikey.com/en/products/detail/omron-electronics-inc-emc-div/G2R-2-DC24/368766 |
| Relay sockets ×2 | Omron P2RF-class through-hole socket for the G2R-2 | $4.14 each, $8.28 for two | listing — DigiKey associated-product price on the G2R-2-SN DC24 page, read in the revision run |
| Terminal block + carrier | 3-position screw terminal block, small carrier/perf board, flyback diodes | ~$5 | **ESTIMATE** |

**Relay option total: about $26.** For a stand whose motor stalls
above about 2.5 A, the design steps up to a 10 A DPDT class
(Omron LY2 class) — that variant's price was not verified in this
run. The relay set is chosen after the stand's transformer plate
is read (DESIGN.md §3.9).

## Not included in any total

- A PoE switch or injector at the hall (the deck needs 802.3af power
  on the cable; most halls will need a small PoE switch or a midspan
  injector — not priced here).
- Ethernet cable, USB-C cable.
- The ADKIDO camera, ATEM, and stand — the deck controls the gear the
  hall already has.
- A second microSD card as a spare config carrier (recommended in
  practice; $16.35 buys the first one).
- Track B: the hall PC itself (B1 and B2 assume the PC the hall
  already runs the app on), and the battery cell if the §17.3
  provision is ever populated (an 18650 and holder — not priced
  in this run).
