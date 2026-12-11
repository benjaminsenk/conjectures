"""Screen Graffiti fullerene conjectures needing the independence number or the largest
induced bipartite subgraph: 842, 844, 845, 860 (IPR), 862 (IPR).
Usage: buckygen -d Nd | python3 alpha_screen.py N [ipr]
"""
import sys, numpy as np, pulp
from screen_planar import read_planar_with_faces

def solve(n, edges, faces, kind):
    P = pulp.LpProblem('p', pulp.LpMaximize)
    x = [pulp.LpVariable(f'x{i}', cat='Binary') for i in range(n)]
    if kind == 'alpha':
        P += pulp.lpSum(x)
        for a, b in edges: P += x[a] + x[b] <= 1
        for f in faces: P += pulp.lpSum(x[v] for v in f) <= len(f) // 2
    else:  # largest induced bipartite subgraph: x = kept, c = colour
        c = [pulp.LpVariable(f'c{i}', cat='Binary') for i in range(n)]
        P += pulp.lpSum(x)
        for a, b in edges:
            P += c[a] + c[b] >= x[a] + x[b] - 1
            P += c[a] + c[b] <= 3 - x[a] - x[b]
        for f in faces:
            if len(f) % 2: P += pulp.lpSum(x[v] for v in f) <= len(f) - 1
        P += c[0] == 0
    P.solve(pulp.PULP_CBC_CMD(msg=0))
    assert pulp.LpStatus[P.status] == 'Optimal'
    return int(round(pulp.value(P.objective)))

def main():
    N = int(sys.argv[1]); ipr = len(sys.argv) > 2
    worst = {}; viol = {}; cnt = 0
    for idx, (adj, faces) in enumerate(read_planar_with_faces(sys.stdin.buffer)):
        n = len(adj); cnt += 1
        edges = [(v, w) for v in range(n) for w in adj[v] if w > v]
        A = np.zeros((n, n))
        for a, b in edges: A[a, b] = A[b, a] = 1
        ev = np.linalg.eigvalsh(A)
        spos = ev[ev > 1e-9].sum(); ge_m1 = int((ev >= -1 - 1e-9).sum())
        # distances
        D = np.full((n, n), -1);
        for s in range(n):
            D[s, s] = 0; fr = [s]; d = 0
            while fr:
                d += 1; nx_ = []
                for u in fr:
                    for w in adj[u]:
                        if D[s, w] < 0: D[s, w] = d; nx_.append(w)
                fr = nx_
        ea = np.array(edges)
        Da, Db = D[:, ea[:, 0]], D[:, ea[:, 1]]
        horiz = Da == Db
        h = horiz.sum(1); h_even = (horiz & (Da % 2 == 0)).sum(1)
        e = (D % 2 == 0).sum(1)
        alpha = solve(n, edges, faces, 'alpha')
        b = solve(n, edges, faces, 'bip')
        hm = h.max(); arg = np.where(h == hm)[0]
        sl = {
          '842 alpha<=e(v*)-2 [all maximizers fail]': max(e[arg]) - 2 - alpha,
          '842b alpha<=e(v*)-2 [some maximizer fails]': min(e[arg]) - 2 - alpha,
          '844 alpha>=#(eig>=-1)': alpha - ge_m1,
          '845 spos<=1+b': 1 + b - spos,
        }
        if ipr:
            sl['860 IPR spos<=-1+b'] = -1 + b - spos
            sl['862 IPR alpha>=1+max(e-h_even)'] = alpha - (1 + max(e - h_even))
        for k, s in sl.items():
            if k not in worst or s < worst[k][0]: worst[k] = (s, idx)
            if s < -1e-9: viol.setdefault(k, []).append(idx)
    print(f'C{N}{" IPR" if ipr else ""}: {cnt} graphs')
    for k in sorted(worst):
        v = viol.get(k, [])
        print(f'  {k:44s} minslack={worst[k][0]:8.4f} violations={len(v)}' + (f' idx={v[:8]}' if v else ''))

if __name__ == '__main__':
    main()
