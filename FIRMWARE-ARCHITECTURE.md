# PTZ Deck Touch — Firmware Architecture

Status: DRAFT for Vaughn's review, 2026-12-16. Built from Vaughn's
requirements given the evening of 2026-12-16 (LDC AV Crew Work chat).
Nothing here is built yet. Open decisions are marked DECISION.
Unproven items are marked GATE.

## 1. Goal

Fit the capabilities of PTZ Deck Lite, plus extras where the hardware
allows, into the PTZ Deck Touch. The Touch runs standalone: deck,
screen, and controller connect to the ESP32-P4 board; the board
connects to the network; the PC is used for programming and for the
macro receiver only.

Brain: Waveshare ESP32-P4-WIFI6-POE-ETH (SKU 32832). 32 MB flash,
32 MB PSRAM, microSD slot, USB 2.0 high-speed host port, 100 Mbps
Ethernet with PoE, ESP32-C6 companion for Wi-Fi 6 / Bluetooth 5.

## 2. Where the software lives

There is no operating system like Windows or Linux. The whole system
is one firmware image: a small bootloader plus our program, built on
FreeRTOS with ESP-IDF. It boots in about a second, straight into
being a camera controller.

Flash partition plan (32 MB):

- Bootloader and partition table.
- App slot A and app slot B (two copies of the firmware, for safe
  updates with automatic rollback).
- Config and image storage (settings JSON, key pictures).
- The microSD card holds larger picture libraries and backups.

## 3. Configuration — web page and JSON transfer

- The Touch serves its own web page at its network address
  (for example ptzdeck.local). Open it in any browser to configure
  buttons, pictures, and features.
- The existing PTZ Deck Lite web editor is a web page already. The
  front end carries over largely as-is. The back end changes: the
  ESP answers instead of the PC app.
- Config is the same JSON the PC app uses. Build the config on the
  computer with the big screen, then upload the JSON and the key
  pictures to the Touch through its web page. Transfer works both
  directions, so a config made on the Touch can come back to the PC.
- Every button, dial, and key starts unassigned. The user chooses
  each assignment and the choice is saved. No default assignments.

## 4. Firmware updates

- OTA update through the web page: upload the new firmware file, it
  lands in the idle app slot, the unit reboots into it.
- If the new version fails to start, the bootloader rolls back to
  the previous version automatically.
- USB flashing from the PC stays as the rescue path.
- Every release carries a version number and release notes, same
  rule as PTZ Deck Lite.

## 5. The 2-inch screen — use it to the full

Screen: AITRIP 2.0-inch TFT with EC11 rotary dial and KEY0 button.
Driver documented as ST7789, 320x240. GATE: the family manual is
internally inconsistent about the 2.0-inch variant; confirm the
driver on the bench when the part arrives.

### 5.1 Status screen (home page)

- Connection to the camera: connected or not, from real command
  answers, never a guess.
- Connection to the ATEM, shown only if an ATEM is set up in
  settings. Bonus from the ATEM protocol: which source is live and
  which is in preview.
- Connection to the computer: green only when the PC-side macro
  receiver has shaken hands and confirmed it is up and running.
- Date and time from network time servers. No battery-backed clock
  chip, so after a power cut the time appears once the network
  answers, which takes seconds.
- Current page or mode name, always visible.

### 5.2 Settings through the dial

- Turn to scroll, press to pick, turn to change, press to save.
- Covers the settings the website has: numbers, toggles, camera
  addresses, assignments. Nothing is web-only.
- Known limits: typing text (names, passwords) letter by letter on
  a character wheel works but is slow, about a minute for a Wi-Fi
  password. Fiddly visual work such as cropping a picture to fit a
  key belongs on the big screen. The dial adjusts everything; the
  website is where heavy typing happens.

### 5.3 Pictures from the SD card

- Browse pictures on the microSD card as thumbnails on the screen.
- Pick a picture, pick which button it belongs on. The firmware
  shrinks and converts it to the format the deck's key screens use.
- Large phone photos are pre-shrunk when loaded, so browsing stays
  quick. The whole flow works on the device, no computer needed.

### 5.4 Camera preview

- ONVIF gives a snapshot address on the camera. The Touch asks, the
  camera returns a JPEG still. Ask a few times a second and the
  screen is a live preview at roughly 2 to 5 frames per second:
  enough to aim the camera and check the shot while driving the PTZ
  with the joystick.
