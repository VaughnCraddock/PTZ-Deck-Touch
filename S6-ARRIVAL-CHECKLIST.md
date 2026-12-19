# STREONOR S6 Mini — buy / arrival checklist

Prepared 2026-12-15 from Vaughn's Amazon screenshots and link
(https://a.co/d/00DsaofY), plus web research this run. Nothing has
been ordered by Quill. Purchase state is Vaughn's to confirm.

## What the screenshots confirm

- 6 LCD picture keys, 3 dials (1 large, 2 small), 3 plain round
  scene buttons under the keys.
- A triangular base bracket / wedge stand.
- The rear USB opening is shaped for a USB Type-A to Type-C
  conversion cable — cable routing and plug depth are cradle-pocket
  dimensions, not afterthoughts. Measure them on the real unit
  before printing the pocket.
- The 3 plain buttons are good fixed page/target keys: they never
  need pictures while the 6 LCD keys change per page.

## Listing facts found (not live-verified on Amazon)

- SpecPicks, sourced from Amazon.com and updated 2026-12-14, lists
  the S6 Mini at $49.99, model S6-WN1, 6 LCD keys + 3 scene keys +
  3 knobs: https://specpicks.com/product/B0GZV7CTCV
- Seller guidance repeated in listings: connect directly to a PC
  USB port with the original cable, preferably USB 3.0, rather than
  through a hub; remove similar stream-controller software first.
- One listing gives dimensions of 18 x 11.2 x 7 cm. Treat that as
  unverified (possibly package size) until the unit is measured.
- Cable contents vary by listing variant (USB-C to USB-C, and in
  some listings also USB-C to USB-A). Check the exact variant in
  the cart before paying.

## The one design risk this raises: the cradle's USB hub

CRADLE-DESIGN.md §3.6 puts the deck behind an Adafruit CH334F hub
so one cable serves deck + brain. The CH334F is a USB 2.0
high-speed (480 Mbps) hub with multi-TT, so the deck's 1024-byte
interrupt endpoint is not a bandwidth problem on paper. But the
seller explicitly warns against hubs, so this becomes an arrival
test gate, not an assumption:

1. Direct to PC first. Confirm identity (expected USB 1500:3006),
   run vendor software once, paint every key.
2. Same tests through the CH334F hub (or any quality powered
   high-speed hub on hand): enumerate, paint all 6 keys, turn all
   3 dials, press all 9 buttons, leave it 30 minutes, replug.
3. Repeat with the brain also on the hub, since that is the real
   cradle topology, and watch for resets or dropped pictures.
4. Only if all of that is clean does the one-cable cradle stand.
   If the deck misbehaves on a hub, the fallback is two rear
   cables (deck direct, brain separate) — a case change, not a
   redesign, and far better learned before printing.

## Arrival session, in order

1. Photograph box, labels, model number, and included cables.
2. Measure body, base bracket angle/depth, rear plug recess, and
   cable bend space with calipers. Record here; these numbers size
   the parametric cradle pocket.
3. Plug direct into a Windows PC. Record USB VID:PID and how it
   enumerates. Expected: 1500:3006.
4. Vendor software once: set brightness, paint 6 distinct key
   pictures, confirm dials and scene buttons. This is the
   reference behavior for the PTZ Deck Lite driver.
5. Deck Check scan: every LCD key, scene button, dial turn both
   ways, dial press if supported. Save the report.
6. Driver proof: paint a test image on each key from our own code
   path (family protocol, per DESIGN.md §12.1), then brightness
   and clear.
7. Hub A/B test as above.
8. Decide QC1 with facts: keep S6, or swap pocket to N4 Pro.

## Before paying, confirm in the cart

- Exact model/variant and that it is the 6-key + 3-knob + 3-button
  unit in the screenshots.
- Price on Vaughn's screen (research price: $49.99 on 2026-12-14).
- Included cables, delivery date, and return window — the return
  window is the insurance if the hub test or protocol proof fails.
