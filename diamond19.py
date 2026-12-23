"""Independent check of two links supporting a possible diamond."""

from collections import Counter
from itertools import combinations


def edge(x, y):
    assert x != y
    return tuple(sorted((x, y)))


def clique(v):
    return set(combinations(sorted(v), 2))


def degrees(e):
    return Counter(i for a in e for i in a)


def test(v, blocked, reduced, role, kind):
    p = {x: i for i, x in enumerate(role + sorted(v - set(role)))}
    assert sorted(p.values()) == list(range(10))
    holes = {edge(p[i], p[j]) for i, j in blocked}
    discount = {p[x] for x in reduced}
    if kind == "early":
        assert holes == clique(range(4)) | {(1, 4)} and discount == {1, 2}
    if kind == "hinge":
        assert holes == {(0, j) for j in range(1, 6)} | {
            (1, 2),
            (2, 3),
        } and discount == {0, 5}
    if kind == "ordinary":
        assert holes == clique(range(4)) | {(4, 5)} and discount == {2, 3}
    tests[kind] += 1


def diamond(v, h, links):
    d = degrees(h)
    support = set(d)
    hinge = sorted(i for i in d if d[i] == 3)
    wing = sorted(i for i in d if d[i] == 2)
    assert len(hinge) == len(wing) == 2
    assert len(v) == 10 and support <= v and set(links) <= support and len(links) == 2
    e = edge(*wing)
    ordinary = sorted(v - support)
    assert h == clique(support) - {e}
    for c in links:
        w = next(i for i in wing if i != c)
        u = ordinary[0]
        f = edge(w, u)
        assert f not in h and e not in h
        a, b = sorted(support - {w, c})
        test(v, h | {e, f}, (w, c), [a, w, c, b, u], "early")
    for x in clique(v) - h:
        touched = set(x) & support
        if x == e:
            for c, y in (links, links[::-1]):
                u = ordinary[0]
                f = edge(y, u)
                assert f not in h and f != x
                a, b = sorted(support - {c, y})
                test(v, h | {x, f}, (c, y), [a, y, c, b, u], "early")
            continue
        if not touched:
            blue = e
            kind, role = "ordinary", hinge + wing + list(x)
        else:
            (t,) = touched
            (u,) = set(x) - support
            if t in hinge:
                z = next(j for j in ordinary if j != u)
                blue = edge(t, z)
                (h2,) = set(hinge) - {t}
                kind, role = "hinge", [t, wing[0], h2, wing[1], u, z]
            else:
                blue = e
                (w,) = set(wing) - {t}
                kind, role = "early", [hinge[0], t, w, hinge[1], u]
        assert blue not in h and blue != x
        test(v, h | {x, blue}, blue, role, kind)


def prefix(last):
    v = set(range(19))
    f = clique(v)
    s = [0] * 19
    records = [
        (0, 1),
        (0, 2),
        (1, 3),
        (1, 4),
        (0, 3),
        (2, 3),
        (1, 5),
        (4, 5),
        (1, 6),
        (1, 2),
        (0, 6),
        (5, 6),
        (0, 7),
        (0, 5),
        last,
        (2, 4),
    ]
    for k, (i, j) in enumerate(records):
        f.remove(edge(i, j))
        for x in (i, j):
            s[x] += 1 - 2 * (k % 2)
    p, q = (1, 5), (2, 4)
    retain = v - set(p + q)

    def coord(a):
        return 1 if a in p else 2 if a in q else a

    bounds = Counter()
    for i in v:
        bounds[coord(i)] += s[i]

    def split(e, g):
        f.remove(e)
        f.remove(g)
        a, b = Counter(map(coord, e)), Counter(map(coord, g))
        for i in v:
            bounds[i] += abs(a[i] - b[i])

    split((2, 5), (3, 5))
    split((0, 4), (3, 4))
    for a, b in (p, q):
        for j in retain:
            if edge(a, j) in f:
                split(edge(a, j), edge(b, j))
    assert f == clique(retain) - {(0, 3), (0, 6), (0, 7), last}
    assert bounds[1] == 0 and bounds[2] == -6 and bounds[3] == 3
    retain.remove(3)
    links = (6, 7)
    rest = sorted(retain - set(links) - {0})
    assert len(rest) == 11
    for i, j in zip(rest[::2], rest[1::2]):
        split(edge(3, i), edge(3, j))
    for i in (*links, rest[-1]):
        f.remove(edge(3, i))
        bounds[i] += 1
    assert bounds[3] + 3 - 2 == 4
    holes = {(0, 6), (0, 7), last}
    assert f == clique(retain) - holes and len(retain) == 14
    assert all(bounds[i] == 1 + degrees(holes)[i] for i in retain)
    return retain, holes


def peel(v, h):
    a, b = sorted(v - set(degrees(h)))[:2]
    assert 1 + 1 - 2 == 0 and edge(a, b) not in h
    return v - {a, b}


tests, total = Counter(), Counter()
for last in sorted(clique(range(7, 19))):
    v, h = prefix(last)
    total["prefix"] += 1

# Four shapes with three red edges and maximum degree two.
v = set(range(14))
for h in [
    {(0, 1), (0, 2), (1, 2)},
    {(0, 6), (0, 7), (7, 8)},
    {(0, 6), (0, 7), (8, 9)},
    {(0, 1), (2, 3), (4, 5)},
]:
    exc = 0
    for x in clique(v) - h:
        h4 = h | {x}
        assert max(degrees(h4).values()) <= 3
        v12 = peel(v, h4)
        exceptional = False
        for y in clique(v12) - h4:
            total["five"] += 1
            h5 = h4 | {y}
            ds = degrees(h5)
            if max(ds.values()) == 4:
                assert any(degrees(h4)[z] == 3 for z in y)
                total["spoke"] += 1
                continue
            v10 = peel(v12, h5)
            if sorted(ds.values()) == [2, 2, 3, 3]:
                assert all(degrees(h4)[z] < 3 for z in y)
                for links in combinations(degrees(h), 2):
                    diamond(v10, h5, links)
                exceptional = True
                total["diamond"] += 1
            else:
                total["fiveholes"] += 1
        exc += exceptional
    print(sorted(h), exc)
print(total, tests)
