"""Certify counterexamples to Written on the Wall Conjecture 850:
'Let w(v) be the number of vertices at odd distance from v, and m the minimum of w.
 If G is a cubic graph of girth 5 then the number of negative eigenvalues of G
 is not more than 1 + m.'
Eigenvalue signs are computed exactly (Sylvester inertia over Q, from certify.py)."""
import networkx as nx
from certify import inertia
W = ['Q???C@?K@O@aw?OoBG?h?@aAA_?', 'Q???C@?K@O@ag_p?AD?J?E_@B??']
ok = True
for g in W:
    G = nx.from_graph6_bytes(g.encode())
    assert nx.is_connected(G) and all(d == 3 for _, d in G.degree())
    girth = min(len(c) for c in nx.minimum_cycle_basis(G))
    pos, neg, zero = inertia(G)
    D = dict(nx.all_pairs_shortest_path_length(G))
    m = min(sum(1 for x in G if D[v][x] % 2 == 1) for v in G)
    bad = girth == 5 and neg > 1 + m
    ok &= bad
    print(f"{g}: n={G.number_of_nodes()} cubic, girth {girth}, inertia (+,-,0) = ({pos},{neg},{zero}), "
          f"min w = {m}: {neg} negative eigenvalues > 1 + {m} -> {'COUNTEREXAMPLE' if bad else 'no'}")
print("ALL CERTIFIED" if ok else "CHECK FAILED")
