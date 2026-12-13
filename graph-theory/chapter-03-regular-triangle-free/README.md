# Graph theory, chapter 3: two Graffiti conjectures on regular triangle-free graphs are false

**Result.** Conjectures **876** and **886** of Siemion Fajtlowicz's *Written on the Wall* (July 2004 version) are false. Both concern regular triangle-free graphs.

Fajtlowicz proved 876 for cubic graphs and wrote that he thought it "should be false for d = 4". This confirms his guess.

## Definitions

These follow Fajtlowicz's text. G is a connected graph.

* A pair of vertices at distance exactly 2 is **red**. The **red graph** joins every red pair.
* A **red independent set** contains no two vertices at distance 2, and the **red independence number** is the size of a largest one.
* An edge xy is **v-horizontal** if d(v, x) = d(v, y).
* ω(v) = (number of vertices at odd distance from v) − (number of v-horizontal edges at odd distance from v).

## Conjecture 886

> *"If G is a regular triangle-free graph then the red independence number is ≥ radius, or G is bipartite and in this case the red independence is at least half of the radius."*

Graffiti's original form was "red independence ≥ radius / number of components of the red graph". All counterexamples below also violate that form, because their red graph is connected.

**Smallest counterexamples: two 4-regular triangle-free graphs on 13 vertices**
* `L?AAFboy?{BoJ_`
* `L?AAFbgu@kDoF_`

Both are non-bipartite with radius 3, but no 3 vertices are pairwise at distances ≠ 2: their red independence number is 2.

| order | degree | regular triangle-free graphs | counterexamples |
|---|---|---|---|
| ≤ 12 | any | all | 0 |
| 13 | 4 | 31 | **2** |
| 14 | 4 | 220 | 10 |
| 15 | 4 | 1,606 | 16 |
| 16 | 5 | 388 | 6 |

All 34 are listed in `counterexamples_886.txt`.

## Conjecture 876

> *"Let G be d-regular, triangle-free connected graph and let ω(v) be the number of vertices at odd distance from v − the number of horizontal v-edges at odd distance from v. Then d ≤ minimum of ω(v). This conjecture is almost certainly false for large d, but it is true … for cubic graphs. I think that the conjecture should be false for d = 4."*

**Smallest counterexamples: 27 four-regular triangle-free graphs on 15 vertices.**
* For example, in `N???E?xMV_Eob_R_Wo?` vertex 3 has 9 vertices at odd distance and 6 horizontal edges at odd distance, so ω(3) = 3 < 4.
* Every regular triangle-free graph on at most 14 vertices satisfies 876.
* No counterexample exists among the 388 five-regular triangle-free graphs on 16 vertices.

All 27 are listed in `counterexamples_876.txt`.

## Search range

Generated with nauty (`geng -c -t -d<d> -D<d> <n>`):
* every connected regular triangle-free graph on at most **14** vertices, of every degree;
* all 4-regular ones on 15 vertices;
* all 5-regular ones on 16 vertices;
* all 6-regular ones on at most 14 vertices.

The 4-regular graphs on 16 vertices (16,828 of them) were not finished.

## Other conjectures in the same section

* **889** (a blue clique, i.e. a set of vertices pairwise at distance ≥ 3, has at least w/4 vertices, where w is the largest number of vertices at odd distance from one vertex). Read with the bound w/4 rounded up, this fails for K₅,₅ and K₇,₇ (blue clique number 1, w/4 = 5/4, 7/4). Read with the bound rounded down, or as a real-number inequality on whole cliques, the question is only one of rounding in trivial complete bipartite graphs. It is **not** claimed here.
* **890** (blue clique number ≥ residue of the square of G) and **894** (for cubic triangle-free graphs, the largest set of vertices pairwise at distance ≤ 2 has at most 2·girth vertices) hold throughout the range above (894 for cubic graphs up to 16 vertices).
* **882** was proved by Fajtlowicz. **880** and **881** were disproved earlier, as recorded in *Written on the Wall*.
* 863, 864, 868, 877, 891 and 893 use invariants ("counter-independence", "span", "spanning set") that the text does not define clearly enough to test.

## Verification

| file | purpose |
|---|---|
| `screen_rtf.py` | The screen. Red and blue cliques and independent sets come from an exact independence-number search (from chapter 2). |
| `certify.py` | Independent check of all 34 + 27 counterexamples. It confirms that each graph is connected, regular and triangle-free, computes the red independence number by plain exhaustive search over vertex subsets, and computes ω(v) directly from breadth-first distances. Output: `certify_output.txt`. |

A web search on 13 Dec 2026 found no earlier counterexample to 876 or 886.

Benjamin Senk, December 2026.
