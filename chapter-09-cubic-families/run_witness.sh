#!/bin/sh
# A211165 to 2e8, then the ten witness conjectures to 1e6 (C pass, then big-integer pass; Fibonacci modes capped at 3000).
cd "$(dirname "$0")"
./a211165 200000000 > search_A211165_2e8.log 2>&1
for m in w1 w2 w3 w4 p1 p2 f1; do ./witness $m 1000000 > witness_${m}_1e6.log 2>&1; python3 bigcheck_witness.py $m witness_${m}_1e6.log > bigcheck_${m}_1e6.log 2>&1; done
for m in f2 f3 f4; do ./witness $m 1000000 > witness_${m}_1e6.log 2>&1; python3 bigcheck_witness.py $m witness_${m}_1e6.log 3000 > bigcheck_${m}_1e6.log 2>&1; done
