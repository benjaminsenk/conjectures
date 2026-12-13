"""Certify the counterexample to Written on the Wall 770:
'Let m = max e(v), where e(v) is the number of vertices at even distance from v.
 If G is cubic then the independence number of G is >= (1 + m)/2.'
alpha is computed by exhaustive search over all 2^18 vertex subsets. Requires networkx."""
import itertools, networkx as nx
g = 'Q??CA?__a_@_a_BCA_`_OOW?`_?'
G = nx.from_graph6_bytes(g.encode()); n = G.number_of_nodes()
assert nx.is_connected(G) and all(d == 3 for _, d in G.degree())
D = dict(nx.all_pairs_shortest_path_length(G))
m = max(sum(1 for x in G if D[v][x] % 2 == 0) for v in G)
V = list(G); alpha = 0
for mask in range(1 << n):
    k = bin(mask).count('1')
    if k > alpha:
        S = [V[i] for i in range(n) if mask >> i & 1]
        if not any(G.has_edge(a, b) for a, b in itertools.combinations(S, 2)): alpha = k
print(f"{g}: connected cubic, n = {n}, alpha = {alpha}, m = {m}, (1 + m)/2 = {(1 + m) / 2} -> "
      f"{'COUNTEREXAMPLE' if alpha < (1 + m) / 2 else 'not a counterexample'}")
