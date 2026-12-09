"""Grimy wired, frosted glass for the barred window on the back wall (board/environment C10b; our own work).

Judge run 7: the window read as a flat, uniform blue-grey "lightbox". This makes the pane an obscured (hammered,
frosted) wired glass with a Georgian wire grid, dirt settled along the bottom and the frame, rain/condensation streaks
running down, a whitewash smear on the upper pane and a crack in the lower one.

Outputs (<out>/window/), 512 x 1024 (the 26 x 56 cm pane; v = 0 at the top):
  T_WindowGlass_Trans.png      linear grey: light let through x 1/1.6 (the material multiplies it back by 1.6),
                               normalised to p95 = 1 (max 1.15), so the window's peak glow stays the rendering
                               architect's TC_WINDOW_GLOW; the dirt takes the mean to ~0.75 of it
  T_WindowGlass_BaseColor.png  sRGB: the dirt film's colour on the room side; alpha = dirt amount (roughness)

Usage: tools/.venv/bin/python ue5/tools/textures/window_glass.py [--out ue5/assets/textures] [--seed 5]
"""
import argparse, os

import numpy as np
from PIL import Image, ImageDraw, ImageFilter

from blood import fbm, smoothstep

W, H = 512, 1024
MULLION_V = 0.38  # the window's mullion (build_scene.py: 0.12 x height above the centre) -> v from the top


def noise(seed, fmax, beta=2.0):
    """0..1 fractal noise over the pane (mean 0.5), features up to fmax cycles per image."""
    return np.clip(0.5 + 0.2 * fbm(W, seed, beta=beta, fmin=1.0, fmax=fmax, shape=(H, W)), 0, 1).astype(np.float32)


