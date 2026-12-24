# PTZ Deck Touch

An open-source hardware controller for PTZ cameras, built around the
Waveshare ESP32-P4-WIFI6-POE-ETH board. It is the hardware companion to
[PTZ Deck Lite](https://github.com/VaughnCraddock/PTZ-Deck-Lite), the
Windows app: the Lite app runs on the PC, the Touch is the physical
controller with a macro deck, a joystick, and a small status screen.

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

## The family

- PTZ Deck Lite - the Windows PC app.
- PTZ Deck Touch - this project, the hardware controller.
- PTZ Deck Interrogator - the deck profiling tool.
- Stage Box - a two-input video switching appliance (spec above).

The Touch and the Lite app share the same settings file format, so a
configuration designed in one can be used by the other.

## License

GNU Affero General Public License v3 (AGPLv3) - the same
license as PTZ Deck Lite. See the LICENSE file.
