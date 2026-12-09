"""Procedural table stains for TownChess (our own work, no third-party data): the non-blood wear of the reference's
table, used as decals through the same material as the blood (build_scene.py blood_decals()).

  ring  a mug/cup ring: a slightly wobbling, broken annulus where the coffee/tea dried at the pinned contact line
        (darker rim, a faint film inside), as left by a wet tin mug base
  scratch  knife scars and scuffs: fine scratches, a few dark grime-filled gouges with a relief normal map (C10)
  dirt  a handled-grime patch: a soft blotch of dark greasy dirt with anisotropic streaks (wiped, never cleaned),
        fading out radially so it never shows a decal edge

Outputs (1024x1024 PNG unless --size) in <out>/stains/: T_Stain_<Variant>_BaseColor.png (RGBA, alpha = coverage),
_Normal.png (flat but valid; Scratch: the gouges' relief), _Roughness.png.

Usage: tools/.venv/bin/python ue5/tools/textures/stains.py [--out ue5/assets/textures] [--size 1024] [--seed 11]
"""
import argparse, os

import numpy as np
from PIL import Image

from blood import fbm, height_to_normal, smoothstep, to_srgb

COFFEE_RIM = np.array([0.050, 0.026, 0.012])   # linear: dried coffee/tea rim
COFFEE_FILM = np.array([0.120, 0.075, 0.040])  # thin tea film
DIRT = np.array([0.022, 0.018, 0.013])         # greasy handled grime
SCUFF = np.array([0.20, 0.165, 0.125])         # bleached, dry oak (linear; the table's oiled wood is ~0.08-0.1)


def grid(n):
    y, x = np.mgrid[0:n, 0:n].astype(np.float64)
    return (x - n / 2) / n, (y - n / 2) / n


def ring(n, seed):
    x, y = grid(n)
    r, ang = np.hypot(x, y), np.arctan2(y, x)
    wob = fbm(n, seed, beta=2.4, fmin=2) * 0.012
    r0 = 0.33 + wob + 0.006 * np.sin(3 * ang + seed)
    width = 0.010 + 0.006 * (fbm(n, seed + 1, beta=2.0, fmin=3) * 0.5 + 0.5)
    d = np.abs(r - r0)
    rim = np.exp(-(d / width) ** 2)
    # broken where the mug was lifted at an angle: a gap of ~70 degrees with ragged ends
    gap_c = (seed * 1.37) % (2 * np.pi) - np.pi
    gd = np.abs(np.angle(np.exp(1j * (ang - gap_c))))
    rim *= smoothstep(0.45, 0.8, gd + 0.12 * fbm(n, seed + 2, beta=2.0, fmin=6))
    inside = smoothstep(r0 + 0.004, r0 - 0.02, r) * 0.14 * (0.6 + 0.4 * fbm(n, seed + 3, beta=1.8, fmin=4))
    alpha = np.clip(rim * 0.8 + inside, 0, 1)
    col = COFFEE_FILM[None, None] + (COFFEE_RIM - COFFEE_FILM)[None, None] * np.clip(rim, 0, 1)[..., None]
    rough = 0.55 - 0.15 * rim
    return col, alpha, rough


def dirt(n, seed):
    x, y = grid(n)
    r = np.hypot(x * 1.2, y)
    blot = fbm(n, seed, beta=2.2, fmin=2) * 0.5 + 0.5
    streak = fbm(n, seed + 1, beta=1.6, fmin=3, aniso=6.0) * 0.5 + 0.5  # wiped in one direction
    m = smoothstep(0.42, 0.75, blot * 0.75 + streak * 0.35) * smoothstep(0.5, 0.2, r)
    alpha = np.clip(m * 0.6, 0, 1)
    col = DIRT[None, None] * (0.85 + 0.3 * streak[..., None])
    rough = 0.45 + 0.3 * (1 - m)  # greasy: a little glossier where thick
    return col, alpha, rough


