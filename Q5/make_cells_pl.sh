#!/bin/bash
# make_cells_pl.sh -- turn the *_pl.sp netlists written by extract_cells.tcl into ONE ngspice library: cells_pl.inc
#   * adds  .subckt / .ends   (ext2spice was run with 'subcircuit off')
#   * nfet -> CMOSN , pfet -> CMOSP   (your model names)
#   * drops capacitors whose two terminals are the same node (harmless, but ngspice rejects some)
#   * port order = the order used by cells.inc / your report testbenches
# usage (Cygwin, folder with the *_pl.sp files):   bash make_cells_pl.sh
OUT=cells_pl.inc
echo "* post-layout library (extracted capacitances included)" > $OUT
conv () {   # conv <name used in testbench> <ports in cells.inc order, using the LAYOUT net names> <extracted file>
  [ -f "$3" ] || { echo "missing $3"; return; }
  echo ".subckt $1 $2" >> $OUT
  grep -v '^\*' "$3" | sed -e 's/ nfet / CMOSN /' -e 's/ pfet / CMOSP /' \
      | awk '!($1 ~ /^[Cc]/ && NF==4 && tolower($2)==tolower($3)) {print}' >> $OUT
  echo ".ends $1" >> $OUT; echo >> $OUT
  echo "  $1  <- $3"
}
conv inv    "y a vdd Gnd"          inv_pl.sp
conv nand2  "y a b vdd Gnd"        nand2_pl.sp
conv nand3  "y a b c vdd Gnd"      nand3_pl.sp
conv nand4  "y a b c d vdd Gnd"    nand4_pl.sp
conv nand5  "y a b c d e vdd Gnd"  nand5_pl.sp
conv xor2   "y a b vdd Gnd"        xor2_pl.sp
conv sumbit "p c s vdd Gnd"        sumbit_pl.sp
conv cla    "p0 p1 p2 p3 g0 g1 g2 g3 c0 c1 c2 c3 c4 vdd Gnd"  cla4_pl.sp
conv dff    "D CLK Q vdd Gnd"      dff_pl.sp
cat >> $OUT <<'LOAD'
.subckt loadinv x vdd gnd
MN o x gnd gnd CMOSN W=0.9u L=0.18u
MP o x vdd vdd CMOSP W=1.8u L=0.18u
.ends loadinv
LOAD
echo "written $OUT"
