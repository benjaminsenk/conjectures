"""Local argument that the ring R_k of k gadgets (10k vertices, cubic) has jet number >= 3k
   and alpha = 4k, so it violates Written on the Wall 777 (jet <= ceil(n/4)) for all k >= 2.

Gadget A: 10 vertices, ports p (degree 2) and q (degree 2); R_k joins q of gadget i to p of gadget i+1.
(1) alpha(A) = 4, so alpha(R_k) <= 4k; an explicit independent set with 4 vertices per gadget and
    no two adjacent across port edges gives alpha(R_k) = 4k. Hence every maximum independent set I of
    R_k meets every gadget in exactly 4 vertices.
(2) A jet X is a subset of a maximum independent set I with Sp(X) = V \\ I. Inside a gadget, the 6
    vertices outside I must be dominated by X. Only the ports can receive domination from outside.
    We enumerate every independent 4-set S of A, and compute the minimum number of vertices of X that
    must lie in S, even when the outside helps as much as possible (every port outside S is assumed to be
    dominated from the neighbouring gadget for free). If this minimum is >= 3 for every S, then |X| >= 3k.
"""
import itertools, networkx as nx
base = nx.from_graph6_bytes(b'S???C@?G?oA___a?``Ag?Go?BO@@_A@G?')
Vs = [0, 2, 6, 7, 9, 12, 13, 16, 17, 18]
A = base.subgraph(Vs).copy(); A.remove_edges_from([(4, 13), (8, 18)])
p, q = 13, 18
assert sorted(d for _, d in A.degree()) == [2, 2] + [3] * 8 and A.degree(p) == 2 and A.degree(q) == 2
ind = lambda S: all(not A.has_edge(a, b) for a, b in itertools.combinations(S, 2))
alphaA = max(k for k in range(11) if any(ind(S) for S in itertools.combinations(Vs, k)))
print("alpha(gadget) =", alphaA)
fours = [S for S in itertools.combinations(Vs, 4) if ind(S)]
print("independent 4-sets in the gadget:", len(fours))
worst = 99
for S in fours:
    need = [v for v in Vs if v not in S and v not in (p, q)]   # ports outside S: assume free outside help
    best = min(k for k in range(5) for Y in itertools.combinations(S, k)
               if all(any(A.has_edge(y, v) for y in Y) for v in need))
    worst = min(worst, best)
print("minimum number of jet vertices forced inside one gadget (with maximal outside help):", worst)
# (1) explicit alpha = 4k: a 4-set S avoiding both ports works for every k (port edges join ports only).
noports = [S for S in fours if p not in S and q not in S]
print("independent 4-sets avoiding both ports:", len(noports), "e.g.", noports[:1])
pin = [S for S in fours if p in S and q not in S]
print("independent 4-sets containing p but not q:", pin)
# Choosing such a set in every gadget gives an independent set of R_k of size 4k (each port edge q_i p_{i+1}
# has q_i outside the set), so alpha(R_k) = 4k for every k >= 1, and every maximum independent set has
# exactly 4 vertices in each gadget. With (2): jet(R_k) >= 3k > ceil(10k/4) for every k >= 2.
assert pin and worst >= 3
print("PROVED: jet(R_k) >= 3k > ceil(10k/4) for all k >= 2.")
