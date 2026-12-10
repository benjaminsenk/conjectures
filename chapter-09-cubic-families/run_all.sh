#!/bin/sh
# All 17 conjectures of A280153 to 10^10 (each uses both cores and ~1.3 GB).
cd "$(dirname "$0")"
L=10000000000
./forms 1 2 2 3 1 3 1 4 2 $L > search_i.log 2>&1         # (i)  x^3 (x>=1) + 2y^3 + z^2 + 4^k
./forms 1 2 2 2 1 3 0 8 1 $L > search_ii.log 2>&1        # (ii) x^2 + 2y^2 + z^3 + 8^k
for t in 1,1,1 1,1,2 1,1,3 1,1,5 1,1,6 1,2,3 1,2,5 2,1,1 2,1,2 2,1,3 2,1,6 4,1,2 5,1,2 8,1,2 9,1,2; do
  a=${t%%,*}; r=${t#*,}; b=${r%%,*}; c=${r#*,}
  ./forms $b 2 $c 2 $a 3 0 4 1 $L > search_iii_${a}_${b}_${c}.log 2>&1   # (iii) a x^3 + b y^2 + c z^2 + 4^k
done
touch ALL_DONE
