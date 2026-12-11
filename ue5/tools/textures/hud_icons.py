"""Line icons for the in-game action list, as in the reference (handshake "Offer Draw", flag "Resign", gear "Settings").

    tools/.venv/bin/python ue5/tools/textures/hud_icons.py [--out ue5/assets/ui]

Drawn here with PIL at 8x and downsampled (no icon font or SVG renderer needed): warm off-white strokes on a
transparent background, 64 px. The level builder imports every PNG in ue5/assets/ui into /Game/TownChess/UI;
ATCHUD::UiTexture() loads them by path. Writes T_Icon_draw.png, T_Icon_resign.png, T_Icon_settings.png.
"""
import argparse, math, os

from PIL import Image, ImageDraw

ap = argparse.ArgumentParser()
ap.add_argument("--out", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "assets", "ui"))
a = ap.parse_args()
N, K = 64, 8
S = N * K
INK = (255, 255, 255, 255)  # tinted by the HUD
W = int(4.2 * K)            # stroke width (4.2 px at 64 px: ~1.5 px at the 22 px the HUD draws)


def canvas():
    im = Image.new("RGBA", (S, S), (0, 0, 0, 0))
    return im, ImageDraw.Draw(im)


def P(x, y):
    return (x * S, y * S)


def poly(d, pts, width=W, closed=False):
    pts = [P(*p) for p in pts]
    if closed:
        pts.append(pts[0])
    d.line(pts, fill=INK, width=width, joint="curve")
    for p in (pts[0], pts[-1]):
        d.ellipse((p[0] - width / 2, p[1] - width / 2, p[0] + width / 2, p[1] + width / 2), fill=INK)


def flag():
    im, d = canvas()
    poly(d, [(0.24, 0.90), (0.24, 0.10)])
    # a waving pennant: top edge and bottom edge as gentle waves, joined at the fly
    top = [(0.24 + t * 0.56, 0.14 + 0.05 * math.sin(t * math.pi * 2)) for t in [i / 20 for i in range(21)]]
    bot = [(0.24 + t * 0.56, 0.52 + 0.05 * math.sin(t * math.pi * 2)) for t in [i / 20 for i in range(21)]]
    poly(d, top + bot[::-1], closed=False)
    return im


def gear():
    im, d = canvas()
    teeth, r_out, r_in = 8, 0.43, 0.33
    pts = []
    for i in range(teeth):
        a0 = i * 2 * math.pi / teeth
        for da, r in ((-0.20, r_in), (-0.13, r_out), (0.13, r_out), (0.20, r_in)):
            pts.append((0.5 + r * math.cos(a0 + da), 0.5 + r * math.sin(a0 + da)))
    poly(d, pts, closed=True)
    c = 0.13
    d.ellipse((*P(0.5 - c, 0.5 - c), *P(0.5 + c, 0.5 + c)), outline=INK, width=W)
    return im


def view():
    # top view (C21): a board square seen from above with an eye-line arrow down onto it
    im, d = canvas()
    poly(d, [(0.22, 0.48), (0.78, 0.48), (0.78, 0.90), (0.22, 0.90)], closed=True)
    poly(d, [(0.5, 0.48), (0.5, 0.90)]); poly(d, [(0.22, 0.69), (0.78, 0.69)])
    poly(d, [(0.5, 0.08), (0.5, 0.34)]); poly(d, [(0.38, 0.24), (0.5, 0.36), (0.62, 0.24)])
    return im


def handshake():
    # the usual line handshake: a cuff at each side, the two hands meeting as a slanted clasp between them; the right
    # hand's fingers wrap the left hand (three short finger lines), the left thumb lies over the top
    im, d = canvas()
    for x0 in (0.03, 0.81):                                      # cuffs
        d.rounded_rectangle((*P(x0, 0.30), *P(x0 + 0.16, 0.62)), radius=0.03 * S, outline=INK, width=W)
    # the clasp: upper edge from the left cuff rising over the thumb, lower edge from the right cuff
    poly(d, [(0.19, 0.36), (0.34, 0.28), (0.50, 0.26), (0.66, 0.34), (0.81, 0.36)])
    poly(d, [(0.19, 0.58), (0.30, 0.66), (0.44, 0.76), (0.56, 0.76), (0.70, 0.64), (0.81, 0.58)])
    poly(d, [(0.34, 0.28), (0.46, 0.42), (0.58, 0.44)])         # left thumb over the back of the right hand
    for x in (0.38, 0.50, 0.62):                                 # finger lines
        poly(d, [(x - 0.05, 0.50), (x + 0.04, 0.64)])
    return im


os.makedirs(a.out, exist_ok=True)
for name, fn in (("draw", handshake), ("resign", flag), ("settings", gear), ("view", view)):
    im = fn().resize((N, N), Image.LANCZOS)
    p = os.path.join(a.out, f"T_Icon_{name}.png")
    im.save(p)
    print("wrote", p)
