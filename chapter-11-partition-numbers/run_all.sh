#!/bin/sh
# Bitset conjectures to 4*10^10 (5 GB each), then the prime-type ones.
cd "$(dirname "$0")"
for m in oct_q pent_p sq_q tri_p; do ./partforms $m 40000000000 > search_${m}_4e10.log 2>&1; done
touch BITSET_DONE
