import sys, networkx as nx
sys.path.insert(0,'../chapter-02-graffiti-fullerenes')
from certify import alpha_exact
for line in sys.stdin:
    g=line.strip()
    if not g: continue
    G=nx.from_graph6_bytes(g.encode())
    rad=nx.radius(G)
    if nx.is_bipartite(G): continue   # bipartite case: bound rad/2 <= 2, never violated here
    D=dict(nx.all_pairs_shortest_path_length(G))
    R=nx.Graph(); R.add_nodes_from(G); R.add_edges_from((u,v) for u in G for v in G if u<v and D[u][v]==2)
    a=alpha_exact(R)[0]
    if a<rad: print(g, 'red_alpha',a,'radius',rad, 'red graph connected', nx.is_connected(R), flush=True)
