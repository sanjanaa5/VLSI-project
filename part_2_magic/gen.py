#!/usr/bin/env python3
"""
Generator for the Part-II layout (SIMD 8-bit adder) for Magic / SCN6M_DEEP.09 (lambda = 0.09 um).
Units in the .mag files are lambda.  Leaf cells: inv, nand2..nand5 (sizes identical to cells.inc).
Top cells: adder4, simd8, base8  (rows of leaf cells + m2/m3 channel routing).
"""
import os, sys
from collections import defaultdict

OUT = sys.argv[1] if len(sys.argv) > 1 else "mag"
os.makedirs(OUT, exist_ok=True)

LAYER_ORDER = ['nwell', 'polysilicon', 'ndiffusion', 'pdiffusion', 'ndcontact', 'pdcontact',
               'nsubstratencontact', 'psubstratepcontact', 'pm12contact', 'metal1',
               'm2contact', 'metal2', 'm3contact', 'metal3']

class Cell:
    def __init__(s, name):
        s.name = name; s.r = defaultdict(list); s.uses = []; s.labels = []
    def rect(s, layer, x1, y1, x2, y2):
        assert layer in LAYER_ORDER, layer
        assert x2 > x1 and y2 > y1, (s.name, layer, x1, y1, x2, y2)
        s.r[layer].append((x1, y1, x2, y2))
    def label(s, layer, x1, y1, x2, y2, text, port=None):
        s.labels.append((layer, x1, y1, x2, y2, text, port))
    def bbox(s, cells):
        xs1, ys1, xs2, ys2 = [], [], [], []
        for L, rs in s.r.items():
            for (a, b, c, d) in rs:
                xs1.append(a); ys1.append(b); xs2.append(c); ys2.append(d)
        for (cn, inst, tx, ty) in s.uses:
            a, b, c, d = cells[cn].bbox(cells)
            xs1.append(a + tx); ys1.append(b + ty); xs2.append(c + tx); ys2.append(d + ty)
        return (min(xs1), min(ys1), max(xs2), max(ys2))
    def write(s, cells, path):
        with open(path, 'w', newline='\n') as f:
            f.write("magic\ntech scmos\nmagscale 1 1\ntimestamp 1700000000\n")
            for L in LAYER_ORDER:
                if s.r.get(L):
                    f.write("<< %s >>\n" % L)
                    for (a, b, c, d) in s.r[L]:
                        f.write("rect %d %d %d %d\n" % (a, b, c, d))
            for (cn, inst, tx, ty) in s.uses:
                a, b, c, d = cells[cn].bbox(cells)
                f.write("use %s %s\ntimestamp 1700000000\ntransform 1 0 %d 0 1 %d\nbox %d %d %d %d\n"
                        % (cn, inst, tx, ty, a, b, c, d))
            if s.labels:
                f.write("<< labels >>\n")
                for (L, a, b, c, d, t, p) in s.labels:
                    f.write("rlabel %s %d %d %d %d 0 %s\n" % (L, a, b, c, d, t))
                    if p is not None:
                        f.write("port %d nsew\n" % p)
            f.write("<< end >>\n")

# ------------------------------------------------------------------ leaf cells
# vertical plan (lambda):  GND rail 0-6 | psc 1-5 | poly 7-105 | ndiff 10..10+WN (WN=10n)
# input pads (pm12c) 62-67 | OUT m1 wire 71-76 | nwell 69-114 | pdiff 78-102 (Wp=24) | nsc 107-111 | VDD rail 106-112
WP = 24
def leaf_name(n): return 'inv' if n == 1 else 'nand%d' % n
def leaf_width(n): return 10 * n + 20

