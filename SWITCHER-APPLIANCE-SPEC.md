# PTZ Deck Stage Box - Mini Switcher Appliance Specification

Working title: "Stage Box" (name not final).
Status: CONCEPT SPEC. Written 2026-12-16 from Vaughn's design session. No parts ordered. No build started.
Project home: `~/workspace/ptz-deck-hardware/` (sits alongside DESIGN.md, FIRMWARE-ARCHITECTURE.md, and the SolidCraft case work in `solidcraft-v2/`).

## 1. Purpose

Build one small appliance for a Kingdom Hall AV position that does the whole video job for a typical meeting:

1. Take in one camera and one computer.
2. Switch between them.
3. Send the chosen picture to the hall screens.
4. Send the chosen picture to the meeting computer as a webcam (for Zoom).
5. Obey the PTZ Deck Touch controller (the macro deck, joystick, and screen unit already designed and cased in this project).

The appliance replaces the role of a Blackmagic ATEM Mini Pro at halls whose real need is small: one camera, one JW Library computer, two destinations. It is NOT a general ATEM replacement for multi-camera production. Section 12 states the limits plainly.

## 2. The meeting it serves

- One camera covers the platform most of the meeting.
- The hall computer runs JW Library. It plays the songs and videos and shows pictures at set points in the meeting.
- The operator switches between CAMERA and COMPUTER. Nothing else is switched.
- The two sources never need to be in sync with each other. Only one is ever on screen.
- The program picture goes to (a) the hall display or projector, and (b) the Zoom congregation on the meeting computer.
- Audio is handled by the hall sound system as today. This appliance is a video device. See section 7 for the audio notes.

## 3. Signal specification

### Inputs

| Input | Connector path | Format | Notes |
|---|---|---|---|
| HDMI IN 1 | HDMI to USB 3.0 capture adapter into the Pi | 1080p60 max, YUYV or MJPEG | For the JW Library computer, or any HDMI source |
| HDMI IN 2 | HDMI to USB 3.0 capture adapter into the Pi | 1080p60 max, YUYV or MJPEG | Spare / second source, for flexibility |
| CAMERA USB | Direct USB (UVC) | 1080p MJPEG/YUYV | USB PTZ cameras (for example the HuddleCam 1080p) plug straight in. No adapter. The appliance also CONTROLS this camera's pan, tilt, and zoom over the same USB connection (UVC Camera Terminal controls; see section 6). |

### Outputs

| Output | Path | Carries |
|---|---|---|
| HDMI OUT | Pi micro-HDMI to the hall display/projector | The selected source (program), full screen |
| USB WEBCAM OUT | Pi USB-C port in USB device (gadget) mode to the meeting computer | The selected source (program), presented as a standard UVC webcam. Zoom and any other app see an ordinary camera. No drivers, no software on the meeting computer. |

### Switching

- Two live sources on the panel at any time: any two of the three inputs. The third input is a hot spare.
- CUT and AUTO (short dissolve) transitions.
- Switching is driven from the PTZ Deck Touch (deck keys, joystick unit screen page) and from a web page the appliance serves, per the pattern already set in FIRMWARE-ARCHITECTURE.md.
- A hardware-feeling fallback: if the Touch is disconnected, the appliance keeps passing the last selected source. It never goes black because a controller went away.

## 4. The computer: which Raspberry Pi, and why

 Researched 2026-12-16 (sources in section 13).

### Recommendation: Raspberry Pi 5, 4 GB

