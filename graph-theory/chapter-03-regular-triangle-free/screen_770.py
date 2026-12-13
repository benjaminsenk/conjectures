import sys, networkx as nx
sys.path.insert(0,'../chapter-02-graffiti-fullerenes')
from certify import alpha_exact
worst=(9,None); viol=[]; cnt=0
for line in sys.stdin:
    g=line.strip(); G=nx.from_graph6_bytes(g.encode()); cnt+=1
    D=dict(nx.all_pairs_shortest_path_length(G))
    m=max(sum(1 for x in G if D[v][x]%2==0) for v in G)
    a=alpha_exact(G)[0]; s=a-(1+m)/2
    if s<worst[0]: worst=(s,g)
    if s<0: viol.append(g)
print(f'{cnt} cubic graphs; min slack {worst[0]} ({worst[1]}); violations {len(viol)} {viol[:3]}')
