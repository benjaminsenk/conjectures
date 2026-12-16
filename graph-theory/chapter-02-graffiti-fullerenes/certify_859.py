"""Independent check of the counterexample to Written on the Wall 859 (min_v h(v) <= 2*radius for fullerenes).
Reads counterexamples.txt, takes the 859 line, checks with networkx only: cubic, planar, faces are
12 pentagons + hexagons, no two pentagons share an edge (IPR), radius, and min_v h(v)."""
import networkx as nx
for line in open('counterexamples.txt'):
    f = line.split()
    if not f or f[0] != '859':
        continue
    G = nx.from_graph6_bytes(f[3].encode()); n = len(G)
    D = dict(nx.all_pairs_shortest_path_length(G))
    h = [sum(1 for a, b in G.edges() if D[v][a] == D[v][b]) for v in G]
    planar, emb = nx.check_planarity(G)
    faces = {frozenset(emb.traverse_face(u, v)) for u, v in emb.edges()}
    pent = [p for p in faces if len(p) == 5]
    ipr = not any(len(p & q) == 2 for i, p in enumerate(pent) for q in pent[i + 1:])
    r = nx.radius(G)
    print(f"n={n} cubic={all(d == 3 for _, d in G.degree())} planar={planar} "
          f"face sizes={sorted({len(x) for x in faces})} pentagons={len(pent)} IPR={ipr} "
          f"radius={r} min h={min(h)} 2*radius={2*r} -> {'COUNTEREXAMPLE' if min(h) > 2*r else 'ok'}")
