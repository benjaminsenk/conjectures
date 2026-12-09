"""Brute-force a(n) for each round-3 conjecture straight from the OEIS definition and compare with OEIS data.
Also prints small zeros / a(n)=1 values for cross-checking the C searches."""
import math
M = 3000

def isprime(n):
    if n < 2: return False
    for p in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        if n % p == 0: return n == p
    d, s = n - 1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        x = pow(a, d, n)
        if x in (1, n - 1): continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1: break
        else: return False
    return True

def report(name, got, oeis):
    print(f'{name}: first {len(oeis)} terms', 'match OEIS' if got == oeis else f'MISMATCH {got}')

# A231577: n = x + y, x,y > 0, 2^x + y(y+1)/2 prime
a = [0] + [sum(isprime(2**x + (n-x)*(n-x+1)//2) for x in range(1, n)) for n in range(1, 41)]
report('A231577', a[1:41], [0,1,2,1,2,2,2,2,4,3,2,2,3,3,3,3,6,3,4,2,5,3,1,4,4,3,4,3,2,4,6,3,3,7,4,7,6,5,4,5])

# A352286: n = w + x^2 + 2y^2 + 3z^2 + xyz, w in {0,1}
a = [0] * (M + 1)
for x in range(0, 60):
    for y in range(0, 40):
        for z in range(0, 35):
            v = x*x + 2*y*y + 3*z*z + x*y*z
            for w in (0, 1):
                if v + w <= M: a[v + w] += 1
report('A352286', a[0:40], [1,2,2,3,4,3,2,3,3,3,2,3,6,4,3,2,2,5,5,5,4,3,4,2,1,5,5,4,6,5,3,3,4,5,4,5,7,5,4,5])
print('   A352286 zeros <= %d:' % M, [n for n in range(M + 1) if a[n] == 0])

# A275471: n = 4^k (1 + x^2 + y^2) + z^2, x <= y, x == y (mod 2), all >= 0
a = [0] * (M + 1)
for k in range(0, 7):
    for x in range(0, 60):
        for y in range(x, 60, 2):
            for z in range(0, 60):
                v = 4**k * (1 + x*x + y*y) + z*z
                if v <= M: a[v] += 1
report('A275471', a[1:41], [1,1,1,2,3,1,1,1,2,2,1,3,3,1,1,2,3,2,2,5,5,1,1,1,3,2,2,4,2,2,1,1,2,2,2,5,6,1,2,2])
print('   A275471 zeros <= %d:' % M, [n for n in range(1, M + 1) if a[n] == 0])

# A308934: n = s^2 + t^2 + x^2 + 2y^2, s >= t both 3-smooth (2^a 3^b)
sm = sorted(2**i * 3**j for i in range(20) for j in range(13) if 2**i * 3**j <= 100)
a = [0] * (M + 1)
for i, s in enumerate(sm):
    for t in sm[:i + 1]:
        for x in range(0, 60):
            for y in range(0, 40):
                v = s*s + t*t + x*x + 2*y*y
                if v <= M: a[v] += 1
report('A308934', a[1:41], [0,1,1,1,2,2,1,3,2,3,5,2,4,6,1,4,5,4,7,6,7,6,4,6,4,9,7,5,10,4,4,7,4,7,10,7,8,9,4,8])
