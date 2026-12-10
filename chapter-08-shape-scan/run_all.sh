#!/bin/sh
# Chapter 8 searches in sequence (each uses both cores, up to ~5 GB RAM).
cd "$(dirname "$0")"
./shapes s12 36000000000 > search_A308661_C1.log 2>&1
./shapes s24 36000000000 > search_A308661_C2.log 2>&1
./shapes phi 20000000000 > search_A262985.log 2>&1
./shapes pi2 1000000000 > search_A262976_ii.log 2>&1
./shapes pi1 4000000000 > search_A262976_i.log 2>&1
for m in q4a q4b k5z k5x; do ./shapes $m 40000000000 > search_$m.log 2>&1; done
./shapes q4c 4000000000 > search_q4c.log 2>&1     # q4c is slow at 4e10 (sparse dense part)
touch ALL_DONE
