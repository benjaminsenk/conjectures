# Graph theory, chapter 2: three Graffiti fullerene conjectures are false

**Result.** Three fullerene conjectures from Siemion Fajtlowicz's *Written on the Wall* (the list of conjectures of his program Graffiti; July 2004 version), **849, 855 and 858**, are false.

The search covered **every fullerene from C20 to C82**, 170,917 isomers generated with buckygen. Each smallest counterexample was certified independently, with exact arithmetic for the eigenvalue counts.

| conjecture | statement | smallest counterexample | counterexamples ≤ C82 |
|---|---|---|---|
| **858** | number of centers ≤ n − 3 + min_v h_odd(v) | **C50** (one isomer) | 11 |
| **855** | number of positive eigenvalues ≥ 2·(max_v h(v) − min_v h(v)) | **C54** (two isomers) | 149 |
| **849** | number of negative eigenvalues ≤ e(v*), where v* maximizes h | **C76** (strict reading) / **C54** (lenient reading) | 2 / 12 |

## Definitions

These follow Fajtlowicz's text. G is a fullerene with n vertices, and λ denotes an eigenvalue of the adjacency matrix.

* An edge is **v-horizontal** if its two endpoints are at the same distance from v (WoW 750).
* **h(v)** is the number of v-horizontal edges.
* **h_odd(v)** is the number of edges whose endpoints are both at odd distance from v. These are exactly the v-horizontal edges on odd levels (WoW 858).
* **e(v)** is the number of vertices at even distance from v, counting v itself.
* A **center** is a vertex of minimum eccentricity.

## The conjectures and their counterexamples

**858.** "A vertex is a center if it has minimum eccentricity. Let h_o(v) be the number of edges whose endpoints are at the odd distance from v, and h the minimum of h_o. Conjecture: the number of centers of a fullerene is not more than n − 3 + h."

Fajtlowicz added that he "was surprised that Graffiti made such a weak conjecture". It is still false.
* The C50 isomer `qsP@H?OC?O`?@??_?GGB??G??O??O??G??E???_??A?_?C???C@??A???@_???K????o???@????@?G???_????K?????o????A?????C@????C@????A??????_?????E??????O??????_G?????_G?????O??????B@??????W??????@_??????@@???????o???????D_` (graph6) is self-centred: all **50** vertices are centers.
* Some vertex has only 2 horizontal edges on odd levels, so the bound is 50 − 3 + 2 = **49**.
* This is the smallest counterexample. There are 11 up to C82.

**855.** "The number of positive eigenvalues of a fullerene is ≥ 2(maximum of horizontal edges − minimum of horizontal edges)."
* Smallest counterexamples: two isomers of **C54**.
  * One has 28 positive eigenvalues, while 2·(22 − 7) = 30.
  * The other has 29, while 2·(22 − 6) = 32.
* It also fails for two isomers of C60, with 33 < 34 and 32 < 34.
* Counterexamples become more frequent and the gap grows with n: 149 up to C82, with gaps up to 14 at C80.

**849.** "Let v be a vertex maximizing the number of horizontal edges. If G is a fullerene then the number of negative eigenvalues of G is not more than the number of vertices at even distance from v."
* **Strict reading** (it fails for every maximizing v): a C76 isomer has a **unique** maximizer v (h(v) = 24) with e(v) = 36, but **37** negative eigenvalues. A second example occurs at C82.
* **Lenient reading** (it fails for some maximizing v): the smallest counterexample is a C54 isomer with 26 negative eigenvalues, where one of its six maximizers has e(v) = 25. There are 12 up to C82.

All graph6 strings are in `counterexamples.txt`, together with their index in buckygen's output order (`buckygen -d <n>d`).

## Verification

| file | purpose |
|---|---|
| `screen_fullerenes.py` | The screen. Reads buckygen's planar code, computes eigenvalues (numpy), the complement's eigenvalues, BFS distances, h, h_odd, e, eccentricities and sphere sizes, and evaluates conjectures 841, 846, 848, 849, 851, 852, 853, 855, 856, 858, 859 (and 861 for IPR isomers). |
| `certify.py` | Independent check (networkx only). It verifies that each graph is a fullerene (connected, cubic, planar, 12 pentagons, the other faces hexagons) and computes the **exact inertia** (+, −, 0) of the adjacency matrix by symmetric Gaussian elimination over ℚ (Sylvester's law of inertia), so the eigenvalue counts involve no rounding. The inertia routine agrees with numpy on 300 random test graphs. Output: `certify_output.txt`. |
| `violation_counts.md` | Number of violations for each n from C20 to C82. |
| `dump_graph6.py` | Extracts graphs by index from buckygen output as graph6. |

**The generator.** buckygen (Brinkmann, Goedgebeur, McKay) was compiled from the public mirror github.com/evanberkowitz/buckygen. Its counts reproduce the known isomer numbers exactly:
* all isomers: C60 = 1,812, C70 = 8,149, C80 = 31,924, C100 = 285,914;
* IPR isomers: C60 = 1, C70 = 1, C80 = 7, C100 = 450.

Reproduce:
```
buckygen -dq 54d | python3 screen_fullerenes.py 54
python3 certify.py
```

## The other fullerene conjectures (no counterexample up to C82)

Conjectures 846, 848, 851 (with "maximum sphere" read as the sphere of radius ecc(v)), 852, 853, 856 and 859 hold for all 170,917 fullerenes up to C82.

* **851.** If "maximum sphere" is read instead as the largest sphere around v, 851 fails already at C30. Graffiti's sample would have caught that, so this reading is surely not the intended one.
* **841.** It holds up to C82, but it was refuted long ago by P. W. Fowler with a 628-vertex fullerene (see below).

## Novelty

* Fajtlowicz, *On the representation and characterization of fullerene C60* (dated 12.12.2002), writes that of about twenty fullerene conjectures in *Written on the Wall* only one, 841, had been settled, by Fowler's 628-vertex counterexample. A footnote adds that afterwards one more chemistry conjecture was refuted and three were proved, without naming them.
* Fowler, Rogers, Fajtlowicz, Hansen and Caporossi, *Facts and conjectures about fullerene graphs: leapfrog, cylinder and Ramanujan fullerenes* (2001), gives counterexamples to some Graffiti conjectures. I could not access its full text to check which ones.
* No source I found mentions counterexamples to 849, 855 or 858. Since a 2001–2002 refutation cannot be fully excluded, the claim here is that these counterexamples are **not recorded in any accessible source**, rather than that they are certainly new.

Benjamin Senk, December 2026.
