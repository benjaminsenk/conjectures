"""Brute-force a(n) for the four squarefree-shift conjectures straight from the OEIS definitions,
compare the first 45 terms with OEIS, and list n <= M with a(n) = 0 or 1.  Usage: python3 validate.py [M]"""
import sys
M = int(sys.argv[1]) if len(sys.argv) > 1 else 100000
sf = bytearray([1]) * (M + 1); sf[0] = 0
p = 2
while p * p <= M:
    sf[p*p::p*p] = bytearray(len(sf[p*p::p*p])); p += 1

def fib(k):
    a, b = 0, 1
    for _ in range(k): a, b = b, a + b
    return a
def lucas(k):
    a, b = 2, 1
    for _ in range(k): a, b = b, a + b
    return a
trib = [0, 0, 1]
while trib[-1] <= M: trib.append(trib[-1] + trib[-2] + trib[-3])

T = {
 'A304689': ([fib(k) * fib(k+1) for k in range(60) if fib(k) * fib(k+1) <= M], lambda m: sf[m]),
 'A304945': ([k * lucas(k) for k in range(60) if k * lucas(k) <= M], lambda m: sf[m]),
 'A304943': (sorted({t for t in trib if 0 < t <= M}), lambda m: m % 2 == 1 and sf[m]),
 'A304720': ([4**k - k for k in range(30) if 4**k - k <= M], lambda m: sf[m]),
}
OEIS = {
 'A304689': [1,2,3,2,2,2,4,3,2,1,3,3,3,2,3,4,4,2,3,3,4,3,4,2,3,2,2,3,3,3,3,4,2,3,4,4,4,3,4,3,5,3,5,4,4],
 'A304945': [1,2,2,1,1,2,3,2,1,1,3,2,3,3,3,2,3,2,3,2,2,3,4,1,2,2,3,1,4,3,4,2,3,4,5,2,2,4,4,2,4,4,5,2,3],
 'A304943': [0,1,1,1,2,1,2,2,2,1,1,2,1,3,2,2,2,3,2,3,2,2,2,3,3,2,2,2,1,3,2,2,2,2,3,3,3,2,3,2,3,3,3,3,4],
 'A304720': [0,1,1,2,1,2,1,2,1,1,1,1,1,2,2,3,2,2,1,3,1,2,1,3,2,1,2,1,2,1,2,2,2,2,2,3,2,2,1,3,1,2,2,3,2],
}
for A, (ts, ok) in T.items():
    a = [0] + [sum(1 for t in ts if t < n and ok(n - t)) for n in range(1, M + 1)]
    print(A, 'first 45', 'match OEIS' if a[1:46] == OEIS[A] else f'MISMATCH {a[1:46]}',
          '| zeros:', [n for n in range(1, M + 1) if a[n] == 0][:20],
          '| ones:', [n for n in range(1, M + 1) if a[n] == 1][:40] if A != 'A304720' else f'{sum(1 for n in range(1, M+1) if a[n]==1)} values')
