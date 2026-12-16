# Conjectures

Computer searches for counterexamples to little-known number-theory conjectures, most of them by
Zhi-Wei Sun and published in the OEIS. Each chapter is one round of searching and has its own
README, source code, logs and validation data.

| Chapter | Conjectures | Result |
|---|---|---|
| [1. Four Sun conjectures with small verification bounds](chapter-01-four-sun-conjectures/) | A387991, A390795, A232174, A185636 | No counterexamples; verified to 10⁸–10¹⁰. Found two errata in OEIS comments. |
| [2. Sparse sums: relatives of recently disproved conjectures](chapter-02-sparse-sums/) | A303401, A303432 (3 parts), A303543, A157237 | No counterexamples; verified to 10¹⁰–4·10¹⁰ (previous bounds 2·10⁶–10⁹); method validated by rediscovering a known counterexample. |
| [3. Growing exception lists and runaway witnesses](chapter-03-growing-exception-lists/) | A352286, A231577, A275471, A308934 (2 parts) | No counterexamples; verified to 10⁶–4·10¹⁰ (previous bounds 10⁴–2·10⁹). A231577 needs witness primes of up to ~6,000 digits, and no covering exists for n ≤ 10⁹. |
| [4. "a(n) = 1 only for these n"](chapter-04-unique-representations/) | A377224, A264025, A264010, A270966, A271026, A274007, A271099 | All seven exact a(n) = 0/1 lists confirmed to 5·10⁹ (previous checks 10²–2·10⁶). Near 10⁹ every n has at least 90 representations, so these lists are safe. |
| [5. A157237 to 10¹²](chapter-05-a157237-to-1e12/) | A157237 (and its disproved twin A157225 as a control) | A157237 holds for every odd N ≤ 10¹². The control independently reproduces the known A157225 counterexamples up to 10¹¹ (Adamczewski; Moshe), with divisor certificates. |
| [6. Squarefree shifts, mined from outside the benchmark](chapter-06-squarefree-shifts/) | A304689, A304945, A304943, A304720/A304721 | All hold to 4·10¹⁰ with exactly Sun's exception lists. Also includes tools that mine all 1,423 Sun conjectures from the OEIS data and a list of 115 slow-growth targets outside the benchmark. |
| [7. Fragile families: **two conjectures disproved**](chapter-07-fragile-families/) | A302982, A302984 (+ A302983, A303601, A303428, A303363, A303233, A351617 family; controls A303338, A303637) | **A302982 is false** (smallest counterexample 558,556,427; 200 below 4·10¹⁰). **A302984 is false** (smallest 4,375,339,279; 9 below 4·10¹⁰). Both confirmed by an independent Python check. The other eight hold. |
| [8. Scanning for the failing shape: **a third conjecture disproved**](chapter-08-shape-scan/) | A262985 (+ A262976 i/ii, A308661 C1/C2, A282426 i–iii, A275675, A275676) | **A262985 is false**: 4,570,188,846 and 17,923,456,860 are not 2^x + φ(y²) + z(z+1)/2 (the only ones ≤ 2·10¹⁰), confirmed by an independent check. The other nine hold. |
| [9. 29 more conjectures: **a fourth disproof, at n = 2500**](chapter-09-cubic-families/) | A231555 (+ A280153 ×17, A211165, A231561 ×4, A233204 ×2, A231555 ×3) | **"Every n > 1 is x + y with x + F(y) prime" (A231555) is false**: n = 2500 fails, proved with explicit divisors and Fermat witnesses. The 28 others hold (A280153 to 10¹⁰, A211165 to 2·10⁸, the rest to 10⁶). |
| [10. Sums of two prime counts: **three more disproofs**](chapter-10-prime-counting-pairs/) | A263020, A263107, A263100 (iii) (+ A263100 (ii), A262980) | **A263020 fails at n = 2,933,100, A263107 at n = 4,451,211, and A263100 (iii) at n = 4,758,912**, all confirmed by an independent re-implementation. Their a(n) = 1 lists are also incomplete (91 and 102 values instead of 28 and 21). A263100 (ii) holds to 10⁹ and A262980 to 10¹¹. |
| [11. Partition numbers as the sparse part](chapter-11-partition-numbers/) | A280472, A280455 (×2), A280386, A229835 (×2), A202650 | All seven hold: four to 4·10¹⁰ (previously 10⁹ or no bound), A229835 (i)/(ii) to 10¹¹ (previously 2·10⁸), A202650 to 10¹⁰ (previously 2·10⁷). |

