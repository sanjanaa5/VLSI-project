#!/usr/bin/env python3
"""Writes the post-layout testbenches. They are the pre-layout Part-II testbenches (same stimuli, loads, .meas)
with the schematic DUT replaced by the extracted layout netlist (simd8_pl.spice / base8_pl.spice)."""
import os, sys
OUT = sys.argv[1] if len(sys.argv) > 1 else "tb"
os.makedirs(OUT, exist_ok=True)
TITLE = "BODDUKURI-SANJANA-2025102016"
bits = range(8)
S = ["s%d" % i for i in bits]

def dut_line(kind, sup="vdda"):
    a = " ".join("a%d" % i for i in bits); b = " ".join("b%d" % i for i in bits)
    if kind == "base": return "XDUT %s %s cin0 %s cout0 cout %s 0 base8" % (a, b, " ".join(S), sup)
    return "XDUT %s %s cin0 simd %s cout0 cout %s 0 simd8" % (a, b, " ".join(S), sup)

def loads(vdd="vdd", c0=False):
    L = ["XL%d s%d %s 0 loadinv" % (i, i, vdd) for i in bits] + ["XLC cout %s 0 loadinv" % vdd]
    if c0: L.append("XLC0 cout0 %s 0 loadinv" % vdd)
    return L

# ------------------------------------------------------------------ delay testbenches (as tb_p2_delay_*.cir)
ALL_MEAS = [("cin", "s3", "cin0", 1, 11), ("cin", "cout0", "cin0", 1, 11), ("cin", "s7", "cin0", 1, 11), ("cin", "cout", "cin0", 1, 11),
            ("b0", "s3", "b0", 21, 31), ("b0", "cout0", "b0", 21, 31), ("b0", "s7", "b0", 21, 31), ("b0", "cout", "b0", 21, 31),
            ("b4", "s7", "b4", 41, 51), ("b4", "cout", "b4", 41, 51)]
M1_MEAS = [m for m in ALL_MEAS if (m[0], m[1]) in [("cin", "s3"), ("cin", "cout0"), ("b0", "s3"), ("b0", "cout0"), ("b4", "s7"), ("b4", "cout")]]

def delay_tb(kind, mode):
    name = {"base": "base", 0: "m0", 1: "m1"}[kind if kind == "base" else mode]
    meas = M1_MEAS if (kind != "base" and mode == 1) else ALL_MEAS
    dutfile = "base8_pl.spice" if kind == "base" else "simd8_pl.spice"
    L = ["* ============================================================",
         "* Part II (Q3/Q4a) : propagation delays, POST-LAYOUT (extracted netlist of the Magic layout)",
         "* Name: BODDUKURI SANJANA Roll: 2025102016   circuit: %s" % {"base": "baseline 8-bit CLA", 0: "SIMD adder, SIMD_MODE=0", 1: "SIMD adder, SIMD_MODE=1"}[kind if kind == "base" else mode],
         "* Same stimulus / loads / .meas as the pre-layout testbench; only the DUT netlist differs.",
         "* ============================================================",
         '.include "tech.txt"', '.include "cells.inc"', '.include "%s"' % dutfile,
         "VDD vdd 0 DC 1.8"]
    if kind != "base": L.append("VSM simd 0 DC %s" % ("0.0" if mode == 0 else "1.8"))
    L += ["VA%d a%d 0 DC 1.8" % (i, i) for i in bits]
    L += ["VB0 b0 0 PULSE(0 1.8 25n 0.1n 0.1n 10n 1u)"] + ["VB%d b%d 0 DC 0" % (i, i) for i in (1, 2, 3, 5, 6, 7)]
    L += ["VB4 b4 0 PULSE(0 1.8 45n 0.1n 0.1n 10n 1u)", "VCI cin0 0 PULSE(0 1.8 5n 0.1n 0.1n 10n 1u)"]
    L.append(dut_line("base" if kind == "base" else "simd", "vdd")); L += loads("vdd", c0=(kind != "base" and mode == 1))
    L += ["", ".control", "tran 5p 65n", "set curplottitle=%s-PII-DELAY-%s-POSTLAYOUT" % (TITLE, name.upper()),
          "plot v(cin0) v(b0)+2 v(b4)+4 v(s3)+6 v(s7)+8 v(cout0)+10 v(cout)+12"]
    names = []
    for (src, dst, trig, t1, t2) in meas:
        up_out = "fall" if dst.startswith("s") else "rise"; dn_out = "rise" if dst.startswith("s") else "fall"
        n_up = "d_%s_%s_up" % (src, dst); n_dn = "d_%s_%s_dn" % (src, dst); names += [n_up, n_dn]
        L.append("meas tran %s trig v(%s) val=0.9 rise=1 td=%dn targ v(%s) val=0.9 %s=1 td=%dn" % (n_up, trig, t1, dst, up_out, t1))
        L.append("meas tran %s trig v(%s) val=0.9 fall=1 td=%dn targ v(%s) val=0.9 %s=1 td=%dn" % (n_dn, trig, t2, dst, dn_out, t2))
    L.append("let wc = 0")
    for n in names: L += ["if ( %s > wc )" % n, "  let wc = %s" % n, "end"]
    L += ["let wcps = wc*1e12", 'echo ""',
          'echo "WORST-CASE delay of this circuit (max of all measurements above) = $&wcps ps"', ".endc", ".end"]
    open(os.path.join(OUT, "tb_pl_delay_%s.cir" % name), "w").write("\n".join(L) + "\n")

