"""Verify 13/03 on the triangle with two pending links."""

from collections import Counter
from itertools import combinations

TABLE = """
A 04 25 25 407 03781694 +16
A 23 45 45 K9Y 0126789AB 3637 3839 3A3B
A 24 45 45 K9Y 0126789AB 232P 3637 3839 3A3B
A 34 56 56 K9Y 0124789AB 2337 3839 3A3B
A 45 46 46 K9Y 0125789AB 355P 2337 3839 3A3B
B 04 56 56 D2 20314 232X
B 05 46 46 D1 20513 1P 252X
B 15 67 67 W9 023145 232X
B 23 56 56 D2 01324 242X
B 24 56 56 D1 01324 2X
B 25 46 46 D1 01325 2X 151P
B 2X 56 56 D1 01234 34
B 34 56 56 D1 01234 2X
B 35 46 46 D1 01235 2X 151P
B 45 56 56 D1 01324 2X 244P
B 56 57 57 W9 023146 166P 232X
"""


def decode(s):
    return tuple("0123456789ABXP".index(i) for i in s)


def edge(i, j):
    return tuple(sorted((i, j)))


def clique(vertices):
    return set(combinations(sorted(vertices), 2))


X, P = 12, 13
V = set(range(12))
T = clique({0, 1, 2})


def check(initial, scores, row):
    _, red, reply, pair, test, labels, *extras = row.split()
    r, b, (u, v), m = map(decode, (red, reply, pair, labels))
    assert r in initial and b in initial - {r} and u != v
    d = scores.copy()
    d.update(r)
    d.subtract(b)
    d[P] = d[u] + d[v]
    ten = V - {u, v}
    assert set(m) <= ten and len(set(m)) == len(m)
    if test == "K9Y":
        assert len(m) == 9 and m[:3] == (0, 1, 2)
        board = clique(m) - T | {(1, X), (2, X)}
        need = {i: 3 * (i in m) - (i == 0) for i in ten}
        need[X] = 1
    else:
        holes, low = {
            "D1": ("01 02 03 12 13 14 34", (0, 1)),
            "D2": ("01 02 03 12 13 14 23 34", (0, 1, 3)),
            "W9": ("01 02 03 12 13 23 34 35", (0, 1, 3)),
            "407": ("01 04 07 14 45", ()),
        }[test]
        board = clique(ten) - {edge(m[i], m[j]) for i, j in map(decode, holes.split())}
        need = {i: 3 - (i in {m[v] for v in low}) for i in ten}
        need[X] = 0
    free = initial - {r, b}
    assert board <= free

    def project(f):
        return edge(*(P if i in (u, v) else i for i in f))

    counts = Counter(map(project, free - board))
    for block in extras:
        if block.startswith("+"):
            y = decode(block[1:])[1]
            assert block[1] == "1" and y in ten - {0, 1}
            for a in ("0P", "1P", "1X", "XP", block[1:]):
                f = decode(a)
                counts[f] -= 1
                d.update(f)
            d.subtract((1, 1, X, X, P, P))
            continue
        f, g = decode(block[:2]), decode(block[2:])
        assert len(f) == 2 and len(g) in (0, 2)
        counts[f] -= 1
        if g:
            counts[g] -= 1
        for i in ten | {P, X}:
            d[i] += abs(f.count(i) - g.count(i))
    assert all(n >= 0 and n % 2 == 0 for n in counts.values())
    assert d[P] <= 0
    assert d[X] + sum(X in f for f in board) - 2 * need[X] <= -4
    assert all(d[i] + sum(i in f for f in board) - 2 * need[i] <= 3 for i in ten)


for tag in "AB":
    links = {(1, X), (2, X)}
    free = clique(V) - T | links
    scores = Counter({0: 2, 1: 1, 2: 1, 3: 2, X: -4})
    for i, g in enumerate(("13 03" if tag == "A" else "13 03 14 1X").split()):
        f = decode(g)
        assert f in free
        free.remove(f)
        (scores.update if i % 2 == 0 else scores.subtract)(f)
    assert len(free) == (63 if tag == "A" else 61)
    if tag == "A":
        groups = [{i} for i in range(4)] + [set(range(4, 12)), {X}]
        later = {(1, X), (2, X)} | {edge(1, i) for i in range(4, 12)}
        assert later <= free
    else:
        groups = [{i} for i in range(5)] + [set(range(5, 12)), {X}]
        later = set()

    def orbit(h):
        return tuple(len(set(h) & c) for c in groups)

    checked = set()
    for row in TABLE.strip().splitlines():
        if not row.startswith(tag):
            continue
        red = decode(row.split()[1])
        assert red not in later and orbit(red) not in checked
        checked.add(orbit(red))
        check(free, scores, row)
    assert checked == set(map(orbit, free - later))
    print(tag, len(checked), "rows covering", len(free - later), "moves")
