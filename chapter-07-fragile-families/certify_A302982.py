"""Independent check that n has NO representation n = x^2 + 5y^2 + 2^z + 3*2^w (x,y,z,w >= 0).
For every s = 2^z + 3*2^w <= n, and every y with 5y^2 <= n - s, it tests whether n - s - 5y^2 is a perfect square.
Pure Python (math.isqrt); entirely separate from the C bitset search.  Usage: python3 certify_A302982.py n [n ...]"""
import sys, math
for n in map(int, sys.argv[1:]):
    S = sorted({2**z + 3 * 2**w for z in range(64) for w in range(64) if 2**z + 3 * 2**w <= n})
    found = None; checks = 0
    for s in S:
        m = n - s
        for y in range(math.isqrt(m // 5) + 1):
            r = m - 5 * y * y; x = math.isqrt(r); checks += 1
            if x * x == r: found = (x, y, s); break
        if found: break
    print(n, f'HAS a representation: x={found[0]}, y={found[1]}, 2^z+3*2^w={found[2]}' if found
          else f'NO REPRESENTATION (checked all {len(S)} values of 2^z+3*2^w, {checks} (s,y) pairs)', flush=True)
