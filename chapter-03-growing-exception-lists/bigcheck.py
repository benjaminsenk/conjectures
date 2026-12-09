"""Finish A231577 for the n that the C search marked HARD (no witness with x <= 62).

For each such n, find the smallest x with 2^x + y(y+1)/2 prime (y = n - x), using a gcd pre-filter
against the odd primes below 2000 and then gmpy2's BPSW probable-prime test. No composite is known to
pass BPSW, but it is not a proof of primality; a witness found this way is a probable prime.

Usage: python3 bigcheck.py LOGFILE [--max N] [--jobs J]
"""
import argparse, re, time
from multiprocessing import Pool
import gmpy2

PR = gmpy2.primorial(2000) // 2


def min_witness(n):
    for x in range(1, n):
        y = n - x
        if y % 4 in (0, 3):
            continue                      # T(y) even, so the value is even
        v = (gmpy2.mpz(1) << x) + y * (y + 1) // 2
        if v > 2000 and gmpy2.gcd(v, PR) != 1:
            continue
        if gmpy2.is_prime(v):
            return n, x
    return n, None


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('log'); ap.add_argument('--max', type=int, default=None); ap.add_argument('--jobs', type=int, default=2)
    a = ap.parse_args()
    hard = sorted({int(m) for m in re.findall(r'HARD: n = (\d+)', open(a.log).read())})
    if a.max: hard = [n for n in hard if n <= a.max]
    print(f'{len(hard)} HARD n to settle', flush=True)
    t0 = time.time(); worst = []; bad = []
    with Pool(a.jobs) as pool:
        for n, x in pool.imap_unordered(min_witness, hard, chunksize=8):
            if x is None: bad.append(n); print('COUNTEREXAMPLE (no x works):', n, flush=True)
            else: worst.append((x, n))
    worst.sort(reverse=True)
    print('largest minimal witnesses (x, n):', worst[:10])
    print(f'settled {len(hard) - len(bad)} of {len(hard)}; counterexamples: {bad}; {time.time() - t0:.0f}s')