# ------------------------------------------------------------------ power testbenches (as tb_p2_power_*.cir)
def power_tb(kind, mode):
    name = {"base": "base", 0: "m0", 1: "m1"}[kind if kind == "base" else mode]
    dutfile = "base8_pl.spice" if kind == "base" else "simd8_pl.spice"
    L = ["* ============================================================",
         "* Part II (Q4b/Q4c) : average power over 10 cycles, POST-LAYOUT (extracted netlist)",
         "* Name: BODDUKURI SANJANA Roll: 2025102016",
         "* The adder core has its OWN supply (VDDA); load inverters and input drivers are on VDD.",
         "* T = 1.1 ns, A=(37n+11) mod 256, B=(91n+5) mod 256, cin0=floor(n/3) mod 2; 10 cycles = 1.1 ns .. 12.1 ns",
         "* If you change T, change .param T, 'tran' and the 'meas from= to=' numbers.",
         "* ============================================================",
         '.include "tech.txt"', '.include "cells.inc"', '.include "%s"' % dutfile,
         ".param T=1.1n", "VDD vdd 0 DC 1.8", "VDDA vdda 0 DC 1.8"]
    if kind != "base": L.append("VSM simd 0 DC %s" % ("0" if mode == 0 else "1.8"))
    L += ["Bn nvec 0 V = floor(time/{T})",
          "BvA vA 0 V = (v(nvec)*37+11) - 256*floor((v(nvec)*37+11)/256)",
          "BvB vB 0 V = (v(nvec)*91+5) - 256*floor((v(nvec)*91+5)/256)",
          "BvC vC 0 V = floor(v(nvec)/3) - 2*floor(v(nvec)/6)"]
    for i in bits:
        L.append("Ba%d a%dr 0 V = 1.8*(floor(v(vA)/%d) - 2*floor(v(vA)/%d))" % (i, i, 2 ** i, 2 ** (i + 1)))
        L.append("Bb%d b%dr 0 V = 1.8*(floor(v(vB)/%d) - 2*floor(v(vB)/%d))" % (i, i, 2 ** i, 2 ** (i + 1)))
    L.append("Bc0 c0r 0 V = 1.8*v(vC)")
    for i in bits: L += ["Ra%d a%dr a%d 50" % (i, i, i), "Ca%d a%d 0 1p" % (i, i)]
    for i in bits: L += ["Rb%d b%dr b%d 50" % (i, i, i), "Cb%d b%d 0 1p" % (i, i)]
    L += ["Rc0 c0r cin0 50", "Cc0 cin0 0 1p", dut_line("base" if kind == "base" else "simd")] + loads("vdd")
    L += ["", ".control", "tran 5p 13.2n", "set curplottitle=%s-PII-POWER-%s-POSTLAYOUT" % (TITLE, name.upper()),
          "plot v(nvec) v(s7)+14 v(cout)+16 v(cout0)+18", "plot -i(vdda)*1e3",
          "meas tran iavg avg i(vdda) from=1.1n to=12.1n", "let p_uW = -iavg*1.8*1e6", 'echo ""',
          'echo "Average power over 10 cycles Pavg = $&p_uW uW"', ".endc", ".end"]
    open(os.path.join(OUT, "tb_pl_power_%s.cir" % name), "w").write("\n".join(L) + "\n")

