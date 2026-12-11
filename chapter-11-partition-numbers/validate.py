"""Brute-force each definition from OEIS and compare with OEIS data."""
import json, math
S = {s['A']: s for s in json.load(open('/home/claude/mine/sun.json'))}
def oeis(A, k=60):
    d = [int(x) for x in S[A]['data'].split(',') if x.strip()][:k]
    return int(S[A]['offset'].split(',')[0]), d
M = 400
# partition numbers p(k) and strict partition numbers q(k) for k >= 0
P = [1] + [0] * 200
for k in range(1, 201):
    for n in range(k, 201): P[n] += P[n - k]
Q = [1] + [0] * 300
for k in range(1, 301):
    for n in range(300, k - 1, -1): Q[n] += Q[n - k]
qvals = sorted({q for q in Q if q <= M})                    # "a term of A000009" = a value
sv = bytearray([1]) * (6 * M + 10); sv[0] = sv[1] = 0
for p in range(2, math.isqrt(len(sv)) + 1):
    if sv[p]: sv[p*p::p] = bytearray(len(sv[p*p::p]))
def show(A, a):
    off, d = oeis(A); mine = a[off:off + len(d)]
    print(A, 'first', len(d), 'terms', 'match OEIS' if mine == d else f'MISMATCH\n mine {mine}\n oeis {d}')
R = range(0, 25)
a = [0] * (M + 1)
for x in R:
    for y in R:
        if x <= y:
            for q in qvals:
                v = x*x + y*y + q
                if v <= M: a[v] += 1
show('A280386', a)
a = [0] * (M + 1)
for x in R:
    for y in R:
        for q in qvals:
            v = x*(3*x-2) + y*(3*y+2) + q
            if v <= M: a[v] += 1
show('A280472', a)
a = [0] * (M + 1)
for x in R:
    for y in R:
        for z in range(1, 30):
            v = x*(3*x-1)//2 + y*(3*y+1)//2 + P[z]
            if v <= M: a[v] += 1
show('A280455', a)
a = [0] * (M + 1)
for n in range(1, M + 1):
    a[n] = sum(1 for q in qvals if q < n and sv[6 * (n - q) + 1])
show('A229835', a)
a = [0] * (M + 1)
for k in range(1, 30):
    for m in range(k, 30):
        s = P[k] + P[m]
        for n in range(s + 2, M + 1):
            if sv[n - s]: a[n] += 1
show('A202650', a)
# no OEIS data for these two: just check small n
b = [n for n in range(2, M + 1) if not any(q < n and sv[6 * (n - q) - 1] for q in qvals)]
print('A229835 (ii) (p+1)/6 + q: n in 2..%d without representation:' % M, b)
t = [n for n in range(1, M + 1) if not any(n - P[z] >= 0 and any(x*(x+1)//2 <= n - P[z] and math.isqrt(8*(n - P[z] - x*(x+1)//2) + 1)**2 == 8*(n - P[z] - x*(x+1)//2) + 1 for x in range(0, 30)) for z in range(0, 30))]
print('two triangular + partition number: n in 1..%d without representation:' % M, t)