def make_leaf(n):
    c = Cell(leaf_name(n)); WN = 10 * n; W = leaf_width(n)
    c.rect('nwell', -4, 69, W + 4, 114)
    c.rect('ndiffusion', 2, 10, 10 * n + 10, 10 + WN)
    c.rect('pdiffusion', 2, 78, 10 * n + 10, 78 + WP)
    for i in range(1, n + 1):
        c.rect('polysilicon', 10 * i, 7, 10 * i + 2, 105)
        c.rect('pm12contact', 10 * i - 3, 62, 10 * i + 2, 67)           # input pin (m2 pad)
    for k in range(n + 1):
        x = 10 * k + 5
        c.rect('pdcontact', x, 79, x + 4, 101)
        if k % 2 == 0: c.rect('metal1', x, 79, x + 4, 112)               # VDD column
        else:          c.rect('metal1', x, 71, x + 4, 101)               # OUT column (pmos)
        if k == 0:                                                       # GND column + tap
            c.rect('ndcontact', x, 11, x + 4, 9 + WN)
            c.rect('metal1', x, 0, x + 4, 9 + WN)
            c.rect('psubstratepcontact', x, 1, x + 4, 5)
            c.rect('nsubstratencontact', x, 107, x + 4, 111)
        elif k == n:                                                     # NMOS OUT column
            c.rect('ndcontact', x, 11, x + 4, 9 + WN)
            c.rect('metal1', x, 9 + WN, x + 4, 76)
    c.rect('metal1', 15, 71, 10 * n + 12, 76)                            # OUT wire
    c.rect('m2contact', 10 * n + 7, 71, 10 * n + 12, 76)                 # OUT pin (m2 pad)
    c.rect('metal1', 0, 0, W, 6); c.rect('metal1', 0, 106, W, 112)       # rails
    c.label('metal1', 1, 1, 4, 5, 'Gnd!'); c.label('metal1', 1, 107, 4, 111, 'Vdd!')
    return c

LEAF = {n: make_leaf(n) for n in range(1, 6)}
CELLS = {c.name: c for c in LEAF.values()}
H = 114

# ------------------------------------------------------------------ gate-level netlists
def nand(g, name, y, ins):   g.append((leaf_name(len(ins)), name, y, list(ins)))
def inv(g, name, y, a):      g.append(('inv', name, y, [a]))
def xor2(g, p, y, a, b):
    nand(g, p + 'X1', p + 'm', [a, b]); nand(g, p + 'X2', p + 's1', [a, p + 'm'])
    nand(g, p + 'X3', p + 's2', [b, p + 'm']); nand(g, p + 'X4', y, [p + 's1', p + 's2'])

def adder4_gates(P, a, b, cin, s, cout):
    g = []
    for i in range(4):
        xor2(g, '%sPG%d_' % (P, i), '%sp%d' % (P, i), a[i], b[i])
        nand(g, '%sPG%d_GN' % (P, i), '%sgnp%d' % (P, i), [a[i], b[i]])
        inv(g, '%sPG%d_G' % (P, i), '%sg%d' % (P, i), '%sgnp%d' % (P, i))
    p = ['%sp%d' % (P, i) for i in range(4)]; gg = ['%sg%d' % (P, i) for i in range(4)]
    gn = ['%sgn%d' % (P, i) for i in range(4)]
    for i in range(4): inv(g, '%sGN%d' % (P, i), gn[i], gg[i])
    c = [cin, P + 'c1', P + 'c2', P + 'c3', cout]
    nand(g, P + 'X11', P + 't11', [p[0], c[0]]);               nand(g, P + 'X1O', c[1], [gn[0], P + 't11'])
    nand(g, P + 'X21', P + 't21', [p[1], gg[0]]);              nand(g, P + 'X22', P + 't22', [p[1], p[0], c[0]])
    nand(g, P + 'X2O', c[2], [gn[1], P + 't21', P + 't22'])
    nand(g, P + 'X31', P + 't31', [p[2], gg[1]]);              nand(g, P + 'X32', P + 't32', [p[2], p[1], gg[0]])
    nand(g, P + 'X33', P + 't33', [p[2], p[1], p[0], c[0]])
    nand(g, P + 'X3O', c[3], [gn[2], P + 't31', P + 't32', P + 't33'])
    nand(g, P + 'X41', P + 't41', [p[3], gg[2]]);              nand(g, P + 'X42', P + 't42', [p[3], p[2], gg[1]])
    nand(g, P + 'X43', P + 't43', [p[3], p[2], p[1], gg[0]])
    nand(g, P + 'X44', P + 't44', [p[3], p[2], p[1], p[0], c[0]])
    nand(g, P + 'X4O', c[4], [gn[3], P + 't41', P + 't42', P + 't43', P + 't44'])
    for i in range(4): xor2(g, '%sS%d_' % (P, i), s[i], p[i], c[i])
    return g

