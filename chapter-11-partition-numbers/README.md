# Chapter 11: partition numbers as the sparse part

## Why these

The partition numbers p(k) (A000041) and strict partition numbers q(k) (A000009) grow faster than any polynomial, so only about
150–300 of them lie below 10¹⁰. A conjecture "every n is (thin binary part) + (one partition number)" therefore gives each n only a
few hundred chances, the same shape as A308597, which failed. Sun himself notes that the "/4" versions of A229835 fail (at
26128189 and 65152682), so the "/6" versions were natural targets.

## Results: all seven hold

| Mode | OEIS | Statement | Previously verified | Checked here | Hardest n (sparse values needed) |
|---|---|---|---|---|---|
| `oct_q` | [A280472](https://oeis.org/A280472) | n = x(3x−2) + y(3y+2) + q(k) | 10⁹ (Q.-H. Hou) | **4·10¹⁰** | 22,313,702,124 (185 of 277) |
| `pent_p` | [A280455](https://oeis.org/A280455) | n = x(3x−1)/2 + y(3y+1)/2 + p(z), z ≥ 1 | 10⁹ (Q.-H. Hou) | **4·10¹⁰** | 17,745,812,501 (102 of 149) |
| `sq_q` | [A280386](https://oeis.org/A280386) | n = x² + y² + q(k) | 10⁹ (Q.-H. Hou) | **4·10¹⁰** | 13,491,276,262 (159 of 277) |
| `tri_p` | A280455 (comment) | n = x(x+1)/2 + y(y+1)/2 + p(z) | none stated | **4·10¹⁰** | 35,021,789,591 (93 of 149) |
| `q6m` | [A229835](https://oeis.org/A229835) (i) | n = (p−1)/6 + q(k), p prime, n > 1 | 2·10⁸ | **10¹¹** | 91,804,891,244 (216 of 295) |
| `q6p` | A229835 (ii) | n = (p+1)/6 + q(k), p prime, n > 1 | 2·10⁸ | **10¹¹** | 75,470,154,063 (210 of 295) |
| `pp` | [A202650](https://oeis.org/A202650) (i) | n = p + p(k) + p(m), p prime, 0 < k ≤ m, n > 3 | 2·10⁷ | **10¹⁰** | 9,881,767,995 (479 of 9,091) |

None fails. The two A229835 conjectures come closest: the hardest n needs about 70% of all available strict partition numbers.

## Method and checks

- `partforms.c`: bitset of the binary part, then a loop over the sparse values, as in chapters 2 and 7. Partition numbers are computed
  exactly in 128-bit arithmetic.
- `segp.c`: n is representable iff A·(n − s) + C is prime for some sparse s. It uses a segmented odd-only bit sieve over each window of
  values, with deterministic 64-bit Miller–Rabin for s beyond the window, as in chapters 5 and 10.
- `validate.py`: brute force from the OEIS definitions. The first 60 terms of A280386, A280472, A280455, A229835 and A202650 match OEIS
  exactly. `segp` agrees with a separate Python search (no exceptions) up to 3·10⁶ for both A229835 variants.

## Reproduce

```sh
gcc -O3 -march=native -fopenmp partforms.c -o partforms -lm && ./partforms oct_q 40000000000
gcc -O3 -march=native -fopenmp segp.c -o segp -lm && ./segp q6m 2 100000000000
```
