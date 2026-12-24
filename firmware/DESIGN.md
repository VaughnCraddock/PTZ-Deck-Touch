# PTZ Deck Touch v1.0.0 - design record

How Vaughn's v1.0.0 spec (2026-12-24, ~02:10 EST; the
requirements file is `TOUCH-V1-SPEC.md` in the
ptz-deck-hardware folder) landed in the firmware, decision
by decision. The bench record for the relay core this
builds on is `BENCH-DEVKIT.md` in the bench-devkit folder.

## The spec, point by point

**Fresh version line, built from the stage-6 relay.**
v1.0.0 is a new project (`ptz-deck-touch`) whose `main.c`
starts from the stage-6.0 relay source, so every proven
driver carries over untouched in behavior: the N3 deck
driver and init recipe, the stage-4 controller, the
measured TK21 calibration and orientation handling, the
screen driver WITH the 5.5 font fix (the fixed
`make_scr_font.py` and its generated header came across
verbatim - glyph table verified 95 entries, 0x5C labeled
"backslash", the 0x5D entry intact; the font was not
regenerated for this build, so the splice trap had no
way back in), Ethernet + dual consoles, and the EVT v=1
stream.

**Two modes.** One firmware. TOUCH mode is the product
and boots active. TROUBLESHOOTING mode is the relay:
same consoles, same dense status page, same raw stream,
same controller. Entry: the Touch menu's Troubleshooting
page (PSH to enter), or the `relay` console command.
Exit: **KEY0 double-tap** (two KEY0 presses within
450 ms, detected in the screen-input path; the single
taps still emit their normal v=1 lines, so the exit is
purely additive), or the `touch` console command. The
mode is session state, not persisted - a reboot always
lands in the product.

One deliberate consequence: in Touch mode the stage-4
controller's press-to-paint behavior is gated off (the
deck's inputs belong to the product there). The
controller's connect recipe and keep-alive still run in
both modes, so the deck wakes and paints its key labels
either way; only the input reactions differ.

**Touch UI.** The existing band renderer and font, a new
page composer: rows of {left, right} at pitch 24 from
y=28, diffed against the previous frame. All six screens
(HOME, MENU, BUTTONS, SETTINGS, TROUBLESHOOTING, ABOUT)
were mocked to PNG with the real font glyphs
(`mock_touch.py`) and read before the C was written -
the mock caught the title version "1.0.0" clipping off
the panel's right edge at the relay's old x=200 slot; it
is right-aligned now. HOME carries product name +
version (title band), selected camera, deck/link state,
orientation, IP, and last action. The strip's third
group is USB (the PC/Lite link session: EVT traffic out,
console activity in) - SER retired per Vaughn. The menu
is deliberately sparse: at most 11 short rows against
the relay page's 14 dense ones.

While a menu page is open, the screen dial/PSH/KEY0
drive the menu and emit no link events. On HOME, a
dial turn or an unassigned PSH opens the menu; PSH/KEY0
with an assignment fire that assignment instead (press
and release both routed, like any other control).

**Assignments.** 24 controls x 28 actions, stored as a
24-byte blob in NVS namespace "touch" (append-only
ordering, so future firmware never scrambles saved
choices). All ship as `none` - the standing
no-auto-assign rule. Routing is a single gate
(`touch_route_control`) that every input path passes
through - deck reports, stick buttons, screen controls -
so physical and injected inputs behave identically.
An assigned control emits
`EVT v=2 src=action name=<action> state=down|up`
instead of its raw v=1 line; knob turns fire as a
down+up pulse (a detent has no hold). Two actions also
act locally: camera-next/prev cycle the selected camera
(persisted), and link-toggle flips the link with the
v=2 edges kept paired (down lands on the newly-live
side when turning on; down+up precede the goodbye when
turning off; the toggle's own up edge is consumed).
Unassigned controls are byte-identical to stage 6.

**The stick is not assignable.** It stays the continuous
pan/tilt control and always speaks v=1 - the spec's
vocabulary applies to buttons, and Lite's continuous
drive depends on the stick stream as-is.

**Web UI.** ESP-IDF HTTP server, port 80, plain
server-rendered pages (no framework, no client JS):
`/` status, `/buttons` (one select per control over the
full vocabulary), `/settings` (orientation, link,
brightness, dead zone, camera). Saves write NVS and
apply live through the same helpers the console and
menu use; pages read live state on every load. Form
bodies are parsed in place; the Buttons page is sent in
small chunks (24 selects x 28 options overflow any
single sane buffer).

**No accounts in v1.0.0 - deliberate.** The web UI has
no sign-in and no auth of any kind: anyone who can
reach the board's IP can change its assignments. That
is recorded here as an open ruling for Vaughn, not a
feature: the device lives on the home LAN today, and
v1.0.0 chose a working tool over an invented account
system. If the ruling changes, the natural shape is the
project's standing account pattern (admins create
accounts, one-time temp password, profile self-service).

