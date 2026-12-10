# Chapter 8: scanning for the failing shape — a third conjecture disproved

## Result

**[A262985](https://oeis.org/A262985) is false.** Zhi-Wei Sun conjectured (2015) that every n > 3 can be written as

> n = 2^x + φ(y²) + z(z+1)/2,  with x, y, z positive integers (φ = Euler's totient),

and verified it for n ≤ 1.3·10⁸. The search found exactly two counterexamples up to 2·10¹⁰:

> **n = 4,570,188,846** and **n = 17,923,456,860**.

Both are confirmed by an independent Python check (`certify_A262985.py`, log `certify_A262985.log`), which computes φ by
factoring each y and tests every power of 2 and every triangular number. The neighbours n ± 1 of the first
counterexample both have representations. As far as we can tell, the result is new (checked Dec 10 2026: the live
OEIS entry gives only the 1.3·10⁸ bound, no OEIS entry in the full database contains either number, and a web search
finds nothing).

It came close elsewhere too: n = 4,664,175,606 needed the 32nd of its 34 powers of 2.

## How the targets were chosen

The mining tools from chapter 6 scanned all 1,423 of Sun's OEIS conjectures for the shape that failed in chapter 7:
**two "quadratic-size" terms plus one or two terms with a variable exponent**, with any n² or prime(n)² variants left out. There are 37 open ones
(`shape_scan.txt`). After dropping those already done in earlier chapters, those with large verification bounds, the robust
quartic ones, and A343400 (already disproved by G. Resta in 2021), ten remained:

| Mode | OEIS | Statement | Previously verified | Checked here | Result |
|---|---|---|---|---|---|
| `phi` | A262985 | n = 2^x + φ(y²) + T(z), x, y, z ≥ 1, n > 3 | 1.3·10⁸ | 2·10¹⁰ | **FALSE**: 2 counterexamples |
| `pi1` | A262976 (i) | n = 2^x + y² + π(z²), n ≥ 1 | none stated | 4·10⁹ | holds |
| `pi2` | A262976 (ii) | n = 2^x + π(y²) + π(z²), n ≥ 1 | none stated | 10⁹ | holds |
| `s12` | A308661 C1 | 12n+5 = (2^a 5^b)² + c² + d², a ≥ 1 | n ≤ 2·10⁸ | n ≤ 3·10⁹ | holds |
| `s24` | A308661 C2 | 24n+10 = a² + b² + (2^c 3^d)², d ≥ 1 | n ≤ 10⁸ | n ≤ 1.5·10⁹ | holds |
| `q4a` | A282426 (i) | n = x⁴ + 4y² + z² + 3^k, k ≤ 4 | 2·10⁷ | 4·10¹⁰ | holds |
| `q4b` | A282426 (ii) | n = x⁴ + y² + z² + 2^k, k ≤ 5 | 10⁷ | 4·10¹⁰ | holds |
| `q4c` | A282426 (iii) | n = 4x⁴ + y³ + z² + 3^k | 10⁷ | 4·10⁹ | holds |
| `k5z` | A275675 | n = 4^k(1 + x² + y²) + 5z² | none stated | 4·10¹⁰ | holds |
| `k5x` | A275676 (i) | n = 4^k(1 + 5x² + y²) + z², x ≤ y | none stated | 4·10¹⁰ | holds |

(T(z) = z(z+1)/2; π(m) = number of primes ≤ m; variables ≥ 0 unless stated.)

## Method and checks

`shapes.c` stores the dense part as a bitset and loops over the sparse part for each n, the same method as chapters 2 and 7.
For A262976 it first computes π(z²) for every z it needs (up to z² ≈ 10¹¹) with a segmented sieve. Those values match an independent
Python computation (z = 1..12: 0, 2, 4, 6, 9, 11, 15, 18, 22, 25, 30, 34).

`validate.py` recomputes a(1..40) by brute force from each OEIS definition. All six sequences with OEIS data (A262976,
A262985, A275675, A275676, A282426, A308661) match exactly, and no conjecture fails below 1500 in the brute force.

## Reproduce

```sh
gcc -O3 -march=native -fopenmp shapes.c -o shapes -lm
python3 validate.py 1500
./shapes phi 20000000000             # A262985: prints 4570188846 and 17923456860
python3 certify_A262985.py 4570188846 17923456860
```