- **USB gadget mode is officially supported on the Pi 5's USB-C port.** Raspberry Pi's own documentation and tutorials cover running a Pi 4 or Pi 5 as a UVC webcam gadget. This is the feature the whole design hangs on, and it is a documented, supported path, not a hack.
- **CPU headroom.** The appliance must decode up to two MJPEG capture streams, composite/switch them, drive an HDMI display, and feed the webcam output at the same time. The Pi 5's quad Cortex-A76 at 2.4 GHz does this with room to spare. This is the deciding factor over the Pi 4.
- **USB bandwidth.** The Pi 4's two USB 3.0 ports share one narrow PCIe lane; two uncompressed 1080p60 streams would not fit through it. The Pi 5's RP1 I/O controller gives the USB ports substantially more total bandwidth. Design rule either way: captures run in MJPEG mode when two are live at once; uncompressed YUYV is for a single live capture.
- **Two micro-HDMI ports**, one used for program out; the second is a free future multiview or confidence monitor.
- **What the Pi 5 does NOT have:** a hardware H.264 encoder (the Pi 4 had one; the Pi 5 dropped it). This design does not need one: the HDMI output is raw frames, and the webcam output passes MJPEG or YUYV. If local recording or direct streaming is ever added, encoding would run in software on the Pi 5 (fine at 1080p) or the design revisits hardware.

### Alternate: Raspberry Pi 4, 4 GB (budget path)

- Also officially supports the USB-C UVC gadget mode.
- Constraints: both captures must run MJPEG; expect less headroom and slightly higher latency; keep the webcam output at 1080p30 if the pipeline feels loaded.
- Bonus: its hardware H.264 encoder exists if a future version records to a USB drive.

### Not chosen

- Pi Zero 2 W: gadget mode works, but it has one slow USB port and nowhere near the CPU for two captures plus switching. It is the right chip for a single-camera UVC-to-HDMI converter (see section 11), not for this switcher.
- Orange Pi / other SBCs: cheaper boards exist and some can run Linux gadget mode, but the documented, community-proven UVC gadget path is a Raspberry Pi path. For a box a volunteer crew depends on, proven beats cheap. (The Orange Pi Zero 3 remains the pick for the separate single-purpose converter appliance.)
- Mini PC (N100 class): more power, but its USB ports are host-only. It cannot present itself as a webcam. It would need an extra capture dongle on the meeting computer to do the webcam job, which breaks the one-cable promise.

### Power note (design requirement)

Gadget mode uses the Pi's USB-C port, which is also its power input. The appliance therefore powers the Pi from an internal 5 V / 5 A supply through the GPIO header pins, and the USB-C cable to the meeting computer carries data (and can take or give a little power, but the design does not depend on it). The official Raspberry Pi USB hub accessory exists for exactly this power-versus-data split and is the fallback pattern.

### Price reality (checked 2026-12-16)

Raspberry Pi raised prices repeatedly through 2026 because of memory costs. Current US list: Pi 5 4 GB is $110 (it launched at $60); Pi 4 4 GB is $100; Pi 5 2 GB is $77.50. Resellers may charge more. Any budget in this spec uses the December 2026 list prices, and they should be re-checked before purchase.

## 5. The HDMI-to-USB capture adapters: which ones, and why

Researched 2026-12-16 (sources in section 13). The chip inside matters more than the brand on the shell.

### The rule: buy the MS2130 chip, avoid the MS2109 chip

- **MacroSilicon MS2130 (USB 3.0):** captures true 1080p60 in uncompressed YUYV or MJPEG, roughly 40 to 70 ms of latency in typical Linux use, works on Linux through the standard uvcvideo driver with no added software. This is the chip this design specifies.
- **MacroSilicon MS2109 (USB 2.0):** the older, cheaper chip in most $10 sticks. It can only do 1080p30, MJPEG only, with roughly 160 to 210 ms of latency, and some listings dishonestly claim 1080p60. Do not buy these for the appliance.
- **Verify on arrival:** plug the adapter into any Linux machine and run `lsusb`. The ID `345f:2130` confirms the MS2130. The ID `534d:2109` means the wrong chip arrived; send it back.

### Named picks

