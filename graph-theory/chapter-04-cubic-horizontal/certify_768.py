"""Independent certificate for counterexamples to Written on the Wall Conjecture 768.

768: Let e(v) be the number of vertices at even distance from v (v itself included,
     distance 0 is even) and h(v) the number of v-horizontal edges (edges xy with
     d(v,x) = d(v,y)). If G is cubic, then alpha(G) >= average of e(v) - min h(v).

Uses networkx for distances and plain brute force over all vertex subsets for alpha.
Exact rational arithmetic throughout. Usage: python3 certify_768.py < file.g6
"""
import sys
from fractions import Fraction
import networkx as nx

def alpha_brute(G):
    n = G.number_of_nodes()
    nb = [sum(1 << u for u in G[v]) for v in range(n)]
    best, witness = 0, 0
    # grow independent sets recursively (exhaustive, no pruning by bounds)
    def rec(i, chosen, forbidden, size):
        nonlocal best, witness
        if size + (n - i) <= best:
            return
        if i == n:
            best, witness = size, chosen
            return
        if not (forbidden >> i) & 1:
            rec(i + 1, chosen | (1 << i), forbidden | nb[i], size + 1)
        rec(i + 1, chosen, forbidden, size)
    rec(0, 0, 0, 0)
    return best, [v for v in range(n) if witness >> v & 1]

for line in sys.stdin:
    g = line.strip()
    if not g:
        continue
    G = nx.from_graph6_bytes(g.encode())
    n = G.number_of_nodes()
    assert nx.is_connected(G) and all(d == 3 for _, d in G.degree()), "not connected cubic"
    D = dict(nx.all_pairs_shortest_path_length(G))
    e = {v: sum(1 for x in G if D[v][x] % 2 == 0) for v in G}
    h = {v: sum(1 for a, b in G.edges() if D[v][a] == D[v][b]) for v in G}
    a, S = alpha_brute(G)
    assert all(not G.has_edge(x, y) for x in S for y in S), "witness not independent"
    bound = Fraction(sum(e.values()), n) - min(h.values())
    status = "COUNTEREXAMPLE" if a < bound else "satisfies 768"
    print(f"{g}  n={n}  alpha={a} (independent set {S})  avg e={Fraction(sum(e.values()), n)}  "
          f"min h={min(h.values())}  bound={bound}  -> {status}")
