"""Brute-force a(n) straight from each OEIS definition, compare the first 40 terms with OEIS,
and list every n <= M with a(n) = 0 or a(n) = 1 (to cross-check the C search).
Usage: python3 validate.py [M]"""
import sys
M = int(sys.argv[1]) if len(sys.argv) > 1 else 20000

sieve = bytearray([1]) * (M + 10); sieve[0] = sieve[1] = 0
for p in range(2, int((M + 10) ** 0.5) + 1):
    if sieve[p]: sieve[p*p::p] = bytearray(len(sieve[p*p::p]))
isp = lambda k: 0 <= k < len(sieve) and sieve[k] == 1

def vals(f, lo, hi, cond=lambda t: True):
    out = []
    for t in range(lo, hi + 1):
        v = f(t)
        if 0 <= v <= M and cond(t): out.append(v)
    return out

R = int(M ** 0.5) + 3
def add_all(lists_with_mult, ordered_pairs=None):
    pass

def count3(A, Bl, Cl):
    """a[n] = #{(a,b,c) in A x B x C : a+b+c = n} (lists may contain repeated values = distinct reps)."""
    ab = [0] * (M + 1)
    for x in A:
        for y in Bl:
            if x + y <= M: ab[x + y] += 1
    a = [0] * (M + 1)
    for z in Cl:
        for s in range(0, M - z + 1):
            if ab[s]: a[s + z] += ab[s]
    return a

res = {}
# A377224: x(5x+1) + y(5y+1)/2 + z(5z+1)/2, integers, y(5y+1) <= z(5z+1)   (offset 0)
T = vals(lambda x: x*(5*x+1), -R, R)
G = sorted(vals(lambda t: t*(5*t+1)//2, -2*R, 2*R))
P = [G[i] + G[j] for i in range(len(G)) for j in range(i, len(G)) if G[i] + G[j] <= M]
res['A377224'] = (count3(T, P, [0]), 0, [1,0,1,1,2,1,3,1,2,3,2,3,2,2,1,3,1,3,4,1,3,2,4,2,6,2,4,5,4,3,5,3,3,4,2,2,4,1,3,3])
# A264025: x^2 + y(2y+1) + T(z), z or z+1 prime   (offset 1)
res['A264025'] = (count3(vals(lambda x: x*x, 0, R), vals(lambda y: y*(2*y+1), 0, R),
                         vals(lambda z: z*(z+1)//2, 0, 2*R, lambda z: isp(z) or isp(z+1))), 1,
                  [1,1,1,2,2,2,3,1,1,5,2,2,4,3,4,2,4,2,4,4,2,7,1,4,6,4,3,5,6,1,8,5,2,3,4,4,5,5,3,9])
# A264010: x^2 + y(y+1) + T(z), y or y+1 prime, z or z+1 prime   (offset 1)
res['A264010'] = (count3(vals(lambda x: x*x, 0, R), vals(lambda y: y*(y+1), 0, R, lambda y: isp(y) or isp(y+1)),
                         vals(lambda z: z*(z+1)//2, 0, 2*R, lambda z: isp(z) or isp(z+1))), 1,
                  [0,0,1,1,1,1,2,2,3,1,1,4,4,2,1,5,4,3,3,1,6,5,4,4,4,3,6,5,1,6,7,5,4,7,4,4,7,3,6,5])
# A270966: x^2 + y^2 + z(3z+1)/2, z integer, 0 <= x <= y, x+1 or y+1 prime   (offset 1)
XY = [x*x + y*y for x in range(R) for y in range(x, R) if x*x + y*y <= M and (isp(x+1) or isp(y+1))]
res['A270966'] = (count3(XY, vals(lambda z: z*(3*z+1)//2, -2*R, 2*R), [0]), 1,
                  [1,2,2,2,2,3,2,2,3,3,2,2,3,2,3,3,5,3,2,4,2,3,3,2,4,3,5,4,2,4,4,5,2,3,2,4,5,4,5,3])
# A271026: x^7 + y^4 + z^3 + w(3w+1)/2, x,y,z >= 0, w integer   (offset 0)
X74 = [x**7 + y**4 for x in range(0, 12) for y in range(0, 40) if x**7 + y**4 <= M]
res['A271026'] = (count3(X74, vals(lambda z: z**3, 0, 60), vals(lambda w: w*(3*w+1)//2, -2*R, 2*R)), 0,
                  [1,4,7,7,4,2,3,4,5,6,5,3,2,4,5,4,6,7,5,3,2,3,4,6,8,5,3,5,7,8,6,5,5,3,3,5,6,4,2,4])
# A274007: x^5 + 2y^5 + z(3z-1)/2 + w(3w+1)/2, all >= 0   (offset 0)
X52 = [x**5 + 2*y**5 for x in range(0, 20) for y in range(0, 20) if x**5 + 2*y**5 <= M]
res['A274007'] = (count3(X52, vals(lambda z: z*(3*z-1)//2, 0, 2*R), vals(lambda w: w*(3*w+1)//2, 0, 2*R)), 0,
                  [1,2,3,4,3,3,2,3,4,3,3,1,2,2,3,4,3,3,2,2,2,2,3,2,2,2,2,4,3,4,3,2,3,2,3,3,2,5,4,6])
# A271099: u^3 + v^3 + 2x^3 + 2y^3 + 3z^3, u <= v, x <= y   (offset 0)
C = [c**3 for c in range(0, 40) if c**3 <= M]
UV = [C[i] + C[j] for i in range(len(C)) for j in range(i, len(C)) if C[i] + C[j] <= M]
XY2 = [2*(C[i] + C[j]) for i in range(len(C)) for j in range(i, len(C)) if 2*(C[i] + C[j]) <= M]
res['A271099'] = (count3(UV, XY2, [3*c for c in C if 3*c <= M]), 0,
                  [1,1,2,2,3,3,2,2,2,2,1,2,2,2,1,1,3,1,3,3,3,3,1,2,2,2,3,4,4,3,4,2,5,3,4,5,2,4,1,1])

for name, (a, off, oeis) in res.items():
    first = a[off:off + 40]
    print(f'{name}: first 40', 'match OEIS' if first == oeis else f'MISMATCH {first}')
    print(f'   zeros: {[n for n in range(off, M + 1) if a[n] == 0]}')
    print(f'   ones:  {[n for n in range(off, M + 1) if a[n] == 1]}')
