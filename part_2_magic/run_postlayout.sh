#!/bin/sh
# usage: sh run_postlayout.sh      (needs ngspice, tech.txt, cells.inc, simd8_pl.spice, base8_pl.spice in this folder)
# runs all post-layout testbenches in batch mode (plot commands removed) and prints the numbers you need.
mkdir -p logs
for tb in tb_pl_func_m0 tb_pl_func_m1 tb_pl_delay_base tb_pl_delay_m0 tb_pl_delay_m1 tb_pl_power_base tb_pl_power_m0 tb_pl_power_m1; do
  grep -v -E '^(plot|set curplottitle)' $tb.cir > logs/$tb.batch.cir
  ngspice -b -o logs/$tb.log logs/$tb.batch.cir
  echo "=== $tb"; grep -E "RESULT|WORST-CASE|Pavg|maxbad" logs/$tb.log
done
