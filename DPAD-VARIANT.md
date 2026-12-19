# PTZ Deck Lite Hardware Deck — D-pad variant addendum

Prepared 2026-12-15, after Vaughn asked whether a D-pad can replace
the joystick. This addendum does not replace DESIGN.md. It prices and
specifies the D-pad path so the choice can be made by hand-feel in
Phase 1 instead of on paper. Nothing here is ordered.

## Recommendation

Build the right-hand control area as a **swappable module bay** with
two top plates:

1. **Analog plate** — the design as written: $8 prototype stick now,
   APEM Hall stick as the finished-deck upgrade.
2. **D-pad plate** — a printed cross over four independent
   microswitches, plus a momentary zoom rocker below it.

Prototype both in Phase 1/2, drive the real ADKIDO camera with each,
and keep the one volunteers handle best. The case, brain, key grid,
target selection, and protocols do not change either way.

## The D-pad that actually gives diagonals

Use a **printed cross rocker over four separate switches**, not a
tiny 5-way navigation switch:

- Four Omron D2F-class microswitches — the same part as the 15 keys,
  about $1.59 each in BOM.md — sit under the four arms of a printed
  cross, roughly 55–65 mm across so a thumb or two fingers can work
  it without looking.
- A center pivot post lets the cross tilt; pressing a corner closes
  two switches at once, so up+left registers as a true diagonal and
  the firmware sends pan+tilt in one combined VISCA drive command,
  same as the joystick path.
- An optional fifth switch under the center is a user-assignable
  press (stop, a preset, whatever the programmer chooses). Per the
  no-auto-assign rule it starts unassigned and does nothing.
- The common $1.95 thru-hole 5-way navigation switch (Adafruit 504,
  https://www.adafruit.com/product/504) is **not** the part for
  this: it is a ~10 mm single-actuator menu switch. Diagonals are
  not a documented behavior, and it is far too small for a hall
  volunteer to find by touch. It would save two dollars and cost
  the diagonal.

## Zoom

A panel-mount **(ON)-OFF-(ON) SPDT momentary rocker** — spring
return to center-off — below the cross. The parentheses matter:
that is the momentary version. A latching ON-OFF-ON rocker would
leave zoom running after release and must not be substituted.
Listings read 2026-12-15 put the momentary part (Multicomp Pro
R13-234I class) at about $2.06:
https://Calycomponents.com/collections/rocker-switches/2.html

## Getting proportional feel back without an analog stick

A D-pad is on/off, but firmware can recover most of the feel:

- **Tap** (press and release quickly): one fine nudge — the timed
  step already in PTZ Deck Lite since v1.1.0.
- **Hold**: motion starts slow and **ramps up** over about a second
  to the programmer-set maximum speed, in small steps. A short hold
  creeps; a long hold sweeps. Release stops instantly, as always.
- **Zoom rocker**: same ramp on the zoom axis.
- Ramp time and maximum speeds are programmer settings in the
  config bundle, not hard-coded. Defaults get tuned on the real
  camera in Phase 2.

What firmware cannot recover: changing speed mid-move by easing
pressure, and twist-zoom while panning with one hand. That is the
analog stick's remaining edge, and it is real for smooth on-air
moves.

## Electrical bonus: the pin budget closes

The analog stick costs 4 GPIO (3 ADC + handle button) and DESIGN.md
§5 is 4 pins over the brain board's advertised count. The D-pad's
seven digital lines (4 directions, center, zoom +/−) join the
existing 74HC165 key chain as a third shift register — **zero extra
GPIO**. On paper that closes the pin overage exactly. Strapping-pin
and PSRAM exclusions still need the Phase 0 worksheet, so this is
relief, not proof. If the swappable bay is built, the ADC pins stay
reserved for the analog plate and the relief only applies to a
D-pad-only build.

Safety carries over unchanged: target switching sends STOP to the
old device first, and the center-gate becomes an all-released gate —
no motion until every direction has been released for 200 ms after
a target change. For the mic stand as target, up/down raise and
lower; left/right do nothing unless the programmer assigns them.

## Arcade stick, honestly

A Sanwa JLF-style arcade lever is digital like the D-pad and gives
natural diagonals, but it is not a drop-in for this case: the
mounting plate is 95 × 53 mm with an 84 × 40 mm bolt pattern and a
24 mm panel hole, and the lever needs depth below and height above
the panel that the sloped wedge does not have (dimensions:
https://core-electronics.com.au/sanwa-8-way-arcade-joystick-ball-top-jlf-tp-8yt-lb-35-white-white.html
and https://jasenscustoms.com/reference/the-frame-design-guide.html).
Genuine Sanwa pricing in the US also runs well above clone-kit
prices. It stays a possible third plate only if the case grows.

## Money

Against the recommended build in BOM.md (about $168 with the $8
prototype stick):

- Remove prototype stick: −$7.85
- Add 4 D2F switches: about +$6.36
- Add momentary zoom rocker: about +$2.06
- Printed cross + pivot: about +$1 filament (ESTIMATE)

**D-pad build total: about $169** — essentially the same as the
prototype-stick build, and about **$242 less** than the finished
APEM Hall build (about $411). The D-pad's saving is against the
finished analog deck, not against the prototype.

## Phase 1 test for this variant

Print the cross and one switch carrier before committing the case:
check corner presses close exactly two switches, center press does
not fire during diagonals, force feels right for a volunteer thumb,
and the ramp makes a held direction usable on the ADKIDO without
overshoot. If the cross feels vague, the analog plate wins and
nothing else in the design was spent on the experiment.
