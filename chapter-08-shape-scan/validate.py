"""Brute-force a(n) from each OEIS definition, compare with OEIS data, and print small zeros (cross-check for the C code)."""
import json, math, sys
S = {s['A']: s for s in json.load(open('/home/claude/mine/sun.json'))}
def oeis(A, k=40):
    d = [int(x) for x in S[A]['data'].split(',') if x.strip()]
    return int(S[A]['offset'].split(',')[0]), d[:k]
M = int(sys.argv[1]) if len(sys.argv) > 1 else 3000
L = 400 * M
sv = bytearray([1]) * (L + 1); sv[0] = sv[1] = 0
for p in range(2, math.isqrt(L) + 1):
    if sv[p]: sv[p*p::p] = bytearray(len(sv[p*p::p]))
pc = [0] * (L + 1); c = 0
for i in range(L + 1): c += sv[i]; pc[i] = c
phi = list(range(M + 1))
for p in range(2, M + 1):
    if phi[p] == p:
        for q in range(p, M + 1, p): phi[q] -= phi[q] // p
def count(gen, size):
    a = [0] * (size + 1)
    for v in gen:
        if 0 <= v <= size: a[v] += 1
    return a
P2 = [2**i for i in range(40) if 2**i <= M]
pis = [pc[z*z] for z in range(1, math.isqrt(L) + 1) if pc[z*z] <= M]
R = math.isqrt(M) + 1
res = {}
res['A262976'] = count((x + y*y + q for x in P2 for y in range(R) for q in pis), M)
res['A262976ii'] = count((x + q1 + q2 for x in P2 for q1 in pis for q2 in pis), M)
res["A262985"] = count((x + y * phi[y] + z*(z+1)//2 for x in P2[1:] for y in range(1, R + 1) for z in range(1, 2*R) ), M)
res['A275675'] = count((4**k * (1 + x*x + y*y) + 5*z*z for k in range(12) for x in range(R) for y in range(x, R) for z in range(R)), M)
res['A275676'] = count((4**k * (1 + 5*x*x + y*y) + z*z for k in range(12) for x in range(R) for y in range(x, R) for z in range(R)), M)
res['A282426'] = count((x**4 + 4*y*y + z*z + 3**k for x in range(8) for y in range(R) for z in range(R) for k in range(5)), M)
res['A282426ii'] = count((x**4 + y*y + z*z + 2**k for x in range(8) for y in range(R) for z in range(R) for k in range(6)), M)
res['A282426iii'] = count((4*x**4 + y**3 + z*z + 3**k for x in range(6) for y in range(20) for z in range(R) for k in range(10)), M)
sm5 = [2**a * 5**b for a in range(1, 30) for b in range(15) if (2**a * 5**b)**2 <= 12*M + 5]
A1 = count((s*s + c*c + d*d for s in sm5 for c in range(math.isqrt(12*M+5) + 1) for d in range(c, math.isqrt(12*M+5) + 1)), 12*M + 5)
res['A308661'] = [A1[12*n + 5] for n in range(M)]
sm3 = [2**a * 3**b for a in range(30) for b in range(1, 20) if (2**a * 3**b)**2 <= 24*M + 10]
A2 = count((s*s + c*c + d*d for s in sm3 for c in range(math.isqrt(24*M+10) + 1) for d in range(c, math.isqrt(24*M+10) + 1)), 24*M + 10)
res['A308661C2'] = [A2[24*n + 10] for n in range(M)]
for A, a in res.items():
    base = A[:7]
    if A in ('A262976', 'A262985', 'A275675', 'A275676', 'A282426', 'A308661'):
        off, d = oeis(A)
        mine = a[off:off + len(d)] if A != 'A308661' else a[:len(d)]
        status = 'first %d match OEIS' % len(d) if mine == d else f'MISMATCH {mine}'
    else: status = '(no OEIS data)'
    start = 0 if A.startswith('A308661') else (4 if A == 'A262985' else 1)
    print(A, status, '| zeros:', [n for n in range(start, len(a) if A.startswith('A308661') else M + 1) if a[n] == 0][:15])
