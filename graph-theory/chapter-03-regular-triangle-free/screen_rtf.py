"""Written on the Wall 876, 886, 889, 890, 894 on regular triangle-free graphs (graph6 on stdin)."""
import sys, networkx as nx
sys.path.insert(0,'../chapter-02-graffiti-fullerenes')
from certify import alpha_exact
def residue(deg):
    d=sorted(deg,reverse=True)
    while d and d[0]>0:
        t=d.pop(0)
        for i in range(t): d[i]-=1
        d.sort(reverse=True)
    return len(d)
worst={}; viol={}; cnt=0
for line in sys.stdin:
    g=line.strip()
    if not g: continue
    G=nx.from_graph6_bytes(g.encode()); n=G.number_of_nodes(); cnt+=1
    deg=[d for _,d in G.degree()]; d=deg[0]
    D=dict(nx.all_pairs_shortest_path_length(G))
    E=list(G.edges())
    om=min(sum(1 for x in G if D[v][x]%2==1)-sum(1 for a,b in E if D[v][a]==D[v][b] and D[v][a]%2==1) for v in G)
    G2=nx.power(G,2)                       # edges = distance <= 2
    blue_clique=alpha_exact(G2)[0]         # pairwise distance >= 3
    R=nx.Graph(); R.add_nodes_from(G); R.add_edges_from((u,v) for u in G for v in G if u<v and D[u][v]==2)
    red_ind=alpha_exact(R)[0]
    rad=nx.radius(G); bip=nx.is_bipartite(G)
    w=max(sum(1 for x in G if D[v][x]%2==1) for v in G)
    blue_ind=max(len(c) for c in nx.find_cliques(G2))   # pairwise distance <= 2
    girth=min((len(c) for c in nx.minimum_cycle_basis(G)),default=0)
    sl={'876 d<=min omega':om-d,
        '886 red ind>=rad (or bip: >=rad/2)': red_ind-(rad/2 if bip else rad),
        '889 blue clique>=w/4': blue_clique-w/4,
        '890 blue clique>=residue(G^2)': blue_clique-residue([x for _,x in G2.degree()])}
    if d==3: sl['894 blue ind<=2 girth']=2*girth-blue_ind
    for k,s in sl.items():
        if k not in worst or s<worst[k][0]: worst[k]=(s,g)
        if s<-1e-9: viol.setdefault(k,[]).append(g)
print(f'{cnt} graphs')
for k in sorted(worst): print(f'  {k:38s} minslack={worst[k][0]:6.2f} violations={len(viol.get(k,[]))} {viol.get(k,[])[:2]}')
