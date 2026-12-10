# Chapter 7: fragile families — two conjectures disproved

## Result

**Two of Zhi-Wei Sun's conjectures are false.** As far as we can tell (see "Is this new?" below), neither counterexample was known before.

| OEIS | Conjecture (x, y, z, w ≥ 0) | Sun verified | Smallest counterexample | Counterexamples ≤ 4·10¹⁰ |
|---|---|---|---|---|
| [A302982](https://oeis.org/A302982) | every n > 3 is x² + 5y² + 2^z + 3·2^w | n ≤ 2·10⁸ | **n = 558,556,427** | 200, all ≡ 3 (mod 8) |
| [A302984](https://oeis.org/A302984) | every n > 5 is x² + 2y² + 2^z + 5·2^w | n ≤ 10⁹ | **n = 4,375,339,279** | 9, all ≡ 79 (mod 400) |

Full lists: `A302982_counterexamples_4e10.txt` and `A302984_counterexamples_4e10.txt`.
The first ten counterexamples to A302982 are

> 558556427, 640123571, 683305451, 1019139947, 1046891187, 1331230131, 1980400011, 2084099947, 2246394051, 2376721003

and all nine counterexamples to A302984 are

> 4375339279, 6285378879, 8525602079, 9731038079, 13523100479, 24920030079, 29312698479, 30034054079, 32269674879.

## How this round chose its targets

The mining tools from chapter 6 list all 1,423 Sun conjectures in the OEIS. This round looked for the shape
**(binary quadratic form) + (one or two terms from a tiny exponential set)**, because four conjectures of exactly
this shape were already known to be false:

| Disproved earlier | Shape | Verified to | Counterexample |
|---|---|---|---|
| [A308597](https://oeis.org/A308597) | T(a) + T(b) + 2^c·5^d, d ≤ 1 | 5·10⁸ | 1,217,712,376 (G. Resta, 2019) |
| [A303338](https://oeis.org/A303338) | x² + 2y² + 3·2^z + 4^w | 10⁹ | 12,558,941,213 (J.-M. Lin, 2022) |
| [A303637](https://oeis.org/A303637) | x² + y² + 2^z + 5·2^w | 5·10⁹ | 18,836,421,387 (J.-M. Lin, 2022) |
| [A301471](https://oeis.org/A301471) | n² = x² + 2y² + 3·2^z | – | n = 5,884,015,571 |

A302982 and A302984 are their closest open relatives. Neither is among the 492 conjectures of the OEIS Open
benchmark that other groups are sweeping.

## All conjectures in this batch

| Mode | OEIS | Statement | Previously verified | Checked here | Result |
|---|---|---|---|---|---|
| `q5_23` | A302982 | n = x² + 5y² + 2^z + 3·2^w, n > 3 | 2·10⁸ | 4·10¹⁰ | **FALSE**: 200 counterexamples |
| `q2_25` | A302984 | n = x² + 2y² + 2^z + 5·2^w, n > 5 | 10⁹ | 4·10¹⁰ | **FALSE**: 9 counterexamples |
| `q2_23` | A302983 | n = x² + 2y² + 2^z + 3·2^w, n > 3 | 6·10⁹ | 4·10¹⁰ | holds |
| `bell` | A303601 | n = T(a) + T(b) + Bell(k) + Bell(m), n > 1 | 7·10⁸ | 4·10¹⁰ | holds |
| `oct33` | A303428 | n = x(3x−2) + y(3y−2) + 3^u + 3^v (x, y ∈ ℤ), n > 1 | 3·10⁸ | 4·10¹⁰ | holds |
| `tt2e` | A303363 | n = T(a) + T(b) + 2^c + 2^d with c even, n > 1 | 10⁹ | 4·10¹⁰ | holds |
| `tt22` | A303233 | n = T(a) + T(b) + 2^c + 2^d, n > 1 | 10⁹ | 4·10¹⁰ | holds |
| `xyzpow` | A351617 (i), (ii) | n = c^w + x² + 2y² + 3z² + xyz for c = 11, 3, 4, 5, 7, 8 | 3·10⁵ | 10⁹ | holds for all six c (only 0.05% of n ≤ 10⁹ lie outside S) |

## Checks

**Controls.** Before trusting any result, the same program was run on the two disproved relatives:
- `c338` (A303338) up to 1.3·10¹⁰ reports exactly one n: **12,558,941,213**, Lin's counterexample.
- `c637` (A303637) up to 1.9·10¹⁰ reports exactly one n: **18,836,421,387**, Lin's counterexample.

So the search finds known failures of this kind, and reports nothing else.

**Validation against OEIS.** `validate.py` recomputes a(1..40) by brute force from each OEIS definition. All ten
sequences involved (A302982, A302983, A302984, A303338, A303637, A303363, A303233, A303428, A303601, A351617) match the
OEIS data exactly.

**Independent confirmation.** `certify_A302982.py` and `certify_A302984.py` re-check counterexamples in plain Python with
a different algorithm: for each value s of the sparse part and each y, test whether n − s − k·y² is a perfect square
(`math.isqrt`). They share no code with the C search.
- A302982: the first 15 counterexamples are confirmed (`certify_A302982_first15.log`), and the neighbours n ± 1 of the
  smallest one both have representations.
- A302984: all 9 counterexamples are confirmed (`certify_A302984_all9.log`).

Anyone can rerun these checks in a few minutes with nothing but Python.

## Is this new?

Checked on Dec 10 2026:
- The OEIS entries A302982 and A302984 (live pages, last modified Dec 10 2026) state only the verification bounds 2·10⁸ and 10⁹,
  with no counterexample.
- The full OEIS database (GitHub mirror, Dec 10 2026) contains none of the counterexamples in any entry.
- A web search for 558556427 and 4375339279 finds nothing relevant.

## Why these fail (heuristic)

x² + 5y² and x² + 2y² represent only numbers whose prime factorization meets congruence conditions, so their values have
density about C/√(log n), and the sparse part offers only ~(log₂ n)² candidates. In some residue classes many candidates are
ruled out at once. All 200 counterexamples to A302982 are ≡ 3 (mod 8), and all 9 to A302984 are ≡ 79 (mod 400),
i.e. ≡ 15 (mod 16) and ≡ 4 (mod 25). This fits a local obstruction that removes a fixed share of the candidates for
every n in those classes, after which the remaining chances run out every so often.

## Reproduce

```sh
gcc -O3 -march=native -fopenmp quadpow.c -o quadpow -lm
gcc -O3 -march=native -fopenmp xyzpow.c  -o xyzpow
python3 validate.py
./quadpow c338 13000000000          # control: must print 12558941213
./quadpow q5_23 40000000000         # A302982: 200 counterexamples
./quadpow q2_25 40000000000         # A302984: 9 counterexamples
python3 certify_A302982.py 558556427
python3 certify_A302984.py 4375339279
```
