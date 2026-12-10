"""Finish the HARD cases of witness.c with big integers, and (with --count) brute-force a(n) for OEIS validation.
A value reported composite by gmpy2.is_prime is certainly composite; a witness reported prime is a BPSW probable prime.
Usage: python3 bigcheck_witness.py MODE LOGFILE [CAP]   or   python3 bigcheck_witness.py MODE --count N
With CAP, only the first CAP candidates are tried; an n without a witness among them is reported as a certified
counterexample if it has at most CAP candidates in total, and otherwise as UNRESOLVED."""
import sys, re, gmpy2, math
from multiprocessing import Pool
mode = sys.argv[1]
def fib(k):
    a, b = 0, 1
    for _ in range(k): a, b = b, a + b
    return a
_primes = None
def prime(m):
    global _primes
    if _primes is None or m >= len(_primes):
        lim = int(max(m, 10) * (math.log(max(m, 10)) + math.log(math.log(max(m, 10)))) + 100)
        sv = bytearray([1]) * (lim + 1); sv[0] = sv[1] = 0
        for p in range(2, math.isqrt(lim) + 1):
            if sv[p]: sv[p*p::p] = bytearray(len(sv[p*p::p]))
        _primes = [0] + [i for i in range(lim + 1) if sv[i]]
    return _primes[m]
def values(n):
    """yield the candidate values for n in the same order as witness.c"""
    for a in range(1, n):
        b = n - a
        if mode in ('w1', 'p2') and a > b: return
        if mode == 'p1' and a >= b: return
        if mode == 'w1': yield (b << a) + 1
        elif mode == 'w2': yield ((b * b) << a) + 1
        elif mode == 'w3': yield (b << a) - 1
        elif mode == 'w4': yield ((b * b) << a) - 1
        elif mode == 'p1': yield (prime(b) << a) + 3
        elif mode == 'p2': yield (prime(b) << a) - 3
        else:
            F = fib(a); x = b
            yield {'f1': x * (x + 1), 'f2': x, 'f3': x * (x + 1) // 2, 'f4': x * x}[mode] + F
CAP = None
def first_witness(n):
    for i, v in enumerate(values(n), 1):
        if CAP and i > CAP: return n, 'unresolved'
        if v > 1 and gmpy2.is_prime(v): return n, i
    return n, None
if __name__ == '__main__':
    if sys.argv[2] == '--count':
        N = int(sys.argv[3])
        print(','.join(str(sum(1 for v in values(n) if v > 1 and gmpy2.is_prime(v))) for n in range(1, N + 1)))
        sys.exit()
    hard = sorted({int(x) for x in re.findall(r'HARD: n = (\d+)', open(sys.argv[2]).read())})
    if len(sys.argv) > 3: CAP = int(sys.argv[3])
    print(f'[{mode}] {len(hard)} HARD n', flush=True)
    worst, bad, unres = (0, None), [], []
    with Pool(2, initializer=globals().update, initargs=({'CAP': CAP},)) as pool:
        for n, i in pool.imap_unordered(first_witness, hard, chunksize=4):
            if i is None: bad.append(n); print('COUNTEREXAMPLE (all candidates composite):', n, flush=True)
            elif i == 'unresolved': unres.append(n); print(f'UNRESOLVED (no witness among first {CAP} candidates):', n, flush=True)
            elif i > worst[0]: worst = (i, n)
    print(f'[{mode}] {len(hard)} HARD: {len(hard) - len(bad) - len(unres)} settled; largest first-witness index {worst[0]} at n = {worst[1]}; '
          f'counterexamples: {sorted(bad)}; unresolved (cap {CAP}): {sorted(unres)}')
