# PTZ Deck Touch

An open-source hardware controller for PTZ cameras, built around the
Waveshare ESP32-P4-WIFI6-POE-ETH board. The Touch is the controller:
a standalone desk unit that holds the camera settings itself and
drives network PTZ cameras directly, sends commands to a video
switcher, and sends macro commands to a computer - it is built to
take the place of PC camera-control software at the operator's
desk, not to assist it.

[PTZ Deck Lite](https://github.com/VaughnCraddock/PTZ-Deck-Lite),
the Windows app, is the family's PC software. In a Touch setup its
job is the relay: a camera that can only attach to a computer (a
USB or serial PTZ camera) stays plugged into that PC, and the
Touch sends its commands for that camera through Lite. For a
network camera the Touch talks to the camera itself and Lite is
not in the path.

Status: the case design is at V3.5 and parts for the first
prototype were ordered in December 2026. The firmware now
exists: v1.0.0 is complete (see "The firmware" below), and
its source lives in the firmware/ folder of this
repository. FIRMWARE-ARCHITECTURE.md describes the original
plan it grew from.

## What is in this repository

- DESIGN.md - the main design document for the controller and its case.
- BUILD-GUIDE.md - step-by-step construction instructions.
- BOM.md - the bill of materials.
- CRADLE-DESIGN.md - the case cradle design notes.
- PANEL-LAYOUT.md - front panel layout.
- FIRMWARE-ARCHITECTURE.md - the firmware plan: web configuration, OTA
  updates, the status screen, and camera, switcher, and media control.
- SWITCHER-APPLIANCE-SPEC.md - the Stage Box, a companion video switching
  appliance designed to work with the Touch.
- DPAD-VARIANT.md - a D-pad variant of the controls.
- CALIPER-CHECKS-V2.md - measurements to verify against the physical parts.
- SHOPPING-LIST.md and S6-ARRIVAL-CHECKLIST.md - parts sourcing and
  arrival checks.
- bench-devkit/BENCH-DEVKIT.md - notes on the bench development board.
- firmware/ - the PTZ Deck Touch firmware v1.0.0: source,
  design notes, and release notes.

Printable case files (SolidCraft, STEP, and STL print packs) will be added
as the design is verified against the physical parts.

## The firmware

PTZ Deck Touch is a standalone hardware controller for PTZ
cameras: a physical desk unit with real buttons, knobs, and
a joystick, so running a camera feels like running a camera
- no mouse, no hunting through menus on a PC screen.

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

### What it does

- A clean on-screen menu on the status display, walked with
  the dial: a home screen, a Buttons page that shows what
  every control is set to do, Settings, and About.
- Assignable controls. Every key, knob, D-pad direction,
  and button can be given a job - pan and tilt, zoom,
  preset recall and save, camera next/previous, boom stand
  up/down/stop, and more - or left unassigned. The stick
  itself always stays the continuous pan/tilt control.
  Nothing is assigned out of the box; the owner chooses,
  and the choices are saved on the device.
- Settings live in two places that stay in step: the
  on-device menu, and a web interface the Touch serves
  itself, so assignments and settings can be changed from
  a browser on the same network. (v1.0.0 has no sign-in;
  it is a tool for a trusted local network.)
- A troubleshooting mode that carries the full PTZ Deck
  Relay console - the bench tool the firmware grew from -
  with its complete status display and command set, one
  menu step away when something needs diagnosing.

### Where it is headed

The Touch is being built to be the whole controller, in
one box:

- Camera control: the Touch holds each camera's connection
  settings itself and drives network PTZ cameras directly.
- Switcher control: commands to an ATEM or similar video
  switcher - cut, transition, select an input - from the
  same keys and knobs.
- Computer macros: commands to a PC - open an app, move a
  window, play or pause media - for the software side of a
  production desk.

The current firmware works through the link to PTZ Deck
Lite described below; direct camera, switcher, and macro
control are the next major step on its roadmap.

### How it works with PTZ Deck Lite

Lite is the relay for the cameras the Touch cannot reach
on its own. A USB or serial PTZ camera has to plug into a
computer; when it does, the Touch sends that camera's
commands to Lite over the network and Lite passes them to
the camera. Lite is also the Touch's endpoint on the PC
for macro commands. A network camera needs no relay: the
Touch speaks to it directly. Having both installed is
fine - each camera has one controller: the Touch, or the
Touch through Lite.

Today's link already carries the Touch's control events to
Lite over the network, and Lite's command log is the test
surface - every command in the chain is written down
there, so the whole path can be proven with no camera
attached.

### How it works with PTZ Deck Interrogator

PTZ Deck Interrogator is the family's profiling tool: run
it on a PC with a new macro deck attached and it captures
how that deck talks - every key, knob, and touch - and
writes the code document and machine-readable profile
needed to support it. Decks profiled that way can then be
added to PTZ Deck Lite and to the Touch.

## The family

- PTZ Deck Touch - this project, the hardware controller.
- PTZ Deck Lite - the Windows PC app: a controller in its
  own right for PC-only setups, and the Touch's relay for
  cameras attached to a PC.
- PTZ Deck Interrogator - the deck profiling tool.
- Stage Box - a two-input video switching appliance (spec above).

The Touch and the Lite app share the same settings file format, so a
configuration designed in one can be used by the other.

## License

GNU Affero General Public License v3 (AGPLv3) - the same
license as PTZ Deck Lite. See the LICENSE file.
