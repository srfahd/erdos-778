"""Verify 34/03 on the triangle with two pending links."""

from collections import Counter
from itertools import combinations

TABLE = """
A 04 56 56 15 3084127 07 1X2X
A 05 67 67 12 1052348 08 1X2X
A 13 25 25 407 30781694 +16
A 14 25 25 507 10783496 +16
A 15 26 26 24 3054178 +17 0408
A 35 67 67 24 1042358 08 1X2X
A 45 67 67 25 1052348 08 1X2X
A 56 78 78 26 1052346 06 1X2X
B 04 56 56 15 1082347 07
B 05 67 67 12 1052348 08
B 13 25 25 407 30781694 0P 161P
B 14 25 25 507 14783096 0P 161P
B 15 23 02 12 3154678 67 1314 1618
B 23 15 15 12 0342678 67 0P2P 3638
B 24 15 15 507 34782096 36 0P2P
B 25 56 56 12 1072348 07 082P
B 35 67 67 24 1042358 08
B 45 67 67 25 1052348 08
B 56 78 78 26 1052346 06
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
    need = {i: 3 for i in ten}
    if test in ("407", "507"):
        assert len(m) == 8
        model = "01 0" + test[0] + " 07 14 45"
    else:
        assert len(m) == 7 and test in ("12", "15", "24", "25", "26")
        model = "01 03 13 14 16 45 " + test
        need[m[1]] = 2
    holes = {edge(m[i], m[j]) for i, j in map(decode, model.split())}
    board = clique(ten) - holes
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
    assert d[P] <= 0 and d[X] <= -4
    assert all(d[i] + sum(i in f for f in board) - 2 * need[i] <= 3 for i in ten)


for tag in "AB":
    links = {(1, X), (2, X)}
    free = clique(V) - T | links
    scores = Counter({0: 2, 1: 1, 2: 1, 3: 2, X: -4})
    for i, g in enumerate(("34 03" if tag == "A" else "34 03 1X 2X").split()):
        f = decode(g)
        assert f in free
        free.remove(f)
        (scores.update if i % 2 == 0 else scores.subtract)(f)
    assert len(free) == (63 if tag == "A" else 61)
    if tag == "A":
        groups = [{0}, {1, 2}, {3}, {4}, set(range(5, 12))]
    else:
        groups = [{i} for i in range(5)] + [set(range(5, 12))]

    def orbit(h):
        return tuple(len(set(h) & c) for c in groups)

    checked = set()
    for row in TABLE.strip().splitlines():
        if not row.startswith(tag):
            continue
        red = decode(row.split()[1])
        assert red not in links and orbit(red) not in checked
        checked.add(orbit(red))
        check(free, scores, row)
    assert checked == set(map(orbit, free - links))
    print(tag, len(checked), "rows covering", len(free - links), "clique moves")

# The earlier 48 and 58 branches reach exactly the same marked game.
for red in ("48", "58"):
    free = clique(set(range(18)))
    d = Counter()
    for i, f in enumerate(
        ("01 02 13 14 03 23 15 45 46 16 17 57 " + red + " 29").split()
    ):
        edge0 = tuple(map(int, f))
        free.remove(edge0)
        (d.update if i % 2 == 0 else d.subtract)(edge0)
    pairs = [(4, 6), (5, 7)] if red == "48" else [(5, 7), (4, 6)]
    assert [d[i] + d[j] for i, j in pairs + [(2, 9)]] == [0, -1, -4]
    survivors = [1, 0, 3, 8] + list(range(10, 18))
    lab = {v: i for i, v in enumerate(survivors)}
    for t, pair in enumerate(pairs + [(2, 9)]):
        for v in pair:
            lab[v] = (14, 15, X)[t]
    counts = Counter(edge(lab[i], lab[j]) for i, j in free)
    odd = {f for f, n in counts.items() if n % 2}
    assert odd == (clique(V) - T) | {(1, X), (2, X), (3, 14), (14, 15)}
    assert [d[i] for i in survivors] == [2, 1, 1, 1] + [0] * 8
    print(red, "29 reaches the same two links")
