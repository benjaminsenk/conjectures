# Graph theory, chapter 3: three Graffiti conjectures on regular graphs are false


> **Prior work (found 15 Dec 2026).** The AI Village project (Claude Opus 5 agents, https://gitlab.com/ai-village-agents/village/graffiti-verification) refuted many *Written on the Wall* conjectures in August–September 2026, before this repository. Their log lists **WOW 876 as their disproof #56 (August 2026)**, so our 876 result is an independent rediscovery. We have not yet been able to check their full list for **770 and 886**; until that is done, those two should not be called new.
**Result.** Conjectures **770**, **876** and **886** of Siemion Fajtlowicz's *Written on the Wall* (July 2004 version) are false. 876 and 886 concern regular triangle-free graphs; 770 concerns cubic graphs.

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
| 16 | 4 | 16,828 | 27 |
| 16 | 5 | 388 | 6 |

The 34 on at most 15 vertices and the 5-regular ones on 16 vertices are listed in `counterexamples_886.txt`; the 27 four-regular ones on 16 vertices are in `counterexamples_886_4reg16.txt`.

## Conjecture 876

> *"Let G be d-regular, triangle-free connected graph and let ω(v) be the number of vertices at odd distance from v − the number of horizontal v-edges at odd distance from v. Then d ≤ minimum of ω(v). This conjecture is almost certainly false for large d, but it is true … for cubic graphs. I think that the conjecture should be false for d = 4."*

**Smallest counterexamples: 27 four-regular triangle-free graphs on 15 vertices.**
* For example, in `N???E?xMV_Eob_R_Wo?` vertex 3 has 9 vertices at odd distance and 6 horizontal edges at odd distance, so ω(3) = 3 < 4.
* Every regular triangle-free graph on at most 14 vertices satisfies 876.
* No counterexample exists among the 388 five-regular triangle-free graphs on 16 vertices.
* Among the 16,828 four-regular triangle-free graphs on 16 vertices, 795 are counterexamples (worst case ω(v) = 1 < 4).

All 27 are listed in `counterexamples_876.txt`.

## Conjecture 770 (cubic graphs)

> *"Let m = max e(v), where e(v) is the number of vertices at even distance from v. If G is cubic then the independence number of G is ≥ (1 + m)/2."*

The neighbouring Conjecture 769 (α ≤ m) was refuted by Caporossi, Hansen and Pujol with an 18-vertex graph, as recorded in *Written on the Wall*. 770 had no recorded status.

**It is false.** Exactly one of the 41,301 connected cubic graphs on 18 vertices violates it, and every connected cubic graph on at most 16 vertices satisfies it. In the counterexample `Q??CA?__a_@_a_BCA_`_OOW?`_?`:
* α = 6, computed by brute force over all 2¹⁸ vertex subsets;
* m = 12, so the bound is 13/2.

The graph satisfies 769 (6 ≤ 12), so it is not the Caporossi–Hansen–Pujol example. Its edges are 0-6, 0-9, 0-12, 1-7, 1-10, 1-16, 2-8, 2-15, 2-17, 3-10, 3-14, 3-15, 4-11, 4-12, 4-13, 5-11, 5-13, 5-14, 6-9, 6-12, 7-16, 7-17, 8-16, 8-17, 9-13, 10-15, 11-14. Files: `screen_770.py` and `certify_770.py` (output in `certify_770_output.txt`).

Conjecture **775** depends on an initial chip placement for the chip-firing game that the text does not specify, so it was not tested.

## Search range

Generated with nauty (`geng -c -t -d<d> -D<d> <n>`):
* every connected regular triangle-free graph on at most **14** vertices, of every degree;
* all 4-regular ones on 15 vertices;
* all 5-regular ones on 16 vertices;
* all 4-regular ones on 16 vertices (16,828, completed 14 Dec 2026);
* all 6-regular ones on at most 14 vertices.

## Other conjectures in the same section

* **889** (a blue clique, i.e. a set of vertices pairwise at distance ≥ 3, has at least w/4 vertices, where w is the largest number of vertices at odd distance from one vertex). Read with the bound w/4 rounded up, this fails for K₅,₅ and K₇,₇ (blue clique number 1, w/4 = 5/4, 7/4). Read with the bound rounded down, or as a real-number inequality on whole cliques, the question is only one of rounding in trivial complete bipartite graphs. It is **not** claimed here.
* **890** (blue clique number ≥ residue of the square of G) and **894** (for cubic triangle-free graphs, the largest set of vertices pairwise at distance ≤ 2 has at most 2·girth vertices) hold throughout the range above, including all 4-regular graphs on 16 vertices for 890 (894 for cubic graphs up to 16 vertices).
* **882** was proved by Fajtlowicz. **880** and **881** were disproved earlier, as recorded in *Written on the Wall*.
* 863, 864, 868, 877, 891 and 893 use invariants ("counter-independence", "span", "spanning set") that the text does not define clearly enough to test.

## Verification

| file | purpose |
|---|---|
| `screen_rtf.py` | The screen. Red and blue cliques and independent sets come from an exact independence-number search (from chapter 2). |
| `certify.py` | Independent check of all 34 + 27 counterexamples. It confirms that each graph is connected, regular and triangle-free, computes the red independence number by plain exhaustive search over vertex subsets, and computes ω(v) directly from breadth-first distances. Output: `certify_output.txt`. |

A web search on 13 Dec 2026 found no earlier counterexample to 770, 876 or 886.

Benjamin Senk, December 2026.
