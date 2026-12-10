"""Brute-force a(n) for n = 1..40 straight from each OEIS definition and compare with the OEIS data."""
import json
S = {s['A']: s for s in json.load(open('/home/claude/mine/sun.json'))}
def oeis(A, k=40):
    d = [int(x) for x in S[A]['data'].split(',') if x.strip()]
    off = int(S[A]['offset'].split(',')[0]); return off, d[:k]
M = 60
R = range(0, 12)
P2 = [2**i for i in range(8)]
T = lambda a: a * (a + 1) // 2
bell = [1, 1, 2, 5, 15, 52, 203]
cnt = {}
def tally(A, gen):
    a = [0] * (M + 1)
    for v in gen:
        if 0 <= v <= M: a[v] += 1
    cnt[A] = a
tally('A302982', (x*x + 5*y*y + 2**z + 3*2**w for x in R for y in R for z in range(7) for w in range(7)))
tally('A302983', (x*x + 2*y*y + 2**z + 3*2**w for x in R for y in R for z in range(7) for w in range(7)))
tally('A302984', (x*x + 2*y*y + 2**z + 5*2**w for x in R for y in R for z in range(7) for w in range(7)))
tally('A303338', (x*x + 2*y*y + 3*2**z + 4**w for x in R for y in R for z in range(7) for w in range(4)))
tally('A303637', (x*x + y*y + 2**z + 5*2**w for x in R for y in R if x <= y for z in range(7) for w in range(7)))
tally('A303363', (T(a) + T(b) + 2**c + 2**d for a in R for b in R if a <= b for c in range(0, 7, 2) for d in range(7) if c <= d))
tally('A303233', (T(a) + T(b) + 2**c + 2**d for a in R for b in R if a <= b for c in range(7) for d in range(7) if c <= d))
tally('A303428', (x*(3*x-2) + y*(3*y-2) + 3**u + 3**v for x in range(-6, 7) for y in range(-6, 7) if x <= y for u in range(5) for v in range(5) if u <= v))
tally('A303601', (T(a) + T(b) + bell[k] + bell[m] for a in R for b in R if a <= b for k in range(1, 7) for m in range(1, 7) if k <= m))
xyz = [x*x + 2*y*y + 3*z*z + x*y*z for x in range(9) for y in range(7) for z in range(6)]
tally('A351617', (11**w + v for w in range(3) for v in xyz))
for A, a in cnt.items():
    off, d = oeis(A)
    mine = a[off:off + len(d)]
    print(A, 'first', len(d), 'terms', 'match OEIS' if mine == d else f'MISMATCH\n   mine {mine}\n   oeis {d}')
