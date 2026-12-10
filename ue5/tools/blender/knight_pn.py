"""Smooth knights for the chess set (C13, BETA V5 "faceted knight close up").

    tools/.venv/bin/python ue5/tools/blender/knight_pn.py <chess_set_2k.fbx> <out.fbx> [level]

The Poly Haven chess_set knight is 1352 polygons (1333 vertices); its normals are already fully smooth (no split
vertex), so the facets seen close up are the polygonal silhouette, not shading. chess_set_2k.fbx and _8k.fbx are the
same file apart from texture names (2,503,004 bytes each), so there is no denser source. This writes a copy of the FBX
that holds only the two knights used by the game (piece_knight_white_01 / piece_knight_black_01, same node transforms,
materials and UVs) with every triangle PN-tessellated (Vlachos et al. 2001, curved point-normal triangles: a cubic
Bezier patch from the corner positions and normals) into level^2 triangles. Shared edges depend only on their two
end vertices, so the surface stays watertight across UV seams; UVs are interpolated linearly, normals quadratically
(Phong-normalised). New vertices never go below the original base (z >= min z), so the piece still stands on z = 0.
"""
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fbx_bin as B  # noqa: E402

SRC, OUT = sys.argv[1], sys.argv[2]
LEVEL = int(sys.argv[3]) if len(sys.argv) > 3 else 4
KEEP = ("piece_knight_white_01", "piece_knight_black_01")

ver, nodes = B.read(SRC)
root = ["", [], nodes]
objs = B.one(root, "Objects")
conns = B.one(root, "Connections")
name_of = lambda n: n[1][1][1].split(b"\x00")[0].decode()
by_id = {n[1][0][1]: n for n in objs[2]}
models = {n[1][0][1]: n for n in objs[2] if n[0] == "Model" and name_of(n) in KEEP}
keep_ids = set(models)
for c in conns[2]:
    kind, child, parent = c[1][0][1], c[1][1][1], c[1][2][1]
    if kind == b"OO" and parent in models and by_id.get(child, [None])[0] in ("Geometry", "Material"):
        keep_ids.add(child)


