"""Independent check of a(n) = #{(k, m) : k, m >= 1, n = pi(f(k)) + pi(g(m))} for single values of n.
pi is computed by a numpy segmented sieve written separately from picount.c; then all pairs are checked.
Usage: python3 certify_pipairs.py tp|hh|sq|hq n [n ...]"""
import sys, math
import numpy as np
fams = {'tp': (lambda k: k*(k+1)//2, lambda m: m*(3*m-1)//2), 'hh': (lambda k: k*k//2, lambda m: 3*m*m//2),
        'sq': (lambda k: k*k, lambda m: (m*m+1)//2), 'hq': (lambda k: k*k//2, lambda m: (m*m+1)//2)}
f, g = fams[sys.argv[1]]
ns = list(map(int, sys.argv[2:])); nmax = max(ns)
X = int(nmax * (math.log(nmax) + math.log(math.log(nmax)) + 0.5)) + 1000    # pi(X) > nmax
pts = sorted({f(k) for k in range(1, math.isqrt(2 * X) + 2) if f(k) <= X} | {g(m) for m in range(1, math.isqrt(2 * X) + 2) if g(m) <= X})
r = math.isqrt(X) + 1
base = np.ones(r + 1, dtype=bool); base[:2] = False
for p in range(2, math.isqrt(r) + 1):
    if base[p]: base[p*p::p] = False
bp = np.nonzero(base)[0]
pi_at = {}; cnt = 0; qi = 0; CH = 1 << 25
for lo in range(0, X + 1, CH):
    hi = min(lo + CH, X + 1)
    seg = np.ones(hi - lo, dtype=bool)
    if lo == 0: seg[:2] = False
    for p in bp:
        p = int(p)
        if p * p >= hi: break
        st = max(p * p, (lo + p - 1) // p * p)
        seg[st - lo::p] = False
    cs = np.cumsum(seg, dtype=np.int64)
    while qi < len(pts) and pts[qi] < hi:
        pi_at[pts[qi]] = cnt + int(cs[pts[qi] - lo]); qi += 1
    cnt += int(cs[-1])
A = [pi_at[f(k)] for k in range(1, math.isqrt(2 * X) + 2) if f(k) <= X]
B = [pi_at[g(m)] for m in range(1, math.isqrt(2 * X) + 2) if g(m) <= X]
from collections import Counter
Bc = Counter(B)
for n in ns:
    a = sum(Bc[n - x] for x in A if x <= n)
    print(sys.argv[1], 'n =', n, 'a(n) =', a, flush=True)
