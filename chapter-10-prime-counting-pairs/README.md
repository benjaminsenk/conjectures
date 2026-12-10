# Chapter 10: sums of two prime counts — three more conjectures disproved

## Results

In October 2015 Zhi-Wei Sun posted a family of conjectures of the form

> every n is π(f(k)) + π(g(m)) for some positive integers k, m,

where π is the prime-counting function, f and g are quadratic, and fractions are rounded down. Several members have
already fallen: A263001 (Adamczewski 2026), A262995 and A263100 (i) (Neal Patel, Oct 2026), and Yufeng Liu found A262999's
a(n) = 1 list incomplete (Nov 2026). We checked the remaining open members to **n ≤ 10⁹**. Three of the four are false:

| OEIS | Statement | Sun verified | Result | a(n) = 0 for n ≤ 10⁹ |
|---|---|---|---|---|
| [A263020](https://oeis.org/A263020) | n = π(k(k+1)/2) + π(m(3m−1)/2) for all n > 1 | 3·10⁵ | **FALSE** | **2,933,100** and 127,857,339 |
| [A263107](https://oeis.org/A263107) | n = π(k²/2) + π(3m²/2) for all n > 0 | 3·10⁵ | **FALSE** | **4,451,211**, 17,229,858, 47,405,314, 335,044,761, 818,076,757 |
| [A263100](https://oeis.org/A263100) (iii) | n = π(k²/2) + π((m²+1)/2) for all n > 0 | – | **FALSE** | **4,758,912**, 227,161,750, 357,573,535, 939,623,426 |
| [A263100](https://oeis.org/A263100) (ii) | n = π(k²) + π((m²+1)/2) for all n > 0 | – | holds to 10⁹ | none |

**The a(n) = 1 lists are incomplete too.** Sun conjectured that a(n) = 1 only for 28 listed n (A263020) and 21 listed n (A263107).
Up to 10⁹ there are **91 and 102** such n. Some are below Sun's own 3·10⁵ search bound: 116212, 135936 and 282828 for A263020;
158639, 170802, 204979, 216197, 261849 and 262691 for A263107. All lists are in `ones_*_1e9.txt` and `zeros_*_1e9.txt`
(tp = A263020, hh = A263107, sq = A263100 (ii), hq = A263100 (iii)). For A263100 (ii) the n ≤ 10⁹ with a(n) = 1 are only 1, 2, 14, 5086 and 188536805.

As far as we can tell, all of this is new (checked Dec 11 2026): the live OEIS pages (last modified Dec 10 2026) contain none of
these values, the only earlier note on A263100 concerns part (i), and the full OEIS database contains none of the
counterexamples. 4758912 does occur in A393875, but only as an unrelated generating-function coefficient.

## A262980: prime + 2^k + π(2^m)

[A262980](https://oeis.org/A262980) claims every n > 2 is p + 2^k + π(2^m) with p prime and k, m ≥ 0 (verified by Sun to 2·10⁸).
It has the shape of A157225 (chapter 5), which failed. **It holds for every n ≤ 10¹¹** (500× Sun's bound; `search_A262980_1e11.log`). The hardest n was 96,174,177,875, which needed 677 of the 1,529 sparse values.

## Method

`picount.c` collects every point f(k), g(m) whose prime count can be at most N, evaluates π at all of them with one segmented sieve
(up to 2.4·10¹⁰ for N = 10⁹), then counts a(n) over all ordered pairs (k, m) in a byte array capped at 2. Each conjecture takes
4–6 minutes to 10⁹ on a 2-core VM.

`seg262980.c` is the segmented-sieve program from chapter 5, adapted to every n (not just odd n) and to the sparse set
{2^k + π(2^m)}. The values π(2^m) are taken from OEIS A007053.

### Checks

- `validate.py` recomputes all five sequences by brute force from the OEIS definitions. The first 60 terms of A263020, A263107 and A262980
  match OEIS exactly, and up to 2·10⁴ the C program gives exactly the same a(n) = 0 and a(n) = 1 lists as the brute force.
- `certify_pipairs.py` is an **independent re-implementation** in Python/numpy: its own segmented sieve, then a direct check of all
  pairs (k, m) for single values of n. It confirms a(n) = 0 for 2,933,100, 127,857,339, 4,451,211, 17,229,858 and 4,758,912, confirms
  that their neighbours n ± 1 have between 8 and 35 representations, and confirms the new a(n) = 1 values below 3·10⁵ (logs `certify_*.log`).

## Reproduce

```sh
gcc -O3 -march=native -fopenmp picount.c -o picount -lm
./picount tp 1000000000 > tp.log       # A263020   (also: hh = A263107, sq / hq = A263100 (ii) / (iii))
pip install numpy && python3 certify_pipairs.py tp 2933100
```