def cgate_gates(y, c, simd):
    g = []
    inv(g, 'CG_NS', 'simdb', simd); nand(g, 'CG_N', 'cg_t', [c, 'simdb'])
    inv(g, 'CG_O1', y, 'cg_t'); inv(g, 'CG_O2', y, 'cg_t')   # KO=2 output inverter = 2 unit inverters in parallel
    return g

A = lambda n: ['a%d' % i for i in range(n)]
def design(name):
    if name == 'adder4':
        g = adder4_gates('', ['a0', 'a1', 'a2', 'a3'], ['b0', 'b1', 'b2', 'b3'], 'cin',
                         ['s0', 's1', 's2', 's3'], 'cout')
        ports = ['a0', 'a1', 'a2', 'a3', 'b0', 'b1', 'b2', 'b3', 'cin', 's0', 's1', 's2', 's3', 'cout']
        half = sum(leaf_width(len(x[3]) if x[0] != 'inv' else 1) for x in g) // 2
        rowA, rowB, w = [], [], 0
        for x in g:
            (rowA if w < half else rowB).append(x); w += leaf_width(len(x[3]))
        return rowA, rowB, ports
    a = ['a%d' % i for i in range(8)]; b = ['b%d' % i for i in range(8)]; s = ['s%d' % i for i in range(8)]
    g0 = adder4_gates('L_', a[:4], b[:4], 'cin0', s[:4], 'cout0')
    if name == 'simd8':
        g0 += cgate_gates('cin1', 'cout0', 'simd')
        g1 = adder4_gates('H_', a[4:], b[4:], 'cin1', s[4:], 'cout')
        ports = a + b + ['cin0', 'simd'] + s + ['cout0', 'cout']
    elif name == 'base8':
        g1 = adder4_gates('H_', a[4:], b[4:], 'cout0', s[4:], 'cout')
        ports = a + b + ['cin0'] + s + ['cout0', 'cout']
    return g0, g1, ports

# ------------------------------------------------------------------ channel router (m2 vertical stubs / m3 horizontal tracks)
def route_channel(nets):
    """nets: name -> [(col, side)], side 'A' (lower row, stub goes up) / 'B' (upper row, stub goes down)
       returns tracks: list (top first) of lists of net names"""
    span = {n: (min(c for c, _ in p), max(c for c, _ in p)) for n, p in nets.items()}
    colA, colB = {}, {}
    for n, pins in nets.items():
        for c, sd in pins:
            d = colA if sd == 'A' else colB
            assert c not in d, ("column clash", c, sd, n, d[c]); d[c] = n
    pred = defaultdict(set)
    for c, nb in colB.items():
        if c in colA and colA[c] != nb: pred[colA[c]].add(nb)      # B-net must lie above A-net
    unplaced = set(nets); tracks = []
    while unplaced:
        elig = sorted([n for n in unplaced if not (pred[n] & unplaced)], key=lambda n: (span[n][0], n))
        if not elig: raise RuntimeError("vertical-constraint cycle: " + str(sorted(unplaced)[:10]))
        last = -10 ** 9; now = []
        for n in elig:
            if span[n][0] > last: now.append(n); last = span[n][1]
        tracks.append(now); unplaced -= set(now)
    return tracks, span

