#!/bin/sh
# Chapter 7 searches, one after another (each uses both cores; up to ~5 GB RAM).
cd "$(dirname "$0")"
./quadpow c338 13000000000 > control_A303338_1.3e10.log 2>&1      # must find 12558941213
./quadpow c637 19000000000 > control_A303637_1.9e10.log 2>&1      # must find 18836421387
for m in q5_23 q2_25 q2_23 bell oct33 tt2e tt22; do
  ./quadpow $m 40000000000 > search_${m}_4e10.log 2>&1
done
./xyzpow 1000000000 > search_A351617_family_1e9.log 2>&1
touch ALL_DONE
