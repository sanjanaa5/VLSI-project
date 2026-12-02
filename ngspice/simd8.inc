* ===== simd8.inc : 8-bit SIMD-reconfigurable adder (2 x 4-bit CLA) =====
* SIMD_MODE = 0 : 8-bit adder, cout of CLA0 ripples into cin of CLA1
* SIMD_MODE = 1 : dual 4-bit adders, cin of CLA1 forced to 0
* Requires cells.inc (adder4, inv, nand2, ...) included first.

* ---- carry-gating cell:  y = c AND (NOT simd) = NAND2 + INV (+ off-path inverter for simd) ----
* kn = NAND2 size multiplier, ko = output-inverter multiplier (delay-optimised drive of CLA1 cin)
.subckt cgate y c simd vdd gnd kn=1 ko=1
* simd inverter (off the critical path, minimum size)
MNS simdb simd gnd gnd CMOSN W=0.9u L=0.18u
MPS simdb simd vdd vdd CMOSP W=2.16u L=0.18u
* NAND2 (c = input next to the output node -> fastest pin)
MPA t c    vdd vdd CMOSP W={2.16u*kn} L=0.18u
MPB t simdb vdd vdd CMOSP W={2.16u*kn} L=0.18u
MNA t c    n1 gnd CMOSN W={1.8u*kn} L=0.18u
MNB n1 simdb gnd gnd CMOSN W={1.8u*kn} L=0.18u
* output inverter
MNO y t gnd gnd CMOSN W={0.9u*ko} L=0.18u
MPO y t vdd vdd CMOSP W={2.16u*ko} L=0.18u
.ends cgate

.param KN=1 KO=2
.subckt simd8 a0 a1 a2 a3 a4 a5 a6 a7 b0 b1 b2 b3 b4 b5 b6 b7 cin0 simd s0 s1 s2 s3 s4 s5 s6 s7 cout0 cout vdd gnd
XCLA0 a0 a1 a2 a3 b0 b1 b2 b3 cin0 s0 s1 s2 s3 cout0 vdd gnd adder4
XCG   cin1 cout0 simd vdd gnd cgate kn={KN} ko={KO}
XCLA1 a4 a5 a6 a7 b4 b5 b6 b7 cin1 s4 s5 s6 s7 cout vdd gnd adder4
.ends simd8