def build_top(name):
    rowA, rowB, ports = design(name)
    top = Cell(name)
    pins = defaultdict(list); pinext = {}           # net -> [(col,side)], (col,side)-> (y_pad_top_or_bottom rel row)
    def place(row, side):
        x = 0
        for (typ, inst, y, ins) in row:
            n = len(ins)
            top.uses.append((typ, ('A_' if side == 'A' else 'B_') + inst, x, 0 if side == 'A' else None))
            for j, net in enumerate(ins):
                col = x // 10 + (n - 1 - j); pins[net].append((col, side)); pinext[(col, side)] = ('in', net)
            col = x // 10 + n; pins[y].append((col, side)); pinext[(col, side)] = ('out', y)
            x += leaf_width(n)
        return x
    # rows placed after we know channel height -> first collect pins with placeholder y
    xa = place(rowA, 'A'); xb = place(rowB, 'B')
    tracks, span = route_channel(pins)
    N = len(tracks); CH = 10 * N + 15; yB = H + CH
    top.uses = [(c, i, x, (0 if i.startswith('A_') else yB)) for (c, i, x, y) in top.uses]
    ytrack = {}
    for k, tr in enumerate(tracks):
        for n in tr: ytrack[n] = yB - 15 - 10 * k          # m3 track occupies [y, y+5]
    for n, p in pins.items():
        y = ytrack[n]; cs = [c for c, _ in p]
        top.rect('metal3', 10 * min(cs) + 7, y, 10 * max(cs) + 12, y + 5)
        for c, sd in p:
            kind, _ = pinext[(c, sd)]
            top.rect('m3contact', 10 * c + 7, y, 10 * c + 12, y + 5)
            if sd == 'A':
                y0 = 65 if kind == 'in' else 74
                top.rect('metal2', 10 * c + 8, y0, 10 * c + 11, y + 5)
            else:
                y1 = yB + (65 if kind == 'in' else 74)
                top.rect('metal2', 10 * c + 8, y, 10 * c + 11, y1)
    # rails: left extension + vertical straps (m2) joining the two rows
    for (yy) in (0, yB):
        top.rect('metal1', -26, yy + 106, 0, yy + 112); top.rect('metal1', -14, yy, 0, yy + 6)
        top.rect('m2contact', -26, yy + 106, -21, yy + 111); top.rect('m2contact', -14, yy, -9, yy + 5)
    top.rect('metal2', -26, 106, -21, yB + 111); top.rect('metal2', -14, 0, -9, yB + 5)
    top.label('metal1', -25, 107, -22, 110, 'Vdd!'); top.label('metal1', -13, 1, -10, 4, 'Gnd!')
    # ports: label on the first via of the net's m3 track
    for i, p in enumerate(ports, start=1):
        c = min(c for c, _ in pins[p]); y = ytrack[p]
        top.label('metal3', 10 * c + 8, y + 1, 10 * c + 11, y + 4, p, port=i)
    info = dict(tracks=N, CH=CH, yB=yB, widthA=xa, widthB=xb, nets=len(pins), gates=len(rowA) + len(rowB))
    return top, info, (rowA, rowB, ports)

def main():
    for c in LEAF.values(): c.write(CELLS, os.path.join(OUT, c.name + '.mag'))
    infos = {}
    for nm in ('adder4', 'simd8', 'base8'):
        top, info, _ = build_top(nm); CELLS[nm] = top
        top.write(CELLS, os.path.join(OUT, nm + '.mag')); infos[nm] = info
        bb = top.bbox(CELLS); info['bbox'] = bb
        info['size_um'] = ((bb[2] - bb[0]) * 0.09, (bb[3] - bb[1]) * 0.09)
        print(nm, info)
main()
