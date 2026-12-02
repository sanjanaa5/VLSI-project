# ---------------------------------------------------------------------------
#  run_layout.tcl  --  DRC + parasitic extraction of the Part-II layout cells
#  Start Magic the same way you start it for your other layouts, e.g.
#       magic -dnull -noconsole -T SCN6M_DEEP_09.tech27 run_layout.tcl
#  (or paste the lines into the Magic console / "source run_layout.tcl")
#  Needs the .mag files (inv nand2..nand5 adder4 base8 simd8) in the current directory.
#  Output: <cell>.spice  (raw extraction, flat)  +  a DRC error count for every cell
# ---------------------------------------------------------------------------
drc euclidean on
foreach cell {inv nand2 nand3 nand4 nand5 adder4 base8 simd8} {
    load $cell
    select top cell
    drc check
    drc catchup
    puts "DRC $cell :  [drc listall count]"
    if {[lsearch {adder4 base8 simd8} $cell] >= 0} {
        extract all
        ext2spice hierarchy off
        ext2spice format ngspice
        ext2spice cthresh 0
        ext2spice rthresh infinite
        ext2spice
        puts "extracted $cell -> $cell.spice"
    }
}
puts "done"
quit -noprompt
