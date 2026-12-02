#!/usr/bin/env python3
"""Independent sanity checker for the generated .mag files (NOT a replacement for Magic DRC / ext2spice).
 1. parses the .mag files (hierarchy, translation only)
 2. extracts connectivity + MOS devices and compares them (graph hash) with the gate-level schematic
 3. spacing / width checks for poly, metal1-3 and well/diffusion rules that Magic's DRC will also apply
 4. gate-level logic test of the netlists (adder4 / base8 / simd8 in both modes)"""
import sys, os, math, random, importlib.util
from collections import defaultdict
import networkx as nx

D = sys.argv[1] if len(sys.argv) > 1 else "mag"
sys.argv = [sys.argv[0], "/tmp/_unused"]
spec = importlib.util.spec_from_file_location("gen", os.path.join(os.path.dirname(os.path.abspath(__file__)), "gen.py"))
gen = importlib.util.module_from_spec(spec)
src = open(spec.origin).read().replace("\nmain()\n", "\n")
exec(compile(src, "gen", "exec"), gen.__dict__)

# ---------------------------------------------------------------- parse .mag
def parse(name, cache={}):
    if name in cache: return cache[name]
    rects = defaultdict(list); uses = []; labels = []; layer = None; cur = None
    lines = open(os.path.join(D, name + ".mag")).read().split("\n")
    i = 0
    while i < len(lines):
        t = lines[i].split()
        if t:
            if t[0] == "<<": layer = t[1]
            elif t[0] == "rect": rects[layer].append(tuple(map(int, t[1:5])))
            elif t[0] == "use": cur = {"cell": t[1], "inst": t[2]}; uses.append(cur)
            elif t[0] == "transform":
                v = list(map(int, t[1:7])); assert v[0] == 1 and v[1] == 0 and v[3] == 0 and v[4] == 1
                cur["tx"], cur["ty"] = v[2], v[5]
            elif t[0] == "rlabel": labels.append((t[1], *map(int, t[2:6]), t[7]))
        i += 1
    cache[name] = (rects, uses, labels); return cache[name]

def flatten(name, tx=0, ty=0, out=None, lab=None):
    out = [] if out is None else out; lab = [] if lab is None else lab
    rects, uses, labels = parse(name)
    for L, rs in rects.items():
        for (a, b, c, d) in rs: out.append((L, a + tx, b + ty, c + tx, d + ty))
    for (L, a, b, c, d, t) in labels: lab.append((L, a + tx, b + ty, c + tx, d + ty, t))
    for u in uses: flatten(u["cell"], tx + u["tx"], ty + u["ty"], out, lab)
    return out, lab

EL = {'nwell': ['NW'], 'polysilicon': ['POLY'], 'ndiffusion': ['ND'], 'pdiffusion': ['PD'],
      'ndcontact': ['ND', 'M1'], 'pdcontact': ['PD', 'M1'], 'nsubstratencontact': ['NT', 'M1'],
      'psubstratepcontact': ['PT', 'M1'], 'pm12contact': ['POLY', 'M1', 'M2'], 'metal1': ['M1'],
      'm2contact': ['M1', 'M2'], 'metal2': ['M2'], 'm3contact': ['M2', 'M3'], 'metal3': ['M3']}
LAB = {'metal1': 'M1', 'metal2': 'M2', 'metal3': 'M3'}

def sub(r, p):                      # rectangle r minus rectangle p -> list of rects
    a, b, c, d = r; e, f, g, h = p
    if g <= a or e >= c or h <= b or f >= d: return [r]
    out = []
    if e > a: out.append((a, b, e, d))
    if g < c: out.append((g, b, c, d))
    mx1, mx2 = max(a, e), min(c, g)
    if f > b: out.append((mx1, b, mx2, f))
    if h < d: out.append((mx1, h, mx2, d))
    return out

def touch(r, s):
    ox = min(r[2], s[2]) - max(r[0], s[0]); oy = min(r[3], s[3]) - max(r[1], s[1])
    return (ox > 0 and oy >= 0) or (oy > 0 and ox >= 0)

