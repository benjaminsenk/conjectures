# Chapter 5: A157237 to 10¹²

## The conjecture

[A157237](https://oeis.org/A157237) (Zhi-Wei Sun, Feb 24 2009): every odd N > 30 except
35, 41, 47, 101, 167, 2021 and 119171 can be written as

> N = p + 2^x + 11·2^y,  p a prime with p ≡ 1 (mod 6),  x, y ≥ 1.

Sun checked odd N < 5·10⁷, and Qing-Hu Hou extended this to 1.5·10⁸. Chapter 2 of this repo pushed it to 4·10¹⁰.

## Why this one

It is the closest call found in this repo. In chapter 2, at N = 27,544,480,869 only the 1,045th of 1,081
possible values of 2^x + 11·2^y left a prime of the right kind. Its twin conjecture
[A157225](https://oeis.org/A157225), with 7·2^y and p ≡ 5 (mod 6), has the same author, date and checked range,
and it is false: Tom Adamczewski found the counterexample n = 716,993,899 (N = 1,433,987,797) in 2026.

## Result

**A157237 holds for every odd N ≤ 10¹²** (`search_A157237_1e12.log`, 6,164 s). The only exceptions are
Sun's seven (35, 41, 47, 101, 167, 2021, 119171) together with the odd N ≤ 29, which is 25× the range of chapter 2 and
6,700× Hou's 1.5·10⁸. The hardest N was **813,022,078,315**: it needed 365 of the 701 values of 2^x + 11·2^y with
a usable residue mod 6. About 1.4·10⁸ Miller–Rabin tests were needed for values beyond the sieve window.

## Control: the disproved twin A157225

Running the same program on A157225 to N ≤ 10¹¹ (`control_A157225_1e11.log`, 583 s) finds Sun's
original exceptions and exactly three counterexamples:

| N (odd) | n = (N+1)/2 | status |
|---|---|---|
| 1,433,987,797 | 716,993,899 | known (Adamczewski 2026) |
| 45,483,661,477 | 22,741,830,739 | known (Yotam Moshe, OEIS comment Nov 26 2026) |
| 85,305,551,767 | 42,652,775,884 | known (Yotam Moshe, OEIS comment Nov 26 2026) |

**Correction (Dec 10 2026):** an earlier version of this README called the last two "not found in the OEIS
entry". That check used a cached copy of the entry from before Nov 26. Both are already in A157225: Yotam Moshe
listed them along with two more below 10¹³, and Jan Jarosz extended the search to 10¹⁴. This search independently
confirms Moshe's list up to 10¹¹, finding the same values and no others.

These are the only odd N ≤ 10¹¹ beyond Sun's list with no representation as p + 2^x + 7·2^y
(p prime ≡ 5 mod 6, x, y ≥ 1).

**Certificates.** `certify.py` checks each of these N independently, with plain Python and gmpy2 rather than the C code.
For every s = 2^x + 7·2^y < N it records either that N − s has the wrong residue mod 6, or an explicit nontrivial
divisor of N − s. The files `certificate_K7_N*.txt` list every s, so anyone can verify each line with one
division. As sanity checks, the script also certifies the known counterexample, correctly finds representations
for its neighbour N + 2, and certifies A157237's last exception, 119171.

So A157225's counterexamples are not a single fluke. According to the OEIS entry there are 10 below 2n − 1 = 10¹⁴. Its twin A157237 has none up to 10¹², which fits the 11·2^y family being a little
more "spread out" mod small primes, though a counterexample beyond 10¹² can't be ruled out.

## Method

`seg.c` handles each odd N independently. It tries the values s = 2^x + K·2^y in increasing order and
stops at the first one where N − s is prime with the right residue mod 6.

- **Residue filter.** Since N is odd, whether N − s can be ≡ 1 (mod 6) depends only on N mod 6 and s mod 6, so
  each N only tries the half of the s values that can work (no division inside the loop).
- **Segmented bit sieve.** Odd N are processed in windows of 2²³. Each window sieves the odd numbers in
  [L − 2²¹, L + 2²³) into a 0.5 MB bit array that stays in cache. N − s is looked up there when s ≤ 2²¹.
- **Large s.** Values of s above 2²¹ are rare (the large s values are tried for only a small fraction of N) and are tested with deterministic
  64-bit Miller–Rabin (bases 2, 325, 9375, 28178, 450775, 9780504, 1795265022), which is exact below 2⁶⁴.

Optimizations, timed on a 2-core VM:

| Version | A157225, odd N ≤ 3·10⁹ | A157237, 10⁹ consecutive odd N near 10¹² |
|---|---|---|
| byte sieve, 2²⁶ windows | 85 s | not measured |
| byte sieve, cache-sized windows | 33 s | 14 s |
| plus residue-filtered lists | 19 s | 9 s |
| plus bit-packed sieve | 18 s | 6.7 s |

### Validation

- From N = 1 the program reports exactly Sun's list: n < 16 and n = 18, 21, 24, 51, 84, 1011, 59586.
- On A157225 (mode `p7`), without being told the answer, it finds exactly one exception beyond Sun's original
  list below N = 3·10⁹: the known counterexample N = 1,433,987,797.
- The chapter 2 bitset program covered odd N ≤ 4·10¹⁰ by a different method, and the two agree on that range.

## Reproduce

```sh
gcc -O3 -march=native -fopenmp seg.c -o seg -lm
./seg p11 1 1000000000000      # about 1.7 hours on 2 cores
./seg p7  1 100000000000       # control, about 10 minutes
pip install gmpy2 && python3 certify.py 7 5 45483661477 85305551767
```
