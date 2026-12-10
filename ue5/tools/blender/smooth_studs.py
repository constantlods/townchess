"""Smooth brass studs on the chess board prop (C15, judge run 12 V5: "faceted brass board pins").

    tools/.venv/bin/python ue5/tools/blender/smooth_studs.py [ue5/assets/props/chess_board.obj]

props.py chess_board() makes the 16 domed studs as UV spheres of 14-16 segments x 7-8 rings, squashed to 0.45 in z,
and the OBJ export writes them flat-shaded (one normal per face): close up each dome is a polygon fan. Blender is not
on the Linux box, so this edits the exported OBJ in place: every connected component of the M_Brass faces is
replaced by a 40 x 20 ellipsoid with the same centre and radii (its bounding box, so the board's bounds do not
change), analytic smooth normals and spherical UVs. The frame and the playing grid are untouched. Idempotent: an
OBJ whose studs are already smooth (more than 600 faces per stud) is left as it is.
"""
import math
import sys

import numpy as np

path = sys.argv[1] if len(sys.argv) > 1 else "ue5/assets/props/chess_board.obj"
SEG, RING = 40, 20
lines = open(path).read().split("\n")
V = [list(map(float, l.split()[1:4])) for l in lines if l.startswith("v ")]
VT = sum(1 for l in lines if l.startswith("vt "))
VN = sum(1 for l in lines if l.startswith("vn "))
start = next(i for i, l in enumerate(lines) if l.strip() == "usemtl M_Brass")
end = next((i for i in range(start + 1, len(lines)) if lines[i].startswith(("usemtl", "o ", "g "))), len(lines))
faces = [[int(t.split("/")[0]) - 1 for t in l.split()[1:]] for l in lines[start + 1:end] if l.startswith("f ")]

# connected components over shared vertices
par = {}
def find(a):
    while par.setdefault(a, a) != a:
        par[a] = par[par[a]]; a = par[a]
    return a
for f in faces:
    for v in f[1:]:
        par[find(v)] = find(f[0])
comps = {}
for f in faces:
    comps.setdefault(find(f[0]), set()).update(f)
if len(faces) / max(len(comps), 1) > 600:
    print("studs already smooth:", len(comps), "components,", len(faces), "faces"); sys.exit(0)

V = np.array(V)
new_v, new_vt, new_vn, new_f = [], [], [], ["usemtl M_Brass"]
nv, nvt, nvn = len(V), VT, VN
for comp in comps.values():
    p = V[sorted(comp)]
    lo, hi = p.min(0), p.max(0)
    c, r = (lo + hi) / 2, (hi - lo) / 2
    base_v, base_t = nv, nvt
    for j in range(RING + 1):
        th = math.pi * j / RING              # 0 = top
        for i in range(SEG + 1):
            ph = 2 * math.pi * i / SEG
            d = np.array([math.sin(th) * math.cos(ph), math.sin(th) * math.sin(ph), math.cos(th)])
            new_v.append("v %.6f %.6f %.6f" % tuple(c + r * d))
            n = d / r; n /= np.linalg.norm(n)   # ellipsoid normal
            new_vn.append("vn %.4f %.4f %.4f" % tuple(n))
            new_vt.append("vt %.5f %.5f" % (i / SEG * 0.25, 1 - j / RING * 0.125))
    nv += (RING + 1) * (SEG + 1); nvt += (RING + 1) * (SEG + 1)
    for j in range(RING):
        for i in range(SEG):
            a = j * (SEG + 1) + i
            q = [a, a + SEG + 1, a + SEG + 2, a + 1]
            if j == 0:
                q = [a, a + SEG + 1, a + SEG + 2]
            elif j == RING - 1:
                q = [a, a + SEG + 1, a + 1]
            new_f.append("f " + " ".join(f"{base_v + k + 1}/{base_t + k + 1}/{nvn + base_v - len(V) + k + 1}" for k in q))
print("replaced", len(comps), "studs (", len(faces), "flat faces ) with", len(new_f) - 1, "smooth faces")
# vertex/uv/normal blocks go before the first face line (OBJ allows them anywhere before use, but keep it tidy)
first_f = next(i for i, l in enumerate(lines) if l.startswith(("s ", "usemtl", "f ")))
out = lines[:first_f] + new_v + new_vt + new_vn + lines[first_f:start] + new_f + lines[end:]
open(path, "w").write("\n".join(out))
