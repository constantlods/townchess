"""The local player's HUD portrait: a ward intake photo of a hooded patient (judge run 10: the old tile, a close-up of
the player's own hands, read as "a hand thumbnail" next to the reference's face cards).

    tools/.venv/bin/python ue5/tools/textures/patient_card.py [--out ue5/assets/ui]

The player is never seen in first person, so the tile is a mugshot of an anonymous patient: a burlap sack hood with
ragged eye holes, tied at the neck, a stained gown collar and a "WARD B" placard, in front of a height chart, under a
hard flash from the upper left. Everything is computed here (height field -> normals -> two lights, weave and grime
noise), no external asset. Graded like the opponents' tiles (ue5/tools/portraits.py): desaturated warm sepia, a soft
vignette, film grain. Writes T_Portrait_player.png (256 px; drawn at ~62 px, so the shapes are kept large).
"""
import argparse, os

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont
from scipy import ndimage

ap = argparse.ArgumentParser()
ap.add_argument("--out", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "assets", "ui"))
ap.add_argument("--size", type=int, default=256)
a = ap.parse_args()

S = 1024  # work at 4x and downsample (clean silhouettes, no aliasing)
rng = np.random.default_rng(65)
yy, xx = np.mgrid[0:S, 0:S].astype(np.float64) / S  # 0..1, y down


def fbm(octaves, base, seed):
    r = np.random.default_rng(seed)
    out = np.zeros((S, S))
    amp = 1.0
    for o in range(octaves):
        n = base * 2 ** o
        g = r.standard_normal((n + 1, n + 1))
        out += amp * ndimage.zoom(g, S / (n + 1), order=3)[:S, :S]
        amp *= 0.5
    return out / np.abs(out).max()


