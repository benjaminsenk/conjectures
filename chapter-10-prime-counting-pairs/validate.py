"""Brute-force the five definitions from OEIS and compare with OEIS data; print n <= M with a(n) = 0 or 1."""
import json, math, sys
S = {s['A']: s for s in json.load(open('/home/claude/mine/sun.json'))}
M = int(sys.argv[1]) if len(sys.argv) > 1 else 20000
X = 30 * M
sv = bytearray([1]) * (X + 1); sv[0] = sv[1] = 0
for p in range(2, math.isqrt(X) + 1):
    if sv[p]: sv[p*p::p] = bytearray(len(sv[p*p::p]))
pc = [0] * (X + 1); c = 0
for i in range(X + 1): c += sv[i]; pc[i] = c
def fam(f):
    out = []; k = 1
    while True:
        x = f(k)
        if x > X or pc[x] > M: break
        out.append(pc[x]); k += 1
    return out
tri = fam(lambda k: k * (k + 1) // 2); pen = fam(lambda m: m * (3 * m - 1) // 2)
sq = fam(lambda k: k * k); h2 = fam(lambda k: k * k // 2); t32 = fam(lambda m: 3 * m * m // 2); hp = fam(lambda m: (m * m + 1) // 2)
def pairs(A, B):
    a = [0] * (M + 1)
    for x in A:
        for y in B:
            if x + y <= M: a[x + y] += 1
    return a
res = {'A263020': pairs(tri, pen), 'A263107': pairs(h2, t32), 'A263100ii': pairs(sq, hp), 'A263100iii': pairs(h2, hp)}
for A, a in res.items():
    if A in S:
        d = [int(x) for x in S[A]['data'].split(',') if x.strip()][:60]; off = int(S[A]['offset'].split(',')[0])
        st = 'first %d match OEIS' % len(d) if a[off:off + len(d)] == d else f'MISMATCH {a[off:off+len(d)]}'
    else: st = '(no OEIS data)'
    print(A, st, '| zeros:', [n for n in range(1, M + 1) if a[n] == 0][:10], '| ones:', [n for n in range(1, M + 1) if a[n] == 1][:40])
# A262980: n = p + 2^k + pi(2^m)
pi2 = [pc[2**m] for m in range(0, 40) if 2**m <= X and pc[2**m] <= M]
a = [0] * (M + 1)
for k in range(0, 40):
    if 2**k > M: break
    for q in pi2:
        s = 2**k + q
        for n in range(s + 2, M + 1):
            if sv[n - s]: a[n] += 1
d = [int(x) for x in S['A262980']['data'].split(',') if x.strip()][:60]
print('A262980', 'first %d match OEIS' % len(d) if a[1:1 + len(d)] == d else f'MISMATCH {a[1:61]}', '| zeros > 2:', [n for n in range(3, M + 1) if a[n] == 0][:10])