def blur(a, r):
    im = Image.fromarray(np.clip(a * 255, 0, 255).astype(np.uint8))
    return np.asarray(im.filter(ImageFilter.GaussianBlur(r))).astype(np.float32) / 255.0


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=os.path.join(here, "..", "..", "assets", "textures"))
    ap.add_argument("--seed", type=int, default=5)
    a = ap.parse_args()
    rng = np.random.default_rng(a.seed)
    v = np.linspace(0, 1, H, dtype=np.float32)[:, None] * np.ones((1, W), np.float32)
    u = np.linspace(0, 1, W, dtype=np.float32)[None, :] * np.ones((H, 1), np.float32)

    # frosted / hammered obscure glass: soft mottling at two scales
    sq = noise(a.seed, 12)
    mott = noise(a.seed + 1, 90, 1.5)
    frost = 0.82 + 0.28 * (sq - 0.5) + 0.16 * (mott - 0.5)

    # Georgian wire: a 2 cm square grid (13 x 28 cells over the pane), thin dark wires, slightly blurred by the glass
    px_per_cm = W / 26.0
    pitch = 2.0 * px_per_cm
    gx = np.abs(((np.arange(W) + 0.3 * pitch) % pitch) - pitch / 2)[None, :]
    gy = np.abs(((np.arange(H) + 0.6 * pitch) % pitch) - pitch / 2)[:, None]
    wire = np.maximum(1 - smoothstep(0.9, 2.2, pitch / 2 - gx), 1 - smoothstep(0.9, 2.2, pitch / 2 - gy))
    wire = blur(wire, 0.8)

    # dirt: settled along the bottom of each pane and in the corners/frame edge, patchy
    patch = noise(a.seed + 2, 20)
    edge = np.minimum(np.minimum(u, 1 - u), np.minimum(v, 1 - v))
    dirt = 0.55 * (1 - smoothstep(0.0, 0.09, edge))
    lower_pane_bottom = smoothstep(0.80, 1.0, v)
    upper_pane_bottom = smoothstep(MULLION_V - 0.12, MULLION_V, v) * (v < MULLION_V)
    dirt += 0.55 * lower_pane_bottom + 0.4 * upper_pane_bottom
    dirt += 0.45 * smoothstep(0.45, 0.75, patch)

    # streaks: water/condensation runs from the top of each pane, varying length and width, a little meander
    streak = np.zeros((H, W), np.float32)
    img = Image.new("L", (W, H), 0)
    d = ImageDraw.Draw(img)
    for _ in range(46):
        x = rng.uniform(0, W)
        top = rng.choice([rng.uniform(0, 0.1), MULLION_V + rng.uniform(0, 0.05)]) * H
        length = rng.uniform(0.08, 0.55) * H
        wd = rng.uniform(1.5, 6.0)
        val = int(rng.uniform(90, 230))
        y, pts = top, []
        while y < min(H, top + length):
            pts.append((x, y))
            x += rng.normal(0, 0.8)
            y += 6
        if len(pts) > 1:
            d.line(pts, fill=val, width=int(round(wd)))
            ex, ey = pts[-1]  # the drip's bead at its end
            d.ellipse((ex - wd, ey - wd * 0.6, ex + wd, ey + wd * 1.6), fill=val)
    streak = np.asarray(img.filter(ImageFilter.GaussianBlur(1.6))).astype(np.float32) / 255.0
    dirt = np.clip(dirt + 0.6 * streak, 0, 1.2)

    # whitewash: an old painted-over smear on the upper pane (brush strokes, partly scraped off)
    ww = Image.new("L", (W, H), 0)
    d = ImageDraw.Draw(ww)
    for _ in range(18):
        y = rng.uniform(0.04, MULLION_V - 0.04) * H
        x0, x1 = rng.uniform(-40, W * 0.3), rng.uniform(W * 0.45, W * 0.9)
        d.line([(x0, y), (x1, y + rng.normal(0, 12))], fill=int(rng.uniform(120, 220)), width=int(rng.uniform(10, 26)))
    wash = np.asarray(ww.filter(ImageFilter.GaussianBlur(3.0))).astype(np.float32) / 255.0
    wash *= smoothstep(0.35, 0.6, noise(a.seed + 3, 30))  # scraped / worn through

    # crack across a lower-pane corner: a dark line with a bright chipped rim
    ck = Image.new("L", (W, H), 0)
    d = ImageDraw.Draw(ck)
    x, y = W * 0.98, H * 0.62
    pts = [(x, y)]
    for _ in range(14):
        x -= rng.uniform(12, 26); y += rng.normal(9, 10)
        pts.append((x, y))
    d.line(pts, fill=255, width=2)
    bx, by = pts[6]
    d.line([(bx, by), (bx - 30, by - 50), (bx - 34, by - 95)], fill=200, width=2)
    crack = np.asarray(ck.filter(ImageFilter.GaussianBlur(0.7))).astype(np.float32) / 255.0
    rim = blur(crack, 3.0)

    trans = frost * (1 - 0.6 * wire) * (1 - 0.62 * np.clip(dirt, 0, 1)) * (1 - 0.45 * wash) * (1 - 0.7 * crack) + 0.25 * rim
    # per-pane variation: the lower pane slightly greener/darker (replaced glass)
    trans *= np.where(v > MULLION_V, 0.92, 1.0)
    trans = np.minimum(trans / np.percentile(trans, 95), 1.15)  # p95 = 1: the brightest glass is no brighter than before
    print("transmission mean %.3f p5 %.3f p95 %.3f max %.3f" % (trans.mean(), np.percentile(trans, 5), np.percentile(trans, 95), trans.max()))

    od = os.path.join(a.out, "window")
    os.makedirs(od, exist_ok=True)
    Image.fromarray(np.clip(trans / 1.6 * 255, 0, 255).astype(np.uint8), "L").save(os.path.join(od, "T_WindowGlass_Trans.png"))
    # room-side colour: grey-green glass, brown-black dirt, off-white whitewash
    dm = np.clip(dirt, 0, 1)[..., None]
    glass = np.array([0.09, 0.10, 0.10])
    grime = np.array([0.10, 0.08, 0.06])
    paint = np.array([0.55, 0.53, 0.47])
    col = glass * (1 - dm) + grime * dm
    col = col * (1 - wash[..., None]) + paint * wash[..., None]
    col = col * (1 - 0.5 * wire[..., None])
    srgb = np.where(col <= 0.0031308, col * 12.92, 1.055 * np.power(np.clip(col, 0, 1), 1 / 2.4) - 0.055)
    rgba = np.concatenate([srgb, np.clip(np.maximum(dm, wash[..., None]), 0, 1)], axis=-1)
    Image.fromarray(np.clip(rgba * 255, 0, 255).astype(np.uint8), "RGBA").save(os.path.join(od, "T_WindowGlass_BaseColor.png"))
    print("wrote", od)


if __name__ == "__main__":
    main()