def dist(r, s):
    dx = max(r[0], s[0]) - min(r[2], s[2]); dy = max(r[1], s[1]) - min(r[3], s[3])
    if dx <= 0 and dy <= 0: return -1
    if dx > 0 and dy > 0: return math.hypot(dx, dy)
    return max(dx, dy)

class UF:
    def __init__(s): s.p = []
    def add(s): s.p.append(len(s.p)); return len(s.p) - 1
    def f(s, x):
        while s.p[x] != x: s.p[x] = s.p[s.p[x]]; x = s.p[x]
        return x
    def u(s, a, b): s.p[s.f(a)] = s.f(b)

def extract(top):
    shapes, labels = flatten(top)
    uf = UF(); items = defaultdict(list)           # electrical layer -> [(rect, idx)]
    polys = [(a, b, c, d) for (L, a, b, c, d) in shapes if L in ('polysilicon', 'pm12contact')]
    for (L, a, b, c, d) in shapes:
        ids = []
        for el in EL[L]:
            r = (a, b, c, d)
            if el in ('ND', 'PD') and L in ('ndiffusion', 'pdiffusion'):
                pieces = [r]
                for p in polys:
                    pieces = [q for x in pieces for q in sub(x, p)]
                for q in pieces:
                    i = uf.add(); items[el].append((q, i))
                continue
            i = uf.add(); items[el].append((r, i)); ids.append(i)
        for k in range(1, len(ids)): uf.u(ids[0], ids[k])
    # connect touching rects per electrical layer (sweep)
    for el, lst in items.items():
        lst.sort(key=lambda t: t[0][0]); act = []
        for (r, i) in lst:
            act = [(s, j) for (s, j) in act if s[2] >= r[0]]
            for (s, j) in act:
                if touch(r, s): uf.u(i, j)
            act.append((r, i))
    # devices
    devs = []
    nd = items['ND']; pd = items['PD']
    for (typ, dl) in (('N', nd), ('P', pd)):
        for (pr, pi) in items['POLY']:
            for (dr, di) in dl:
                pass
    # channel regions: poly rect x original diffusion strips
    strips = {'N': [(a, b, c, d) for (L, a, b, c, d) in shapes if L == 'ndiffusion'],
              'P': [(a, b, c, d) for (L, a, b, c, d) in shapes if L == 'pdiffusion']}
    pr_all = [(a, b, c, d, i) for (r, i) in items['POLY'] for (a, b, c, d) in [r]]
    for typ in 'NP':
        dl = nd if typ == 'N' else pd
        for s in strips[typ]:
            for (a, b, c, d, i) in pr_all:
                ch = (max(a, s[0]), max(b, s[1]), min(c, s[2]), min(d, s[3]))
                if ch[2] > ch[0] and ch[3] > ch[1] and (a, b, c, d) != ch:
                    # poly pad rectangles of pm12c are not on diffusion; gate poly spans
                    W = ch[3] - ch[1]; L = ch[2] - ch[0]
                    left = right = None
                    for (q, j) in dl:
                        if q[2] == ch[0] and min(q[3], ch[3]) - max(q[1], ch[1]) > 0: left = uf.f(j)
                        if q[0] == ch[2] and min(q[3], ch[3]) - max(q[1], ch[1]) > 0: right = uf.f(j)
                    devs.append((typ, W, L, uf.f(i), left, right))
    # labels -> components
    lab = []
    for (L, a, b, c, d, t) in labels:
        x, y = (a + c) / 2, (b + d) / 2; found = None
        for (r, i) in items[LAB[L]]:
            if r[0] <= x <= r[2] and r[1] <= y <= r[3]: found = uf.f(i); break
        assert found is not None, ("label not on metal", t, x, y)
        lab.append((t, found))
    return uf, items, devs, lab

def merged(devs):
    m = defaultdict(lambda: [0, None])
    for (typ, W, L, g, s, d) in devs:
        k = (typ, g, frozenset((s, d))); m[k][0] += W; m[k][1] = L
    return [(k[0], v[0], v[1], k[1], tuple(k[2])) for k, v in m.items()]

