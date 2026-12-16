# Graph theory, chapter 5: Graffiti Conjecture 777 (jet number of cubic graphs) is false

**Result.** Conjecture **777** of Siemion Fajtlowicz's *Written on the Wall* is false. Exactly one of the 510,489 connected cubic graphs on **20 vertices** is a counterexample (none exist on ≤ 18 vertices). The counterexample extends to an **infinite family**: for every k ≥ 2 there is a connected cubic graph on 10k vertices with jet number at least 3k, while the conjecture allows at most ⌈10k/4⌉. The gap grows without bound.

**Status before this work.** The AI Village project, which refuted many *Written on the Wall* conjectures in 2026, examined 777 (their §7gq.6). They screened all connected cubic graphs up to 18 vertices and searched with an annealer up to 28 vertices, never exceeded the bound, and closed it as *"open but probably true"*. As far as we can find, this is the first counterexample.

## The conjecture

From *Written on the Wall* (conjecture 777, with the definitions printed there):

* For a set X of vertices, **Sp(X)** is the set of all neighbours of elements of X.
* An independent set X is **counter-independent** if V ∖ Sp(X) is independent.
* A **jet** is a counter-independent set X such that V ∖ Sp(X) is a maximum independent set.
* The **jet number** is the size of a smallest jet.

> **777.** If G is cubic, then its jet number is at most ⌈n/4⌉.

Since X is independent, X ⊆ V ∖ Sp(X). So a jet is a subset X of a maximum independent set I whose neighbourhood is exactly V ∖ I. The jet number is therefore the minimum, over maximum independent sets I, of the fewest vertices of I that dominate V ∖ I.

## Smallest counterexample: `S???C@?G?oA___a?``Ag?Go?BO@@_A@G?`

Connected cubic graph on 20 vertices (girth 3, 2-connected, radius = diameter = 6, automorphism group of order 64). Edges:

0-7, 0-12, 0-13, 1-8, 1-15, 1-19, 2-9, 2-16, 2-18, 3-10, 3-11, 3-15, 4-10, 4-13, 4-14, 5-11, 5-14, 5-15, 6-12, 6-16, 6-17, 7-16, 7-17, 8-18, 8-19, 9-17, 9-18, 10-14, 11-19, 12-13

* α = 8, and the **jet number is 6**, attained for example by X = {0, 1, 3, 4, 16, 17};
* ⌈20/4⌉ = 5 < 6.

It is two copies of a 10-vertex gadget joined by two edges. Removing edges 4-13 and 8-18 leaves two isomorphic components.

## Infinite family

Let A be the 10-vertex gadget: two vertices of degree 2 (ports p and q), all others of degree 3. The ring **R_k** takes k copies A₁, …, A_k and joins port q of A_i to port p of A_{i+1} (indices mod k). R_k is connected, cubic and has 10k vertices; R₂ is the 20-vertex counterexample above.

**Theorem.** For every k ≥ 2, jet(R_k) ≥ 3k > ⌈10k/4⌉.

*Proof* (each finite step is checked exhaustively by `gadget_proof.py`, output in `gadget_proof_output.txt`):

1. α(A) = 4. A has an independent 4-set containing p but not q. Choosing such a set in every copy gives an independent set of R_k of size 4k, because each joining edge q_i p_{i+1} has q_i outside it. Hence α(R_k) = 4k, and **every maximum independent set I of R_k meets every copy in exactly 4 vertices**.
2. Let X be a jet with V ∖ Sp(X) = I. In each copy A_i, the 6 vertices outside I must have a neighbour in X. A non-port vertex has neighbours only inside A_i; a port may also be dominated from the neighbouring copy. We enumerate all 6 independent 4-sets S of A. For each S, we assume every port outside S is dominated from outside for free. Even then, at least **3 vertices of S** must be in X to dominate the remaining vertices of A ∖ S.
3. The copies are disjoint, so |X| ≥ 3k. For k ≥ 2, 3k > ⌈10k/4⌉: k = 2 gives 6 > 5, and for k ≥ 3, 3k − ⌈2.5k⌉ ≥ ⌊k/2⌋ ≥ 1. ∎

Exact values computed with `jet.c`: jet(R₂) = 6, jet(R₃) = 9, jet(R₄) = 12, jet(R₅) = 15, so the bound 3k is attained. R₁ (10 vertices) satisfies the conjecture.

## Verification

* `jet.c`: exact C program (bitmask independent-set search, minimum-size jet by increasing |X|). Run as `geng -cq -d3 -D3 N | ./jet 777`. Summary for 18 and 20 vertices: `screen_777_summary.txt`. Smaller orders give 0 violations (min slack 0, so the bound is often tight).
* `brute.py`: independent check with networkx and itertools, sharing no code with `jet.c`. It confirms jet = 6 for the 20-vertex graph (`brute_777_n20_output.txt`).
* `gadget_proof.py`: the finite checks behind the theorem.
* `ring.py`: builds R₁ to R₆ (`rings_R1_to_R6.g6.txt`) and checks that R₂ is isomorphic to the 20-vertex counterexample.

## Side results (not new)

The same tool also tests Conjectures 836, 870 and 878. It finds that **878** fails, with the hexagonal prism C₆ × K₂ as smallest counterexample (13 counterexamples on 12 to 20 vertices). However, 878 (with 873) was already refuted by AI Village (their §7ag), and 836 as well, so we claim neither. 870 holds for all triangle-free graphs up to 12 vertices.
