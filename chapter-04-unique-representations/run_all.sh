#!/bin/sh
# Every mode to 5*10^9 (needs ~5 GB RAM), one after another.
cd "$(dirname "$0")"
for m in five hexprime twoprime sqpent seven fifth cubes; do
  ./unique $m 5000000000 > search_${m}_5e9.log 2>&1
done
touch ALL_DONE
