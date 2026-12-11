"""Independent brute-force certification of counterexamples to
Written on the Wall II (Graffiti.pc) Conjecture 402:

  For a connected graph G on n > 2 vertices,
  gamma_2(G) <= 2 * ( isolates(G[A_delta]) + |{v : |N(v) & A_Delta| = 1}| + gamma_t(G) ).

gamma_2 / gamma_t are computed by exhaustive search over vertex subsets
(no solver, no shared code with the C screen). Requires only networkx.
Usage: python3 certify_402.py [max_t]
"""
import itertools, sys
import networkx as nx

def min_set(G, ok):
    V = list(G)
    for k in range(1, len(V) + 1):
        for D in itertools.combinations(V, k):
            if ok(set(D)):
                return k, D

def gamma2(G):
    return min_set(G, lambda S: all(len(set(G[v]) & S) >= 2 for v in G if v not in S))

def gammat(G):
    return min_set(G, lambda S: all(set(G[v]) & S for v in G))

def rhs_terms(G):
    deg = dict(G.degree())
    dmin, dmax = min(deg.values()), max(deg.values())
    Ad = [v for v in G if deg[v] == dmin]
    AD = [v for v in G if deg[v] == dmax]
    iso = sum(1 for v in Ad if not any(G.has_edge(v, u) for u in Ad))
    c1 = sum(1 for v in G if sum(1 for u in AD if G.has_edge(v, u)) == 1)
    return iso, c1

def certify(G, label):
    assert nx.is_connected(G) and G.number_of_nodes() > 2
    iso, c1 = rhs_terms(G)
    g2, D2 = gamma2(G)
    gt, Dt = gammat(G)
    rhs = 2 * (iso + c1 + gt)
    status = "VIOLATES 402" if g2 > rhs else "holds"
    print(f"{label}: n={G.number_of_nodes()} m={G.number_of_edges()} gamma2={g2} "
          f"isolates={iso} one-maxdeg-nbr={c1} gamma_t={gt} (e.g. {sorted(Dt)}) RHS={rhs} -> {status}")
    return g2 > rhs

def family(t):
    """G_t on 4t+5 vertices: twin hubs a,b joined to S = {s, x0..x_{2t+1}};
    the x's form a perfect matching; s is joined to r0..r_{2t-1}, which form a perfect matching."""
    G = nx.Graph()
    S = ["s"] + [f"x{i}" for i in range(2 * t + 2)]
    for v in S:
        G.add_edge("a", v); G.add_edge("b", v)
    for i in range(0, 2 * t + 2, 2):
        G.add_edge(f"x{i}", f"x{i+1}")
    for i in range(0, 2 * t, 2):
        G.add_edge(f"r{i}", f"r{i+1}")
    for i in range(2 * t):
        G.add_edge("s", f"r{i}")
    return G

if __name__ == "__main__":
    tmax = int(sys.argv[1]) if len(sys.argv) > 1 else 3
    allok = True
    for i, line in enumerate(open("counterexamples_n11.g6")):
        g6 = line.strip()
        if g6:
            allok &= certify(nx.from_graph6_bytes(g6.encode()), g6)
    for t in range(2, tmax + 1):
        allok &= certify(family(t), f"family G_{t} (claimed gamma2={t+3}, RHS=4)")
    print("ALL CERTIFIED" if allok else "SOME CHECK FAILED")
