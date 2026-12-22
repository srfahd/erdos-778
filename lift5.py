"""Finite check of the +5 transfer for odd m, residual scores."""

from itertools import combinations as pairs


def check(m):
    # After first round ux,uw, discard u,w. Mark x=0, special s={-1,0}.
    V = set(range(m + 3))
    x = 0
    s = frozenset([-1, 0])
    E = {frozenset(e) for e in pairs(V, 2)} | {s}
    counts = [0] * 4

    def fresh(blocked):
        return min(V - blocked)

    for e in (s, frozenset([0, 1]), frozenset([1, 2])):
        h = frozenset(sorted(V - e - {x})[:2])
        for f in E - {e, h}:
            R = {e, f}
            touched = e | f | h | {x}
            if x not in e | f:
                tag = 0
                if f & (e | h):
                    v = min(f & e or e)
                    pq = h
                else:
                    v = min(f)
                    pq = frozenset([min(e), fresh(touched)])
            elif x in e & f:
                tag = 1
                v = x
                pq = h
            elif not e & f:
                tag = 2
                v = x
                a = e if x not in e else f
                pq = h if a & h else frozenset([min(a), fresh(touched)])
            else:
                tag = 3
                v = min(e & f)
                pq = frozenset([x, fresh(touched)])
            counts[tag] += 1
            p, q = sorted(pq)
            C = V - pq - {v}
            assert len(C) == m
            seed = h if pq != h else frozenset(sorted(C)[:2])
            B = {seed, pq}
            assert h in B and not R & B and seed <= C and not any(g <= C for g in R)
            free = {g for g in E - R - B if not g <= C}
            M = []

            def reserve(a, b):
                a = frozenset(a)
                b = frozenset(b)
                free.remove(a)
                free.remove(b)
                M.append((a, b))

            for z in C:
                t = [i for i in [p, q] if frozenset([z, i]) in free]
                if len(t) == 2:
                    reserve([p, z], [q, z])
                elif len(t) == 1:
                    reserve([t[0], z], [v, z])
                else:
                    raise ValueError
            if tag == 0:
                reserve(s, [v, x])
            if tag == 3:
                reserve(s, [q, v])
            A = [i for i in [p, q] if frozenset([v, i]) in free]
            if len(A) == 2:
                reserve([p, v], [q, v])
            assert all(v in g for g in free) and len(free) % 2 == 0
            while free:
                reserve(*list(free)[:2])

            def score(X):
                def w(g):
                    return len(g & X)

                return (
                    int(x in X)
                    + sum(w(g) for g in R)
                    - sum(w(g) for g in B - {seed})
                    + sum(abs(w(g) - w(j)) for g, j in M)
                )

            assert (
                score(pq) <= 0 and score({v}) <= 3 and all(score({z}) <= 1 for z in C)
            ), (tag, e, f, h, pq, v, seed)
    print(m, counts)


for m in range(5, 32, 2):
    check(m)