def graph_hash(devlist, netname):
    G = nx.Graph()
    for n, nm in netname.items(): G.add_node(('n', n), lbl='net:' + nm)
    for i, (typ, W, L, g, sd) in enumerate(devlist):
        G.add_node(('d', i), lbl='%s%d_%d' % (typ, W, L))
        G.add_edge(('d', i), ('n', g), lbl='g')
        for s in sd: G.add_edge(('d', i), ('n', s), lbl='sd')
    return nx.weisfeiler_lehman_graph_hash(G, node_attr='lbl', edge_attr='lbl', iterations=8), G

def schematic(gates):
    devs = []; names = {}
    names['Vdd!'] = 'Vdd!'; names['Gnd!'] = 'Gnd!'
    for (typ, nm, y, ins) in gates:
        n = len(ins)
        for j in range(n): devs.append(('P', 24, 2, ins[j], ('Vdd!', y)))
        chain = [y] + ['%s_n%d' % (nm, j) for j in range(1, n)] + ['Gnd!']
        for j in range(n): devs.append(('N', 10 * n, 2, ins[j], (chain[j], chain[j + 1])))
    # merge parallel
    m = defaultdict(lambda: [0, None])
    for (t, W, L, g, sd) in devs:
        k = (t, g, frozenset(sd)); m[k][0] += W; m[k][1] = L
    return [(k[0], v[0], v[1], k[1], tuple(k[2])) for k, v in m.items()]

def check_lvs(name):
    rowA, rowB, ports = gen.design(name)
    uf, items, devs, lab = extract(name)
    ok = True
    comp_names = defaultdict(set)
    for t, c in lab: comp_names[c].add(t)
    for c, ns in comp_names.items():
        ports_in = [n for n in ns if n not in ('Vdd!', 'Gnd!')]
        if len(ports_in) > 1 or (ports_in and len(ns) > len(ports_in)):
            print("  SHORT between labels:", ns); ok = False
    for n in ('Vdd!', 'Gnd!'):
        cs = {c for t, c in lab if t == n}
        if len(cs) != 1: print("  rail", n, "split into", len(cs), "nets"); ok = False
    pcs = [c for t, c in lab if t in ports]
    if len(set(pcs)) != len(ports): print("  port nets merged/missing"); ok = False
    ml = merged(devs)
    # layout graph
    ln = {}
    for t, c in lab: ln[c] = t
    nets = set()
    for (typ, W, L, g, sd) in ml:
        nets.add(g); nets.update(sd)
    lay_names = {n: ln.get(n, '') for n in nets}
    sch = schematic(gen_gates(name))
    snets = set()
    for (typ, W, L, g, sd) in sch:
        snets.add(g); snets.update(sd)
    sch_names = {n: (n if (n in ports or n in ('Vdd!', 'Gnd!')) else '') for n in snets}
    h1, G1 = graph_hash(ml, lay_names); h2, G2 = graph_hash(sch, sch_names)
    cnt = lambda dl: (sum(1 for d in dl if d[0] == 'N'), sum(1 for d in dl if d[0] == 'P'))
    print("  layout devices(merged) N/P:", cnt(ml), " schematic:", cnt(sch), " raw layout MOS:", len(devs))
    print("  WL hash equal:", h1 == h2, " net count:", len(nets), len(snets))
    # exact (VF2) isomorphism on the device graph
    gm = nx.isomorphism.GraphMatcher(G1, G2, node_match=lambda a, b: a['lbl'] == b['lbl'],
                                     edge_match=lambda a, b: a['lbl'] == b['lbl'])
    iso = gm.is_isomorphic()
    print("  exact graph isomorphism (LVS):", iso)
    return ok and h1 == h2 and iso

def gen_gates(name):
    a, b, p = gen.design(name); return a + b

