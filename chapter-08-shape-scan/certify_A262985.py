"""Independent check that n is NOT of the form 2^x + phi(y^2) + z(z+1)/2 with x, y, z positive integers.
phi(y^2) = y*phi(y). We list every value y*phi(y) <= n using a smallest-prime-factor sieve (y up to 10*sqrt(n);
since phi(y) > y/10 for all y < 10^12, larger y give y*phi(y) > 10n), then for every x >= 1 and z >= 1 test whether
n - 2^x - z(z+1)/2 is one of those values.  Pure Python, shares no code with the C search.
Usage: python3 certify_A262985.py n [n ...]"""
import sys, math
for n in map(int, sys.argv[1:]):
    Y = 10 * math.isqrt(n) + 10
    spf = list(range(Y + 1))
    for p in range(2, math.isqrt(Y) + 1):
        if spf[p] == p:
            for q in range(p * p, Y + 1, p):
                if spf[q] == q: spf[q] = p
    vals = set()
    for y in range(1, Y + 1):
        t, ph = y, y
        while t > 1:
            p = spf[t]; ph -= ph // p
            while t % p == 0: t //= p
        if y * ph <= n: vals.add(y * ph)
    hits = []
    x = 1
    while 2**x < n:
        m = n - 2**x; z = 1
        while z * (z + 1) // 2 < m:
            if m - z * (z + 1) // 2 in vals: hits.append((x, z)); break
            z += 1
        x += 1
    print(n, 'NO REPRESENTATION (certified: %d values of y*phi(y), all x and z checked)' % len(vals) if not hits
          else f'HAS representation(s), e.g. 2^{hits[0][0]} + phi(y^2) + T({hits[0][1]})', flush=True)
