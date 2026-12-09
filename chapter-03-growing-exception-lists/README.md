# Chapter 3: growing exception lists and runaway witnesses

## Why these conjectures

This round targets open Sun conjectures that look fragile in one of two ways:

- **Growing exception lists.** A352286 already has the exceptions 106, 744, 5469 and 331,269, a list that
  keeps going. Its companion "a(n) = 1" conjecture has already failed (Scott Moore, May 2026).
- **Tiny verification ranges.** A231577 and A275471 had only a 10⁴-term table behind them.
  A308934 has the same shape as A303540, which failed at 2.1·10¹¹ in November 2026.

All four come from the still-open part of the OEIS Open benchmark (https://tadamcz.com/oeis-open/).

## Results

| Conjecture | Statement (all variables ≥ 0 unless stated) | Previously verified | Verified here | Counterexamples |
|---|---|---|---|---|
| [A352286](https://oeis.org/A352286), Conj. 1 | n = w + x² + 2y² + 3z² + xyz (w ∈ {0,1}) fails only for n = 106, 744, 5469, 331269 | 10⁶ (Sun); a(n)=1 scan to 5·10⁷ (Moore) | **10⁹** | 0 new |
| [A231577](https://oeis.org/A231577) | every n > 1 is x + y (x, y > 0) with 2^x + y(y+1)/2 prime | table to 7·10³ | **10⁶** | 0 |
| [A275471](https://oeis.org/A275471) | every n ≥ 1 except 449 is 4^k(1 + x² + y²) + z² with x ≤ y, x ≡ y (mod 2) | table to 10⁴ | **4·10¹⁰** | 0 new |
| [A308934](https://oeis.org/A308934), Conj. 1 | every n > 1 is s² + t² + x² + 2y² with s ≥ t of the form 2^a3^b | 2·10⁹ | **4·10¹⁰** | 0 |
| [A308934](https://oeis.org/A308934), Conj. 2 | every n > 1 is s² + t² + x² + 2y² with s = 2^a3^b, t = 2^c5^d | 10⁹ | **4·10¹⁰** | 0 |

### Hardest cases

| Conjecture | Hardest n | How much of the search it needed |
|---|---|---|
| A308934 Conj. 1 | 21,994,497,790 | 350 of 6,297 values s² + t² |
| A308934 Conj. 2 | 20,492,942,046 | 452 of 8,685 values s² + t² |
| A275471 | 36,373,004,288 = 2²⁷·271 | z up to ≈155,648 (155,649 of 200,001 squares) |

The A275471 hard cases are numbers with a large power of 2. n − z² has to be 4^k times a number ≡ 1 (mod 2)
of the form 1 + 2(u² + v²), and for such n few z produce that 2-adic shape.

## A231577: witnesses that run away

A231577 behaves very differently from the others. For most n a small x works. But for 4.2% of n ≤ 10⁶ there
is no witness with x ≤ 62, and for some n the smallest witness is enormous:

| n | smallest x with 2^x + y(y+1)/2 prime | size of that prime |
|---|---|---|
| 476,635 | 20,161 | ≈ 6,070 digits |
| 184,083 | 15,873 | ≈ 4,780 digits |
| 560,372 | 15,155 | ≈ 4,560 digits |
| 336,203 | 12,986 | ≈ 3,910 digits |
| 61,943 | 7,149 | ≈ 2,150 digits |

A search to large n therefore needs big-number primality tests, which is why this conjecture stops at 10⁶ here.

**Is there a covering?** If, for some n, a finite set of primes divided 2^x + y(y+1)/2 for every x, that n
would be a provable counterexample, in the same way Sierpiński numbers are proved. For a prime p, divisibility
depends only on x mod p·ord_p(2), and parity already kills every x with y ≡ 0 or 3 (mod 4). `cover.c` sieves
x ≤ 20,000 with every prime ≤ 200 for each n ≤ 10⁹. **No n is covered.** Every n has a surviving x ≤ 137, so the
huge witnesses come from survivors that happen to be composite, not from a covering pattern.

### Primality certificate caveat

Witnesses with x ≤ 62 are proven prime (deterministic 64-bit Miller–Rabin). Larger witnesses are BPSW
probable primes (gmpy2). No composite is known to pass BPSW, but these are not formal primality proofs.

## Method

| File | What it does |
|---|---|
| `validate.py` | Brute-force a(n) from each OEIS definition. The first 40 terms of A231577, A352286, A275471 and A308934 match OEIS, and the small zeros match the conjectures (106, 744 and 449). |
| `direct.c` | `xyzbits`: enumerates every (x, y, z) with x² + 2y² + 3z² + xyz ≤ N into a bitset: 3.3·10⁹ triples for N = 10⁸ and 4.2·10¹⁰ for N = 10⁹, which took 12 minutes. Reaching 10¹⁰ would need about 5·10¹¹ triples, several hours on this machine. `pow2`: A231577 with 64-bit witnesses. (`xyz`: slower per-n version, kept for cross-checking.) |
| `bigcheck.py` | Settles the A231577 n that need x > 62, using big integers. |
| `cover.c` | Covering-congruence sieve for A231577. |
| `sums3.c` | Bitset method from chapter 2: modes `q33` and `q35` (A308934) and `r449` (A275471). |

The per-n and bitset versions of A352286 agree up to 10⁶ (both give exactly 106, 744, 5469, 331269).

## Reproduce

```sh
gcc -O3 -march=native -fopenmp direct.c -o direct -lm
gcc -O3 -march=native -fopenmp sums3.c  -o sums3  -lm
gcc -O3 -march=native -fopenmp cover.c  -o cover
python3 validate.py
./direct xyzbits 0 1000000000
./direct pow2 2 1000000 > a231577.log && pip install gmpy2 && python3 bigcheck.py a231577.log
./cover 2 1000000000 20000 200
./sums3 q33 40000000000    # also: q35, r449
```
