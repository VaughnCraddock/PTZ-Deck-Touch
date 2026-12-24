# PTZ Deck Touch - official Touch software

**Version 1.0.0** - the firmware for the PTZ Deck Touch: a
Stream Dock N3 deck + TK21 stick + bench screen on an
ESP32-P4, working as a direct hardware controller for PTZ
cameras through PTZ Deck Lite on the PC. No vendor software
in the runtime path: the Touch talks to the deck over USB
HID itself, and to Lite over a plain-text event stream on
the consoles.

This tree is the `firmware/` tree of the PTZ-Deck-Touch
repository (the repo also holds the case/CAD work).

## Overview

PTZ Deck Touch is a standalone hardware controller for PTZ
cameras: a physical desk unit with real buttons, knobs, and
a joystick, so running a camera feels like running a camera
- no mouse, no hunting through menus on a PC screen. It
gives the operator a clean on-screen menu, fully assignable
controls (pan and tilt, zoom, preset recall and save,
camera next/previous, boom stand up/down/stop - or left
unassigned; nothing is assigned out of the box, and the
choices are saved on the device), settings kept in step
between the on-device menu and the Touch's own web
interface, and a troubleshooting mode that carries the
full PTZ Deck Relay console. The sections below describe
each piece.

### What it runs on

The firmware is built for a small set of parts that work
together as one unit:

- A modern dual-core microcontroller board with wired
  Ethernet and USB. It is the brain of the unit and hosts
  the macro deck.
- A small color status display module with a rotary dial
  and a push button - the Touch's own screen and menu
  controls.
- An analog joystick module with a D-pad and push buttons -
  the pan/tilt stick, with a click, a D-pad, and extra
  buttons around it.
- A USB macro deck with LCD keys and rotary knobs - the
  grid of picture keys and dials the operator taps and
  turns.

### How it works with PTZ Deck Lite

The Touch links to PTZ Deck Lite on a PC over the network
and streams its control events to it. Lite is the relay to
the cameras: it turns the Touch's controls into camera
commands for network PTZ cameras and for cameras attached
to the PC. Lite's command log is the test surface - every
command the Touch generates is written down there, so the
whole chain can be proven with no camera attached.
Controls that have an assignment send action-level events
("preset 1", "boom up") instead of raw control events;
teaching Lite that action stream is the documented next
step, planned for Lite 3.8.

### How it works with PTZ Deck Interrogator

PTZ Deck Interrogator is the family's profiling tool: run
it on a PC with a new macro deck attached and it captures
how that deck talks - every key, knob, and touch - and
writes the code document and machine-readable profile
needed to support it. Decks profiled that way can then be
added to PTZ Deck Lite and to the Touch.

## Two modes, one firmware

- **TOUCH mode** (boots here) - the product. A clean menu UI
  on the screen, per-control action assignments, settings,
  and a web UI.
- **TROUBLESHOOTING mode** - the stage-6 bench relay,
  exactly as it always behaved: full consoles, dense status
  page, raw event stream, the autonomous deck controller.
  Enter it from the Touch menu (Settings, then
  Troubleshooting) or with the `relay` console command.
  Leave it by **double-tapping the screen board's KEY0**,
  or with the `touch` console command.

## The Touch UI

HOME shows the selected camera, deck and link state,
orientation, IP, and the last action taken. The screen
dial opens the menu (turn = move, PSH = select, KEY0 =
back): **Buttons** (view current assignments), **Settings**
(orientation, link on/off, screen brightness, stick dead
zone), **Troubleshooting** (enter), **About**. The bottom
strip shows DECK / NET / USB activity.

## Assignments

Every control - deck keys 1A-3C, deck knob pushes and
turns, the stick's D-pad, center buttons and KEY, the
screen PSH and KEY0 - can carry one action: pan, tilt,
zoom, preset recall/save 1-8, camera next/prev, boom
stand up/down/stop, or link toggle. **All controls ship
unassigned**; the user chooses, and the choice is saved on
the device (NVS) and survives reboots. Set them on the
web Buttons page or with the console `assign` command;
the on-device Buttons page shows them.

An assigned control emits `EVT v=2 src=action name=<action>
state=down|up` on the link **instead of** its raw event.
Unassigned controls keep emitting the raw `EVT v=1` lines
of the relay core, byte for byte. PTZ Deck Lite 3.7 reads
v=1 and ignores v=2; teaching Lite the v=2 action stream
is the Lite 3.8 follow-up. The stick is never assigned -
it stays the continuous pan/tilt control.

## Web UI

Served by the Touch itself on port 80: a status page, the
Buttons page (a dropdown per control), and the Settings
page. Saves apply live and persist. **There are no
accounts and no sign-in in v1.0.0** - a deliberate omission
for a LAN tool, recorded in DESIGN.md for the owner's
ruling. Anyone who can reach the device's IP can change
its assignments.

## Consoles

Serial (UART0, 115200 8N1) and TCP port 2323 show the same
lines and take the same commands (`help` lists them). The
`log` command does not exist and never will (deck safety
rule, see BENCH-DEVKIT.md in the bench-devkit folder).

## Build and flash (bench)

PlatformIO, ESP-IDF 6.1.1, env `ptz-deck-touch`:

```
pio run -e ptz-deck-touch
```

Flash the merged factory image at 0x0 with esptool, with
`PYTHONIOENCODING=utf-8` and `PYTHONUTF8=1` set (esptool
crashes on cp1252 progress output otherwise), and verify
the hash. The bench board is the ESP32-P4-Module-DEV-KIT;
`sdkconfig.defaults` carries the chip-revision lines the
P4 silicon in use requires - do not remove them.

The screen font is generated by `make_scr_font.py`. If it
is ever regenerated, run the symbol-anchored verification
from the stage-5.5 entry in BENCH-DEVKIT.md before
flashing: a comment in the generator once spliced a glyph
entry out of the compiled table, and file text alone does
not prove what the compiler saw.

## Files

- `src/main.c` - the whole firmware (relay core + product
  layer), heavily sectioned and commented
- `src/key_images.h`, `src/scr_font.h` - generated tables
- `mock_touch.py` - renders the Touch screens to PNG with
  the real font; the v1.0.0 screens were mocked and read
  before the C was written
- `DESIGN.md` - how each requirement of the v1.0.0 spec
  landed, and the open follow-ups
- `RELEASE-NOTES.md` - version history, newest on top

## License

GNU Affero General Public License v3 (AGPLv3) - the same
license as PTZ Deck Lite. See the LICENSE file.
