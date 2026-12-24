# PTZ Deck Touch - release notes

Newest on top.

## v1.0.0 - 2026-12-24

The first official Touch software. Built on the proven
bench relay (stages 1-6, which stays inside as the
troubleshooting mode) at Vaughn's direction.

- **Two modes.** Boots into TOUCH mode (the product).
  TROUBLESHOOTING mode is the stage-6 relay exactly -
  consoles, dense status page, raw EVT v=1 stream,
  stage-4 controller. Enter from the menu or the `relay`
  console command; exit by double-tapping the screen
  board's KEY0 (450 ms window) or the `touch` command.
- **Touch UI** on the ST7789: HOME (camera, deck, link,
  orientation, IP, last action), MENU, BUTTONS (view
  assignments), SETTINGS, TROUBLESHOOTING, ABOUT. Dial
  turns move, PSH selects, KEY0 goes back. Bottom strip:
  DECK / NET / USB (USB = the PC/Lite link session; SER
  retired from the strip). Screens were mocked to PNG
  with the real font and read before the C was written;
  the mock caught the title version running off the
  panel edge ("1.0.0" does not fit where "6.0" did).
- **Assignments.** 24 assignable controls (deck keys,
  knob pushes/turns, D-pad, center buttons, stick KEY,
  screen PSH/KEY0) x 28 actions (none, pan/tilt, zoom,
  preset recall/save 1-8, camera next/prev, boom
  up/down/stop, link-toggle), persisted in NVS. ALL
  ship unassigned. Assigned controls emit
  `EVT v=2 src=action ...` instead of their raw v=1
  line; camera-next/prev and link-toggle also act
  locally on the device. Unassigned controls are
  byte-identical to stage 6 (Lite 3.7 compatible - it
  ignores v=2; the v=2 consumer is the Lite 3.8
  follow-up).
- **Web UI** on port 80 (ESP-IDF HTTP server): status,
  Buttons (one dropdown per control), Settings
  (orientation, link, brightness, dead zone, camera).
  Saves write NVS and apply live. No accounts in
  v1.0.0 - deliberate, see DESIGN.md.
- **Settings on-device:** orientation bench/touch, link
  on/off, backlight brightness (now real PWM via LEDC,
  10-100%), stick dead zone (now the live value behind
  the link stream, 0-300) - all persisted.
- **Console additions:** `mode`, `touch`, `relay`,
  `assign`, `inject` (synthetic control edge through the
  real routing - the test hook that proved v=2 and the
  KEY0 double-tap), `bright`, `dz`.
- Relay core carried over unchanged in behavior: N3 deck
  driver + init recipe, stage-4 controller (active in
  troubleshooting mode; in Touch mode the deck still
  wakes and paints labels, but presses belong to the
  product), measured TK21 calibration + orientation,
  the 5.5 font fix, Ethernet + dual consoles, EVT v=1.

Bench verification (2026-12-24): boot into Touch mode,
web GET/POST + reboot persistence, v1 regression, v2 via
inject, mode enter/exit by console, KEY0 double-tap via
inject, controller regression in troubleshooting mode -
see DESIGN.md for the verified-vs-hands-on split.
