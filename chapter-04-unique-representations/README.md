# Chapter 4: "a(n) = 1 only for these n"

## Why these conjectures

Many of Sun's conjectures add a sharper claim to "every n has a representation": the number of
representations a(n) equals 1 only for a short explicit list of n. Claims of this kind have failed
before, for example A263001 (a new a(n) = 1 at n = 51,156), A261876 (n = 69,383) and A352286
Conjecture 2 (several new values up to 3.8·10⁷). So this round tests seven such lists that were still open
in the OEIS Open benchmark (https://tadamcz.com/oeis-open/) and had only been checked to 10²–2·10⁶.

## Results

All seven hold to **5·10⁹**. The values with a(n) = 0 or a(n) = 1 are exactly Sun's lists, with nothing new.

| OEIS | Representation (variables ≥ 0 unless stated) | Conjectured a(n)=0 / a(n)=1 sets | Previously checked | Verified here |
|---|---|---|---|---|
| [A377224](https://oeis.org/A377224) | x(5x+1) + y(5y+1)/2 + z(5z+1)/2, integers, y(5y+1) ≤ z(5z+1) | 0: {1}; 1: {0,2,3,5,7,14,16,19,37,43,58,61,79} | 2·10⁶ | **5·10⁹** |
| [A264025](https://oeis.org/A264025) | x² + y(2y+1) + z(z+1)/2, z or z+1 prime | 1: {1,2,3,8,9,23,30,44,48,198,219,1344} | program to 100 | **5·10⁹** |
| [A264010](https://oeis.org/A264010) | x² + y(y+1) + z(z+1)/2, y or y+1 prime, z or z+1 prime | 0: {1,2}; 1: {3,4,5,6,10,11,15,20,29,1125} | table to 10⁴ | **5·10⁹** |
| [A270966](https://oeis.org/A270966) | x² + y² + z(3z+1)/2, z integer, x ≤ y, x+1 or y+1 prime | 1: {1,49,608} | table to 10⁴ | **5·10⁹** |
| [A271026](https://oeis.org/A271026) | x⁷ + y⁴ + z³ + w(3w+1)/2, w integer | 1: {0,47,61,62,112,175,448,573,714,1073,1175,1839,2167,8043,13844} | 2·10⁶ | **5·10⁹** |
| [A274007](https://oeis.org/A274007) | x⁵ + 2y⁵ + z(3z−1)/2 + w(3w+1)/2 | 1: {0,11,57,198,229,232,1168,2624} | table to 10⁴ | **5·10⁹** |
| [A271099](https://oeis.org/A271099) | u³ + v³ + 2x³ + 2y³ + 3z³, u ≤ v, x ≤ y | 1: {0,1,10,14,15,17,22,38,39,45,47,50,52,76,102,103,188,295,366,534} | 10⁶ | **5·10⁹** |

(A262813 was also on the list but is skipped: Mauro Fiorentini already verified it to 10¹¹ in 2023.)

## Why these lists are safe

The smallest exact a(n) just below 10⁹ (`min_a_near_1e9.log`) shows how far each is from producing a new 1:

| OEIS | smallest a(n) found near 10⁹ | sample |
|---|---|---|
| A271026 | 90 | last 2·10⁴ n ≤ 10⁹ |
| A264010 | 316 | last 10⁶ n ≤ 10⁹ |
| A264025 | 1,068 | last 10⁶ |
| A274007 | 1,253 | last 2·10⁴ |
| A270966 | 1,590 | last 2·10⁴ |
| A377224 | 5,409 | last 10⁶ |
| A271099 | 51,035 | last 2·10⁴ |

In all seven, the typical number of representations grows like a power of n, between n^0.23 for A271026 and
n^0.67 for A271099. Once past the small cases, a(n) = 1 never comes back. The refinements that *have*
failed belong to other families: sums with an exponentially sparse part, or forms like A352286's
x² + 2y² + 3z² + xyz whose counts fluctuate wildly. **Lesson for future rounds:** an a(n) = 1 list is only
worth attacking when a(n) grows like a power of log n, not a power of n.

## Method

`unique.c` splits each sum into a thin part T (kept as a list, with multiplicity) and a dense part whose
representation counts are precomputed into a byte array capped at 2. Then a(n) = Σ_{t ∈ T} Cnt[n − t], stopping as soon
as the sum reaches 2. Running to 5·10⁹ takes 30 s–2 min per conjecture (5 GB of memory) on a 2-core VM.
`./unique MODE N min [SAMPLE]` reruns with the cap at 255 to compute exact small a(n).

### Validation

- `validate.py` recomputes a(n) by brute force from each OEIS definition. The first 40 terms of all seven match
  OEIS, and up to 2·10⁴ its lists of a(n) = 0 and a(n) = 1 are exactly Sun's.
- The C search gives the same lists as `validate.py` up to 2·10⁴.

## Reproduce

```sh
gcc -O3 -march=native -fopenmp unique.c -o unique -lm
python3 validate.py 20000
./unique five 5000000000        # modes: five hexprime twoprime sqpent seven fifth cubes
./unique seven 1000000000 min 20000
```
