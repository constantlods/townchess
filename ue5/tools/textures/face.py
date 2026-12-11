"""The caged patient's grimy face (pass C13, judge run 10: "face and scalp are clean damp skin"; the reference's figure
has a dirty face). Paints over the cinematic MetaHuman head's own baked base colour (T_Head_BC_VT, 2048, exported by
an editor export step) in its UV layout: a grey-brown grime film, heavier on the scalp, forehead, neck and round the
ears; dirt worked into the skin's creases (cavity from the baked normal map); darker, bruised eye sockets; a darker
blue-grey stubble shadow on the jaw, chin and upper lip; a few sweat-streaked smears and specks of dried blood.

    tools/.venv/bin/python ue5/tools/textures/face.py --bc T_Head_BC_VT.tga --normal T_Head_LOD2_N_VT.tga --out <dir>

Inputs are Epic MetaHuman content, so the output (T_PatientFace_BC.png, sRGB) stays in the workspace
(C:/TownChess/assets/face_c13), never in the repo. UV landmarks below are fractions of the 2048 map (MH_Walter).
"""
import argparse
import os

import numpy as np
from PIL import Image
from scipy import ndimage

ap = argparse.ArgumentParser()
ap.add_argument("--bc", required=True)
ap.add_argument("--normal", required=True)
ap.add_argument("--out", required=True)
ap.add_argument("--seed", type=int, default=13)
ap.add_argument("--strength", type=float, default=1.0)
a = ap.parse_args()
rng = np.random.default_rng(a.seed)


def noise(R, scale, aniso=1.0):
    n = ndimage.gaussian_filter(rng.standard_normal((R, R)).astype(np.float32), (scale / 2.5, scale * aniso / 2.5), mode="wrap")
    return (n - n.mean()) / (n.std() + 1e-6)


def smooth(e0, e1, x):
    t = np.clip((x - e0) / (e1 - e0), 0, 1)
    return t * t * (3 - 2 * t)


def lin(x):
    return np.where(x <= 0.04045, x / 12.92, ((x + 0.055) / 1.055) ** 2.4)


def srgb(x):
    x = np.clip(x, 0, 1)
    return np.where(x <= 0.0031308, x * 12.92, 1.055 * x ** (1 / 2.4) - 0.055)


bc = np.asarray(Image.open(a.bc).convert("RGB")).astype(np.float32) / 255.0
R = bc.shape[0]
col = lin(bc)
nm = np.asarray(Image.open(a.normal).convert("RGB").resize((R, R), Image.BILINEAR)).astype(np.float32) / 127.5 - 1.0
# cavity: the divergence of the tangent-space normal (creases, wrinkles, pores' clusters), at two scales
nx, ny = nm[..., 0], nm[..., 1]
div = np.gradient(nx, axis=1) - np.gradient(ny, axis=0)   # DirectX green (image down) flips the y term
cav = {}
for s in (2.0, 6.0):
    d = ndimage.gaussian_filter(div, s)
    cav[s] = np.clip(-d / (np.percentile(np.abs(d), 98) + 1e-6), 0, 1)
crease = np.clip(0.6 * cav[2.0] + 0.8 * cav[6.0], 0, 1)

yy, xx = np.mgrid[0:R, 0:R].astype(np.float32) / R


def ell(cx, cy, rx, ry):
    return np.sqrt(((xx - cx) / rx) ** 2 + ((yy - cy) / ry) ** 2)


k = a.strength
# grime film: broad, blotchy, heavier on the scalp (top), the neck (bottom) and round the ears
region = 0.45 + 0.7 * smooth(0.32, 0.05, yy) + 0.25 * smooth(0.72, 0.92, yy) + 0.3 * smooth(0.22, 0.32, np.abs(xx - 0.5))
film = smooth(-0.5, 1.2, 0.6 * noise(R, R / 10) + 0.4 * noise(R, R / 35)) * region
grime = np.array([0.46, 0.4, 0.33], np.float32)            # multiplies: grey-brown, desaturating the orange skin
m = np.clip(0.55 * film * k, 0, 0.8)
col = col * (1 - m[..., None]) + col * grime * m[..., None]
# C14 (judge run 11: "the scalp is still hot and clean"): the scalp (top of the map, above the brow) gets its own
# dull grey-brown coat of grime with blotches, so it stops being the palest, most orange skin under the lamp
scalp = smooth(0.3, 0.12, yy) * (0.7 + 0.3 * smooth(-0.8, 0.8, noise(R, R / 14)))
msc = np.clip(0.68 * scalp * min(k, 1.5), 0, 0.85)   # C21 (judge run 18 fix 4: "the crown is a smooth warm dome"): 0.5 -> 0.68
col = col * (1 - msc[..., None]) + col * np.array([0.38, 0.36, 0.34], np.float32) * msc[..., None]
# C21: shaved-scalp stubble on the crown and a heavier beard shadow: fine dark follicle specks (a texel or two each),
# denser on the jaw; at the seat's distance they average into a grey shadow, up close they read as stubble
fol = (rng.random((R, R)) < 0.035).astype(np.float32)
fol = ndimage.gaussian_filter(fol, 0.7)
fol = np.clip(fol / (fol.max() + 1e-6) * 2.2, 0, 1)
crown = smooth(0.34, 0.16, yy) * smooth(0.05, 0.12, yy)
stb_mask = np.clip(0.55 * crown + 0.8 * np.clip(jaw0 := smooth(1.0, 0.6, ell(0.5, 0.64, 0.3, 0.13)) * smooth(0.5, 0.56, yy), 0, 1), 0, 1)
mf = np.clip(0.6 * fol * stb_mask, 0, 0.8)
col = col * (1 - mf[..., None]) + np.array([0.02, 0.018, 0.016], np.float32) * mf[..., None]
# dirt in the creases
mc = np.clip(0.6 * crease * (0.5 + 0.5 * film) * min(k, 1.1), 0, 0.8)   # creases capped: stronger read as drawn lines
col = col * (1 - mc[..., None]) + col * np.array([0.32, 0.27, 0.22], np.float32) * mc[..., None]
# sunken, bruised eye sockets (eyes at u 0.376 / 0.62, v 0.376 of the map)
sock = np.zeros((R, R), np.float32)
for ex in (0.376, 0.62):
    sock = np.maximum(sock, smooth(1.0, 0.35, ell(ex, 0.385, 0.095, 0.075)))
