"""Boxwood figure for the white chess pieces (C13, judge run 10: "smooth clean cream: painted plaster or clay").

    tools/.venv/bin/python ue5/tools/textures/piece_wood.py [--res 1024] [--out ue5/assets/textures/pieces]

The Poly Haven piece scan is a white marble (veins, pits) with no wood in it. This takes the CC0 white_maple_veneer scan
(Poly Haven, 1 x 1 m, grain along x), the closest pale, fine, low-contrast hardwood to boxwood, and keeps only its
figure: each channel divided by a wide wrapped blur (no tone, no lighting gradient), so the result multiplies any
tint without shifting it. Stored as 0.5 x relative colour (mean 0.5, linear), tileable. M_TC_PBR samples it
triplanar in object space (WoodTex / WoodAmount / WoodScale), so it does not follow the atlas's UV islands.
"""
import argparse
import json
import os
import urllib.request

import numpy as np
from PIL import Image
from scipy import ndimage

ap = argparse.ArgumentParser()
ap.add_argument("--res", type=int, default=1024)
ap.add_argument("--out", default="ue5/assets/textures/pieces")
ap.add_argument("--cache", default="tools/.cache/polyhaven")
ap.add_argument("--slug", default="white_maple_veneer")
ap.add_argument("--gain", type=float, default=1.6, help="contrast of the figure around the mean (1 = the scan's)")
a = ap.parse_args()


def fetch(slug, res="2k"):
    os.makedirs(a.cache, exist_ok=True)
    path = os.path.join(a.cache, f"{slug}_Diffuse_{res}.png")
    if not os.path.exists(path):
        files = json.load(urllib.request.urlopen(urllib.request.Request(f"https://api.polyhaven.com/files/{slug}", headers={"User-Agent": "townchess"})))
        entry = files["Diffuse"][res]
        url = (entry.get("png") or entry.get("jpg"))["url"]
        with urllib.request.urlopen(urllib.request.Request(url, headers={"User-Agent": "townchess"})) as r, open(path, "wb") as f:
            f.write(r.read())
    return np.asarray(Image.open(path).convert("RGB"), np.float32) / 255.0


img = fetch(a.slug)
lin = img ** 2.2
# downsample with area averaging (no aliasing of the fine figure)
k = img.shape[0] // a.res
if k > 1:
    lin = lin[: a.res * k, : a.res * k].reshape(a.res, k, a.res, k, 3).mean(axis=(1, 3))
# relative colour: divide by a wide wrapped blur (sigma ~ 1/16 of the tile) -> figure only, mean ~1
base = np.stack([ndimage.gaussian_filter(lin[..., c], a.res / 16, mode="wrap") for c in range(3)], -1)
rel = lin / np.maximum(base, 1e-4)
rel = 1.0 + (rel - 1.0) * a.gain
rel /= rel.reshape(-1, 3).mean(0)
out = np.clip(rel * 0.5, 0, 1)
print("relative figure: mean", out.reshape(-1, 3).mean(0).round(3), "std", out.reshape(-1, 3).std(0).round(3),
      "p1/p99", np.percentile(out[..., 1], [1, 99]).round(3))
os.makedirs(a.out, exist_ok=True)
Image.fromarray((out * 255 + 0.5).astype(np.uint8)).save(os.path.join(a.out, "T_PieceWood.png"))
print("wrote", os.path.join(a.out, "T_PieceWood.png"))