**Settings.** Orientation (the relay's existing NVS
key), link on/off (session state, as in stage 6),
brightness (now real: LEDC PWM on the backlight pin,
10-100%, persisted; plain GPIO on/off remains the
fallback if LEDC refuses), dead zone (now the live
value the link stream uses, 0-300, persisted; 60 is
the factory default stage 6 shipped), camera index
(1-4, persisted; a label until a camera consumer
exists). All four surfaces - menu, console, web -
write the same NVS keys through the same helpers.

**`inject`.** A console test hook: `inject <control>
down|up` pushes a synthetic edge through the exact
routing physical inputs take (screen PSH/KEY0 go to the
UI handlers, menu semantics included). It exists so the
v=2 stream and the KEY0 double-tap are provable from a
script; the physical feel of both stays a hands-on
check.

## Follow-ups (not in v1.0.0)

- **Lite 3.8**: teach PTZ Deck Lite the EVT v=2 action
  stream (it currently parses v=1 and ignores v=2, so
  assigned controls are invisible to Lite 3.7 beyond
  their local effects). Until then, assignments are a
  device-side feature: local actions work, and the v=2
  lines are on the wire for any listener.
- **Web auth**: Vaughn's ruling (see above).
- **On-device assignment editing**: the Buttons page is
  view-only in v1.0.0 by design (the web page and the
  console are the editors); a menu editor is a natural
  v1.1.
- The Touch product requirements recorded during the
  relay work (built-in stick calibration wizard,
  circle-gesture auto-cal, auto dead zone proposal)
  remain future work, per the spec's scope.

## Verified vs hands-on (2026-12-24 bench)

Verified by log / HTTP / console on the bench board
(2026-12-24; build 106.6 s, factory image 998,672 B,
SHA-256 FB2504B756BF...6D9A5, flashed at 0x0 with the
hash verified; first screen draw 37,446 us for 19 band
pushes): boot into Touch mode (v1.0.0 banner, web live
line, "[scr] Touch UI (HOME) live"), all 24 controls
listed unassigned on a fresh NVS, web GET /, /buttons,
/settings plus POST assignment (deck-2a -> zoom-in) and
POST settings (dz 123, bright 90, camera 2) read back
live, cross-checked on the console, and still in effect
after a reboot (NVS) - 15/15 web checks passed, factory
state restored afterwards; EVT v=1 regression (hello
"state=on orient=touch", stick at rest x=0 y=0,
goodbye), EVT v=2 via inject (preset-recall-1 down/up
with no v=1 line for that control) and v=1 restored
after unassign; troubleshooting enter/exit by console;
KEY0 double-tap exit via inject (a single tap correctly
did NOT exit); stage-4 controller regression in
troubleshooting mode (recipe + keep-alive + six key
repaints); zero panics or watchdogs in any log. The
board was left in Touch mode, link off, all controls
unassigned, brightness 100, dead zone 60, camera 1.

Awaiting Vaughn's hands: physical menu navigation feel,
the physical KEY0 double-tap, stick feel, brightness
levels on the real panel, and any real camera move
(the PTZ cameras live at the hall).