# ------------------------------------------------------------------ functional testbench (both modes, 600 vectors)
def func_tb(mode):
    nvec = 600; T = 4
    L = ["* ============================================================",
         "* Part II (Q1) : functional check of the EXTRACTED SIMD adder, SIMD_MODE = %d" % mode,
         "* Name: BODDUKURI SANJANA Roll: 2025102016",
         "* %d vectors, %d ns each: A=(37n+11) mod 256, B=(91n+5) mod 256, cin0=floor(n/3) mod 2" % (nvec, T),
         "* mode 0: expected = A+B+cin0 (9 bits).  mode 1: low nibble A[3:0]+B[3:0]+cin0 (5 bits = s3..s0,cout0)",
         "*         and high nibble A[7:4]+B[7:4] (5 bits = s7..s4,cout) checked separately.",
         "* Outputs are compared in the last 0.5 ns of every vector; v(bad)=1 flags a mismatch.  PASS if max v(bad)=0.",
         "* ============================================================",
         '.include "tech.txt"', '.include "cells.inc"', '.include "simd8_pl.spice"',
         ".param T=%dn" % T, "VDD vdd 0 DC 1.8", "VSM simd 0 DC %s" % ("0" if mode == 0 else "1.8"),
         "Bn nvec 0 V = floor(time/{T})",
         "BvA vA 0 V = (v(nvec)*37+11) - 256*floor((v(nvec)*37+11)/256)",
         "BvB vB 0 V = (v(nvec)*91+5) - 256*floor((v(nvec)*91+5)/256)",
         "BvC vC 0 V = floor(v(nvec)/3) - 2*floor(v(nvec)/6)"]
    for i in bits:
        L.append("Ba%d a%dr 0 V = 1.8*(floor(v(vA)/%d) - 2*floor(v(vA)/%d))" % (i, i, 2 ** i, 2 ** (i + 1)))
        L.append("Bb%d b%dr 0 V = 1.8*(floor(v(vB)/%d) - 2*floor(v(vB)/%d))" % (i, i, 2 ** i, 2 ** (i + 1)))
    L.append("Bc0 c0r 0 V = 1.8*v(vC)")
    for i in bits: L += ["Ra%d a%dr a%d 50" % (i, i, i), "Ca%d a%d 0 1p" % (i, i)]
    for i in bits: L += ["Rb%d b%dr b%d 50" % (i, i, i), "Cb%d b%d 0 1p" % (i, i)]
    L += ["Rc0 c0r cin0 50", "Cc0 cin0 0 1p", dut_line("simd", "vdd")] + loads("vdd", c0=True)
    if mode == 0:
        L.append("Bexp expv 0 V = v(vA)+v(vB)+v(vC)")
        L.append("Bobs obsv 0 V = " + " + ".join("%d*u(v(s%d)-0.9)" % (2 ** i, i) for i in bits) + " + 256*u(v(cout)-0.9)")
    else:
        L.append("Bexp expv 0 V = (v(vA)-16*floor(v(vA)/16)) + (v(vB)-16*floor(v(vB)/16)) + v(vC) + 32*(floor(v(vA)/16)+floor(v(vB)/16))")
        L.append("Bobs obsv 0 V = u(v(s0)-0.9) + 2*u(v(s1)-0.9) + 4*u(v(s2)-0.9) + 8*u(v(s3)-0.9) + 16*u(v(cout0)-0.9)"
                 " + 32*(u(v(s4)-0.9) + 2*u(v(s5)-0.9) + 4*u(v(s6)-0.9) + 8*u(v(s7)-0.9) + 16*u(v(cout)-0.9))")
    L += ["Bwin win 0 V = u(v(nvec)-0.5) * u((time/{T} - floor(time/{T})) - 0.875)",
          "Bbad bad 0 V = v(win)*u(abs(v(obsv)-v(expv))-0.5)", "", ".control",
          "tran 20p %dn" % (nvec * T), "set curplottitle=%s-PII-FUNC-M%d-POSTLAYOUT" % (TITLE, mode),
          "plot v(expv) v(obsv)+70 v(bad)*5+140",
          "meas tran maxbad max v(bad)", "meas tran wintime integ v(win)",
          'echo ""', 'echo "Checked window time (should be %.3e s = %d vectors x 0.5 ns)"' % ((nvec - 1) * 0.5e-9, nvec - 1),
          "if ( maxbad < 0.5 )", '  echo "RESULT: PASS - extracted adder correct for every checked vector"', "else",
          '  echo "RESULT: FAIL - see v(bad) in the plot"', "end", ".endc", ".end"]
    open(os.path.join(OUT, "tb_pl_func_m%d.cir" % mode), "w").write("\n".join(L) + "\n")

for kind, mode in (("base", 0), ("simd", 0), ("simd", 1)):
    delay_tb(kind, mode); power_tb(kind, mode)
func_tb(0); func_tb(1)
print(sorted(os.listdir(OUT)))
