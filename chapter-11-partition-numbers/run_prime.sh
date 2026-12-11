#!/bin/sh
cd "$(dirname "$0")"
while [ ! -f BITSET_DONE ]; do sleep 20; done
./segp q6m 2 100000000000 > search_q6m_1e11.log 2>&1
./segp q6p 2 100000000000 > search_q6p_1e11.log 2>&1
./segp pp 4 10000000000 > search_pp_1e10.log 2>&1
touch PRIME_DONE