| Pick | What it is | Approx. price (Dec 2026) | Notes |
|---|---|---|---|
| UGREEN capture card, model 25773 | MS2130, USB 3.0, 1080p60 YUYV, no loop-out | about $20 to $40 depending on variant and seller | Independently measured at about 19 ms capture-to-app on a fast host. The value pick with a real brand behind it. |
| Mirabox HSV321 | MS2130, USB 3.0, 1080p60, WITH HDMI loop-out | about $40 to $50 | The loop-out lets the source also feed a local monitor without a splitter. Useful for the computer input at some halls. |
| Hagibis UHC07P | MS2130, USB-C, 1080p60, 100 W power pass-through | about $40 to $46 | The power pass-through variant; handy if a future layout powers devices through the capture path. |
| Elgato Cam Link 4K | Proprietary, USB 3.0, 4K30 / 1080p60 in | $99.99 | The premium anchor. Buy this when "it must just work for years" outranks price. No loop-out. |

Buy two of the same MS2130 model so both HDMI inputs behave identically. Keep one spare MS2130 stick in the AV cabinet; at these prices the spare is cheap insurance.

### Cabling note

The two capture adapters and the camera all land on the Pi's USB ports. Use short, good USB 3.0 cables, strain-relieve every dongle inside the case (section 8), and put the two captures on the Pi's two USB 3.0 ports. The camera goes on a USB 2.0 port if it runs MJPEG (plenty), or shares USB 3.0 planning if it needs YUYV.


## 6. Control: how the Touch runs the appliance

Everything already designed for the PTZ Deck Touch applies. The appliance is one more thing the Touch controls, next to the network cameras and the ATEM it already speaks to.

- The ESP32-P4 in the Touch talks to the appliance over the local network (wired Ethernet preferred) with short commands: select source, cut, auto, camera preset, and so on.
- The appliance reports its state back: which source is live, which inputs have signal, and health (temperature, input lock, gadget connection). The Touch status screen shows the appliance alongside the camera and computer link status, exactly as specified in FIRMWARE-ARCHITECTURE.md.
- USB cameras get their pan, tilt, and zoom from the appliance over UVC controls, driven by the Touch joystick with the same calibration, three speed ranges, and large adjustable dead zone already specified for the joystick. Network cameras keep being driven directly by the Touch over VISCA/ONVIF as before; the appliance does not sit in that path.
- The macro deck's picture keys show source thumbnails: the appliance can hand the Touch small still frames of each input (the ONVIF snapshot pattern from the firmware spec, applied to its own inputs), so the operator sees CAMERA and COMPUTER before taking either one.
- A web page served by the appliance mirrors the controls and holds the settings: input labels, transition length, webcam output format, per-input delay trim (section 7), and firmware update. Settings are also adjustable from the Touch screen through the EC11 dial, per the existing on-device settings design.
- The PC-side macro receiver story is unchanged: PTZ Deck Lite on the hall computer still handles computer macros (window moves, media keys). The appliance handles video. The Touch commands both.

## 7. Audio notes

- HDMI sources carry their audio into the appliance through the capture adapters. When the COMPUTER source is live, its audio (JW Library songs and videos) is available to the appliance.
- The USB webcam gadget standard carries video only. Zoom audio at the hall already comes from the sound system into the meeting computer by its own path, and this design does not change that.
- In the hall, program audio for the screens follows the existing sound-system routing. If a hall wants the appliance to pass the live source's audio out with the HDMI program feed, the pipeline can embed the selected source's audio into the HDMI output; that is a settings option, off by default, because most halls already feed the projector's sound from the mixer.
- Lip sync: with one camera there is no source-to-source sync problem. The camera path and the hall audio path can differ by a small fixed amount. The settings page provides a per-input audio/video delay trim, set once at install with a clap test, and then left alone.

## 8. Fitting the existing PTZ Deck Touch cases

The Touch cases are built and verified (V3.4, SolidCraft): two joined wedge cases, 300 mm wide by 140 mm deep by 143.4 mm high including feet, triangle profile with a 53-degree front face, joined by the four-point M4 mount. Their interiors are fully spoken for: the left case holds the macro controller on its stand supports; the right case holds the ESP32-P4, the screen board, the joystick, and the 40-pin breakout.

