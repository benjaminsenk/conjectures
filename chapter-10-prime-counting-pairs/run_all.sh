#!/bin/sh
# All four pi-pair conjectures to 10^9 (each ~1 GB for the counts, both cores).
cd "$(dirname "$0")"
for m in tp hh sq hq; do ./picount $m 1000000000 > search_${m}_1e9.log 2>&1; done
touch ALL_DONE
