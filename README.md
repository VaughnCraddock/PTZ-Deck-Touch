# PTZ Deck Touch

An open-source hardware controller for PTZ cameras, built around the
Waveshare ESP32-P4-WIFI6-POE-ETH board. It is the hardware companion to
[PTZ Deck Lite](https://github.com/VaughnCraddock/PTZ-Deck-Lite), the
Windows app: the Lite app runs on the PC, the Touch is the physical
controller with a macro deck, a joystick, and a small status screen.

Status: design phase. The case design is at V3.5 and parts for the first
prototype were ordered in December 2026. The firmware is not written yet;
FIRMWARE-ARCHITECTURE.md describes the plan.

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

Printable case files (SolidCraft, STEP, and STL print packs) will be added
as the design is verified against the physical parts.

## The family

- PTZ Deck Lite - the Windows PC app.
- PTZ Deck Touch - this project, the hardware controller.
- Stage Box - a two-input video switching appliance (spec above).

The Touch and the Lite app share the same settings file format, so a
configuration designed in one can be used by the other.