Honest finding: the Pi, two capture dongles, and their cabling do NOT fit inside the existing two cases alongside the current contents. Do not force it. Heat and cable bend radius would suffer, and the ESP's finger room (which Vaughn deliberately increased in V3.1) would be lost.

### Design direction: a third matching module

- Add a third wedge module in the same family: same 150 mm width, same 140 mm depth, same triangle profile and 53-degree face, same feet, same vent language (bottom slots plus two vertical upper-back slots), same four-point M4 joining pattern, so it docks to the right of the Controls case (or to the left of the Deck case) and reads as one designed unit, about 450 mm wide overall.
- The module is mostly empty by design: it holds the Pi 5 on standoffs, the two capture dongles strain-relieved in printed cradles, and short internal cables. The Pi's ports face the rear panel: HDMI in 1, HDMI in 2, camera USB, Ethernet (for control and updates), program HDMI out, and the USB-C webcam out.
- Cooling: the Pi 5 gets its official active cooler. The module's vents follow the V3.4 pattern; a quiet 40 mm fan is an option if the bench thermal test (section 10) calls for it. The V3.3/V3.4 vent placement rules apply: keep slots clear of feet, bosses, and cable passages.
- Heat-set inserts: the module's panels use the same standard M3 heat-set insert spec as V3.4 (printed 4.5 mm holes, inserts pressed at assembly, M3 by 8 screws).
- Alternate layout if a third module is unwanted: a low-profile plinth tray under the joined cases holding the same parts. It raises the unit by about 35 to 40 mm and keeps the footprint. The wedge module is preferred because it keeps the working height and the design language.
- The SolidCraft work for this module is a future CAD pass in `solidcraft-v2/`, following the same rules as V3.4: documented part dimensions first, interference verified at 0.0, print on the solid outer side, PETG.

## 9. Software and reliability requirements

The appliance succeeds or fails on behavior, not features. Requirements:

1. **Boot to ready.** Power on, and within about 30 to 45 seconds the last selected source is on both outputs with no login, no desktop, no prompts. The image is built as an appliance image (a GStreamer-based switching pipeline under a small supervisor), not a desktop with an app on top.
2. **Read-only system.** The root filesystem is read-only in normal operation. A power cut at any moment cannot corrupt it. Settings live on a small writable partition.
3. **Watchdog.** A software watchdog restarts the pipeline if a frame stalls; the Pi's hardware watchdog reboots the board if the system itself wedges. Recovery target: picture back within a minute, on the same source, with no human touch.
4. **No surprise updates.** Updates are manual, from the settings page or the Touch, as an A/B image swap with automatic rollback on a failed boot, the same pattern specified for the Touch firmware. Nothing updates itself during the week.
5. **Input behavior.** A source that disappears (computer sleeps, camera unplugged) shows a clean "NO SIGNAL" slate on that input, never a frozen crash frame on program. If the LIVE source disappears, the appliance holds the slate and tells the Touch; it does not auto-switch on its own. The operator decides.
6. **Latency budget.** Camera-to-screen target under about 150 ms end to end; the MS2130 path measures well under that. The webcam output adds no network hop; gadget latency is a frame or two past the pipeline.
7. **Logging.** A simple local log the crew can read from the settings page: boot times, input lock events, watchdog restarts, temperatures. When something misbehaves, the log says what happened.

## 10. Bench gates before any hall use

Do not skip these. Each closes a named unknown from this spec.

