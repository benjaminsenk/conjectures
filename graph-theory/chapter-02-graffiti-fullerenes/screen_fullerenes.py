"""Test Graffiti fullerene conjectures (Written on the Wall 841-861) on all fullerenes.
Usage: buckygen -d Nd | python3 full.py N   (planar code of the cubic fullerene graphs on stdin)
"""
import sys, numpy as np

def read_planar(f):
    hdr = f.read(15)
    assert hdr == b'>>planar_code<<', hdr
    data = f.read()
    i = 0; out = []
    while i < len(data):
        n = data[i]; i += 1
        adj = []
        for v in range(n):
            nb = []
            while data[i] != 0:
                nb.append(data[i] - 1); i += 1
            i += 1
            adj.append(nb)
        out.append(adj)
    return out

def batch(graphs, N, ipr):
    B = len(graphs); n = N
    A = np.zeros((B, n, n))
    for b, adj in enumerate(graphs):
        for v, nb in enumerate(adj):
            A[b, v, nb] = 1
    ev = np.linalg.eigvalsh(A)
    J = np.ones((n, n)) - np.eye(n)
    evc_min = np.linalg.eigvalsh(J[None] - A)[:, 0]
    # distances by BFS layers with matrix products
    D = np.full((B, n, n), -1, dtype=np.int16)
    reach = np.broadcast_to(np.eye(n, dtype=bool), (B, n, n)).copy()
    D[reach] = 0
    frontier = reach.copy(); d = 0
    Ab = A.astype(np.float32)
    while True:
        d += 1
        nxt = (np.matmul(frontier.astype(np.float32), Ab) > 0) & ~reach
        if not nxt.any(): break
        D[nxt] = d; reach |= nxt; frontier = nxt
    res = []
    for b, adj in enumerate(graphs):
        e = ev[b]; Db = D[b]
        npos = int((e > 1e-9).sum()); nneg = int((e < -1e-9).sum())
        spos = float(e[e > 1e-9].sum()); ge_m1 = int((e >= -1 - 1e-9).sum())
        edges = np.array([(v, w) for v, nb in enumerate(adj) for w in nb if w > v])
        Da, Dw = Db[:, edges[:, 0]], Db[:, edges[:, 1]]
        horiz = (Da == Dw)
        h = horiz.sum(1)
        h_odd = (horiz & (Da % 2 == 1)).sum(1)
        even = (Db % 2 == 0).sum(1)
        ecc = Db.max(1); rad = int(ecc.min()); diam = int(ecc.max())
        avgd = Db.sum() / (n * (n - 1))
        ncent = int((ecc == rad).sum())
        bnd = np.where(ecc == diam)[0]
        s_last = [int((Db[v] == diam).sum()) for v in bnd]          # sphere of radius ecc(v)
        s_big = [int(np.bincount(Db[v]).max()) for v in bnd]       # largest sphere around v
        hmax = int(h.max()); hmin = int(h.min())
        argmax = np.where(h == hmax)[0]
        chk = {
          '841 npos>=nneg': npos - nneg,
          '846 spos>=1+npos-lmin(comp)': spos - (1 + npos - evc_min[b]),
          '848 nneg<=mean e': even.mean() - nneg,
          '849 nneg<=e(v*) [all v* fail]': max(even[argmax]) - nneg,
          '849b nneg<=e(v*) [some v* fails]': min(even[argmax]) - nneg,
          '851 rad>=s-2 (sphere at ecc, worst v)': rad - (max(s_last) - 2),
          '851b rad>=s-2 (largest sphere, worst v)': rad - (max(s_big) - 2),
          '852 nneg>=max h': nneg - hmax,
          '853 avgdist<=rad-1': (rad - 1) - avgd,
          '855 npos>=2(maxh-minh)': npos - 2 * (hmax - hmin),
          '856 spos>=1+#(eig>=-1)': spos - (1 + ge_m1),
          '858 centers<=n-3+min h_odd': n - 3 + int(h_odd.min()) - ncent,
          '859 min h<=2 rad': 2 * rad - hmin,
        }
        if ipr:
            chk['861 IPR spos>=3n/4+1.6'] = spos - (0.75 * n + 1.6)
        res.append(chk)
    return res

if __name__ == '__main__':
    N = int(sys.argv[1]); ipr = len(sys.argv) > 2
    graphs = read_planar(sys.stdin.buffer)
    worst = {}; viol = {}
    for k in range(0, len(graphs), 2000):
        chunk = graphs[k:k + 2000]
        for j, r in enumerate(batch(chunk, N, ipr)):
            for key, sl in r.items():
                if key not in worst or sl < worst[key][0]:
                    worst[key] = (sl, k + j)
                if sl < -1e-9:
                    viol.setdefault(key, []).append(k + j)
    print(f'C{N}{" IPR" if ipr else ""}: {len(graphs)} graphs')
    for key in sorted(worst):
        v = viol.get(key, [])
        print(f'  {key:42s} minslack={worst[key][0]:9.4f}  violations={len(v)}' + (f'  first idx={v[:5]}' if v else ''))
