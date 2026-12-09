# Chapter 1: four Sun conjectures with small verification bounds

A computational search for counterexamples to four little-known number-theory conjectures by Zhi-Wei Sun.
We chose them because their published verification bounds were small (some only n ≤ 2·10⁵), so a
counterexample seemed at least plausible.

**Result: no counterexample was found.** Every conjecture held throughout the range searched, and each
bound below goes well past what was published. Along the way we found two small errata in OEIS comments.

| Conjecture | OEIS | Statement | Previously verified | Verified here | Counterexamples |
|---|---|---|---|---|---|
| Sums of four k·p_k | [A387991](https://oeis.org/A387991) | Every n ≥ 3070 is i·p_i + j·p_j + k·p_k + m·p_m (p_t = t-th prime) | n ≤ 2·10⁵ | **n ≤ 10¹⁰** | 0 |
| Quartic + practical | [A390795](https://oeis.org/A390795) | Every n ≥ 0 is ((p−1)/2)⁴ + x² + 2y² + 3z², with p = 1 or an odd prime and 2x, 2y, 2z practical (or 0) | n ≤ 2·10⁵ | **n ≤ 10¹⁰** | 0 |
| x+ny & x²+ny² ($200 prize) | [A232174](https://oeis.org/A232174) | Every n > 1 is x + y (x, y > 0) with x + ny and x² + ny² both prime | b-file n ≤ 10⁴ (no bound stated) | **n ≤ 10⁸** | 0 |
| n+k & n+k² | [A185636](https://oeis.org/A185636) | Every n > 1 has k ∈ [0, n) with n + k and n + k² both prime | n ≤ 10⁸ | **n ≤ 10⁹** | 0 |

The raw logs are in each folder (`search_*.log`, `*_1e8.log`, `*_1e9.log`).

## Hardest cases found

These are the n that needed the most work before a representation turned up. They hint at where a
counterexample would be most likely, if one exists:

- **A387991:** n = 6,221,335,253 needed 1,293 candidate (m, k) pairs before the remaining part was a sum of two k·p_k terms.
- **A390795:** n = 6,559,924,623 needed 5,983 (z, p) candidates.
- **A232174:** n = 64,098,326. Its smallest valid y is 7,343, while for typical n a small y already works.
- **A185636:** n = 529,902,161. Its smallest valid k is 10,050, the largest of any n ≤ 10⁹.

## OEIS errata found

Each program first reproduced the OEIS data exactly, and that check turned up two small slips in the OEIS comments:

1. **A390795.** The comment says a(n) = 1 only for n = 0, 26, 74, 123, 251, 2714, 3707, 4047. However **a(78) = 1** too
   (78 = 0⁴ + 8² + 2·1² + 3·2² is the only representation), and the sequence's own b-file agrees.
   The full list for n ≤ 10⁴ is 0, 26, 74, **78**, 123, 251, 2714, 3707, 4047.
2. **A232174.** The comment says a(n) = 1 only for n = 2, 5, 8, 14, 19, 20, 24, 32, 54, 68, 101, 168. However **a(66) = 1** too
   (the b-file agrees), so the list for n ≤ 10⁴ is 2, 5, 8, 14, 19, 20, 24, 32, 54, **66**, 68, 101, 168.

## Method

Everything is plain C with OpenMP (`gcc -O3 -march=native -fopenmp`), and it ran on a 2-core, 7 GB cloud VM.

- **A387991** (`a387991/four_kpk.c`): build a bitset of all pairwise sums s_a + s_b, where s_t = t·p_t.
  For each n, subtract two terms s_m + s_k (largest first) and test whether the remainder is in the bitset.
  Running to 10¹⁰ needs a 1.25 GB bitset and takes about 5 minutes.
- **A390795** (`a390795/quartic_practical.c`): build a bitset of {x² + 2y² : 2x, 2y practical or 0}.
  For each n, loop over z and t = (p−1)/2 and look up n − t⁴ − 3z². Practicality is tested with the
  Stewart–Sierpiński criterion. Running to 10¹⁰ takes about 9 minutes.
- **A232174 / A185636** (`prime_reps/prime_reps.c`): direct search for a witness, using a
  deterministic 64-bit Miller–Rabin test (7 fixed bases) with 128-bit multiplication. The program aborts if any value overflows 64 bits.

### Validation

Before each search, the program's `count` mode recomputed the sequence a(n) exactly and compared it with OEIS:

- A387991: the first 40 terms, the list of n > 3000 with a(n) = 1, and the largest exception 3069 all match.
- A390795: the first 40 terms match, along with the b-file value a(78) = 1.
- A232174 and A185636: the first 30 terms of each match.

The counts for n ≤ 10⁴ are saved in each folder as `counts_*.txt`.

## Reproduce

```sh
cd a387991     && gcc -O3 -march=native -fopenmp four_kpk.c -o four_kpk && ./four_kpk search 10000000000
cd a390795     && gcc -O3 -march=native -fopenmp quartic_practical.c -o quartic_practical -lm && ./quartic_practical search 10000000000
cd prime_reps  && gcc -O3 -march=native -fopenmp prime_reps.c -o prime_reps && ./prime_reps xy 2 100000000 && ./prime_reps nk 2 1000000000
```

## Caveats

A finite check never proves these conjectures. Each one is a Goldbach-type statement whose expected number
of representations grows with n, so a counterexample becomes *less* likely as n increases. The most
likely place to find one would have been the small range that was already checked. This search is a
sanity check and an extension of the verified range, and it does not disprove anything.

## References

- Z.-W. Sun, *Conjectures on representations involving primes*, in: Combinatorial and Additive Number Theory II, Springer, 2017. [arXiv:1211.1588](https://arxiv.org/abs/1211.1588)
- OEIS entries [A387991](https://oeis.org/A387991), [A390795](https://oeis.org/A390795), [A232174](https://oeis.org/A232174), [A185636](https://oeis.org/A185636)
