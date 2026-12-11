import networkx as nx, itertools
def sub(G,S): return G.subgraph(S)
def brute(G):
  V=list(G); n=len(V); N={v:set(G[v]) for v in V}
  subsets=[set(S) for k in range(1,n+1) for S in itertools.combinations(V,k)]
  g2=min(len(S) for S in subsets if all(v in S or len(N[v]&S)>=2 for v in V))
  gt=min(len(S) for S in subsets if all(N[v]&S for v in V))
  # max leaf spanning tree brute
  best=0
  E=list(G.edges())
  for T in itertools.combinations(E,n-1):
    H=nx.Graph(T); H.add_nodes_from(V)
    if nx.is_tree(H): best=max(best,sum(1 for v in V if H.degree(v)==1))
  Ls=best
  idom=min(len(S) for S in subsets if all(not (N[v]&S) for v in S) and all(v in S or N[v]&S for v in V))
  tree=max(len(S) for S in subsets if nx.is_tree(sub(G,S)))
  forest=max(len(S) for S in subsets if nx.is_forest(sub(G,S)))
  b=max(len(S) for S in subsets if nx.is_bipartite(sub(G,S)))
  pathn=max(len(S) for S in subsets if nx.is_tree(sub(G,S)) and max(dict(sub(G,S).degree()).values(),default=0)<=2)
  if n==1: kap=0
  else: kap=min([len(S) for k in range(n-1) for S in itertools.combinations(V,k) if not nx.is_connected(G.subgraph(set(V)-set(S)))]+[n-1])
  alpha=max(len(S) for S in subsets if all(not(N[v]&S) for v in S))
  mu=len(nx.max_weight_matching(G,maxcardinality=True))
  hp=int(any(all(G.has_edge(p[i],p[i+1]) for i in range(n-1)) for p in itertools.permutations(V)))
  C=nx.complement(G); sw=max(min(dict(C.subgraph(S).degree()).values()) for S in subsets)
  # path cover number
  pc=None
  for k in range(1,n+1):
    # partition check via brute: try permutations with k-1 breaks
    for p in itertools.permutations(V):
      breaks=sum(1 for i in range(n-1) if not G.has_edge(p[i],p[i+1]))
      if breaks<=k-1: pc=k;break
    if pc: break
  d=dict(nx.all_pairs_shortest_path_length(G)); de=max(sum(1 for w in V if d[v][w]%2==0) for v in V)
  return [g2,gt,Ls,idom,tree,forest,b,pathn,kap,alpha,mu,hp,sw,pc,de]
bad=0
for L in open('dbg.txt'):
  p=L.split(); G=nx.from_graph6_bytes(p[0].encode())
  r=brute(G)
  if list(map(int,p[1:]))!=r: bad+=1; print('MISMATCH',p,r) if bad<10 else None
print('mismatches',bad)
