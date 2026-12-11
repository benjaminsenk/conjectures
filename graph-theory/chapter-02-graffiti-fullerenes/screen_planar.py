"""Read buckygen planar code (with rotation system) and extract the faces."""
def read_planar_with_faces(f):
    assert f.read(15) == b'>>planar_code<<'
    data = f.read(); i = 0
    while i < len(data):
        n = data[i]; i += 1
        adj = []
        for v in range(n):
            nb = []
            while data[i] != 0:
                nb.append(data[i] - 1); i += 1
            i += 1
            adj.append(nb)
        seen = set(); faces = []
        for u in range(n):
            for v in adj[u]:
                if (u, v) in seen: continue
                face = []; a, b = u, v
                while (a, b) not in seen:
                    seen.add((a, b)); face.append(a)
                    k = adj[b].index(a); c = adj[b][(k - 1) % len(adj[b])]
                    a, b = b, c
                faces.append(face)
        sizes = sorted(len(fc) for fc in faces)
        assert sizes.count(5) == 12 and all(s in (5, 6) for s in sizes), sizes
        yield adj, faces
