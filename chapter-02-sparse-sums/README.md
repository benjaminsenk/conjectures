# Chapter 2: sparse sums, relatives of recently disproved conjectures

## Why these conjectures

Zhi-Wei Sun has many conjectures of the form

> every n > 1 is (two numbers from a fairly dense set) + (two numbers from an exponentially sparse set),

for example two squares plus two central binomial coefficients. Since the sparse set has only about
(log n)² pair sums below n, representations are rare and the conjectures are fragile. Several have
recently failed just past their verification bounds:

| Disproved conjecture | Verified to | Smallest counterexample | Found by |
|---|---|---|---|
| [A303639](https://oeis.org/A303639): a² + b² + C(2c+1,c) + C(2d+1,d) | 6·10⁸ | 800,322,180 | OEIS Open benchmark, [arXiv:2608.11941](https://arxiv.org/abs/2608.11941) |
| [A303540](https://oeis.org/A303540): a² + b² + C(2c,c) + C(2d,d) | 10¹¹ | 210,107,364,447 | Grégoire Golfier, Nov 2026 |
| [A157225](https://oeis.org/A157225): odd N = p + 2^x + 7·2^y, p ≡ 5 (mod 6) prime | odd N < 1.5·10⁸ | n = 716,993,899 (N = 1,433,987,797) | Tom Adamczewski |

A157225 is the exact twin of A157237 below: same author, same date, same verification bound, with 7·2^y and p ≡ 5 (mod 6) in place of 11·2^y and p ≡ 1 (mod 6).

This chapter searches the closest relatives of these that were still open and had the smallest bounds.

## Results

| Mode | Conjecture | Statement (all variables ≥ 0) | Previously verified | Verified here | Counterexamples |
|---|---|---|---|---|---|
| `hexm2` | [A303432](https://oeis.org/A303432), Conj. 1 | every n > 1 is a(2a−1) + b(2b−1) + 2^c + 2^d | 2·10⁶ | **10¹⁰** | 0 |
| `hexp2` | [A303432](https://oeis.org/A303432), Conj. 2 | every n > 1 is a(2a+1) + b(2b+1) + 2^c + 2^d | 2·10⁶ | **10¹⁰** | 0 |
| `hexx2` | [A303432](https://oeis.org/A303432), Conj. 3 | every n > 1 is a(2a−1) + b(2b+1) + 2^c + 2^d | 2·10⁶ | **10¹⁰** | 0 |
| `pent3` | [A303401](https://oeis.org/A303401) | every n > 1 is a(3a−1)/2 + b(3b−1)/2 + 3^c + 3^d | 7·10⁶ | **10¹⁰** | 0 |
| `cat` | [A303543](https://oeis.org/A303543) | every n > 1 is a² + b² + C_k + C_m (Catalan numbers, k, m ≥ 1) | 10⁹ | **4·10¹⁰** | 0 |
| `p11` | [A157237](https://oeis.org/A157237) | every odd N > 30 except 35, 41, 47, 101, 167, 2021, 119171 is p + 2^x + 11·2^y (p ≡ 1 mod 6 prime, x, y ≥ 1) | 1.5·10⁸ | **odd N ≤ 4·10¹⁰** | 0 new (only the 7 known exceptions) |

### Hardest cases

These are the n that needed the most candidates from the sparse set before a representation turned up:

| Mode | Hardest n | Sparse-set values tried | Total available |
|---|---|---|---|
| `hexm2` | 5,092,422,329 | 162 | 592 |
| `hexp2` | 5,817,173,093 | 163 | 592 |
| `hexx2` | 1,170,990,647 | 93 | 592 |
| `pent3` | 5,181,060,758 | 113 | 231 |
| `cat` | 21,628,751,270 | 160 | 230 |
| `p11` | N = 27,544,480,869 | 1,045 | 1,081 |

The `p11` case comes closest to failing. At N = 27,544,480,869 only the 1,045th of 1,081 possible values of
2^x + 11·2^y left a prime p ≡ 1 (mod 6), so 36 values short of a counterexample. If A157237 fails, it is most
likely somewhere past 4·10¹⁰, as its twin A157225 did at 1.4·10⁹.

## Control: rediscovering a known counterexample

To check that the search can actually find counterexamples, mode `p7` runs it on A157225, the disproved twin
of A157237. Searching all odd N ≤ 3·10⁹ (`control_p7_3e9.log`), it reports Sun's original exceptions plus exactly
one more: **N = 1,433,987,797 (n = 716,993,899)**, the known counterexample. So a null result here means there
is no exception in range, not that the code missed it.

## Method

`sparse_sums.c` builds a bitset of the dense set B (pair sums of polygonal numbers or squares, or the primes
≡ 1 mod 6 via a segmented sieve). For each n it then tries n − x ∈ B for every x in the small sparse set X,
in increasing order. Building B for 10¹⁰ takes 35–75 s and the scan about 1 minute, on a 2-core cloud VM.
Running to 4·10¹⁰ needs a 5 GB bitset and took 4–6 minutes per stage. (The p11 4·10¹⁰ log was made before the summary-label fix, so its "hardest represented n" is the odd number N.)

### Validation

`validate.py` recomputes a(n) by brute force directly from each OEIS definition:

- The first 30 terms of A303401, A303432 and A303543 and the first 40 terms of A157237 match OEIS exactly.
- The search rediscovers the known A157225 counterexample (see Control above).
- The C search and the Python brute force find the same set of zeros. For A157237 that is exactly Sun's list
  (n < 16 and n = 18, 21, 24, 51, 84, 1011, 59586) and nothing else up to 10¹⁰.

## Reproduce

```sh
gcc -O3 -march=native -fopenmp sparse_sums.c -o sparse_sums -lm
python3 validate.py 3000                 # definitions vs OEIS data
./sparse_sums hexm2 10000000000          # any mode: pent3 hexm2 hexp2 hexx2 cat p11 p7
```

## Sources

- OEIS Open results explorer (which conjectures are settled): https://tadamcz.com/oeis-open/
- T. Adamczewski, *OEIS Open: How many conjectures can language models turn into theorems?*, arXiv:2608.11941
- Z.-W. Sun, *Conjectures on representations involving primes*, arXiv:1211.1588
