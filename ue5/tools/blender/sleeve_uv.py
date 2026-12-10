"""Re-map the player sleeve's V by surface arc length (C13; judge run 10, V5 "cuff weave stretch").

    tools/.venv/bin/python ue5/tools/blender/sleeve_uv.py ue5/assets/props/player_sleeve.obj

Run it on player_sleeve.obj after props.py writes it. props.py gives the tube V = ring index / ring count, and the
solidify modifier copies those UVs to the inner shell and leaves the rim faces at the cuff with one V across their whole
width, so the tiled weave stretched into streaks round the rolled cuff, the rim and the turned-in edge. Here V follows
the surface: the outside by its arc length along the profile (the roll's rise and fall included), the rim bridges
outside to inside, and the inside continues back from the opening (mirrored, so the cuff grime of sleeve.py's wear mask
sits inside the opening as well). The outside keeps 1 V = 20 cm with the cuff end at V ~1, as the wear mask expects.
U is unchanged. Rewrites the file in place."""
import sys
import numpy as np
LEN = 20.0   # cm per V unit (the C5 sleeve: 20 cm long, V 0..1)
p = sys.argv[1]
L = open(p).read().splitlines()
V = np.array([list(map(float, l.split()[1:4])) for l in L if l.startswith('v ')])
T = np.array([list(map(float, l.split()[1:3])) for l in L if l.startswith('vt ')])
fl = [i for i, l in enumerate(L) if l.startswith('f ')]
F = [[[int(x) for x in t.split('/')] for t in L[i].split()[1:]] for i in fl]
r = np.hypot(V[:, 1], V[:, 2])
kind = []
for f in F:
    P = V[[c[0] - 1 for c in f]]
    n = np.cross(P[1] - P[0], P[2] - P[0])
    if len(P) > 3:
        n += np.cross(P[2] - P[0], P[3] - P[0])
    n /= np.linalg.norm(n) + 1e-12
    c = P.mean(0)
    rad = np.array([0, c[1], c[2]]) / (np.hypot(c[1], c[2]) + 1e-12)
    d = n @ rad
    kind.append(0 if d > 0.5 else 1 if d < -0.5 else 2)   # outer, inner, rim
kind = np.array(kind)
print('faces outer/inner/rim', [(kind == k).sum() for k in range(3)])


def profile(k):
    vs = sorted({c[0] - 1 for f, kk in zip(F, kind) if kk == k for c in f})
    x, rr = V[vs, 0], r[vs]
    bins = np.arange(x.min(), x.max() + 0.05, 0.05)
    b = np.digitize(x, bins)
    xm = np.array([x[b == i].mean() for i in np.unique(b)])
    rm = np.array([rr[b == i].mean() for i in np.unique(b)])
    S = np.concatenate([[0], np.cumsum(np.hypot(np.diff(xm), np.diff(rm)))]) + xm[0]
    return xm, rm, S


xo, ro, So = profile(0)
xi, ri, Si = profile(1)
S_out = lambda x: np.interp(x, xo, So)
S_in = lambda x: np.interp(x, xi, Si)
end_out, end_in = So[-1], Si[-1]
print('outer arc', round(end_out, 2), 'over x', round(xo[-1] - xo[0], 2), 'inner arc', round(end_in, 2))
newT = {}
out_faces = []
vval = {}
for f, k in zip(F, kind):     # per vertex: its outer-surface value, else its inner-surface value (rim faces bridge them)
    for c in f:
        x = V[c[0] - 1, 0]
        if k == 0:
            vval[c[0]] = (S_out(x) - end_out) / LEN + 0.9875
        elif k == 1 and c[0] not in vval:
            vval[c[0]] = 1.0 - (end_in - S_in(x)) / LEN
for f, k in zip(F, kind):
    P = V[[c[0] - 1 for c in f]]
    rr = r[[c[0] - 1 for c in f]]
    toks = []
    for j, c in enumerate(f):
        u = T[c[1] - 1, 0]
        x = P[j, 0]
        s = vval.get(c[0], (S_out(x) - end_out) / LEN + 0.9875)
        key = f"vt {u:.6f} {s:.6f}"
        if key not in newT:
            newT[key] = len(newT) + 1
        toks.append(f"{c[0]}/{newT[key]}/{c[2]}")
    out_faces.append('f ' + ' '.join(toks))
out, fi, done_vt = [], 0, False
for i, l in enumerate(L):
    if l.startswith('vt '):
        if not done_vt:
            out += list(newT)
            done_vt = True
        continue
    if l.startswith('f '):
        out.append(out_faces[fi]); fi += 1
        continue
    out.append(l)
open(p, 'w').write('\n'.join(out) + '\n')
print('vt', len(T), '->', len(newT))
