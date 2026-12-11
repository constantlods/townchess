"""Wear for the clipboard's game-record sheet (C21, judge run 18 fix 3: "a mug ring, smudges, a crease and pencilled
notes"). The record itself is drawn by the game into a render target (ATCClipboard); M_TC_Paper multiplies it by this
texture, so everything here is a darkening multiplier (white = no change) laid out in the sheet's own coordinates
(1024 x 1365 canvas, header at the top, the move grid from y 330 to 1322, two columns split at x 512).

    tools/.venv/bin/python ue5/tools/textures/record_wear.py [--out ue5/assets/textures/forms]

Kept off the left column's first rows (where every game's moves are written) and light enough that pencil over it still
reads from the seat: a coffee ring at the lower right, graphite smudges where a hand dragged along the left edge, a
diagonal fold with its shadow, grimy handled corners, tally marks in the margin and a faint scrawled note at the foot.
Written stretched to 1024 x 2048 (power of two, full mips); the material samples it with the sheet's UVs.
"""
import argparse, os

import numpy as np
from PIL import Image, ImageDraw, ImageFont
from scipy import ndimage

ap = argparse.ArgumentParser()
ap.add_argument("--out", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "assets", "textures", "forms"))
a = ap.parse_args()
W, H = 1024, 1365
rng = np.random.default_rng(21)
yy, xx = np.mgrid[0:H, 0:W].astype(np.float64)


def noise(scale, seed, octaves=4):
    r = np.random.default_rng(seed)
    out = np.zeros((H, W)); amp = 1.0
    for o in range(octaves):
        n = max(2, int(scale * 2 ** o))
        g = r.standard_normal((n, int(n * W / H) + 2))
        out += amp * ndimage.zoom(g, (H / g.shape[0], W / g.shape[1]), order=3)[:H, :W]
        amp *= 0.5
    return out / np.abs(out).max()


dark = np.zeros((H, W))            # 0 = clean, 1 = full darkening
tint = np.zeros((H, W, 3))         # colour of the darkening (coffee brown, graphite grey, grime)
def add(mask, colour):
    global dark
    m = np.clip(mask, 0, 1)
    w = m / np.maximum(dark + m, 1e-6)
    tint[:] = tint * (1 - w[..., None]) + np.array(colour) * w[..., None]
    dark = np.clip(dark + m * (1 - dark), 0, 1)


# 1. coffee ring: a mug base set down once, slightly off-round, darker at the rim where the coffee dried, a faint fill
#    and a second partial ring where it was set down again
for cx, cy, r, strength, arc in ((760, 1080, 120, 0.42, None), (705, 1150, 118, 0.22, (0.2, 3.6))):
    jit = noise(3, 30 + cx) * 6
    d = np.hypot(xx - cx, (yy - cy) * 1.04) + jit
    rim = np.exp(-((d - r) / 5.0) ** 2) * strength + np.exp(-((d - r + 9) / 10.0) ** 2) * strength * 0.35
    fill = (d < r - 6) * 0.05 * (0.6 + 0.4 * noise(6, 31))
    if arc:
        ang = np.arctan2(yy - cy, xx - cx) % (2 * np.pi)
        rim *= (ang > arc[0]) & (ang < arc[1])
        fill = 0
    add(rim + fill, (0.55, 0.36, 0.20))
# 2. graphite smudges: the side of a hand dragged along the left column's edge and across the foot
sm = np.zeros((H, W))
for (x0, y0, x1, y1, s) in ((40, 420, 70, 980, 0.34), (300, 1180, 620, 1240, 0.22), (520, 520, 560, 760, 0.16)):
    t = np.clip(((xx - x0) * (x1 - x0) + (yy - y0) * (y1 - y0)) / ((x1 - x0) ** 2 + (y1 - y0) ** 2), 0, 1)
    d = np.hypot(xx - (x0 + t * (x1 - x0)), yy - (y0 + t * (y1 - y0)))
    sm += np.exp(-(d / 26.0) ** 2) * s * (0.5 + 0.5 * np.clip(noise(10, 40 + x0), 0, 1))
add(sm, (0.42, 0.42, 0.44))
# 3. a fold across the sheet: a thin dark crease with a soft shadow on its lower side
fy = 0.47 * H + (xx - W / 2) * -0.12
dist = yy - fy
add(np.exp(-(dist / 1.6) ** 2) * 0.30 + np.clip(np.exp(-(np.maximum(dist, 0) / 18.0)) * 0.08, 0, 1), (0.45, 0.40, 0.33))
# 4. handled corners and edges: grime from fingers, strongest at the lower corners where the sheet is lifted
edge = np.minimum.reduce([xx, W - 1 - xx, yy, H - 1 - yy]) / 60.0
corners = sum(np.exp(-((xx - cx) ** 2 + (yy - cy) ** 2) / (2 * 140.0 ** 2)) for cx, cy in ((0, H), (W, H), (W, 0)))
grime = np.clip(np.exp(-edge) * 0.25 + corners * 0.22, 0, 1) * (0.55 + 0.45 * np.clip(noise(8, 50) + 0.4, 0, 1))
add(grime, (0.40, 0.33, 0.24))
# 5. foxing: a few small brown age spots
for _ in range(14):
    cx, cy, r = rng.uniform(80, W - 80), rng.uniform(360, H - 60), rng.uniform(3, 9)
    add(np.exp(-((xx - cx) ** 2 + (yy - cy) ** 2) / (2 * r ** 2)) * rng.uniform(0.15, 0.35), (0.55, 0.38, 0.22))

# 6. pencil: tally marks in the left margin (games played?), a scrawled note at the foot, a circled question mark
pen = Image.new("L", (W, H), 0)
d = ImageDraw.Draw(pen)
for g in range(3):  # three groups of five
    bx, by = 12, 960 + g * 62
    for i in range(4):
        d.line((bx + i * 7, by, bx + i * 7 + 2, by + 34), fill=150, width=3)
    d.line((bx - 4, by + 28, bx + 28, by + 8), fill=150, width=3)
fonts = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "assets", "fonts")
try:
    f = ImageFont.truetype(os.path.join(fonts, "PatrickHand-Regular.ttf"), 44)
except OSError:
    f = ImageFont.load_default()
note = Image.new("L", (760, 70), 0)
ImageDraw.Draw(note).text((4, 4), "he never blinks. do not let him win", font=f, fill=125)
note = note.rotate(2.5, expand=True, resample=Image.BICUBIC)
pen.paste(Image.fromarray(np.maximum(np.asarray(pen.crop((150, 1268, 150 + note.width, 1268 + note.height))), np.asarray(note))), (150, 1268))
d.ellipse((930, 960, 990, 1030), outline=140, width=3)
d.text((946, 962), "?", font=f, fill=140)
p = ndimage.gaussian_filter(np.asarray(pen).astype(float) / 255.0, 0.8)
p *= 0.75 + 0.25 * np.clip(noise(40, 60, 2) + 0.5, 0, 1)  # graphite grain
add(p, (0.30, 0.30, 0.32))

# multiplier = 1 - dark * (1 - tint)
mult = 1 - dark[..., None] * (1 - tint)
mult *= (0.985 + 0.015 * noise(30, 70, 2))[..., None]  # a little paper mottling
img = Image.fromarray((np.clip(mult, 0, 1) * 255).round().astype(np.uint8)).resize((1024, 2048), Image.LANCZOS)
os.makedirs(a.out, exist_ok=True)
p = os.path.join(a.out, "T_RecordWear.png")
img.save(p)
print("wrote", p)
