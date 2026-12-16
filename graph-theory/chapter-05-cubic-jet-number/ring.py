import networkx as nx, sys
base=nx.from_graph6_bytes(b'S???C@?G?oA___a?``Ag?Go?BO@@_A@G?')
h=base.copy(); h.remove_edges_from([(4,13),(8,18)])
A=h.subgraph([0,2,6,7,9,12,13,16,17,18]).copy()
A=nx.relabel_nodes(A,{v:i for i,v in enumerate(sorted(A))}); m={v:i for i,v in enumerate([0,2,6,7,9,12,13,16,17,18])}
pin,pout=m[13],m[18]
for k in range(1,7):
    G=nx.Graph()
    for i in range(k):
        G.add_edges_from(((i,u),(i,v)) for u,v in A.edges())
    for i in range(k):
        G.add_edge((i,pout),((i+1)%k,pin))
    G=nx.convert_node_labels_to_integers(G)
    assert all(d==3 for _,d in G.degree()), k
    print(k, nx.to_graph6_bytes(G,header=False).decode().strip(), nx.is_isomorphic(G,base) if k==2 else '')
