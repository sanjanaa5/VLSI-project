* ===== base8.inc : baseline 8-bit CLA adder (NO gating cell) =====
* cout0 is brought out as a port only so that the same testbenches can be used;
* it is connected directly to cin of CLA1.
.subckt base8 a0 a1 a2 a3 a4 a5 a6 a7 b0 b1 b2 b3 b4 b5 b6 b7 cin0 s0 s1 s2 s3 s4 s5 s6 s7 cout0 cout vdd gnd
XCLA0 a0 a1 a2 a3 b0 b1 b2 b3 cin0 s0 s1 s2 s3 cout0 vdd gnd adder4
XCLA1 a4 a5 a6 a7 b4 b5 b6 b7 cout0 s4 s5 s6 s7 cout vdd gnd adder4
.ends base8
