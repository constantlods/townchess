"""Minimal binary FBX (7.x) reader/writer: a node tree of (name, [props], [children]).

Props: python int (I/L by size), float (D), str (S), bytes (R), bool (C) and numpy arrays (i4 -> i, i8 -> l, f4 -> f,
f8 -> d; zlib-compressed). Enough to read the Poly Haven chess_set FBX and write a modified copy of a subset of it
(ue5/tools/blender/knight_pn.py), no Blender needed.
"""
import struct
import zlib

import numpy as np


def read(path):
    d = open(path, "rb").read()
    ver = struct.unpack_from("<I", d, 23)[0]
    big = ver >= 7500

    def prop(o):
        t = chr(d[o]); o += 1
        if t in "YCILFD":
            fmt = {"Y": "<h", "C": "<?", "I": "<i", "L": "<q", "F": "<f", "D": "<d"}[t]
            return (t, struct.unpack_from(fmt, d, o)[0]), o + struct.calcsize(fmt)
        if t in "fdlib":
            n, enc, cl = struct.unpack_from("<III", d, o); o += 12
            raw = d[o:o + cl]; o += cl
            if enc:
                raw = zlib.decompress(raw)
            return (t, np.frombuffer(raw, {"f": "<f4", "d": "<f8", "l": "<i8", "i": "<i4", "b": "u1"}[t]).copy()), o
        if t in "SR":
            n = struct.unpack_from("<I", d, o)[0]; o += 4
            return (t, d[o:o + n]), o + n
        raise ValueError(t)

    def node(o):
        if big:
            end, nprop, _ = struct.unpack_from("<QQQ", d, o); o += 24
        else:
            end, nprop, _ = struct.unpack_from("<III", d, o); o += 12
        nl = d[o]; o += 1
        if end == 0:
            return None, o
        name = d[o:o + nl].decode(); o += nl
        props = []
        for _ in range(nprop):
            v, o = prop(o); props.append(v)
        ch = []
        while o < end:
            c, o = node(o)
            if c is None:
                break
            ch.append(c)
        return [name, props, ch], end

    nodes, off = [], 27
    while off < len(d):
        n, off = node(off)
        if n is None:
            break
        nodes.append(n)
    return ver, nodes


def write(path, nodes, ver=7400):
    big = ver >= 7500
    hw = 8 if big else 4
    null = b"\0" * (3 * hw + 1)
    out = bytearray(b"Kaydara FBX Binary  \x00\x1a\x00" + struct.pack("<I", ver))

    def enc_prop(p):
        t, v = p
        if t in "YCILFD":
            return t.encode() + struct.pack({"Y": "<h", "C": "<?", "I": "<i", "L": "<q", "F": "<f", "D": "<d"}[t], v)
        if t in "fdlib":
            a = np.ascontiguousarray(v, {"f": "<f4", "d": "<f8", "l": "<i8", "i": "<i4", "b": "u1"}[t])
            raw = a.tobytes()
            z = zlib.compress(raw, 9)
            return t.encode() + struct.pack("<III", len(a), 1, len(z)) + z
        if t in "SR":
            return t.encode() + struct.pack("<I", len(v)) + bytes(v)
        raise ValueError(t)

    def enc_node(n, base):
        name, props, ch = n
        pb = b"".join(enc_prop(p) for p in props)
        head_len = 3 * hw + 1 + len(name)
        body = bytearray()
        pos = base + head_len + len(pb)
        for c in ch:
            cb = enc_node(c, pos)
            body += cb; pos += len(cb)
        if ch or not props:
            body += null; pos += len(null)
        fmt = "<QQQ" if big else "<III"
        return struct.pack(fmt, pos, len(props), len(pb)) + bytes([len(name)]) + name.encode() + pb + body

    for n in nodes:
        out += enc_node(n, len(out))
    out += null
    # footer as Blender's exporter writes it (FBX SDK checks only loosely)
    out += bytes([0xfa, 0xbc, 0xab, 0x09, 0xd0, 0xc8, 0xd4, 0x66, 0xb1, 0x76, 0xfb, 0x83, 0x1c, 0xf7, 0x26, 0x7e])
    out += b"\0" * ((16 - len(out) % 16) % 16 or 16)
    out += struct.pack("<I", ver) + b"\0" * 120
    out += bytes([0xf8, 0x5a, 0x8c, 0x6a, 0xde, 0xf5, 0xd9, 0x7e, 0xec, 0xe9, 0x0c, 0xe3, 0x75, 0x8f, 0x29, 0x0b])
    open(path, "wb").write(bytes(out))


def find(n, name):
    return [c for c in n[2] if c[0] == name]


def one(n, name):
    r = find(n, name)
    return r[0] if r else None