1. Pi 5 gadget test: run the USB-C UVC gadget at 1080p (MJPEG and YUYV) into a Windows PC and confirm Zoom shows it as a camera, for a full two-hour soak.
2. Two-capture test: both MS2130 adapters live at 1080p60 MJPEG on the Pi 5's USB 3.0 ports, switching every few seconds for two hours. Watch for the known MS2130 rough edge: an occasional unit lock-up that only an unplug clears. If a dongle locks, the supervisor must detect the stall and the design must survive it (USB port power-cycle via a switched hub is the planned mitigation; verify it works).
3. Thermal test: full pipeline running in the closed third module for two hours; log Pi temperature; confirm no throttling.
4. Power-cut test: pull power mid-meeting-simulation ten times; confirm clean boot to the same source every time.
5. Camera control test: the project's HuddleCam 1080p on the camera input: pan, tilt, zoom, and preset behavior over UVC through the appliance, driven by the Touch joystick, including the vendor extension-unit preset question flagged in the firmware work.
6. Crew test: a volunteer who has never seen the system runs a mock meeting segment from the Touch alone. Any step they cannot do unaided is a design defect, not a training issue.

## 11. Family: where this appliance sits in the project

- **PTZ Deck Touch** (ESP32-P4 controller, cased, V3.4): the hands and eyes. Unchanged.
- **This appliance** (working title Stage Box): the video heart for a one-camera hall.
- **UVC-to-HDMI converter** (smaller sibling, from the same research): a Pi Zero 2 W class board or an Orange Pi Zero 3 turning one USB camera into one HDMI feed, for halls that only need the camera on a screen. About $30 to $70 in parts depending on the board source.
- **PTZ Deck Lite** (PC software): unchanged; runs the hall computer's macros and can drive network cameras directly, as today.
- A hall can adopt in steps: Touch alone with an existing ATEM; Touch plus converter; Touch plus Stage Box. Nothing already built is wasted by any step.

## 12. Honest limits (say these out loud when presenting)

