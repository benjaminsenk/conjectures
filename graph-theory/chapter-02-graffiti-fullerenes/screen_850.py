import sys, numpy as np, networkx as nx
worst=(1e9,None); viol=[]; cnt=0
for line in sys.stdin:
    g=line.strip()
    if not g: continue
    G=nx.from_graph6_bytes(g.encode()); n=G.number_of_nodes(); cnt+=1
    ev=np.linalg.eigvalsh(nx.to_numpy_array(G)); nneg=int((ev<-1e-9).sum())
    D=dict(nx.all_pairs_shortest_path_length(G))
    m=min(sum(1 for w in G if D[v][w]%2==1) for v in G)
    s=1+m-nneg
    if s<worst[0]: worst=(s,g)
    if s<0: viol.append(g)
print(f'{cnt} graphs; min slack {worst[0]} at {worst[1]}; violations {len(viol)} {viol[:3]}')
