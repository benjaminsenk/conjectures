#!/bin/sh
# Runs every search to 10^10 in turn (each uses all cores and ~1.3 GB of RAM).
cd "$(dirname "$0")"
for m in hexm2 hexp2 hexx2 pent3 cat p11; do
  ./sparse_sums $m 10000000000 > search_${m}_1e10.log 2>&1
done
touch ALL_DONE