# ---- background: a dim stained plaster wall with a height chart (lines every "inch", a heavier rule every "foot")
wall = 0.09 + 0.035 * fbm(5, 4, 1) + 0.02 * fbm(3, 16, 2)
for i in range(0, S, 32):
    w = 5 if (i // 32) % 4 == 0 else 2
    wall[i:i + w, :] -= 0.05 if w > 2 else 0.025
alb = np.stack([wall] * 3, -1)

# ---- figure height field: a sack pulled over the head (two slack corners at the top), gathered and tied at the neck,
# sloping shoulders in a gown
cx = 0.5
wob = 0.035 * fbm(3, 3, 3)
# the sack's outline: a cranium ellipse widened at the top into the bag's corners, narrowing to the tie
t = np.clip((yy - 0.12) / 0.55, 0, 1)                       # 0 at the top, 1 at the tie
half_w = 0.25 + 0.04 * np.sin(t * np.pi * 0.9) - 0.15 * t ** 2.2 + wob
top = 0.14 + 0.05 * ((xx - cx) / 0.25) ** 2 - 0.03 * np.exp(-((np.abs(xx - cx) - 0.23) / 0.05) ** 2)  # slack corners
inside = (np.abs(xx - cx) < half_w) & (yy > top) & (yy < 0.70)
u = np.clip(1 - ((xx - cx) / np.maximum(half_w, 1e-3)) ** 2, 0, 1)
head_h = np.where(inside, np.sqrt(u) * (0.75 + 0.15 * (1 - t)) * np.clip((yy - top) / 0.06, 0, 1) ** 0.5, 0)
neck_w = 0.085 + 0.012 * np.sin((yy - 0.69) * 60 + fbm(2, 4, 11) * 3)
neck = np.clip(1 - ((xx - cx) / neck_w) ** 2, 0, None) * ((yy > 0.64) & (yy < 0.80))
neck_h = np.sqrt(neck) * 0.45
# shoulders: a low, sloping trapezius line into the frame's lower corners
shoulder_top = 0.79 + 0.55 * np.clip(np.abs(xx - cx) - 0.07, 0, None) ** 1.4
sh = np.clip((yy - shoulder_top) / 0.12, 0, 1) * np.clip(1 - ((xx - cx) / 0.7) ** 2, 0, 1)
sh_h = np.sqrt(sh) * 0.6
h = np.maximum.reduce([head_h, neck_h, sh_h])
mask_head = (head_h > 0) & (head_h >= sh_h)
mask_neck = (neck_h > 0) & ~mask_head & (neck_h >= sh_h)
mask_body = (sh_h > 0) & ~mask_head & ~mask_neck
mask = mask_head | mask_neck | mask_body
# cloth: slack wrinkles running from the corners and the cranium down to the tie, crumpled where it is gathered
fold = fbm(4, 6, 4)
ang = np.arctan2(xx - cx, 0.70 - yy)
radial = np.sin(ang * 17 + fold * 3.0) * np.clip((yy - 0.30) / 0.35, 0, 1) ** 1.5
crumple = fbm(5, 10, 12)
h += mask_head * (0.035 * fold + 0.035 * radial + 0.012 * crumple)
h += mask_neck * (0.012 * np.sin((xx - cx) * 140 + fold * 6) + 0.03 * crumple)
h += mask_body * (0.05 * fbm(4, 5, 5) + 0.015 * np.sin((xx - cx) * 60 + fbm(3, 4, 13) * 4))
# a V-neck collar on the gown
collar = mask_body & (np.abs(np.abs(xx - cx) - (yy - 0.79) * 0.9) < 0.012) & (yy < 0.95)
h -= collar * 0.02
# the rope tie
rope = mask & (np.abs(yy - 0.675 - 0.008 * np.sin(xx * 50)) < 0.013)
h += rope * 0.03 * (1 + 0.5 * np.sin(xx * 300 + yy * 120))
h = ndimage.gaussian_filter(h, 3.5)

# ---- albedo: burlap sack (weave + grime), off-white gown, a dark rope
weave = 0.5 + 0.25 * np.sin(xx * S * 0.9) * np.sin(yy * S * 0.9)
grime = fbm(5, 5, 6)
sack = np.stack([0.36, 0.29, 0.20], 0)[:, None, None] * (0.8 + 0.25 * weave) * (0.85 + 0.35 * grime)
gown = np.stack([0.30, 0.28, 0.24], 0)[:, None, None] * (0.9 + 0.2 * fbm(4, 8, 7))
for c in range(3):
    alb[..., c] = np.where(mask_head | mask_neck, sack[c], alb[..., c])
    alb[..., c] = np.where(mask_body, gown[c], alb[..., c])
    alb[..., c] = np.where(rope, 0.16, alb[..., c])
# eye holes: ragged dark ovals (the face behind is unlit), a frayed rim; a stitched mouth slit
eyes = np.zeros((S, S), bool)
rag = fbm(4, 20, 8) * 0.25
for ex in (cx - 0.075, cx + 0.085):
    eyes |= (((xx - ex) / 0.042) ** 2 + ((yy - 0.40) / 0.03) ** 2 + rag) < 1
rim = ndimage.binary_dilation(eyes, iterations=10) & ~eyes
stitch = np.zeros((S, S), bool)  # (a stitched mouth read as a cartoon at 62 px: left out)
# old stains: one dark seep under the left eye, a spatter on the gown
stain = np.clip(fbm(4, 10, 9) * 0.8 + 0.5 - np.hypot(xx - cx + 0.06, (yy - 0.48) * 0.6) * 6, 0, 1)
stain2 = np.clip(fbm(4, 14, 10) + 0.4 - np.hypot(xx - cx - 0.22, yy - 0.9) * 7, 0, 1) * mask_body
for c, k in enumerate((0.55, 0.35, 0.3)):
    alb[..., c] *= 1 - 0.5 * stain * mask_head * (1 - k * 0.3) - 0.45 * stain2 * (1 - k * 0.3)
alb[rim] *= 0.55
alb[stitch & mask_head] = 0.10

# ---- lighting: hard flash from the upper left plus a weak fill; cast shadow of the figure on the wall
gy, gx = np.gradient(h * S * 0.9)
n = np.stack([-gx, -gy, np.ones_like(h)], -1)
n /= np.linalg.norm(n, axis=-1, keepdims=True)
key = np.array([-0.75, -0.40, 0.45]); key /= np.linalg.norm(key)
fill = np.array([0.6, 0.1, 0.8]); fill /= np.linalg.norm(fill)
diff = np.clip(n @ key, 0, 1) * 1.5 + np.clip(n @ fill, 0, 1) * 0.2
shade = np.where(mask, diff, 1.0)
# cavity darkening in folds (ambient occlusion from the height field)
ao = np.clip(1 - (ndimage.gaussian_filter(h, 12) - h) * 6, 0.55, 1)
shade *= np.where(mask, ao, 1.0)
# the figure's shadow on the wall, down and to the right of it (the flash is upper left)
shadow = ndimage.shift(mask.astype(float), (S * 0.035, S * 0.06), order=0)
shadow = ndimage.gaussian_filter(shadow, 14)
shade = np.where(mask, shade, 1 - 0.55 * shadow)
img = alb * shade[..., None]
img[eyes] = 0.015  # holes: no light inside
# a falloff from the flash: brighter upper left
img *= np.clip(1.25 - 0.9 * np.hypot(xx - 0.3, yy - 0.25), 0.15, 1.2)[..., None]

# ---- placard on the chest: dark slate, chalk-white letters
im = Image.fromarray((np.clip(img, 0, 1) ** (1 / 2.2) * 255).astype(np.uint8))
d = ImageDraw.Draw(im)
px0, py0, px1, py1 = int(S * 0.33), int(S * 0.84), int(S * 0.67), int(S * 0.97)
d.rectangle((px0, py0, px1, py1), fill=(28, 26, 24))
d.rectangle((px0 + 8, py0 + 8, px1 - 8, py1 - 8), outline=(120, 114, 104), width=4)
fonts = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "assets", "fonts")
try:
    f = ImageFont.truetype(os.path.join(fonts, "CourierPrime-Bold.ttf"), 78)
except OSError:
    f = ImageFont.load_default()
d.text(((px0 + px1) // 2, (py0 + py1) // 2 + 4), "WARD B", font=f, fill=(170, 164, 150), anchor="mm")
# chart numbers at the right edge
try:
    fs = ImageFont.truetype(os.path.join(fonts, "CourierPrime-Regular.ttf"), 44)
except OSError:
    fs = ImageFont.load_default()
for i, lab in enumerate(("6'", "5'6", "5'", "4'6")):
    d.text((S - 20, 128 * i + 6), lab, font=fs, fill=(110, 106, 98), anchor="ra")

# ---- grade: desaturate towards sepia, grain, vignette, downsample
x = np.asarray(im).astype(float) / 255.0
lum = x @ [0.2126, 0.7152, 0.0722]
sep = lum[..., None] * np.array([1.0, 0.86, 0.66])  # warm, like the lamp-lit opponent tiles
x = sep * 0.7 + x * 0.3
x += rng.normal(0, 0.025, lum.shape)[..., None]
v = 1 - 0.6 * np.clip((np.hypot(xx - 0.5, yy - 0.5) - 0.3) / 0.4, 0, 1) ** 1.5
x = np.clip(x * v[..., None] * 0.85, 0, 1)
out = Image.fromarray((x * 255).round().astype(np.uint8)).filter(ImageFilter.GaussianBlur(1.2))
out = out.resize((a.size, a.size), Image.LANCZOS)
os.makedirs(a.out, exist_ok=True)
p = os.path.join(a.out, "T_Portrait_player.png")
out.save(p)
print("wrote", p)