def scratch(n, seed):
    """Knife scars and scuffs (the reference's near table edge): a few deep gouges cut into the oak, packed with dark
    grime, over a sparse set of fine grime-filled scratches running mostly one way; faded out radially.

    C10 (judge run 7, finding 5: "pale paired claw-swoosh strokes drawn on the surface"; the lead's "pale curly brush
    strokes" left of the board, which are these gouges' rims seen end-on): the C8 gouges still had a continuous pale rim
    of fresh wood round each cut, and on the dark table only that outline read, as a drawn stroke. A cut in old oiled
    wood is darker than the wood, not lighter: its walls are grimy end grain and its floor is packed dirt. Now there is no
    pale rim at all; each gouge is a dark grime-filled V whose depth goes into a real normal map (T_Stain_Scratch_Normal,
    used through the decal material's NormalAmount), so the lamp lights one wall and shades the other.
    Returns col, alpha, rough, height (0 = surface, negative = into the cut)."""
    from PIL import ImageDraw, ImageFilter
    rng = np.random.default_rng(seed)
    S = 2 * n
    dark = Image.new("L", (S, S), 0)
    dd = ImageDraw.Draw(dark)
    for k in range(150):
        cx, cy = rng.uniform(0.15, 0.85, 2) * S
        ang = rng.normal(0.0, 0.2) if k % 6 else rng.uniform(0, np.pi)
        ln = rng.uniform(0.03, 0.16) * S
        dx, dy = np.cos(ang) * ln / 2, np.sin(ang) * ln / 2
        pts = [(cx - dx, cy - dy), (cx + dx * 0.5 + rng.normal(0, 3), cy + dy * 0.5 + rng.normal(0, 3)), (cx + dx, cy + dy)]
        dd.line(pts, fill=int(rng.uniform(70, 170)), width=int(rng.integers(1, 3)))
    hair = np.asarray(dark.filter(ImageFilter.GaussianBlur(1.0)).resize((n, n), Image.LANCZOS)).astype(np.float64) / 255
    # gouges: a depth profile across each cut (V-shaped, rounded at the floor), drawn as nested bands at 2x
    depth = Image.new("L", (S, S), 0)
    dg = ImageDraw.Draw(depth)
    halo = Image.new("L", (S, S), 0)
    dh = ImageDraw.Draw(halo)
    for k in range(4):
        cx, cy = rng.uniform(0.3, 0.7, 2) * S
        ang = np.pi / 2 + rng.normal(0.0, 0.3)  # along texture y: the long side of the near-edge strips (22 x 7 cm)
        ln = rng.uniform(0.3, 0.5) * S
        wmax = rng.uniform(40, 70)  # px at 2x: narrower than C8's 90-130: knife cuts, not claw swooshes
        bend = rng.normal(0, 0.03) * S
        t = np.linspace(0, 1, 161)
        tang = np.array([np.cos(ang), np.sin(ang)])
        nrm = np.array([-np.sin(ang), np.cos(ang)])
        ph = rng.uniform(0, 2 * np.pi, 4)
        wob = bend * np.sin(np.pi * t) + 0.002 * S * (0.6 * np.sin(2 * np.pi * 1.7 * t + ph[0]) + 0.4 * np.sin(2 * np.pi * 3.1 * t + ph[1]))
        c = np.array([cx, cy])[None] + ((t - 0.5) * ln)[:, None] * tang[None] + wob[:, None] * nrm[None]
        w = wmax * np.sin(np.pi * t) ** 0.45 * (0.85 + 0.15 * np.sin(2 * np.pi * 2.3 * t + ph[2]))

        def band(h0, h1):
            return [tuple(p) for p in c + h0[:, None] * nrm[None]] + [tuple(p) for p in c + h1[:, None] * nrm[None]][::-1]
        dh.polygon(band(w * 1.8 + 6, -(w * 1.8 + 6)), fill=255)
        for j in range(12):  # nested bands, each deeper towards the middle of the cut
            f = 1 - j / 12
            dg.polygon(band(w / 2 * f, -w / 2 * f), fill=int(255 * (j + 1) / 12))
    D = np.asarray(depth.filter(ImageFilter.GaussianBlur(2.0)).resize((n, n), Image.LANCZOS)).astype(np.float64) / 255
    H = np.asarray(halo.filter(ImageFilter.GaussianBlur(14)).resize((n, n), Image.LANCZOS)).astype(np.float64) / 255
    x, y = grid(n)
    fade = smoothstep(0.5, 0.25, np.hypot(x, y)) * (0.6 + 0.4 * smoothstep(-0.5, 0.5, fbm(n, seed + 1, beta=2.0, fmin=2)))
    cut = smoothstep(0.0, 0.15, D)                        # inside a gouge
    floor = smoothstep(0.55, 0.9, D)                      # packed grime at the bottom
    grime_halo = np.clip(H - cut, 0, 1) * 0.35 * (0.6 + 0.4 * (fbm(n, seed + 7, beta=1.6, fmin=12) * 0.5 + 0.5))
    alpha = np.clip(np.maximum.reduce([cut * 0.9, hair * 0.85, grime_halo]) * fade, 0, 1)
    wall = np.array([0.045, 0.028, 0.016])    # linear: grimy end grain of the cut walls (darker than the table's ~0.08)
    groove = np.array([0.010, 0.008, 0.006])  # packed dirt at the floor
    grime = np.array([0.030, 0.022, 0.014])
    col = wall[None, None] * (1 - floor[..., None]) + groove[None, None] * floor[..., None]
    col = np.where((cut > 0.05)[..., None], col, grime[None, None])
    rough = 0.72 + 0.2 * floor + 0.1 * hair
    height = -(D * 6.0 + hair * 0.8) * fade               # depth units for height_to_normal
    return col, alpha, rough, height


