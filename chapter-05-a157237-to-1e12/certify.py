"""Independent certificate that an odd N has NO representation N = p + 2^x + K*2^y with p prime,
p == r (mod 6), x, y >= 1. For every s = 2^x + K*2^y < N it either shows N - s has the wrong residue
mod 6, or gives a nontrivial divisor of N - s (so N - s is not prime). Pure Python plus gmpy2.
Usage: python3 certify.py K R N [N ...]      (A157225: K=7 R=5; A157237: K=11 R=1)"""
import sys, math, random, gmpy2

def factor_of(m):
    for p in range(2, 10000):
        if m % p == 0 and m != p: return p
    if gmpy2.is_prime(m): return None
    while True:                                   # Pollard rho
        c = random.randrange(1, m); f = lambda v: (v * v + c) % m
        x = y = random.randrange(2, m); d = 1
        while d == 1: x = f(x); y = f(f(y)); d = math.gcd(abs(x - y), m)
        if d != m: return d

K, R = int(sys.argv[1]), int(sys.argv[2])
for N in map(int, sys.argv[3:]):
    S = sorted({2**x + K * 2**y for x in range(1, 64) for y in range(1, 64) if 2**x + K * 2**y < N})
    lines, bad = [], []
    for s in S:
        m = N - s
        if m % 6 != R: lines.append(f'{s} {m} residue {m % 6}'); continue
        d = factor_of(m)
        if d is None: bad.append(s); lines.append(f'{s} {m} PRIME'); continue
        assert m % d == 0 and 1 < d < m
        lines.append(f'{s} {m} divisor {d}')
    open(f'certificate_K{K}_N{N}.txt', 'w').write(
        f'# N = {N} = p + 2^x + {K}*2^y, p prime == {R} mod 6: all {len(S)} values s checked\n# s  N-s  reason\n' + '\n'.join(lines) + '\n')
    print(N, 'NO REPRESENTATION (certified)' if not bad else f'HAS representation(s) via s = {bad[:3]}', f'- {len(S)} values of s checked')
