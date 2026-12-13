import sys, numpy as np, networkx as nx
w105=(1e9,None); w578=(1e9,None); v105=[]; v578=[]; cnt=0
def ndistinct(x,tol=1e-7):
    x=np.sort(x); return 1+int((np.diff(x)>tol).sum()) if len(x) else 0
for line in sys.stdin:
    g=line.strip()
    if not g: continue
    G=(nx.from_sparse6_bytes(g.encode()) if g[0]==":" else nx.from_graph6_bytes(g.encode())); n=G.number_of_nodes(); cnt+=1
    A=nx.to_numpy_array(G); ev=np.linalg.eigvalsh(A)
    D=np.array(nx.floyd_warshall_numpy(G))
    trans=D.sum(1); degs=A.sum(1)
    s105=ndistinct(trans)-ndistinct(degs)
    rad=int(D.max(1).min()); s578=ndistinct(ev[ev>1e-9])-rad
    if s105<w105[0]: w105=(s105,g)
    if s578<w578[0]: w578=(s578,g)
    if s105<0: v105.append(g)
    if s578<0: v578.append(g)
print(f'{cnt} trees | 105 min slack {w105[0]} viol {len(v105)} {v105[:2]} | 578 min slack {w578[0]} viol {len(v578)} {v578[:2]}')
