#!/bin/sh
# Long searches for chapter 3, run one after another (each uses all cores; up to ~5 GB RAM).
cd "$(dirname "$0")"
./direct xyzbits 0 1000000000 > search_A352286_1e9.log 2>&1
./sums3 q33  40000000000 > search_A308934_conj1_4e10.log 2>&1
./sums3 q35  40000000000 > search_A308934_conj2_4e10.log 2>&1
./sums3 r449 40000000000 > search_A275471_4e10.log 2>&1
touch ALL_DONE
