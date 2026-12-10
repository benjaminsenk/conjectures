# Chapter 6: squarefree shifts, mined from outside the benchmark list

## Why a new source of conjectures

Chapter 5 showed that the 492 conjectures of the OEIS Open benchmark (https://tadamcz.com/oeis-open/) are now
being swept by several groups with far more computing power. For example, A157218 and A157225 were searched to
10¹³–10¹⁴ within weeks. So this chapter looks elsewhere.

## Mining Sun's conjectures (`mining/`)

1. `extract.py` reads the full OEIS database from the official GitHub mirror (https://github.com/oeis/oeisdata,
   snapshot of Dec 10 2026, 402,610 sequences). It finds the **1,423** sequences authored by Zhi-Wei Sun that state a
   conjecture, **1,277** of which are *not* in the benchmark.
2. `rank.py` keeps open "a(n) > 0" conjectures (660), drops any already marked false, and extracts stated
   verification bounds. Output: `candidates_ranked.txt`.
3. `family.py` keeps the **slow-growth** shape learned in chapters 2–5: a term of an exponentially growing sequence
   (2^k, Fibonacci, Lucas, tribonacci, Catalan, factorials, …) plus or minus something from a dense set. Then a(n) only
   grows like log n. Output: `slow_growth_family.txt` (115 conjectures), a ready-made target list for future chapters.

## The four conjectures

All four ask whether n minus a term of a fast-growing sequence is squarefree. Below 10¹⁰ there are only 18–43 usable terms,
so each n gets only a few dozen chances.

| OEIS | a(n) counts… | Conjecture | Previously verified | Verified here |
|---|---|---|---|---|
| [A304689](https://oeis.org/A304689) | k ≥ 0 with n − F(k)F(k+1) > 0 squarefree | a(n) > 0; a(n) = 1 only for n = 1, 10, 90, 66690, 67452, 22756020 | no bound stated | **4·10¹⁰** |
| [A304945](https://oeis.org/A304945) | k ≥ 0 with n − k·L(k) > 0 squarefree (L = Lucas) | a(n) > 0; a(n) = 1 only for 22 listed n ≤ 1860 | no bound stated | **4·10¹⁰** |
| [A304943](https://oeis.org/A304943) | positive tribonacci T with n − T odd, squarefree, > 0 | a(n) > 0 for n > 1; a(n) = 1 only for n = 2, 3, 4, 6, 10, 11, 13, 29, 76, 1332, 25249 | no bound stated | **4·10¹⁰** |
| [A304720](https://oeis.org/A304720) | k ≥ 0 with n − (4^k − k) > 0 squarefree | a(n) > 0 for n > 1 | 2·10¹⁰ | **4·10¹⁰** |
| [A304721](https://oeis.org/A304721) | n with A304720(n) = 1 | exactly 112 terms | 2·10⁹ | **4·10¹⁰** (still 112) |

**Result: no counterexamples.** For all four, the n with a(n) = 0 and with a(n) = 1 up to 4·10¹⁰ are exactly Sun's lists.
In particular A304689's last listed exception, 22,756,020, is still the last one at 1,700× that size.

A plausible reason (a heuristic, not a proof) why these hold better than a naive estimate suggests: if each n − t were squarefree independently with probability
6/π² ≈ 0.61, a failure among n ≤ 10¹⁰ would be likely for A304689. But squarefreeness is mostly decided by small
square factors (4, 9, 25, …), and the terms F(k)F(k+1) are spread across residues mod 4 and mod 9. So for most n, several
of the n − t are likely safe from the most common obstructions at once, and the independence estimate is too pessimistic.

## Method

`sqfree.c` sieves a bitset of the squarefree numbers up to N (clearing multiples of p² for every prime p ≤ √N), then
checks all four conjectures in one pass. Each n stops counting at 2. Running to 4·10¹⁰ takes 10 minutes with a 5 GB
bitset on a 2-core VM.

### Validation

- `validate.py` computes a(n) by brute force from each OEIS definition. The first 45 terms of all four match OEIS,
  and up to 10⁵ the lists of n with a(n) = 0 and a(n) = 1 are exactly Sun's.
- `sqfree.c` gives the same lists up to 10⁵, and reaches Sun's 22,756,020 for A304689.

## Reproduce

```sh
gcc -O3 -march=native -fopenmp sqfree.c -o sqfree -lm
python3 validate.py 100000
./sqfree 40000000000
# mining (needs the oeisdata mirror and the LeanOpenProblems-results repo next to it):
python3 mining/extract.py && python3 mining/rank.py && python3 mining/family.py
```