- It is a computer doing an appliance's job. The design in section 9 exists precisely because of that. An ATEM still boots faster, syncs multiple cameras in hardware, and never needs a fan.
- Two live sources is the design center. A third input is a spare, not a third live production source; three simultaneous 1080p decodes plus outputs are beyond the verified plan until bench gate 2 says otherwise.
- No recording and no direct streaming in version 1. Zoom on the meeting computer remains the stream, exactly as halls run today. Recording can come later (the Pi 4's hardware encoder, or software encode on the Pi 5).
- No multiview in version 1. The operator previews on the Touch screen thumbnails. The Pi 5's second HDMI port makes a future confidence monitor possible.
- Prices moved a lot in 2026. Every price in this spec is a December 2026 snapshot, not a promise.

## 13. Bill of materials (December 2026 prices, re-check before buying)

| Item | Pick | Approx. |
|---|---|---|
| Computer | Raspberry Pi 5, 4 GB | $110 list |
| Power | Official 27 W USB-C supply (bench) / internal 5 V 5 A supply (installed) | about $13 to $25 |
| Cooling | Raspberry Pi 5 Active Cooler | about $5 |
| Storage | 32 GB A2 microSD (or USB SSD for the installed unit) | about $10 to $20 |
| Capture x2 | UGREEN 25773 (MS2130) or Mirabox HSV321 (MS2130, loop-out) | about $20 to $50 each |
| Case | Third wedge module, printed PETG, M3 heat-set inserts (V3.4 spec) | filament + inserts, about $15 |
| Cables | Short USB 3.0 and HDMI leads, strain reliefs | about $20 |
| **Total** | | **about $210 to $280** |

For scale: the ATEM Mini Pro sits in the roughly $500 class before the capture and conversion extras this appliance includes. The premium capture variant (two Cam Link 4K instead of MS2130 sticks) brings the total to roughly $370 to $440 and is the no-compromises build.

## 14. Why others would want this (the presentation case)

Written for showing this to LDC AV crews, hall AV teams, and brothers and sisters who run meeting AV and are tired of the current chain of boxes.

1. **One box where four used to be.** Today the chain is: camera converter, capture dongle for Zoom, an HDMI switcher or an ATEM, and a tangle of adapters between them. The Stage Box is the chain, in one case, with one power supply.
2. **It fits the meeting we actually have.** Most halls run one camera and one computer. The big switchers are built for television. This is built for the meeting: two sources, one button, both audiences (the hall and Zoom) served at once.
3. **The controller is the product.** The Touch gives the operator big physical keys with pictures, a real joystick for the camera, and a screen that shows what is connected and what is live. Volunteers who would never open switcher software will run this confidently after one meeting.
4. **A USB camera finally plugs straight in.** USB PTZ cameras are cheaper than HDMI PTZ cameras, but switchers cannot take them. This box takes the USB camera directly, controls its movement over the same cable, and still hands Zoom a normal webcam feed.
5. **No software to open, no account, no subscription, no cloud.** It boots into its job. There is nothing to log into and nothing that expires. In five years it will still boot into its job.
6. **Repairable by the hall.** Every part is off the shelf: a Pi, two capture sticks, printed case parts. If a capture stick dies, a $25 spare from the cabinet fixes it in five minutes. Nothing goes back to a manufacturer.
7. **Open source, start to finish.** The plans, the case files, and the software are open. Any hall can build one, improve it, and share the improvement. That matches how the LDC AV community already works: knowledge moves from hall to hall.
8. **It grows in steps and wastes nothing.** Start with the Touch driving the switcher you already own. Add the converter when a USB camera arrives. Build the Stage Box when the old switcher retires. Each step keeps the steps before it.
9. **The cost of a spare.** At roughly $210 to $280 all in, a hall can build a second one as a hot spare for the price of a single repair on a name-brand switcher. Two boxes, zero single points of failure.
10. **Designed by the people who run it.** The dead zone on the joystick is big because operators asked for it. The screen shows connection status because operators asked for it. The feature list is the crew's list, not a marketing department's.

## 15. Open decisions (Vaughn's, when he is ready)

1. The name. "Stage Box" is a working title only.
2. Third wedge module versus under-tray plinth for the Pi (section 8).
3. Value capture build (MS2130 pair) versus premium build (Cam Link 4K pair).
4. Whether version 1.1 adds recording (USB drive) or stays switching-only.
5. Whether the second HDMI port becomes a confidence monitor output in version 1 or waits.

## 16. Sources for the researched claims

- Raspberry Pi, "USB gadget mode in Raspberry Pi OS" (raspberrypi.com): gadget mode supported on Pi 4 and Pi 5 via the USB-C port; official rpi-usb-gadget package in Raspberry Pi OS Trixie.
- Raspberry Pi, "Plug-and-play Raspberry Pi USB webcam" (raspberrypi.com tutorials): the official UVC gadget walkthrough.
- Raspberry Pi news, December 2025, and PCWorld's November 2026 coverage of the 2026 price rises: Pi 5 4 GB list $110, Pi 4 4 GB list $100, Pi 5 2 GB $77.50 (memory-cost driven).
- ComputingForGeeks, "Best Capture Card for Linux": MS2130 versus MS2109 behavior on Linux, USB IDs 345f:2130 and 534d:2109, uvcvideo support, the MS2130 lock-up rough edge.
- MacroSilicon distributor selection guide: MS2130 is USB 3.0, 4K30 in / 1080p60 capture; MS2109 is USB 2.0.
- plugview.app capture card database: UGREEN 25773 verified as MS2130, 1080p60 uncompressed 4:2:2, measured capture-to-app latency about 19 ms on the test host.
- ThePostFlow capture card roundup, December 2026: Elgato Cam Link 4K at $99.99; UGREEN 1080p60 card at $19.99; UGREEN loop-out card at $39.99.
- Earlier project research (2026-12-16 session): Orange Pi Zero 3 pricing (about $40 on Amazon US for 1 GB; $15 to $25 direct), ODROID-C4 US pricing ($70 to $100 at ameriDroid), ESP32-P4 video limits, and the UVC-to-HDMI converter box prices (ANDYCINE $99, J-Tech $150 class, OBSBOT $159).

Spec written 2026-12-16 by Quill, from Vaughn's voice design session of the same evening. Prices and product claims were checked by web search on that date and are labeled as of that date. Nothing in this spec has been purchased or built yet.
