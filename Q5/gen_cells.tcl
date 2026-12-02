# ======================================================================
#  gen_cells.tcl  --  builds  inv, nand2-5, xor2/sumbit, c2mos, dff, cla4
#  Usage (from the folder that holds SCN6M_DEEP_09.tech27 + vlsi_lib.tcl):
#      magic -dnull -noconsole -T SCN6M_DEEP.09 gen_cells.tcl
#  or inside the Magic console:   source gen_cells.tcl
#  Output: one .mag file per cell in the current directory.
# ======================================================================
source vlsi_lib.tcl
# load the course tech file unless Magic was already started with it (-T SCN6M_DEEP.09)
if {![string match *DEEP* [tech filename]]} { tech load SCN6M_DEEP.09 }

# ---------------------------------------------------------------------
# 1) NAND-row library   (Wn: inv 10, NANDn 10*n lambda ; Wp = 24 lambda)
# ---------------------------------------------------------------------
set YP 75 ; set WPM 24
make_inv inv $YP $WPM
foreach n {2 3 4 5} { make_nand $n nand$n $YP $WPM }

# ---------------------------------------------------------------------
# 2) SUM BIT  :  s = p XOR c  = four NAND2        (also used as XOR2)
#      m  = nand(p,c) ; s1 = nand(p,m) ; s2 = nand(c,m) ; s = nand(s1,s2)
# ---------------------------------------------------------------------
buildrow sumbit {{x1 nand2} {x2 nand2} {x3 nand2} {x4 nand2}} {
  {p  {x1.a x2.a}}  {c  {x1.b x3.a}}  {m  {x1.y x2.b x3.b}}
  {s1 {x2.y x4.a}}  {s2 {x3.y x4.b}}  {s  {x4.y}} }
buildrow xor2 {{x1 nand2} {x2 nand2} {x3 nand2} {x4 nand2}} {
  {a  {x1.a x2.a}}  {b  {x1.b x3.a}}  {m  {x1.y x2.b x3.b}}
  {s1 {x2.y x4.a}}  {s2 {x3.y x4.b}}  {y  {x4.y}} }

# ---------------------------------------------------------------------
# 3) CLA  (NAND-NAND, c_{i+1} = g_i + p_i c_i expanded)
#    inputs p0..p3 g0..g3 c0      outputs c1 c2 c3 c4(=Cout)
#    gbar_i is made inside with a unit inverter
# ---------------------------------------------------------------------
set cl {}      ;# instance list
set nl {}      ;# net -> pin list (built below)
proc addg {inst cell} { global cl; lappend cl [list $inst $cell] }
array set NETS {}
proc con {net args} { global NETS; foreach a $args {lappend NETS($net) $a} }

#  c1 = nand2( nand2(p0,c0) , gb0 )
addg ig0 inv;    con g0 ig0.a;  con gb0 ig0.y
addg n1a nand2;  con p0 n1a.a;  con c0 n1a.b;  con n1a n1a.y
addg c1  nand2;  con n1a c1.a;  con gb0 c1.b;  con c1 c1.y
#  c2 = nand3( nand2(p1,g0) , nand3(p1,p0,c0) , gb1 )
addg ig1 inv;    con g1 ig1.a;  con gb1 ig1.y
addg n2a nand2;  con p1 n2a.a;  con g0 n2a.b;  con n2a n2a.y
addg n2b nand3;  con p1 n2b.a;  con p0 n2b.b;  con c0 n2b.c;  con n2b n2b.y
addg c2  nand3;  con n2a c2.a;  con n2b c2.b;  con gb1 c2.c;  con c2 c2.y
#  c3 = nand4( p2g1 , p2p1g0 , p2p1p0c0 , gb2 )
addg ig2 inv;    con g2 ig2.a;  con gb2 ig2.y
addg n3a nand2;  con p2 n3a.a;  con g1 n3a.b;  con n3a n3a.y
addg n3b nand3;  con p2 n3b.a;  con p1 n3b.b;  con g0 n3b.c;  con n3b n3b.y
addg n3c nand4;  con p2 n3c.a;  con p1 n3c.b;  con p0 n3c.c;  con c0 n3c.d;  con n3c n3c.y
addg c3  nand4;  con n3a c3.a;  con n3b c3.b;  con n3c c3.c;  con gb2 c3.d;  con c3 c3.y
#  c4 = nand5( p3g2 , p3p2g1 , p3p2p1g0 , p3p2p1p0c0 , gb3 )
addg ig3 inv;    con g3 ig3.a;  con gb3 ig3.y
addg n4a nand2;  con p3 n4a.a;  con g2 n4a.b;  con n4a n4a.y
addg n4b nand3;  con p3 n4b.a;  con p2 n4b.b;  con g1 n4b.c;  con n4b n4b.y
addg n4c nand4;  con p3 n4c.a;  con p2 n4c.b;  con p1 n4c.c;  con g0 n4c.d;  con n4c n4c.y
addg n4d nand5;  con p3 n4d.a;  con p2 n4d.b;  con p1 n4d.c;  con p0 n4d.d;  con c0 n4d.e;  con n4d n4d.y
addg c4  nand5;  con n4a c4.a;  con n4b c4.b;  con n4c c4.c;  con n4d c4.d;  con gb3 c4.e;  con c4 c4.y
foreach n [array names NETS] { lappend nl [list $n $NETS($n)] }
buildrow cla4 $cl $nl

# ---------------------------------------------------------------------
# 4) C2MOS master-slave D flip-flop  (rising-edge, non-inverting)
#    clocked inverter : P stack = (D , CKP)   N stack = (D , CKN)
#    master: CKP=CLK , CKN=CLKB   (transparent while CLK = 0)
#    slave : CKP=CLKB, CKN=CLK    (transparent while CLK = 1)
#    Wn = 20 lambda (1.8 um) , Wp = 48 lambda (4.32 um), L = 2 lambda
# ---------------------------------------------------------------------
set YP2 45 ; set WPM2 48
make_inv dffinv $YP2 $WPM2
stackcell c2mos -wn 20 -wp 48 -yp $YP2 -wpmax $WPM2 \
    -pg {d ckp {}} -ng {d {} ckn} -pn {vdd {} {} y} -nn {Gnd {} {} y} -outs y
buildrow dff {{ci dffinv} {m c2mos} {s c2mos}} {
  {CLK  {ci.a m.ckp s.ckn}}  {CLKB {ci.y m.ckn s.ckp}}
  {D    {m.d}}  {X {m.y s.d}}  {Q {s.y}} }

# ---------------------------------------------------------------------
# 5) DRC all cells
# ---------------------------------------------------------------------
foreach c {inv nand2 nand3 nand4 nand5 sumbit xor2 cla4 dffinv c2mos dff} {
  load $c; select top cell; drc on; drc check; drc catchup
  puts "DRC  $c : [expr {[llength [drc listall why]]/2}] rule(s) violated"
}
puts "done."
quit -noprompt
