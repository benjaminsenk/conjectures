"""Independent certification of counterexamples to Graffiti's fullerene conjectures
848, 849, 855, 858 and 859 (S. Fajtlowicz, Written on the Wall, July 2004 version).

For each graph in counterexamples.txt this script
  * checks that it is a fullerene: connected, cubic, planar, every face a pentagon or hexagon;
  * computes the inertia (numbers of positive / negative / zero eigenvalues of the
    adjacency matrix) EXACTLY, by symmetric Gaussian elimination over the rationals
    (Sylvester's law of inertia), so no floating point is involved;
  * computes all distances by BFS and the quantities in the conjectures.
Requires only networkx. Usage: python3 certify.py
"""
from fractions import Fraction
import networkx as nx

def is_fullerene(G):
    if not nx.is_connected(G) or any(d != 3 for _, d in G.degree()):
        return False
    ok, emb = nx.check_planarity(G)
    if not ok:
        return False
    seen, faces = set(), []
    for u, v in emb.edges():
        if (u, v) not in seen:
            faces.append(len(emb.traverse_face(u, v, mark_half_edges=seen)))
    return set(faces) <= {5, 6} and faces.count(5) == 12

def inertia(G):
    """(n_pos, n_neg, n_zero) of the adjacency matrix, exactly."""
    V = list(G); n = len(V); idx = {v: i for i, v in enumerate(V)}
    M = [[Fraction(0)] * n for _ in range(n)]
    for a, b in G.edges():
        M[idx[a]][idx[b]] = M[idx[b]][idx[a]] = Fraction(1)
    pos = neg = 0; k = 0; size = n
    act = list(range(n))
    while act:
        # find a nonzero diagonal entry among active indices
        p = next((i for i in act if M[i][i] != 0), None)
        if p is None:
            pair = next(((i, j) for i in act for j in act if i < j and M[i][j] != 0), None)
            if pair is None:
                break                      # remaining block is zero
            i, j = pair                    # congruence: row/col i += row/col j
            for t in range(n):
                M[i][t] += M[j][t]
            for t in range(n):
                M[t][i] += M[t][j]
            p = i                          # now M[i][i] = 2*M[i][j] (+ M[j][j] = 0) != 0
        d = M[p][p]
        if d > 0: pos += 1
        else: neg += 1
        act.remove(p)
        for i in act:
            if M[i][p] != 0:
                f = M[i][p] / d
                for j in act:
                    if M[p][j] != 0:
                        M[i][j] -= f * M[p][j]
        for i in act:
            M[i][p] = M[p][i] = Fraction(0)
    return pos, neg, n - pos - neg

def quantities(G):
    dist = dict(nx.all_pairs_shortest_path_length(G))
    E = list(G.edges())
    h = {v: sum(1 for a, b in E if dist[v][a] == dist[v][b]) for v in G}
    h_odd = {v: sum(1 for a, b in E if dist[v][a] == dist[v][b] and dist[v][a] % 2 == 1) for v in G}
    even = {v: sum(1 for w in G if dist[v][w] % 2 == 0) for v in G}   # includes v itself
    ecc = {v: max(dist[v].values()) for v in G}
    return h, h_odd, even, ecc

def main():
    allok = True
    for line in open("counterexamples.txt"):
        if line.startswith("#") or not line.strip():
            continue
        conj, n, idx, g6 = line.split()
        G = nx.from_graph6_bytes(g6.encode())
        assert G.number_of_nodes() == int(n) and is_fullerene(G), "not a fullerene"
        npos, nneg, nzero = inertia(G)
        h, h_odd, even, ecc = quantities(G)
        n = G.number_of_nodes()
        if conj == "855":
            lhs, rhs = npos, 2 * (max(h.values()) - min(h.values()))
            bad = lhs < rhs
            msg = f"positive eigenvalues = {lhs} < 2(max h - min h) = 2({max(h.values())} - {min(h.values())}) = {rhs}"
        elif conj == "858":
            rad = min(ecc.values()); centers = sum(1 for v in G if ecc[v] == rad)
            rhs = n - 3 + min(h_odd.values())
            bad = centers > rhs
            msg = f"centers = {centers} > n - 3 + min h_odd = {n} - 3 + {min(h_odd.values())} = {rhs}"
        elif conj == "848":
            mean_e = Fraction(sum(even.values()), n)
            bad = nneg > mean_e
            msg = f"negative eigenvalues = {nneg} > mean e(v) = {mean_e} = {float(mean_e):.4f}"
        elif conj == "859":
            rad = min(ecc.values()); hmin = min(h.values())
            bad = hmin > 2 * rad
            msg = f"min h = {hmin} > 2 * radius = 2 * {rad} = {2 * rad}"
        elif conj in ("849", "849b"):
            hm = max(h.values()); vs = [v for v in G if h[v] == hm]
            evens = [even[v] for v in vs]
            bad = all(nneg > e for e in evens) if conj == "849" else any(nneg > e for e in evens)
            msg = (f"negative eigenvalues = {nneg}; vertices maximizing h (h = {hm}): {len(vs)}; "
                   f"even-distance counts there: {sorted(set(evens))} "
                   f"({'every' if conj == '849' else 'some'} maximizer violates)")
        print(f"C{n} [{conj}] inertia (+,-,0) = ({npos},{nneg},{nzero}): {msg} -> {'COUNTEREXAMPLE' if bad else 'NOT a counterexample'}")
        allok &= bad
    print("ALL CERTIFIED" if allok else "SOME CHECK FAILED")

if __name__ == "__main__":
    main()
