# mock_touch.py - render the PTZ Deck Touch v1.0.0 screens with
# the REAL scr_font.h glyphs, at the exact geometry the firmware
# renderer will use, so the pages can be read before any C is
# written (the stage-5.3 precedent). Panel 240x320, scale 3.
#
# Geometry (must match main.c):
#   title band y=0 (20 px), text dy=2, title x=6, version x=200
#   content rows: row i band at y=28+i*24 (20 px), text dy=2,
#     left text x=6, right text right-aligned ending at x=234
#   selected row: band bg = TITLE_BG, text white
#   strip band y=296: labels DECK/NET/USB at x=6/86/166,
#     TX dot at gx+48, RX dot at gx+64 (radius 4)
import re, sys
from PIL import Image, ImageDraw

SRC = sys.argv[1] if len(sys.argv) > 1 else 'src/scr_font.h'
OUT = sys.argv[2] if len(sys.argv) > 2 else '.'
SCALE = 3
W, H = 240, 320

txt = open(SRC).read()
glyphs = []
for m in re.finditer(r'\{((?:\s*0x[0-9A-Fa-f]+,?){16})\s*\}', txt):
    vals = [int(v, 16) for v in re.findall(r'0x[0-9A-Fa-f]+', m.group(1))]
    if len(vals) == 16:
        glyphs.append(vals)
assert len(glyphs) == 95, f'glyph count {len(glyphs)} != 95'

def c565(c):
    return ((c >> 11 & 31) * 255 // 31, (c >> 5 & 63) * 255 // 63,
            (c & 31) * 255 // 31)

BLACK = c565(0x0000); WHITE = c565(0xFFFF); GRAY = c565(0x8410)
GREEN = c565(0x07E0); RED = c565(0xF800); YELLOW = c565(0xFFE0)
BLUE = c565(0x001F); TITLE_BG = c565(0x1906); STRIP_BG = c565(0x1082)
DOT_OFF = c565(0x3186)

img = Image.new('RGB', (W, H), BLACK)
dr = ImageDraw.Draw(img)

def text(x, y, s, color):
    for ch in s:
        code = ord(ch)
        if code < 0x20 or code > 0x7E:
            code = 0x3F
        g = glyphs[code - 0x20]
        for gy in range(16):
            bits = g[gy]
            for gx in range(10):
                if bits & (1 << (15 - gx)):
                    dr.point((x + gx, y + gy), fill=color)
        x += 10
        if x >= W:
            break

def band(y, bg):
    dr.rectangle((0, y, W - 1, y + 19), fill=bg)

def title(version='1.0.0'):
    band(0, TITLE_BG)
    text(6, 2, 'PTZ DECK TOUCH', WHITE)
    # version right-aligned ending at x=234 (x=200 only fit the
    # relay's 3-char "6.0"; "1.0.0" there ran off the panel edge)
    text(234 - len(version) * 10, 2, version, WHITE)

def row(i, left, right, color=WHITE, rcolor=None, sel=False):
    y = 28 + i * 24
    band(y, TITLE_BG if sel else BLACK)
    lc = WHITE if sel else color
    rc = WHITE if sel else (rcolor if rcolor is not None else color)
    if left:
        text(6, y + 2, left, lc)
    if right:
        text(234 - len(right) * 10, y + 2, right, rc)

def strip(deck=True, net=True, usb=True):
    band(296, STRIP_BG)
    for g, (name, on) in enumerate((('DECK', deck), ('NET', net),
                                    ('USB', usb))):
        gx = 6 + g * 80
        text(gx, 300, name, GRAY)
        for dx, col in ((48, BLUE), (64, RED)):
            cx, cy = gx + dx, 306
            for yy in range(-4, 5):
                for xx in range(-4, 5):
                    if xx * xx + yy * yy <= 16:
                        dr.point((cx + xx, cy + yy),
                                 fill=col if on else DOT_OFF)

def save(name):
    img.resize((W * SCALE, H * SCALE), Image.NEAREST).save(
        f'{OUT}/mock-{name}.png')
    img.paste(BLACK, (0, 0, W, H))

# HOME
title()
row(0, 'CAMERA', 'Camera 1')
row(1, 'DECK', 'CONNECTED', rcolor=GREEN)
row(2, 'LINK', 'ON', rcolor=GREEN)
row(3, 'ORIENT', 'TOUCH')
row(4, 'IP', '192.168.100.245')
row(5, 'LAST ACTION', '--', color=GRAY)
row(7, 'DIAL OR PSH: MENU', '', color=GRAY)
strip()
save('home')

# MENU (sel = Buttons)
title()
row(0, 'MENU', '', color=GRAY)
row(1, 'Buttons', '', sel=True)
row(2, 'Settings', '')
row(3, 'Troubleshooting', '')
row(4, 'About', '')
row(5, 'Close', '')
strip()
save('menu')

# BUTTONS (view window, sel on first control row)
title()
row(0, 'BUTTONS', 'VIEW', color=GRAY)
btns = [('DECK 1A', 'NONE'), ('DECK 2A', 'PRESET R1'),
        ('DECK 3A', 'NONE'), ('DECK 1B', 'NONE'),
        ('DECK 2B', 'PAN LEFT'), ('DECK 3B', 'NONE'),
        ('DECK 1C', 'BOOM UP'), ('DECK 2C', 'BOOM DOWN'),
        ('DECK 3C', 'BOOM STOP')]
for i, (l, r) in enumerate(btns):
    row(1 + i, l, r, sel=(i == 0))
strip()
save('buttons')

# SETTINGS (sel = ORIENT)
title()
row(0, 'SETTINGS', '', color=GRAY)
row(1, 'ORIENT', 'TOUCH', sel=True)
row(2, 'LINK', 'ON')
row(3, 'BRIGHT', '100%')
row(4, 'DEAD ZONE', '60')
row(6, 'PSH: CHANGE', '', color=GRAY)
row(7, 'KEY0: BACK', '', color=GRAY)
strip()
save('settings')

# TROUBLESHOOTING confirm
title()
row(0, 'TROUBLESHOOTING', '', color=GRAY)
row(2, 'PSH: ENTER', '')
row(3, 'KEY0: BACK', '')
row(5, 'IN RELAY MODE,', '', color=GRAY)
row(6, 'DOUBLE-TAP KEY0', '', color=GRAY)
row(7, 'TO COME BACK.', '', color=GRAY)
strip()
save('trouble')

# ABOUT
title()
row(0, 'PTZ DECK TOUCH', '')
row(1, 'VERSION', '1.0.0')
row(2, 'RELAY CORE', '6.0')
row(3, 'IP', '192.168.100.245')
row(4, 'DECK FW', '')
row(5, 'V3.VSDN3_PXL.02.010', '', color=GRAY)
row(7, 'KEY0: BACK', '', color=GRAY)
strip()
save('about')

print('mocks written')