def pn(geo):
    V = B.one(geo, "Vertices")[1][0][1].reshape(-1, 3)
    PV = B.one(geo, "PolygonVertexIndex")[1][0][1]
    ln = B.one(geo, "LayerElementNormal")
    assert B.one(ln, "MappingInformationType")[1][0][1] == b"ByPolygonVertex"
    NC = B.one(ln, "Normals")[1][0][1].reshape(-1, 3)
    lu = B.one(geo, "LayerElementUV")
    UV = B.one(lu, "UV")[1][0][1].reshape(-1, 2)
    UVI = B.one(lu, "UVIndex")[1][0][1]
    # per-vertex normal (the file has no split normals: checked, max corner spread 0)
    N = np.zeros_like(V)
    polys, cur = [], []
    for k, i in enumerate(PV):
        vi = ~i if i < 0 else i
        cur.append((vi, k))
        N[vi] += NC[k]
        if i < 0:
            polys.append(cur); cur = []
    N /= np.linalg.norm(N, axis=1, keepdims=True)
    zmin = V[:, 2].min()
    tris = [(p[0], p[j], p[j + 1]) for p in polys for j in range(1, len(p) - 1)]
    L = LEVEL
    # barycentric grid (i, j) with i + j <= L; weights for corners (w0, w1, w2)
    grid = [(i, j) for i in range(L + 1) for j in range(L + 1 - i)]
    gidx = {g: n for n, g in enumerate(grid)}
    sub = []
    for i in range(L):
        for j in range(L - i):
            sub.append((gidx[(i, j)], gidx[(i + 1, j)], gidx[(i, j + 1)]))
            if i + j < L - 1:
                sub.append((gidx[(i + 1, j)], gidx[(i + 1, j + 1)], gidx[(i, j + 1)]))
    bw = np.array([[1 - (i + j) / L, i / L, j / L] for i, j in grid])  # weights of corners 0,1,2
    pos_key, out_v, out_n = {}, [], []
    uv_list, pvi, uvi = [], [], []

    def vkey(p):
        return tuple(np.round(p, 7))

    for (a, ka), (b, kb), (c, kc) in tris:
        P1, P2, P3 = V[a], V[b], V[c]
        N1, N2, N3 = N[a], N[b], N[c]
        w = lambda Pi, Pj, Ni: np.dot(Pj - Pi, Ni)
        b300, b030, b003 = P1, P2, P3
        b210 = (2 * P1 + P2 - w(P1, P2, N1) * N1) / 3
        b120 = (2 * P2 + P1 - w(P2, P1, N2) * N2) / 3
        b021 = (2 * P2 + P3 - w(P2, P3, N2) * N2) / 3
        b012 = (2 * P3 + P2 - w(P3, P2, N3) * N3) / 3
        b102 = (2 * P3 + P1 - w(P3, P1, N3) * N3) / 3
        b201 = (2 * P1 + P3 - w(P1, P3, N1) * N1) / 3
        E = (b210 + b120 + b021 + b012 + b102 + b201) / 6
        b111 = E + (E - (P1 + P2 + P3) / 3) / 2
        u0, u1, u2 = UV[UVI[ka]], UV[UVI[kb]], UV[UVI[kc]]
        loc = []
        for (w0, w1, w2) in bw:
            p = (b300 * w0 ** 3 + b030 * w1 ** 3 + b003 * w2 ** 3 + 3 * b210 * w0 * w0 * w1 + 3 * b120 * w0 * w1 * w1
                 + 3 * b201 * w0 * w0 * w2 + 3 * b021 * w1 * w1 * w2 + 3 * b102 * w0 * w2 * w2 + 3 * b012 * w1 * w2 * w2
                 + 6 * b111 * w0 * w1 * w2)
            # exact corners and straight-edge vertices keep the original positions where weights are 0/1
            p[2] = max(p[2], zmin)
            n = N1 * w0 + N2 * w1 + N3 * w2
            n /= np.linalg.norm(n)
            key = vkey(p)
            if key not in pos_key:
                pos_key[key] = len(out_v); out_v.append(p); out_n.append(np.zeros(3))
            vi = pos_key[key]
            out_n[vi] = out_n[vi] + n
            uv_list.append(u0 * w0 + u1 * w1 + u2 * w2)
            loc.append((vi, len(uv_list) - 1))
        for s in sub:
            for m, t in enumerate(s):
                vi, ui = loc[t]
                pvi.append(~vi if m == 2 else vi)
                uvi.append(ui)
    out_v = np.array(out_v)
    out_n = np.array(out_n); out_n /= np.linalg.norm(out_n, axis=1, keepdims=True)
    # dedupe UVs (same vertex + same uv -> one entry)
    uv_arr = np.array(uv_list)
    uq, inv = np.unique(np.round(uv_arr, 7), axis=0, return_inverse=True)
    uvi = inv.reshape(-1)[np.array(uvi)]
    pvi = np.array(pvi, np.int32)
    corner_v = np.where(pvi < 0, ~pvi, pvi)
    # write back into the geometry node
    B.one(geo, "Vertices")[1][0] = ("d", out_v.reshape(-1).astype(np.float64))
    B.one(geo, "PolygonVertexIndex")[1][0] = ("i", pvi)
    geo[2] = [c for c in geo[2] if c[0] != "Edges"]
    B.one(ln, "Normals")[1][0] = ("d", out_n[corner_v].reshape(-1).astype(np.float64))
    B.one(lu, "UV")[1][0] = ("d", uq.reshape(-1).astype(np.float64))
    B.one(lu, "UVIndex")[1][0] = ("i", uvi.astype(np.int32))
    print(name_of(geo), "verts", len(V), "->", len(out_v), "tris", len(tris), "->", len(pvi) // 3, "z", round(float(out_v[:, 2].min()), 5), round(float(out_v[:, 2].max()), 5))
    return out_v


objs[2] = [n for n in objs[2] if n[1] and n[1][0][1] in keep_ids]
for n in objs[2]:
    if n[0] == "Geometry":
        pn(n)
conns[2] = [c for c in conns[2] if c[1][1][1] in keep_ids and (c[1][2][1] in keep_ids or c[1][2][1] == 0)]
# drop takes (animation) and keep everything else (header, global settings, definitions)
nodes = [n for n in nodes if n[0] != "Takes"]
B.write(OUT, nodes, ver)
print("wrote", OUT, os.path.getsize(OUT), "bytes;", len(objs[2]), "objects,", len(conns[2]), "connections")
