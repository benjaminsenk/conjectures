"""Brute-force A280153(n) = #{(x,y,z,k): n = x^3 + 2y^3 + z^2 + 4^k, x >= 1} and compare with OEIS data."""
import json
S = {s['A']: s for s in json.load(open('/home/claude/mine/sun.json'))}
d = [int(x) for x in S['A280153']['data'].split(',') if x.strip()][:60]
M = 70; a = [0] * (M + 1)
for x in range(1, 5):
    for y in range(0, 4):
        for z in range(0, 9):
            for k in range(0, 4):
                v = x**3 + 2*y**3 + z*z + 4**k
                if v <= M: a[v] += 1
off = int(S['A280153']['offset'].split(',')[0])
print('A280153 first', len(d), 'terms:', 'match OEIS' if a[off:off+len(d)] == d else f'MISMATCH {a[off:off+len(d)]} vs {d}')