def scuff(n, seed):
    """C11 bleached, worn wood (the reference's near table: broad pale patches where the oil and dirt are rubbed off by
    years of forearms and dragged boards, mottled with the grime that stayed in the grain). Broad patches with a crisp
    1-2 px edge, darker grain-wise flecks inside, a few short faint scuff marks; faded out radially. Not strokes: the
    C10 lesson is that thin pale lines on the dark table read as drawn. Returns col, alpha, rough."""
    rng = np.random.default_rng(seed)
    x, y = grid(n)
    r = np.hypot(x * 1.15, y)
    big = fbm(n, seed, beta=2.4, fmin=2)
    mid = fbm(n, seed + 1, beta=2.0, fmin=6)
    grain = fbm(n, seed + 2, beta=1.4, fmin=8, aniso=9.0)                 # streaks along the grain (x)
    m = smoothstep(0.15, 0.32, big * 0.7 + mid * 0.3 + 0.35 - r * 1.1)    # patch with a crisp edge
    fleck = smoothstep(0.6, 1.4, grain + 0.4 * mid)                        # grime left in the grain
    m = m * (1 - 0.65 * fleck)
    # a few short faint scuffs (2-6 % of the width), broad and soft, along the grain
    sc = np.zeros((n, n))
    for _ in range(40):
        cx, cy = rng.uniform(0.2, 0.8, 2) * n
        L = rng.uniform(0.02, 0.06) * n
        ang = rng.normal(0, 0.2)
        t = np.linspace(-L / 2, L / 2, int(L * 2))
        xs = np.clip((cx + np.cos(ang) * t).astype(int), 0, n - 1)
        ys = np.clip((cy + np.sin(ang) * t).astype(int), 0, n - 1)
        sc[ys, xs] = rng.uniform(0.3, 0.7)
    from scipy import ndimage
    sc = np.clip(ndimage.gaussian_filter(sc, 1.6) * 3.0, 0, 1)
    fade = smoothstep(0.5, 0.28, r + 0.09 * big)                          # ragged outline, never an oval
    alpha = np.clip((0.75 * m + 0.35 * sc) * fade, 0, 1)
    col = SCUFF[None, None] * (0.9 + 0.2 * mid[..., None].clip(-1, 1))
    rough = 0.85 + 0.1 * m                                                 # dry and matte
    return col, alpha, rough


