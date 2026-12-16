"""Independent brute-force check (networkx + itertools, no shared code with jet.c)."""
import sys, itertools, networkx as nx
def red_graph(G):
    D=dict(nx.all_pairs_shortest_path_length(G))
    R=nx.Graph(); R.add_nodes_from(G); R.add_edges_from((u,v) for u,v in itertools.combinations(G,2) if D[u].get(v)==2); return R
def indep(H,S): return all(not H.has_edge(a,b) for a,b in itertools.combinations(S,2))
def sp(H,X): return set().union(*[set(H[x]) for x in X]) if X else set()
def ci(H):
    V=list(H)
    for k in range(0,len(V)+1):
        for X in itertools.combinations(V,k):
            if indep(H,X) and indep(H,set(V)-sp(H,X)): return k,X
def jet(H):
    V=list(H); a=max(len(c) for c in nx.find_cliques(nx.complement(H)))
    for k in range(1,len(V)+1):
        for X in itertools.combinations(V,k):
            if indep(H,X):
                rest=set(V)-sp(H,X)
                if len(rest)==a and indep(H,rest): return k,X
mode=sys.argv[1]
for line in sys.stdin:
    g=line.split()[0] if mode!='raw' else line.strip()
    G=nx.from_graph6_bytes(g.encode()); n=len(G)
    R=red_graph(G); H=nx.complement(R)
    if sys.argv[1]=='878':
        w=max(len(c) for c in nx.find_cliques(R)); c,X=ci(H)
        print(g,'n',n,'cubic',all(d==3 for _,d in G.degree()),'triangle-free',sum(nx.triangles(G).values())==0,
              'omega(red)',w,'ci(compl red)',c,'witness',X,'->','VIOLATES' if w<1+c else 'ok')
    if sys.argv[1]=='777':
        j,X=jet(G); print(g,'n',n,'jet',j,X,'ceil(n/4)',(n+3)//4)
