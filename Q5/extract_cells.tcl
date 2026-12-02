# extract_cells.tcl -- post-layout netlists for every generated cell
#   magic -dnull -noconsole -T SCN6M_DEEP.09 extract_cells.tcl
# Produces  <cell>.sp  (no parasitic C, flat)  and  <cell>_pl.sp  (with extracted C).
# In the .sp files: nfet -> CMOSN , pfet -> CMOSP  (your TSMC_180nm.txt model names), e.g.
#   sed -i 's/ nfet / CMOSN /; s/ pfet / CMOSP /' cla4_pl.sp
if {![string match *DEEP* [tech filename]]} { tech load SCN6M_DEEP.09 }
foreach c {inv nand2 nand3 nand4 nand5 sumbit xor2 cla4 dffinv c2mos dff} {
  load $c
  extract all
  ext2spice lvs ; ext2spice hierarchy off ; ext2spice subcircuit off
  ext2spice -o $c.sp
  ext2spice cthresh 0
  ext2spice -o ${c}_pl.sp
}
quit -noprompt