def wear(n, seed):
    """C13 table-top wear overlay (judge run 10 fix 3; the reference's table top is scraped pale and grey in broad
    irregular patches, crusted with dark grime in the grain and cut with countless fine scratches). One large decal
    (~45 cm) per table quadrant; the shared material's radial fade blends neighbours. Pale scraped wood (bleached oak,
    0.17-0.28 linear) in medium-scale patches, dark greasy grime streaked along the grain between them, and a dense
    field of short pale scratches with a slight relief. Returns col, alpha, rough, height."""
    from scipy import ndimage
    rng = np.random.default_rng(seed)
    x, y = grid(n)
    r = np.hypot(x, y)
    big = fbm(n, seed, beta=2.6, fmin=2)
    mid = fbm(n, seed + 1, beta=2.0, fmin=8)
    fine = fbm(n, seed + 2, beta=1.2, fmin=40)
    grain = fbm(n, seed + 3, beta=1.5, fmin=10, aniso=10.0)
    # pale scraped patches: crisp-edged, broken up by the grain and fine noise
    pale = smoothstep(0.05, 0.25, big * 0.6 + mid * 0.35 + fine * 0.12 + grain * 0.15 - 0.15)
    # grime: in the grain and in the gaps between the patches
    grime = smoothstep(0.3, 1.1, grain * 0.7 + mid * 0.4 - big * 0.3) * (1 - pale)
    # scratches: short straight pale strokes, mostly along the grain, some across
    sc = np.zeros((n, n))
    for _ in range(int(n * 0.9)):
        cx, cy = rng.uniform(0, 1, 2) * n
        L = rng.uniform(0.008, 0.05) * n
        ang = rng.normal(0, 0.25) if rng.random() < 0.7 else rng.uniform(-np.pi, np.pi)
        t = np.linspace(-L / 2, L / 2, int(L * 2) + 2)
        xs = np.clip((cx + np.cos(ang) * t).astype(int), 0, n - 1)
        ys = np.clip((cy + np.sin(ang) * t).astype(int), 0, n - 1)
        sc[ys, xs] = np.maximum(sc[ys, xs], rng.uniform(0.25, 0.8))
    sc = np.clip(ndimage.gaussian_filter(sc, 0.6) * 2.2, 0, 1)
    fade = smoothstep(0.5, 0.36, r + 0.06 * big)
    PALE = np.array([0.24, 0.205, 0.165])
    GRIME = np.array([0.018, 0.014, 0.010])
    tone = (0.75 + 0.25 * (mid * 0.5 + 0.5) + 0.12 * fine).clip(0.5, 1.2)[..., None]
    col = PALE[None, None] * tone
    col = col * (1 - grime[..., None]) + GRIME[None, None] * grime[..., None]
    col = col * (1 - 0.3 * sc[..., None]) + (PALE * 1.1)[None, None] * (0.3 * sc[..., None])
    alpha = np.clip((0.8 * pale + 0.7 * grime + 0.3 * sc) * fade, 0, 1)
    rough = 0.82 + 0.1 * pale - 0.25 * grime
    height = -(sc * 1.2 + pale * 0.3) * fade
    return col, alpha, rough, height


def save(col, alpha, rough, base, height=None):
    rgb = (to_srgb(np.clip(col, 0, 1)) * 255).round()
    Image.fromarray(np.dstack([rgb, alpha * 255]).round().clip(0, 255).astype(np.uint8), "RGBA").save(base + "_BaseColor.png")
    if height is None:
        nm = np.zeros(alpha.shape + (3,), np.uint8); nm[...] = (128, 128, 255)
    else:
        nm = height_to_normal(height, 0.9)
    Image.fromarray(nm, "RGB").save(base + "_Normal.png")
    Image.fromarray((np.clip(rough, 0, 1) * 255).round().astype(np.uint8), "L").save(base + "_Roughness.png")


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=os.path.join(here, "..", "..", "assets", "textures"))
    ap.add_argument("--size", type=int, default=1024)
    ap.add_argument("--seed", type=int, default=11)
    a = ap.parse_args()
    d = os.path.join(a.out, "stains")
    os.makedirs(d, exist_ok=True)
    for k, (name, fn) in enumerate((("Ring", ring), ("Dirt", dirt), ("Scratch", scratch), ("Scuff", scuff), ("Wear", wear))):
        out = fn(a.size, a.seed + 50 * k)
        alpha = out[1]
        save(*out[:3], os.path.join(d, f"T_Stain_{name}"), height=out[3] if len(out) > 3 else None)
        print("stain", name, f"coverage {alpha.mean():.3f}", flush=True)


if __name__ == "__main__":
    main()
