* ===== cells.inc : static-CMOS cell library + TG master-slave DFF =====
* lambda = 0.09u, L = 2*lambda = 0.18u.  Unit inverter Wn=0.9u (10L) Wp=1.8u (20L)
* NOTE: model names CMOSN / CMOSP -- change if your tech file names them differently.

.subckt inv y x vdd gnd
MN y x gnd gnd CMOSN W=0.9u L=0.18u
MP y x vdd vdd CMOSP W=2.16u L=0.18u
.ends inv

* NAND-n : n series NMOS (W = n*0.9u), n parallel PMOS (W = 1.8u)
.subckt nand2 y a b vdd gnd
MP1 y a vdd vdd CMOSP W=2.16u L=0.18u
MP2 y b vdd vdd CMOSP W=2.16u L=0.18u
MN1 y a n1 gnd CMOSN W=1.8u L=0.18u
MN2 n1 b gnd gnd CMOSN W=1.8u L=0.18u
.ends nand2

.subckt nand3 y a b c vdd gnd
MP1 y a vdd vdd CMOSP W=2.16u L=0.18u
MP2 y b vdd vdd CMOSP W=2.16u L=0.18u
MP3 y c vdd vdd CMOSP W=2.16u L=0.18u
MN1 y a n1 gnd CMOSN W=2.7u L=0.18u
MN2 n1 b n2 gnd CMOSN W=2.7u L=0.18u
MN3 n2 c gnd gnd CMOSN W=2.7u L=0.18u
.ends nand3

.subckt nand4 y a b c d vdd gnd
MP1 y a vdd vdd CMOSP W=2.16u L=0.18u
MP2 y b vdd vdd CMOSP W=2.16u L=0.18u
MP3 y c vdd vdd CMOSP W=2.16u L=0.18u
MP4 y d vdd vdd CMOSP W=2.16u L=0.18u
MN1 y a n1 gnd CMOSN W=3.6u L=0.18u
MN2 n1 b n2 gnd CMOSN W=3.6u L=0.18u
MN3 n2 c n3 gnd CMOSN W=3.6u L=0.18u
MN4 n3 d gnd gnd CMOSN W=3.6u L=0.18u
.ends nand4

.subckt nand5 y a b c d e vdd gnd
MP1 y a vdd vdd CMOSP W=2.16u L=0.18u
MP2 y b vdd vdd CMOSP W=2.16u L=0.18u
MP3 y c vdd vdd CMOSP W=2.16u L=0.18u
MP4 y d vdd vdd CMOSP W=2.16u L=0.18u
MP5 y e vdd vdd CMOSP W=2.16u L=0.18u
MN1 y a n1 gnd CMOSN W=4.5u L=0.18u
MN2 n1 b n2 gnd CMOSN W=4.5u L=0.18u
MN3 n2 c n3 gnd CMOSN W=4.5u L=0.18u
MN4 n3 d n4 gnd CMOSN W=4.5u L=0.18u
MN5 n4 e gnd gnd CMOSN W=4.5u L=0.18u
.ends nand5

* XOR from four NAND2 (16 T)
.subckt xor2 y a b vdd gnd
X1 m  a b  vdd gnd nand2
X2 s1 a m  vdd gnd nand2
X3 s2 b m  vdd gnd nand2
X4 y  s1 s2 vdd gnd nand2
.ends xor2

* P/G bit : p = a^b , g = a.b
.subckt pgbit a b p g vdd gnd
X1 p  a b vdd gnd xor2
X2 gn a b vdd gnd nand2
X3 g  gn vdd gnd inv
.ends pgbit

* Carry look-ahead generator (NAND-NAND, no ripple)
.subckt cla p0 p1 p2 p3 g0 g1 g2 g3 c0 c1 c2 c3 c4 vdd gnd
XGN0 gn0 g0 vdd gnd inv
XGN1 gn1 g1 vdd gnd inv
XGN2 gn2 g2 vdd gnd inv
XGN3 gn3 g3 vdd gnd inv
* c1 = g0 + p0 c0
X11 t11 p0 c0 vdd gnd nand2
X1O c1 gn0 t11 vdd gnd nand2
* c2 = g1 + p1 g0 + p1 p0 c0
X21 t21 p1 g0 vdd gnd nand2
X22 t22 p1 p0 c0 vdd gnd nand3
X2O c2 gn1 t21 t22 vdd gnd nand3
* c3
X31 t31 p2 g1 vdd gnd nand2
X32 t32 p2 p1 g0 vdd gnd nand3
X33 t33 p2 p1 p0 c0 vdd gnd nand4
X3O c3 gn2 t31 t32 t33 vdd gnd nand4
* c4
X41 t41 p3 g2 vdd gnd nand2
X42 t42 p3 p2 g1 vdd gnd nand3
X43 t43 p3 p2 p1 g0 vdd gnd nand4
X44 t44 p3 p2 p1 p0 c0 vdd gnd nand5
X4O c4 gn3 t41 t42 t43 t44 vdd gnd nand5
.ends cla

* Complete combinational 4-bit adder
.subckt adder4 a0 a1 a2 a3 b0 b1 b2 b3 cin s0 s1 s2 s3 cout vdd gnd
XPG0 a0 b0 p0 g0 vdd gnd pgbit
XPG1 a1 b1 p1 g1 vdd gnd pgbit
XPG2 a2 b2 p2 g2 vdd gnd pgbit
XPG3 a3 b3 p3 g3 vdd gnd pgbit
XCLA p0 p1 p2 p3 g0 g1 g2 g3 cin c1 c2 c3 cout vdd gnd cla
XS0 s0 p0 cin vdd gnd xor2
XS1 s1 p1 c1  vdd gnd xor2
XS2 s2 p2 c2  vdd gnd xor2
XS3 s3 p3 c3  vdd gnd xor2
.ends adder4

* Fixed load required by the handout: Wp/Wn = 20L/10L, L = 2L
.subckt loadinv x vdd gnd
MN o x gnd gnd CMOSN W=0.9u L=0.18u
MP o x vdd vdd CMOSP W=1.8u L=0.18u
.ends loadinv

* Transmission gate: n-gate = cn, p-gate = cp

* C2MOS master-slave D flip-flop, rising edge
.subckt dff d clk q vdd gnd
XCI clkb clk vdd gnd inv
MPM1 pm clk vdd vdd CMOSP W=4.32u L=0.18u
MPM2 x d pm vdd CMOSP W=4.32u L=0.18u
MNM1 x d nm gnd CMOSN W=1.8u L=0.18u
MNM2 nm clkb gnd gnd CMOSN W=1.8u L=0.18u
MPS1 ps clkb vdd vdd CMOSP W=4.32u L=0.18u
MPS2 q x ps vdd CMOSP W=4.32u L=0.18u
MNS1 q x ns gnd CMOSN W=1.8u L=0.18u
MNS2 ns clk gnd gnd CMOSN W=1.8u L=0.18u
.ends dff