# ---------------------------------------------------------------- spacing / width checks
RULE_SP = {'M1': 3, 'M2': 4, 'M3': 4, 'POLY': 3}
RULE_W = {'M1': 3, 'M2': 3, 'M3': 3, 'POLY': 2}
def check_drc(name):
    uf, items, devs, lab = extract(name)
    bad = 0
    for el, sp in RULE_SP.items():
        lst = sorted(items[el], key=lambda t: t[0][0]); act = []
        for (r, i) in lst:
            if min(r[2] - r[0], r[3] - r[1]) < RULE_W[el]:
                print("  width", el, r); bad += 1
            act = [(s, j) for (s, j) in act if s[2] + sp > r[0]]
            for (s, j) in act:
                if uf.f(i) != uf.f(j):
                    d = dist(r, s)
                    if 0 <= d < sp or d == -1:
                        print("  spacing", el, r, s, d); bad += 1
            act.append((r, i))
    shapes, _ = flatten(name)
    nw = [(a, b, c, d) for (L, a, b, c, d) in shapes if L == 'nwell']
    nd = [(a, b, c, d) for (L, a, b, c, d) in shapes if L in ('ndiffusion', 'ndcontact')]
    pdf = [(a, b, c, d) for (L, a, b, c, d) in shapes if L in ('pdiffusion', 'pdcontact')]
    for x in nd:
        for w in nw:
            if dist(x, w) != 0 and dist(x, w) < 6 and not (w[0] <= x[0] and x[2] <= w[2] and w[1] <= x[1] and x[3] <= w[3]):
                print("  nwell-ndiff spacing", x, w, dist(x, w)); bad += 1
            if dist(x, w) == -1: print("  ndiff inside nwell", x, w); bad += 1
    for x in pdf:
        if not any(w[0] + 6 <= x[0] and x[2] <= w[2] - 6 and w[1] + 6 <= x[1] and x[3] <= w[3] - 6 for w in nw):
            print("  pdiff not enclosed by nwell by 6", x); bad += 1
    for x in nd:
        for y in pdf:
            if 0 <= dist(x, y) < 12 or dist(x, y) == -1: print("  ndiff-pdiff spacing", x, y, dist(x, y)); bad += 1
    print("  DRC-lite violations:", bad)
    return bad == 0

# ---------------------------------------------------------------- logic test of the gate netlists
def evalnet(gates, inputs):
    val = dict(inputs); drv = defaultdict(list)
    for (t, n, y, ins) in gates: drv[y].append((t, ins))
    def f(net):
        if net in val: return val[net]
        t, ins = drv[net][0]
        r = 1 - int(all(f(i) for i in ins)); val[net] = r; return r
    return f

def logic_test():
    ok = True
    for name in ('adder4', 'base8', 'simd8'):
        gates = gen_gates(name); rnd = random.Random(1)
        for _ in range(3000):
            if name == 'adder4':
                A, B, c = rnd.randrange(16), rnd.randrange(16), rnd.randrange(2)
                inp = {'cin': c}
                for i in range(4): inp['a%d' % i] = A >> i & 1; inp['b%d' % i] = B >> i & 1
                f = evalnet(gates, inp)
                got = sum(f('s%d' % i) << i for i in range(4)) + (f('cout') << 4)
                if got != A + B + c: ok = False; print("  adder4 FAIL", A, B, c); break
            else:
                A, B, c = rnd.randrange(256), rnd.randrange(256), rnd.randrange(2)
                for mode in ((0,) if name == 'base8' else (0, 1)):
                    inp = {'cin0': c}
                    if name == 'simd8': inp['simd'] = mode
                    for i in range(8): inp['a%d' % i] = A >> i & 1; inp['b%d' % i] = B >> i & 1
                    f = evalnet(gates, inp)
                    s = sum(f('s%d' % i) << i for i in range(8)); co = f('cout'); c0 = f('cout0')
                    if mode == 0:
                        exp = A + B + c; got = s + (co << 8)
                    else:
                        lo = (A & 15) + (B & 15) + c; hi = (A >> 4) + (B >> 4)
                        exp = (lo & 15) + ((hi & 15) << 4) + ((lo >> 4) << 8) + ((hi >> 4) << 9)
                        got = s + (c0 << 8) + (co << 9)
                    if got != exp: ok = False; print("  %s mode %d FAIL" % (name, mode), A, B, c, got, exp); break
        print("  logic test", name, "OK" if ok else "FAIL")
    return ok

if __name__ == "__main__":
    allok = logic_test()
    for nm in ('inv', 'nand2', 'nand3', 'nand4', 'nand5'):
        print("DRC-lite", nm); allok &= check_drc(nm)
    for nm in ('adder4', 'simd8', 'base8'):
        print("== LVS", nm); allok &= check_lvs(nm)
        print("== DRC-lite", nm); allok &= check_drc(nm)
    print("ALL OK" if allok else "PROBLEMS FOUND")
