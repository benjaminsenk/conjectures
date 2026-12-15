# Graph theory, chapter 2: eight Graffiti conjectures from the fullerene section are false


> **Prior work (found 15 Dec 2026).** The AI Village project (Claude Opus 5 agents, https://gitlab.com/ai-village-agents/village/graffiti-verification) refuted many *Written on the Wall* conjectures in August–September 2026, before this repository. Their logs show refutations of **848 and 858** (and of 851, which we did not treat), so those two are independent rediscoveries. We have not yet been able to check their full list for **842, 849, 850, 855, 859 and 862**; until that is done, none of the results in this chapter should be called new. P. W. Fowler's reply (Dec 2026, not aware of other work on 849, 855, 858) concerns the published literature and predates this check.
**Result.** Five fullerene conjectures from Siemion Fajtlowicz's *Written on the Wall* (the list of conjectures of his program Graffiti; July 2004 version), **848, 849, 855, 858 and 859**, are false.

**Search range:**
* **every fullerene from C20 to C102**: 1,798,256 isomers;
* **every IPR isomer** (no two pentagons adjacent) **from C60 to C140**: 578,806 isomers;
* for the conjectures that need the independence number α or the largest bipartite subgraph: **all fullerenes up to C60** and **all IPR isomers up to C100**.

All isomers were generated with buckygen. The witnesses below were certified independently, with exact arithmetic for all eigenvalue counts.

| conjecture | statement | smallest counterexample found |
|---|---|---|
| **842** | α ≤ e(v*) − 2, where v* maximizes h | **C28**: the tetrahedral C28 (the smallest overall) |
| **862** | IPR isomers: α ≥ 1 + max_v (e(v) − h_even(v)) | **C84** (one IPR isomer; the smallest IPR counterexample) |
| **858** | number of centers ≤ n − 3 + min_v h_odd(v) | **C50** (one isomer; the smallest overall) |
| **855** | number of positive eigenvalues ≥ 2·(max_v h(v) − min_v h(v)) | **C54** (two isomers; the smallest overall) |
| **849** | number of negative eigenvalues ≤ e(v*), where v* maximizes h | **C76** under the strict reading, **C54** under the lenient reading (the smallest overall) |
| **848** | number of negative eigenvalues ≤ mean_v e(v) | **C102** (a single IPR isomer; the smallest overall, since all fullerenes ≤ C100 satisfy it) |
| **859** | min_v h(v) ≤ 2·radius | **C140** (a single IPR isomer; no counterexample among all fullerenes ≤ C102 or IPR isomers ≤ C138) |

Per-size violation counts are in `violation_counts.md`. Those counts use floating-point eigenvalues, and a few graphs per size have eigenvalues within 10⁻⁶ of 0 or −1. The witnesses below, however, are certified exactly.

## Definitions

These follow Fajtlowicz's text. G is a fullerene with n vertices, and λ denotes an eigenvalue of the adjacency matrix.

* An edge is **v-horizontal** if its two endpoints are at the same distance from v (WoW 750).
* **h(v)** is the number of v-horizontal edges.
* **h_odd(v)** is the number of edges whose endpoints are both at odd distance from v. These are exactly the horizontal edges on odd levels.
* **e(v)** is the number of vertices at even distance from v, counting v itself.
* A **center** is a vertex of minimum eccentricity.

## The counterexamples

**842.** *"Let v be a vertex maximizing the number of v-horizontal edges, and let e be the number of vertices at even distance from v. If G is a fullerene then the independence number of G is at most e − 2."*
* The **tetrahedral C28** fails it: α = 12, its 12 vertices maximizing h (h = 11) all have e(v) = 13, and 12 > 13 − 2 = 11.
* There are 16 counterexamples up to C60 under the strict reading (it fails for every maximizer), and 25 under the lenient one.
* 842 holds for every IPR isomer up to C100.

**862.** *"The independence number of an IP isomer is at least 1 + max (e(v) − h(v)), where e(v) is the number of vertices at even distance from v, and h(v) the number of horizontal edges at even distance from v."*
* Fajtlowicz notes that the inequality without the "1 +" is a theorem. So 862 asserts that this bound is never attained by an IPR fullerene.
* It is attained by one IPR isomer of **C84**, with α = 36 = max(e − h_even), and also at C92 (1), C94 (2), C96 (2) and C100 (3).

**858.** *"The number of centers of a fullerene is not more than n − 3 + h"*, where h is the minimum over v of h_odd(v). Fajtlowicz was "surprised that Graffiti made such a weak conjecture".
* A self-centred **C50** isomer has all **50** vertices as centers.
* Some vertex has h_odd = 2, so the bound is 50 − 3 + 2 = **49**.

**855.** *"The number of positive eigenvalues of a fullerene is ≥ 2(maximum of horizontal edges − minimum of horizontal edges)."*
* Two **C54** isomers fail it: 28 < 2·(22 − 7) = 30, and 29 < 2·(22 − 6) = 32.
* So do two C60 isomers.
* Counterexamples become more frequent and the gap grows with n, up to 23 at C98.

**849.** *"Let v be a vertex maximizing the number of horizontal edges. … the number of negative eigenvalues of G is not more than the number of vertices at even distance from v."*
* **Strict reading** (it fails for every maximizer): a **C76** isomer with a unique maximizer has e(v) = 36 but **37** negative eigenvalues.
* **Lenient reading** (it fails for some maximizer): the smallest counterexample is a **C54** isomer.
* Hundreds of further counterexamples appear among IPR isomers up to C140.

**848.** *"The number of negative eigenvalues of a fullerene is not more than mean e(v)."*
* Exactly one of the 341,658 isomers of **C102** fails it. It is an IPR isomer with **51** negative eigenvalues, while the mean of e(v) is **866/17 ≈ 50.94**.
* Every fullerene up to C100 satisfies 848, so this is the smallest counterexample.
* Further IPR counterexamples occur at C120 (four isomers), C126, C132 and C138.

**859.** *"If G is a fullerene then the minimum of horizontal edges is not more than 2 × radius."*
* An IPR isomer of **C140** has radius **13**, but every vertex has at least **27** horizontal edges, more than 2·13 = 26.
* Larger non-IPR fullerenes (C104–C140) were not searched, so a smaller counterexample may exist there.

All witnesses (graph6, with their index in buckygen's output order) are in `counterexamples.txt`.

## Conjecture 850 (cubic graphs of girth 5)

*"Let w(v) be the number of vertices at odd distance from v, and let m be the minimum of w. If G is a cubic graph of girth 5 then the number of negative eigenvalues of G is not more than 1 + m."*

This conjecture sits in the same section of *Written on the Wall* as the fullerene conjectures, and it is **false**.

* All connected cubic graphs of girth ≥ 5 were generated with nauty (`geng -c -d3 -D3 -tf n`). The counts 1, 2, 9, 49, 455, 5,783 and 90,938 for n = 10, …, 22 match the known values.
* The smallest counterexamples are **two graphs on 18 vertices**, both of girth exactly 5: `Q???C@?K@O@aw?OoBG?h?@aAA_?` and `Q???C@?K@O@ag_p?AD?J?E_@B??`.
* Each has **9** negative eigenvalues (exact inertia (9, 9, 0)), while min w = 7, so the bound is 8.
* There are 547 counterexamples on 20 vertices and 31,442 on 22.
* No source I found mentions a counterexample.

Files: `screen_850.py` (screen) and `certify_850.py` (exact certification, output in `certify_850_output.txt`).

## A note on Conjecture 105 (trees)

*"If G is a tree then the range of the degree sequence ≤ the range of transmission of distance."*

Aouchiche, Caporossi and Hansen (*Variable Neighborhood Search for Extremal Graphs 8: Variations on Graffiti 105*, Les Cahiers du GERAD G-2001-29) proved it for trees, with equality only for stars. That characterization corresponds to reading "range" as max − min.

If "range" is instead read as the number of distinct values (the glossary of Brewster, Dinneen and Faber uses this for some invariants), it fails:
* The 16-vertex tree `:O`EShQ`]{LY`vn` has 5 distinct degrees (1, 2, 3, 4, 5) but only 4 distinct transmissions (30, 34, 40, 54).
* There is a second counterexample on 19 vertices.
* All trees up to 19 vertices were checked (`screen_trees_105_578.py`).

Since the conjecture is proved under its standard reading, this is **not** claimed as a disproof. In the same run, Conjecture 578 (for trees, radius ≤ number of distinct positive eigenvalues) holds for all trees up to 19 vertices.

## Verification

| file | purpose |
|---|---|
| `fscreen.c` | Fast screen in C. Reads buckygen's planar code and computes the eigenvalues (Householder tridiagonalization + QL). The complement's smallest eigenvalue is computed as −1 − λ₂, valid for regular graphs. Also computes BFS distances, h, h_odd, e, eccentricities and spheres. Evaluates conjectures 841, 846, 848, 849, 851, 852, 853, 855, 856, 858, 859 and 861. About 0.7 ms per C82 isomer. |
| `screen_fullerenes.py` | The original numpy screen (used for C20–C82). It agrees with `fscreen.c` on every size compared. |
| `certify.py` | Independent check using networkx only. It verifies the fullerene property (connected, cubic, planar, 12 pentagons, the other faces hexagons) and computes the **exact inertia** of the adjacency matrix by symmetric Gaussian elimination over ℚ (Sylvester's law of inertia), so the eigenvalue counts involve no rounding. Output: `certify_output.txt`. |
| `violation_counts.md` | Violation counts per size: all fullerenes C20–C102 and IPR isomers C60–C140. |
| `alpha_screen.py`, `screen_planar.py` | Screen for 842, 844, 845, 860 and 862. It computes α and the largest induced bipartite subgraph exactly with the CBC integer-programming solver, with face constraints taken from buckygen's embedding. Both were checked against brute force on all fullerenes up to C30. |
| `mis.c` | Independent exact maximum-independent-set search (branch and bound, upper bound |R| − greedy matching). It confirms the solver's α on every 862 witness. `certify.py` contains a Python version of the same search, checked against brute force on 200 random graphs. |
| `dump_graph6.py` | Extracts graphs by index from buckygen output. |

**The generator.** buckygen (Brinkmann, Goedgebeur, McKay) was compiled from the public mirror github.com/evanberkowitz/buckygen. Its counts reproduce the known isomer numbers exactly:
* all isomers: C60 = 1,812, C80 = 31,924, C100 = 285,914, C102 = 341,658;
* IPR isomers: C60 = 1, C80 = 7, C100 = 450, C120 = 10,774, C140 = 121,354.

```
gcc -O3 -o fscreen fscreen.c -lm
buckygen -dq 102d | ./fscreen 102          # all isomers of C102
buckygen -dqI 140d | ./fscreen 140 ipr     # IPR isomers of C140
python3 certify.py
```

## The other fullerene conjectures

* **843** (α ≥ n/2 − 8) is false, but this already follows from Faria, Klein and Stehlík (SIAM J. Discrete Math. 26 (2012)): α ≥ n/2 − √(3n/5), with equality exactly for the icosahedral fullerenes on 60k² vertices. At n = 240 that gives α = 108 < 112. It is not claimed here.
* **844** (α ≥ number of eigenvalues ≥ −1) fails for every fullerene from C28 on, often by 7–9. That cannot be what Graffiti meant, so the printed statement is presumably garbled; it is not claimed here.
* **845** and **860** (sum of positive eigenvalues ≤ 1 + b, and ≤ −1 + b for IPR isomers, where b is the order of a largest induced bipartite subgraph) hold for all fullerenes up to C60 and all IPR isomers up to C100. The smallest slack is 0.42, for 860 at C60.

* **841, 846, 851, 852, 853, 856** hold for all fullerenes up to C102 and all IPR isomers up to C140. For 851, "maximum sphere" is read as the sphere of radius ecc(v); read instead as the largest sphere around v, it fails already at C30, so that reading is surely not the intended one.
* **841** was already refuted by P. W. Fowler with a 628-vertex fullerene.
* **861.** *"The sum of positive eigenvalues of an IP isomer is at least 3n/4 + 1.6"* fails, as printed, for **C60 itself**: its sum of positive eigenvalues is half of its π-energy, 93.1616…/2 = 46.5808 < 46.6. Every other IPR isomer up to C140 clears the bound by at least 0.31. Graffiti's sample certainly contained C60, so the printed constant 1.6 is very probably a rounding of a slightly smaller number. This is recorded as an observation rather than a disproof.

## Novelty

* Fajtlowicz, *On the representation and characterization of fullerene C60* (dated 12.12.2002), writes that of about twenty fullerene conjectures in *Written on the Wall* only one, 841, had been settled, by Fowler's counterexample. A footnote adds that afterwards one more chemistry conjecture was refuted and three were proved, without naming them.
* Fowler, Rogers, Fajtlowicz, Hansen and Caporossi, *Facts and conjectures about fullerene graphs: leapfrog, cylinder and Ramanujan fullerenes* (2001), gives counterexamples to some Graffiti conjectures. I could not access its full text.
* No accessible source mentions counterexamples to 842, 848, 849, 855, 858, 859 or 862. The claim is therefore that these counterexamples are **not recorded in any accessible source**, rather than that they are certainly new. I have asked P. W. Fowler about 849, 855 and 858.

Benjamin Senk, December 2026.
