* ===== top4.inc : complete circuit of Fig. 1(i) =====
* 8 input DFFs -> 4-bit CLA adder -> 5 output DFFs, one common clock.
* Assumption: every adder output (s0..s3, cout) drives the fixed 20L/10L load inverter
* (as required by the handout) in addition to the D input of its output flip-flop.
* cin is a plain input of the adder block (tied to ground for Fig. 1(i)).
.subckt cla4_sys a0 a1 a2 a3 b0 b1 b2 b3 cin clk s0 s1 s2 s3 cout vdd gnd
* input registers
XDA0 a0 clk qa0 vdd gnd dff
XDA1 a1 clk qa1 vdd gnd dff
XDA2 a2 clk qa2 vdd gnd dff
XDA3 a3 clk qa3 vdd gnd dff
XDB0 b0 clk qb0 vdd gnd dff
XDB1 b1 clk qb1 vdd gnd dff
XDB2 b2 clk qb2 vdd gnd dff
XDB3 b3 clk qb3 vdd gnd dff
* combinational adder
XADD qa0 qa1 qa2 qa3 qb0 qb1 qb2 qb3 cin sx0 sx1 sx2 sx3 cx vdd gnd adder4
* handout load on each adder output
XLA0 sx0 vdd gnd loadinv
XLA1 sx1 vdd gnd loadinv
XLA2 sx2 vdd gnd loadinv
XLA3 sx3 vdd gnd loadinv
XLAC cx  vdd gnd loadinv
* output registers
XDS0 sx0 clk s0   vdd gnd dff
XDS1 sx1 clk s1   vdd gnd dff
XDS2 sx2 clk s2   vdd gnd dff
XDS3 sx3 clk s3   vdd gnd dff
XDSC cx  clk cout vdd gnd dff
.ends cla4_sys
