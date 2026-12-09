"""Brute-force a(n) for each conjecture straight from the OEIS definition, compare with OEIS data,
and print the n <= M with a(n) = 0 (for cross-checking the C search)."""
import sys
M = int(sys.argv[1]) if len(sys.argv) > 1 else 3000

def counts(fa, fb, sym, X_pairs, M):
    A = [v for v in (fa(a) for a in range(0, 10**5)) if v <= M]
    Bv = [v for v in (fb(b) for b in range(0, 10**5)) if v <= M]
    base = [0] * (M + 1)
    for i, x in enumerate(A):
        for j, y in enumerate(Bv):
            if sym and j < i: continue
            if x + y <= M: base[x + y] += 1
    a = [0] * (M + 1)
    for s in X_pairs:
        for n in range(s, M + 1): a[n] += base[n - s]
    return a

def pows(b, M):
    out, v = [], 1
    while v <= M: out.append(v); v *= b
    return out

def pairs(L, sym=True):
    return [x + y for i, x in enumerate(L) for j, y in enumerate(L) if (j >= i or not sym)]

cat = [1]
for k in range(60): cat.append(cat[-1] * 2 * (2 * k + 1) // (k + 2))
catL = [c for c in cat[1:] if c <= M]

tests = {
  'pent3': (lambda a: a*(3*a-1)//2, lambda a: a*(3*a-1)//2, True, pairs(pows(3, M)),
            [0,1,1,2,1,2,2,2,1,2,2,4,1,3,2,3,2,3,3,2,1,2,3,3,2,2,2,4,4,4]),
  'hexm2': (lambda a: a*(2*a-1), lambda a: a*(2*a-1), True, pairs(pows(2, M)),
            [0,1,2,3,3,3,2,3,4,5,4,4,2,3,3,4,5,7,5,5,4,4,4,7,5,4,3,2,2,4]),
  'hexp2': (lambda a: a*(2*a+1), lambda a: a*(2*a+1), True, pairs(pows(2, M)), None),
  'hexx2': (lambda a: a*(2*a-1), lambda a: a*(2*a+1), False, pairs(pows(2, M)), None),
  'cat':   (lambda a: a*a, lambda a: a*a, True, pairs(catL),
            [0,1,2,3,2,3,4,4,2,3,5,5,2,3,5,5,4,3,6,8,4,3,6,6,3,3,5,7,6,3]),
}
for name, (fa, fb, sym, X, oeis) in tests.items():
    a = counts(fa, fb, sym, X, M)
    first = a[1:31]
    status = ('matches OEIS' if first == oeis else 'MISMATCH ' + str(first)) if oeis else 'no OEIS data to compare'
    zeros = [n for n in range(2, M + 1) if a[n] == 0]
    print(f'{name}: first 30 {status}; zeros in [2,{M}]: {zeros}')

# A157237: N = 2n-1 = p + 2^x + 11*2^y, p prime == 1 mod 6, x,y >= 1
L = 2 * M
sieve = bytearray([1]) * (L + 1); sieve[0] = sieve[1] = 0
for p in range(2, int(L**0.5) + 1):
    if sieve[p]: sieve[p*p::p] = bytearray(len(sieve[p*p::p]))
X = [2**x + 11 * 2**y for x in range(1, 40) for y in range(1, 40) if 2**x + 11 * 2**y <= L]
a = [0] * (M + 1)
for n in range(1, M + 1):
    N = 2 * n - 1
    a[n] = sum(1 for s in X if s < N and sieve[N - s] and (N - s) % 6 == 1)
oeis = [0]*15 + [1,1,0,2,1,0,2,2,0,1,1,1,2,2,2,4,1,2,5,2,1,3,1,1,2]
print('p11: first 40', 'matches OEIS' if a[1:41] == oeis else 'MISMATCH ' + str(a[1:41]),
      '; zeros n in [1,%d]:' % M, [n for n in range(1, M + 1) if a[n] == 0])
