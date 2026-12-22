"""Verify the marked twelve after one triangle corner drops by two."""

from collections import Counter
from itertools import combinations

TABLE = """
03 04 05 25 12 3041678 67 0608 1PPP
03 14 25 25 407 03781496 1P 060P
03 23 45 45 444 0312
03 24 45 45 444 0312 232P
03 34 25 25 407 31780694 1P 060P
03 45 23 12 12 3067458 37 0406 0708
23 04 15 15 12 3042678 67 0608 0P2P
23 13 45 45 444 1302
23 14 35 35 12 0142678 67 0P2P 1618
23 24 15 15 12 3240678 67 0P2P 2628
23 34 15 15 12 0342678 67 0P2P 3638
23 45 16 16 12 3072458 07 0408 0P2P
34 03 36 56 12 1072348 PP 0708
34 04 45 35 12 1042678 67 0608
34 05 06 56 24 0241378 28 2337 3PPP
34 06 45 35 12 1062478 47 0408
34 23 45 45 24 0261378 28 3637
34 24 45 35 12 0241678 67 2628
34 25 46 46 15 0281357 27 233P
34 26 45 35 12 0261478 24 2847
34 36 45 45 24 0261378 28 2337
34 45 06 06 24 3524178 58 1517 1P2P
34 46 45 35 12 0172468 17 1418
34 56 36 56 12 0172348 17 1318
34 67 45 35 12 0142678 16 1418
"""


def decode(s):
    return tuple("0123456789ABP".index(i) for i in s)


def edge(i, j):
    return tuple(sorted((i, j)))


def clique(vertices):
    return set(combinations(sorted(vertices), 2))


P = 12
V = set(range(12))
T = clique({0, 1, 2})
start = clique(V) - T
scores = Counter({0: 2, 1: 2, 3: 2})
first_blue = {"03": "13", "23": "03", "34": "35"}


def check(initial, row):
    first, second, reply, pair, test, labels, *extras = row.split()
    r, b, (u, v), m = map(decode, (second, reply, pair, labels))
    assert r in initial and b in initial - {r} and u != v
    d = scores.copy()
    d.update(decode(first))
    d.subtract(decode(first_blue[first]))
    d.update(r)
    d.subtract(b)
    d[P] = d[u] + d[v]
    ten = V - {u, v}
    assert set(m) <= ten and len(set(m)) == len(m)
    need = {i: 3 for i in ten}
    if test == "444":
        assert len(m) == 4
        holes = clique(m)
        need[m[2]] = need[m[3]] = 2
    else:
        if test == "407":
            assert len(m) == 8
            model = "01 04 07 14 45"
        else:
            assert len(m) == 7 and test in ("12", "15", "24")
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
        f, g = decode(block[:2]), decode(block[2:])
        assert len(f) == 2 and len(g) in (0, 2)
        counts[f] -= 1
        if g:
            counts[g] -= 1
        for i in ten | {P}:
            d[i] += abs(f.count(i) - g.count(i))
    assert all(n >= 0 and n % 2 == 0 for n in counts.values())
    assert d[P] <= 0
    assert all(d[i] + sum(i in f for f in board) - 2 * need[i] <= 3 for i in ten)


untouched = {f for f in start if 3 not in f}
assert len(untouched) == 52
for f in untouched:
    fresh = min(V - {0, 1, 2, 3} - set(f))
    assert edge(3, fresh) in start - {f}
    assert max(Counter(i for g in T | {f} for i in g).values()) <= 3

for first, blue in first_blue.items():
    f, g = decode(first), decode(blue)
    assert f in start and g in start - {f}
    free = start - {f, g}
    assert len(free) == 61
    if first == "34":
        classes = [{0, 1}, {2}, {3}, {4}, {5}, set(range(6, 12))]
    else:
        classes = [{i} for i in range(4)] + [set(range(4, 12))]

    def orbit(h):
        return tuple(len(set(h) & c) for c in classes)

    checked = set()
    for row in TABLE.strip().splitlines():
        if not row.startswith(first):
            continue
        key = orbit(decode(row.split()[1]))
        assert key not in checked
        checked.add(key)
        check(free, row)
    assert checked == set(map(orbit, free))
    print(first, blue, len(checked), "rows covering", len(free), "moves")
