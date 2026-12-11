# Graph theory, chapter 1: Graffiti.pc Conjecture 402 is false

**Result.** Conjecture 402 of *Written on the Wall II* (DeLaViña's list of Graffiti.pc conjectures, January 2010), which is still listed as open, is **false**. The smallest counterexamples have **11 vertices**, and an explicit infinite family shows the gap between the two sides is **unbounded**.

## The conjecture

For a connected graph G on n > 2 vertices,

  γ₂(G) ≤ 2 · ( isolates(G[A_δ]) + |{ v : |N(v) ∩ A_Δ| = 1 }| + γ_t(G) ),

where

* γ₂ is the 2-domination number: the minimum size of a set D such that every vertex outside D has at least two neighbours in D;
* γ_t is the total domination number;
* A_δ and A_Δ are the sets of vertices of minimum and maximum degree;
* isolates(G[A_δ]) is the number of minimum-degree vertices with no minimum-degree neighbour.

Sources:
* E. DeLaViña, *Written on the Wall II*, Conjecture 402 (Jan. 2010). The entry carries no comment or counterexample.
* The Lean formalization `FormalConjectures/WrittenOnTheWallII/GraphConjecture402.lean` in [google-deepmind/formal-conjectures](https://github.com/google-deepmind/formal-conjectures), tagged `category research open` as of 11 Dec 2026.

The definitions used here are exactly those of the Lean file.

## Smallest counterexample (11 vertices, 20 edges)

graph6: `J`??HR_Fw~?`

Edges: 0-1, 0-8, 1-8, 2-3, 2-7, 2-8, 3-9, 3-10, 4-7, 4-9, 4-10, 5-6, 5-9, 5-10, 6-9, 6-10, 7-9, 7-10, 8-9, 8-10.

| quantity | value |
|---|---|
| degrees | 0,1: 2 · 2–6: 3 · 7: 4 · 8: 5 · 9,10: 6 |
| A_δ = {0, 1}, which are adjacent | isolates(G[A_δ]) = 0 |
| A_Δ = {9, 10}, twins with N(9) = N(10) = {3,…,8} | every vertex has 0 or 2 neighbours in A_Δ, so the count is 0 |
| γ_t | 2 (D = {8, 9}) |
| **right-hand side** | 2·(0 + 0 + 2) = **4** |
| **γ₂** | **5** |

* An exhaustive check of **all connected graphs on at most 10 vertices** (11,716,571 graphs on 10 vertices) finds no counterexample, so 11 is the minimum order.
* A randomized search found **215 non-isomorphic 11-vertex counterexamples**, listed in `counterexamples_n11.g6` (canonical graph6 from nauty `labelg`, sorted by edge count). The list is not claimed to be complete.

## Infinite family: the gap is unbounded

For t ≥ 1 let G_t have 4t + 5 vertices:

* two hubs a and b, both adjacent to every vertex of S = {s, x₀, …, x_{2t+1}} (|S| = 2t + 3);
* the x's form a perfect matching x₀x₁, x₂x₃, …;
* s is also adjacent to r₀, …, r_{2t−1}, and the r's form a perfect matching r₀r₁, r₂r₃, ….

**Claim.** γ_t(G_t) = 2, the right-hand side equals 4, and γ₂(G_t) = t + 3. Hence G_t is a counterexample for every t ≥ 2, and γ₂ − RHS = t − 1 → ∞.

*Proof.*

* **Degrees.** deg a = deg b = 2t + 3, deg s = 2t + 2, deg x = 3 and deg r = 2. So A_Δ = {a, b} and A_δ = {r₀, …, r_{2t−1}} (for t ≥ 1).
* **Isolates term.** Each r is adjacent to its partner, which is also in A_δ, so isolates(G[A_δ]) = 0.
* **Maximum-degree term.** A vertex is adjacent to a exactly when it lies in S, which is exactly when it is adjacent to b. So no vertex has exactly one neighbour in A_Δ, and the term is 0.
* **Total domination.** {a, s} is a total dominating set: a covers S, and s covers a, b and all r's. So γ_t = 2 and the RHS is 4.
* **Upper bound on γ₂.** D = {a, b, s} ∪ {r₀, r₂, …, r_{2t−2}} is 2-dominating:
  * each x has a and b in D;
  * each odd r has s and its partner in D.

  This gives γ₂ ≤ t + 3.
* **Lower bound on γ₂.** Let D be 2-dominating. A vertex r has only the neighbours s and its partner r′.
  * If s ∉ D, then every r must be in D, giving 2t vertices. Moreover a ∉ D would force at least two vertices of S into D, and the same holds for b. Either way D contains at least two further vertices, so |D| ≥ 2t + 2 ≥ t + 3.
  * If s ∈ D, every pair {r, r′} must meet D, contributing t vertices.
    * If a, b ∈ D, then |D| ≥ t + 3.
    * If exactly one hub, say a, is missing, then each x ∉ D has only b and its partner available. So every x-pair meets D, adding t + 1 vertices, and |D| ≥ 2t + 3.
    * If both hubs are missing, every x must be in D, adding 2t + 2 vertices.

  In all cases |D| ≥ t + 3. ∎

The 11-vertex example above has the same shape: hubs 9 and 10, s = 8, one r-pair {0, 1}, and a slightly different arrangement of S.

## Computational verification

| file | purpose |
|---|---|
| `screen_wowii.c` | Exhaustive screen of 25 open WOWII conjectures, plus simulated-annealing search (`-DSEARCH`). Invariants are computed by subset DP: γ₂, γ_t, γ_c (giving L_s = n − γ_c), i, α of every induced subgraph, matching number of every induced subgraph, largest induced tree/forest/bipartite subgraph/path, κ, Hamiltonian path, path cover number, distances, Szekeres–Wilf number of the complement. |
| `validate_invariants.py` | Checks all 15 invariants of the C code against networkx brute force on all 995 connected graphs with ≤ 7 vertices: 0 mismatches. |
| `certify_402.py` | Independent pure-Python brute force (networkx only). Certifies all 215 eleven-vertex counterexamples and the family members G_2 and G_3. Output in `certify_output.txt`. |
| `check_356_trees.py` | WOWII 356 (trees), checked on all trees up to 18 vertices: holds. |

Reproduce:

```
gcc -O3 -march=native -o wowc screen_wowii.c -lm               # exhaustive screen
geng -cq 10 | ./wowc                                            # nauty geng
gcc -O3 -march=native -DSEARCH -o wows screen_wowii.c -lm      # annealing search
./wows 402 11 11 3000 7                                         # conj, nmin, nmax, steps, seed
python3 certify_402.py 3
```

## Other conjectures screened (no counterexample found)

All 25 other WOWII conjectures that formal-conjectures tags as open, as of 11 Dec 2026, hold on **every connected graph with at most 10 vertices**: 40, 84, 111, 133, 137, 157, 169, 177, 180, 183, 189, 190, 199, 298, 384b, 389a, 392e, 392f, 394, 395a, 399c, 418b, 434d and 434e. Conjecture 356 holds on all trees with at most 18 vertices. Short annealing runs on 11–15 vertices also found nothing for these.

The four open TxGraffiti conjectures of Davila–Brimkov–Pepper (arXiv:2507.17780) were also checked. Two of them, μ* ≤ H and Z ≤ α+1, had already been refuted by others in 2026. The other two hold on all connected graphs with at most 10 vertices, all cubic graphs with at most 16 vertices and all 4-regular graphs with at most 12 vertices. The one exception is K₂, which violates Conjecture 1 as literally stated (α = 1 < (a + R)/Δ = 2).

Benjamin Senk, December 2026.
