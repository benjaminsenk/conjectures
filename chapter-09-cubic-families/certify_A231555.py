"""Deterministic certificate that n has NO representation n = x + y (x, y > 0) with g(x) + F(y) prime, F = Fibonacci,
for g(x) = x (variant 'f2'), x(x+1)/2 ('f3') or x^2 ('f4')  [OEIS A231555, comments (i) and (ii)].
For every y = 1..n-1, v = g(n - y) + F(y) is shown composite by an explicit divisor < 10^4 or by a Fermat witness
b with pow(b, v-1, v) != 1 (a proof of compositeness).  Pure Python.  Usage: python3 certify_A231555.py f2|f3|f4 n [n ...]"""
import sys
mode = sys.argv[1]
g = {'f2': lambda x: x, 'f3': lambda x: x * (x + 1) // 2, 'f4': lambda x: x * x}[mode]
small = [p for p in range(2, 10000) if all(p % q for q in range(2, int(p**0.5) + 1))]
for n in map(int, sys.argv[2:]):
    F = [0, 1]
    while len(F) <= n: F.append(F[-1] + F[-2])
    ndiv = nferm = 0; found = None
    for y in range(1, n):
        v = g(n - y) + F[y]
        if v < 2: continue
        d = next((p for p in small if v % p == 0 and v != p), None)
        if d: ndiv += 1; continue
        if v < 10**8:
            if all(v % p for p in small if p * p <= v): found = y; break
        w = next((b for b in (2, 3, 5, 7, 11, 13) if pow(b, v - 1, v) != 1), None)
        if w: nferm += 1; continue
        found = y; break
    print(mode, n, f'IS representable (y = {found} gives a (probable) prime)' if found else
          f'NOT representable: all candidates composite ({ndiv} by divisor < 10^4, {nferm} by Fermat witness)', flush=True)