- The P4 has a hardware JPEG decoder, so this is cheap to run.
- Stretch goal: the P4 also has hardware H.264 decoding, so the
  camera's real video stream at full motion may be possible. GATE:
  prove it on the bench before promising it.

### 5.5 Media mode

- A transport page on the screen for PC playback: play, pause,
  stop, forward, back. Built for JW Library songs and videos.
- Path: standard Windows media keys sent through the PC-side macro
  receiver. Deck keys and the dial drive it; dial for volume, press
  to play or pause.
- Honest wrinkle: seeking inside a video may need JW Library to be
  the focused window. The receiver can bring its window forward,
  then send the keys. Next and previous for songs just work.
- When nothing is playing, the page says so. It never pretends.

## 6. Joystick

Stick: Lonely Binary TinkerBlock slim joystick, two analog axes,
click for KEY.

- Calibration: at power-up the firmware samples the resting center
  while nobody touches the stick, and learns the travel extremes
  during use. A settings routine gives an exact calibration: push
  the stick in a slow circle twice, done, saved to the device.
- Three speed ranges, switchable, shown on the screen: fine for
  very small nudges, medium for normal work, high for swinging
  across the hall. VISCA takes a pan and tilt speed value, so each
  range is a mapping, not a hack.
- Really big dead zone: the middle quarter to third of travel does
  nothing, adjustable in settings. This stops camera creep from a
  resting thumb.

## 7. Camera and switcher protocols

These are network messages and port cleanly from PTZ Deck Lite:

- VISCA over IP (the hall ADKIDO 20X: UDP 52381).
- ONVIF (port 2000 on the hall camera), including the snapshot
  preview in 5.4.
- ATEM Ethernet protocol (UDP 9910), including live/preview tally.
- PTZOptics HTTP CGI and OBSBOT OSC, as in the PC app.

The port is a rewrite in C with ESP-IDF. The Go code does not run
on the ESP. The design, the JSON config, and the web editor carry
over.

## 8. PC-side macros

Some jobs live on the computer, not the Touch. Example from
Vaughn's parents' Kingdom Hall: move Zoom's second window onto a
chosen display, press again to move it back.

- AutoHotkey (free, open source, GPL v2 or later) does this job
  well: it can list every window an app owns, find Zoom's meeting
  window, and move it to exact coordinates, with toggle state kept
  in the script. Scripts compile to a standalone exe with Ahk2Exe,
  no install on the hall PC.
- Licensing: PTZ Deck Lite is AGPL v3. AutoHotkey's "version 2 or
  any later version" grant makes combining possible under AGPL v3.
  Cleanest pattern: ship AutoHotkey beside PTZ Deck Lite and run
  scripts as a separate program, with license text and a source
  link included. True embedding exists only through the community
  AutoHotkey_H DLL fork; least maintained, buys nothing.
- Recommendation: built-in actions (window move, media keys,
  keystrokes) are plain Windows system calls. PTZ Deck Lite's Go
  code can do them natively, one codebase, one license. AutoHotkey
  becomes the user layer: any tech at any hall can write a script
  and point a button at it.
- The link: the Touch sends a short command over the network, for
  example "zoom toggle". The PC side runs the action and reports
  success back. That report is what lights the computer status
  green on the status screen (5.1).
- DECISION: does the network listener live inside PTZ Deck Lite on
  the PC (one program, recommended), or inside an AutoHotkey script?
  The macro protocol design is its own conversation with Vaughn.

## 9. Gates before this is real

1. GATE, the big one: the ESP as USB host to the Stream Dock,
   speaking the deck's protocol (EspUsbHost on the real P4 with the
   real deck). This spike decides everything else.
2. PoE rail under real load, about 5 W.
3. Screen driver bench check (ST7789 inconsistency, section 5).
4. ONVIF snapshot preview rate on the hall camera.
5. Macro receiver handshake and status reporting end to end.

## 10. Open decisions for Vaughn

- DECISION: macro listener home (section 8).
- DECISION: battery-option and relay parts documented modeling
  (still open from 2026-12-16).
- DECISION: corner rounding model check, 5 mm or 10 mm (still open
  from 2026-12-16).

## Sources

Vaughn's requirements, LDC AV Crew Work chat, evening of
2026-12-16. Board and part facts from the documented-measurement
reports in solidcraft-v2/ (DECK-DOCUMENTED.md, ESP-DOCUMENTED.md,
JOYSTICK-DOCUMENTED.md, SCREEN-DOCUMENTED.md,
BREAKOUT-SPACE-CHECK.md). AutoHotkey and PowerToys comparison from
web research the same evening.
