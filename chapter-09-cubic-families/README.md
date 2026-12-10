# Chapter 9: 29 more conjectures, and a fourth disproof at n = 2500

## Result

**Part of Sun's conjecture in [A231555](https://oeis.org/A231555) is false.** The comment of A231555 (Zhi-Wei Sun, 2013) states:

> Also, any integer n > 1 can be written as x + y (x, y > 0) with x + F(y) prime  (F = Fibonacci numbers).

**n = 2500 cannot.** All 2,499 numbers (2500 − y) + F(y), y = 1..2499, are composite: 2,398 have an explicit divisor below
10⁴, and the other 101 fail a Fermat test (b^(v−1) ≢ 1 mod v), which proves them composite. The neighbours 2499 and 2501 do
have representations. The check (`certify_A231555.py f2 2500`) is pure Python, takes under a second and involves no probabilistic step.

Up to n = 10⁶, 2500 is the only certified counterexample. 72 values of n had no witness among their first 3,000 candidates,
almost all multiples of 5. A recheck with 30,000 candidates was stopped before finishing, and so far it has left five of them
unresolved: **339405, 347025, 427605, 614085, 636555** (`bigcheck_f2_unresolved_cap30000.log`). Settling them would mean testing
hundreds of thousands of numbers with up to ~130,000 digits, so they remain open. They are candidates for further counterexamples.

As far as we can tell this is new (checked Dec 10–11 2026): the live OEIS page states the claim with no remark, no OEIS entry
defines this variant separately, and a web search finds nothing.

## Everything checked in this chapter

### A280153: 17 conjectures with cubes, squares and powers of 4 or 8 (Sun 2016, all verified to 10⁶)

| Statement | Checked here | Result |
|---|---|---|
| (i) every n > 1 is x³ + 2y³ + z² + 4^k with x ≥ 1 | 10¹⁰ | holds |
| (ii) every n ≥ 1 is x² + 2y² + z³ + 8^k | 10¹⁰ | holds |
| (iii) every n ≥ 1 is a·x³ + b·y² + c·z² + 4^k, for each of the 15 listed triples (a, b, c) | 10¹⁰ each | all 15 hold |

Part (iii) says this works *if and only if* (a, b, c) is one of 15 triples. As a validation we ran **all 280 triples with
a ≤ 10, b ≤ c ≤ 7** up to 10⁶ (`iii_zero_exceptions_1e6.txt`). Exactly Sun's 15 have no exception, and every other triple has one.
This also confirms that the code computes what the conjecture means. None of the 17 comes close to failing: the hardest n
needs at most 561 of ~30,000 sparse values (3,230 of 36,144 for part (i)).

### A211165: prime (with p ± 1 practical) + lesser twin prime + Fibonacci number (verified to 3·10⁵)

Holds for every n ≤ **2·10⁸**. No n needs more than 13 Fibonacci numbers (`search_A211165_2e8.log`).

### "n = x + y with f(x, y) prime" (Sun 2013, no bound stated): checked to n ≤ 10⁶

| Mode | OEIS | Statement (x, y > 0) | Result to 10⁶ |
|---|---|---|---|
| w1 | A231561 (i) | x ≤ y, 2^x·y + 1 prime | holds (21,817 n needed big integers; largest first witness: 1,670th candidate) |
| w2 | A231561 (i) | 2^x·y² + 1 prime | holds |
| w3 | A231561 (ii) | 2^x·y − 1 prime | holds |
| w4 | A231561 (ii) | 2^x·y² − 1 prime | holds |
| p1 | A233204 (i) | k < m, 2^k·prime(m) + 3 prime | holds |
| p2 | A233204 (i) | k ≤ m, 2^k·prime(m) − 3 prime | holds |
| f1 | A231555 (i) | x(x+1) + F(y) prime | holds |
| **f2** | **A231555 (i)** | **x + F(y) prime** | **FALSE at n = 2500**; 5 further n unresolved (see above) |
| f3 | A231555 (ii) | x(x+1)/2 + F(y) prime, except n = 1, 7, 55 | exceptions confirmed (55 certified); no new certified ones, 211 n unresolved at cap 3000, smallest checked (13365) is representable |
| f4 | A231555 (ii) | x² + F(y) prime, except n = 1, 10, 13, 20, 255 | exceptions confirmed (255 certified); no new certified ones, 295 n unresolved at cap 3000, smallest checked (8145) is representable |

For each n, `witness.c` tries the candidates in order with deterministic 64-bit Miller–Rabin. An n where every value that fits in
64 bits is composite is passed to `bigcheck_witness.py` (gmpy2). There, a reported composite is certain, and a reported prime
witness is a BPSW probable prime. For the Fibonacci variants (f2–f4) the big-integer pass looks at the first 3,000 candidates only,
because F(y) for y near 10⁶ has ~200,000 digits. The C code and the big-integer pass together reproduce Sun's own exception lists
(1, 7, 55 and 1, 10, 13, 20, 255).

## Validation

- A280153: the first 60 terms match OEIS (`validate.py`), and the 280-triple test above matches.
- A211165: the first 60 terms match OEIS (`./a211165 60 count`).
- A231561, A233204, A231555: the first 60 terms each match OEIS (`bigcheck_witness.py MODE --count N`).

## Reproduce

```sh
gcc -O3 -march=native -fopenmp forms.c -o forms -lm
gcc -O3 -march=native -fopenmp a211165.c -o a211165
gcc -O3 -march=native -fopenmp witness.c -o witness -lm
./run_all.sh                                   # A280153, 17 runs to 1e10
./a211165 200000000
./witness f2 1000000 > w.log && python3 bigcheck_witness.py f2 w.log 3000
python3 certify_A231555.py f2 2500             # the counterexample, < 1 s
```
