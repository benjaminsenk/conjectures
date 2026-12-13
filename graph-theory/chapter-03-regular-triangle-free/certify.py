"""Independent certification of counterexamples to Written on the Wall 876 and 886.
886: 'If G is a regular triangle-free graph then the red independence number is >= radius,
      or G is bipartite and the red independence is at least half of the radius.'
      (red graph: pairs at distance exactly 2; red independent set: no two vertices at distance 2)
876: 'Let G be d-regular, triangle-free, connected, and let omega(v) be the number of vertices at
      odd distance from v minus the number of horizontal v-edges at odd distance from v.
      Then d <= min omega(v).'   (horizontal v-edge: both ends at the same distance from v)
The red independence number is computed by plain exhaustive search over vertex subsets.
Requires networkx. Usage: python3 certify.py"""
import itertools, networkx as nx

def check_basic(G, d):
    assert nx.is_connected(G), "not connected"
    assert all(x == d for _, x in G.degree()), "not regular"
    assert sum(nx.triangles(G).values()) == 0, "has a triangle"

def red_independence(G, D):
    V = list(G); best = 1
    for k in range(2, len(V) + 1):
        if not any(all(D[x][y] != 2 for x, y in itertools.combinations(S, 2))
                   for S in itertools.combinations(V, k)):
            break
        best = k
    return best

ok = True
for line in open("counterexamples_886.txt"):
    if line.startswith("#"): continue
    n, d, g = line.split(); G = nx.from_graph6_bytes(g.encode()); check_basic(G, int(d))
    D = dict(nx.all_pairs_shortest_path_length(G))
    r, rad, bip = red_independence(G, D), nx.radius(G), nx.is_bipartite(G)
    bad = (not bip and r < rad) or (bip and 2 * r < rad)
    ok &= bad
    print(f"886  n={n} d={d} {g}: bipartite={bip} radius={rad} red independence={r} -> {'COUNTEREXAMPLE' if bad else 'no'}")
for line in open("counterexamples_876.txt"):
    if line.startswith("#"): continue
    n, d, g = line.split(); d = int(d); G = nx.from_graph6_bytes(g.encode()); check_basic(G, d)
    D = dict(nx.all_pairs_shortest_path_length(G))
    best = min((sum(1 for x in G if D[v][x] % 2 == 1)
                - sum(1 for a, b in G.edges() if D[v][a] == D[v][b] and D[v][a] % 2 == 1), v) for v in G)
    bad = best[0] < d; ok &= bad
    print(f"876  n={n} d={d} {g}: min omega = {best[0]} (at vertex {best[1]}) < d = {d} -> {'COUNTEREXAMPLE' if bad else 'no'}")
print("ALL CERTIFIED" if ok else "SOME CHECK FAILED")
