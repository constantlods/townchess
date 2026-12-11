"""Worn-UI overlays for the HUD (C21, judge run 18 fix 8: "grit on the HUD panels and a stained patient card", as in the
reference's scuffed dark-glass cards).

    tools/.venv/bin/python ue5/tools/textures/hud_wear.py [--out ue5/assets/ui]

T_HudGrit.png (256 px, tiles): dust specks, soot smears and a few fine pale scratches, as colour + alpha; ATCHUD::Plate()
draws it over every panel at a low opacity, offset by the panel's position so no two panels show the same patch.
T_CardStain.png (256 px, not tiled): an old photo's wear over the portrait tiles: a coffee tide-line across one corner,
foxing, a crease and rubbed, lightened corners. Both stay under the text (drawn before it) and keep alpha low over the
middle of the panels so names, ratings and clocks read as before.
"""
import argparse, os

import numpy as np
from PIL import Image
from scipy import ndimage

ap = argparse.ArgumentParser()
ap.add_argument("--out", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "assets", "ui"))
a = ap.parse_args()
N = 256
rng = np.random.default_rng(8)
yy, xx = np.mgrid[0:N, 0:N].astype(float)


def tile_noise(freq, seed):
    """Tileable smooth noise: sum of random periodic sines."""
    r = np.random.default_rng(seed)
    out = np.zeros((N, N))
    for _ in range(24):
        fx, fy = r.integers(-freq, freq + 1, 2)
        ph = r.uniform(0, 2 * np.pi)
        out += np.sin(2 * np.pi * (fx * xx + fy * yy) / N + ph) / max(1, np.hypot(fx, fy))
    return out / np.abs(out).max()


def save(rgb, alpha, name):
    im = np.dstack([np.clip(rgb, 0, 1), np.clip(alpha, 0, 1)])
    p = os.path.join(a.out, name)
    Image.fromarray((im * 255).round().astype(np.uint8), "RGBA").save(p)
    print("wrote", p)


os.makedirs(a.out, exist_ok=True)

# ---- grit (tileable). On dark glass what shows is pale: a dusty haze and fingerprint smears that catch the light,
# pale dust specks, a few dark flecks, and short straight hairline scratches
haze = np.clip(tile_noise(5, 1) * 0.6 + tile_noise(13, 2) * 0.4, 0, 1) * 0.22
specks_l = np.zeros((N, N)); specks_d = np.zeros((N, N))
for i in range(260):
    cx, cy, r = rng.uniform(0, N), rng.uniform(0, N), rng.uniform(0.4, 1.3)
    dx = (xx - cx + N / 2) % N - N / 2
    dy = (yy - cy + N / 2) % N - N / 2
    g = np.exp(-(dx ** 2 + dy ** 2) / (2 * r ** 2)) * rng.uniform(0.3, 0.8)
    if i % 3: specks_l = np.maximum(specks_l, g)
    else: specks_d = np.maximum(specks_d, g)
scratch = np.zeros((N, N))
for _ in range(6):
    x0, y0 = rng.uniform(0, N, 2)
    ang = rng.uniform(-0.35, 0.35) + (np.pi / 2 if rng.random() < 0.3 else 0)
    L = rng.uniform(20, 60)
    t = np.linspace(0, 1, 300)
    px = (x0 + np.cos(ang) * L * t) % N
    py = (y0 + np.sin(ang) * L * t) % N
    m = np.zeros((N, N)); m[py.astype(int) % N, px.astype(int) % N] = 1
    scratch = np.maximum(scratch, ndimage.gaussian_filter(m, 0.45, mode="wrap") * 1.6 * rng.uniform(0.4, 0.9))
scratch = np.clip(scratch, 0, 1) * 0.4
pale = np.clip(haze + specks_l * 0.5 + scratch, 0, 1)
dark = np.clip(specks_d * 0.7, 0, 1)
alpha = np.clip(pale + dark, 0, 1)
w = dark / np.maximum(alpha, 1e-3)
rgb = (1 - w)[..., None] * np.array([0.62, 0.57, 0.48]) + w[..., None] * np.array([0.05, 0.04, 0.03])
save(rgb, alpha, "T_HudGrit.png")

# ---- card stain (one tile): tide-line across the lower-right corner, foxing, a crease, rubbed corners
u, v = xx / N, yy / N
jit = ndimage.gaussian_filter(rng.standard_normal((N, N)), 6) * 25
d = np.hypot(u - 1.05, v - 1.0) * N + jit           # a ring centred off the tile's lower-right corner
tide = np.exp(-((d - 150) / 7.0) ** 2) * 0.9 + (d < 147) * 0.38  # (run u21a: the r120 ring was invisible at 62 px)
fox = np.zeros((N, N))
for _ in range(10):
    cx, cy, r = rng.uniform(10, N - 10), rng.uniform(10, N - 10), rng.uniform(1.5, 5)
    fox = np.maximum(fox, np.exp(-((xx - cx) ** 2 + (yy - cy) ** 2) / (2 * r ** 2)) * rng.uniform(0.3, 0.7))
crease = np.exp(-(((yy - (0.30 * N + 0.25 * xx))) / 1.2) ** 2) * 0.55
stain_a = np.clip(tide + fox + crease * 0.6, 0, 0.85)
stain_rgb = np.array([0.36, 0.24, 0.12])
# rubbed corners: lighter (the emulsion worn off), drawn as pale colour
cr = sum(np.exp(-((xx - cx) ** 2 + (yy - cy) ** 2) / (2 * 14.0 ** 2)) for cx, cy in ((0, 0), (N, 0), (0, N), (N, N)))
rub = np.clip(cr * (0.6 + 0.4 * ndimage.gaussian_filter(rng.random((N, N)), 2)), 0, 0.7)
alpha = np.clip(stain_a + rub, 0, 0.9)
wr = rub / np.maximum(alpha, 1e-3)
rgb = (1 - wr)[..., None] * stain_rgb + wr[..., None] * np.array([0.72, 0.66, 0.56])
save(rgb, alpha, "T_CardStain.png")
