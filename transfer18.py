"""Transfer to prescribed pairs and triples in both branches of reply46two.md."""

from itertools import combinations, product
from collections import Counter


def e(*t):
    return tuple(sorted(t))


def allE(L):
    return {e(i, j) for i, j in combinations(L, 2)}


verts = set(range(18))
O = {2, 4, 5, 6, 7}
S = verts - O
fixed = {(0, 1), (0, 3), (1, 3), (1, 4), (4, 5), (1, 6)}
for last in ("89", "9A"):
    pref = "0102131403231545461617571812" + last
    pre = [tuple(int(c, 16) for c in pref[i : i + 2]) for i in range(0, len(pref), 2)]
    fresh = verts - {i for a in pre for i in a}
    n = 0
    for B in fresh:
        for A in fresh - {B} if last == "89" else [10]:
            p, q, t = (8, 9, A) if last == "89" else (9, 10, 8)
            core = S - {B}
            C = [0, 1, min(core - {0, 1, 3, p, q, t}), 3, p, q, t]
            C += sorted(core - set(C))
            assert len(C) == 12
            lab = lambda a: e(*(C.index(v) for v in a))
            H = pre + [(2, B)]
            xyz = [((0, B), (3, B)), ((1, B), (1, A if last == "89" else 9))]
            assert len(set(H)) == len(H) == 16
            removed = {(4, 7)}
            for s in xyz:
                removed.update(s)
            assert not removed.intersection(H)
            assert len(removed) == 5
            missing = allE(core).intersection(set(H) | removed)
            assert set(map(lab, missing)) == fixed
            free = allE(verts) - allE(core) - set(H) - removed
            G = {2: -1, B: -1, 4: -2, 6: -2, 5: -3, 7: -3}

            def group(edge):
                return e(*(G.get(i, i) for i in edge))

            assert len(free) == 72
            assert all(num % 2 == 0 for num in Counter(map(group, free)).values())
            for eps in product([1, -1], repeat=2):
                d = Counter()
                for i, edge in enumerate(H + [(4, 7)]):
                    for v in group(edge):
                        d[v] += (-1) ** i
                for s, (u, v) in zip(eps, xyz):
                    for i in group(u):
                        d[i] += s
                    for i in group(v):
                        d[i] -= s
                assert d[-1] <= -4 and d[-2] == d[-3] == 0
                for i, v in enumerate(C):
                    f = sum(v in edge for edge in allE(core) - missing)
                    assert d[v] + f - 2 * (3 if i == 1 else 4) <= 3
                n += 1
    pairs = 0
    for T in combinations(S, 2):
        B = min(fresh - set(T))
        assert len(S - {B} - set(T)) == 10
        if last == "89":
            assert fresh - set(T) - {B}
        pairs += 1
    assert pairs == 78
    tri = 0
    for T in combinations(S, 3):
        B = min(fresh - set(T))
        assert len(S - {B} - set(T)) == 9
        tri += 1
    print(last, len(fresh), n, "orientations;", tri, "triples", pairs, "pairs")