## Graph theory

> **Note on priority (16 Dec 2026).** The AI Village project refuted many *Written on the Wall* conjectures in Aug–Sep 2026, before us: 768, 770, 842, 848, 849, 850, 855, 858, 862, 876, 886 (and 878). Those results here are **independent rediscoveries** and are marked as such. **New here: WOWII 402 (chapter 1; credited by later work via Formal Conjectures issue #10209), WoW 859 (chapter 2, first counterexample, IPR C140) and WoW 777 (chapter 5, first counterexample and an infinite family).**

| Chapter | Conjectures | Result |
|---|---|---|
| [1. Graffiti.pc Conjecture 402: **disproved**](graph-theory/chapter-01-wowii-402/) | Written on the Wall II 402 (+ 25 other open WOWII conjectures, 4 TxGraffiti conjectures) | **WOWII 402 is false**: γ₂ ≤ 2(isolates(G[A_δ]) + \|{v : \|N(v)∩A_Δ\| = 1}\| + γ_t) fails on 11-vertex graphs (minimum order; 215 examples found), and an infinite family on 4t+5 vertices has γ₂ = t+3 against a bound of 4. The other 25 open WOWII conjectures hold on all connected graphs with ≤ 10 vertices. |
| [2. Graffiti fullerene conjectures: **859 disproved (new)**; seven more rediscovered](graph-theory/chapter-02-graffiti-fullerenes/) | Written on the Wall 842, 848, 849, 850, 855, 858, 859, 862 (+ 841, 843–846, 851–853, 856, 860, 861) | **842, 848, 849, 850, 855, 858, 859 and 862 are false** (850: cubic girth-5 graphs, smallest counterexamples on 18 vertices): smallest counterexamples C28 (tetrahedral), C102, C76, C54, C50, C140 and C84, found among all 1,798,256 fullerenes up to C102 and all IPR isomers up to C140 (α-based conjectures: up to C60, and IPR isomers up to C100). All witnesses are certified with exact eigenvalue counts and an exact independence search. |
| [3. Regular graphs: 770, 876, 886 (independent rediscoveries)](graph-theory/chapter-03-regular-triangle-free/) | Written on the Wall 770, 876, 886 (+ 889, 890, 894) | **770, 876 and 886 are false.** 770 fails for one cubic graph on 18 vertices (α = 6 < 13/2); 886 fails first for two 4-regular triangle-free graphs on 13 vertices; 876 fails for 27 four-regular triangle-free graphs on 15 vertices, as Fajtlowicz himself suspected. |
| [4. Cubic graphs and horizontal edges: 768 (independent rediscovery; first refuted by AI Village, Aug 2026)](graph-theory/chapter-04-cubic-horizontal/) | Written on the Wall 768 (+ 766, 766-even, 767, 773) | **768 is false**: α ≥ avg e(v) − min h(v) fails first on a 16-vertex cubic graph (α = 7 < 29/4), although *Written on the Wall* records that any counterexample needs at least 21 vertices. 1, 5, 37 and 462 counterexamples on 16, 18, 20 and 22 vertices. 766, 767 and 773 hold for all 7.9 million connected cubic graphs up to 22 vertices. |
| [5. Jet number of cubic graphs: **777 disproved (new)**](graph-theory/chapter-05-cubic-jet-number/) | Written on the Wall 777 | **777 is false**: a 20-vertex cubic graph has jet number 6 > ⌈20/4⌉; rings of k ≥ 2 gadgets give jet ≥ 3k > ⌈10k/4⌉ on 10k vertices (proved). AI Village had judged 777 "probably true". |

## How each number-theory search works

1. Pick a conjecture whose published verification bound is small.
2. Reimplement the OEIS definition, reproduce the published terms exactly, and only then search.
3. Search as far as one cloud machine allows, and log every n that has no representation.
4. Record the hardest cases, so later searches know where to look.

A counterexample reported here would be confirmed independently before being claimed.
