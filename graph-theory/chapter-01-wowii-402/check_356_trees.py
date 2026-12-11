import networkx as nx, sys
from fractions import Fraction
INF=10**9
def gt(T):
  r=0; order=list(nx.dfs_preorder_nodes(T,r)); par={r:None}
  for u in order:
    for w in T[u]:
      if w not in par: par[w]=u
  st={}
  for v in reversed(order):
    ch=[w for w in T[v] if par.get(w)==v and w!=par[v]]
    # a: in D, has child in D; b: in D, no child in D; c: not in D, child in D; d: not in D, no child in D
    allm=[min(st[w]) for w in ch]; s=sum(allm)
    inD=[min(st[w][0],st[w][1]) for w in ch]
    a=1+s+min((inD[i]-allm[i] for i in range(len(ch))),default=INF)
    b=1+sum(min(st[w][2],st[w][3]) for w in ch)
    s2=sum(min(st[w][0],st[w][2]) for w in ch)
    c=s2+min((st[w][0]-min(st[w][0],st[w][2]) for w in ch),default=INF)
    d=sum(st[w][2] for w in ch)
    st[v]=(a,b,c,d)
  return min(st[r][0],st[r][2])
def check(T):
  n=T.number_of_nodes(); L=[v for v in T if T.degree(v)==1]
  dl=nx.multi_source_dijkstra_path_length(T,L)
  P=[v for v in T if dl[v]>0]
  C=nx.center(T)
  lhs=Fraction(len(C)*sum(dl[v] for v in P),len(P))
  return lhs, gt(T)
# validate gt vs brute on small trees
import itertools
for n in range(3,9):
  for T in nx.nonisomorphic_trees(n):
    V=list(T); b=min(k for k in range(1,n+1) for S in itertools.combinations(V,k) if all(set(T[v])&set(S) for v in V))
    assert b==gt(T),(n,list(T.edges()))
print('gt validated')
mx=Fraction(0)
for n in range(3,int(sys.argv[1])+1):
  c=0;worst=Fraction(0)
  for T in nx.nonisomorphic_trees(n):
    lhs,g=check(T); c+=1
    if lhs/g>worst: worst=lhs/g
    if lhs>g: print('VIOLATION',n,nx.to_graph6_bytes(T,header=False).decode().strip(),lhs,g); 
  print(n,c,'max lhs/gt',float(worst),flush=True)
