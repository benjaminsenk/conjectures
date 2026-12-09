#!/bin/sh
# Runs the long searches sequentially (each uses all cores).
cd "$(dirname "$0")"
while pgrep -x four_kpk >/dev/null; do sleep 10; done
( cd a390795 && ./quartic_practical search 10000000000 > search_1e10.log 2>&1 )
( cd prime_reps && ./prime_reps xy 2 100000000 > xy_1e8.log 2>&1 )
( cd prime_reps && ./prime_reps nk 2 1000000000 > nk_1e9.log 2>&1 )
echo done > ALL_DONE
