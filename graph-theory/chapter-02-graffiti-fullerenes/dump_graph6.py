import sys
from screen_fullerenes import read_planar
N=int(sys.argv[1]); idx=[int(x) for x in sys.argv[2:]]
g=read_planar(sys.stdin.buffer)
import networkx as nx
for i in idx:
  G=nx.Graph(); [G.add_edge(v,w) for v,nb in enumerate(g[i]) for w in nb]
  print(i, nx.to_graph6_bytes(G,header=False).decode().strip())