# C15 (judge run 12: "the reference's face is dirty, gaunt, shadowed"): deeper sockets, plus hollows under the
# cheekbones and at the temples, so the face reads gaunt through the cage from the seat
ms = np.clip(0.75 * sock * min(k, 1.3), 0, 0.85)
hol = np.zeros((R, R), np.float32)
for cx, cy, rx, ry in ((0.31, 0.56, 0.07, 0.085), (0.69, 0.56, 0.07, 0.085), (0.26, 0.33, 0.05, 0.07), (0.74, 0.33, 0.05, 0.07)):
    hol = np.maximum(hol, smooth(1.0, 0.25, ell(cx, cy, rx, ry)))
mh = np.clip(0.6 * hol, 0, 0.8)
col = col * (1 - mh[..., None]) + col * np.array([0.45, 0.38, 0.36], np.float32) * mh[..., None]
col = col * (1 - ms[..., None]) + col * np.array([0.42, 0.33, 0.36], np.float32) * ms[..., None]
# stubble shadow: jaw, chin, upper lip and cheeks below the cheekbones (not the lips themselves)
jaw = smooth(1.0, 0.6, ell(0.5, 0.64, 0.3, 0.13)) * smooth(0.5, 0.56, yy)
lips = smooth(1.0, 0.7, ell(0.5, 0.582, 0.085, 0.032))
lip_up = smooth(1.0, 0.5, ell(0.5, 0.548, 0.085, 0.02))
stub = np.clip(jaw + lip_up, 0, 1) * (1 - lips) * (0.75 + 0.25 * smooth(-1, 1, noise(R, R / 400)))
mb = np.clip(0.5 * stub * k, 0, 0.8)
col = col * (1 - mb[..., None]) + col * np.array([0.38, 0.37, 0.38], np.float32) * mb[..., None]
# smears: a few dark sweat-streaked smudges (forehead, cheek, temple), run downward
sm = np.zeros((R, R), np.float32)
for cx, cy, rx, ry in ((0.44, 0.24, 0.07, 0.04), (0.67, 0.47, 0.05, 0.07), (0.28, 0.36, 0.04, 0.06), (0.56, 0.12, 0.09, 0.05)):
    sm = np.maximum(sm, smooth(1.0, 0.3, ell(cx, cy, rx, ry) + 0.3 * noise(R, R / 25)))
sm = ndimage.gaussian_filter(sm, (R / 200, R / 600))
msm = np.clip(0.5 * sm * k, 0, 0.8)
col = col * (1 - msm[..., None]) + col * np.array([0.35, 0.29, 0.22], np.float32) * msm[..., None]
# dried blood specks on the forehead and one cheek
spk = np.zeros((R, R), np.float32)
for cx, cy, n in ((0.47, 0.2, 40), (0.64, 0.5, 25)):
    for _ in range(n):
        y = int((cy + rng.normal(0, 0.03)) * R)
        x = int((cx + rng.normal(0, 0.04)) * R)
        if 0 <= y < R and 0 <= x < R:
            spk[y, x] = 1
spk = np.clip(ndimage.gaussian_filter(ndimage.grey_dilation(spk, size=3), 1.2) * 3, 0, 1)
col = col * (1 - 0.85 * spk[..., None]) + np.array([0.06, 0.015, 0.01], np.float32) * 0.85 * spk[..., None]

os.makedirs(a.out, exist_ok=True)
Image.fromarray((srgb(col) * 255 + 0.5).astype(np.uint8)).save(os.path.join(a.out, "T_PatientFace_BC.png"))
print("face grime film", round(float(m.mean()), 3), "crease", round(float(mc.mean()), 3), "luma ratio",
      round(float((col.mean()) / lin(bc).mean()), 3))
