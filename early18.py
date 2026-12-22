"""Check the continuation after 17/57 18/2B, with 1 renamed 0."""

from collections import Counter
from functools import lru_cache
from itertools import combinations

TABLE = """
O 14 05 56 407 02781493
O 34 05 56 12 1072348
O 45 06 67 12 1032458
S 06 07 57 12 1032486
S 13 15 15 407 02783694
S 14 15 15 407 02784693
S 15 25 25 407 03781694
S 16 13 35 407 02781694
S 1X 2X 25 407 03781694
S 34 06 56 15 1082347
S 35 06 56 24 1072384
S 36 06 56 24 1072384
S 45 06 56 24 1072483
S 46 06 56 24 1072483
S 56 06 56 12 1032478
S 67 06 56 12 1032784
L 04 05 25 407 03781694
L 13 23 23 407 04781596
L 14 05 56 407 02781493
L 23 04 45 202 61203
L 24 05 56 407 01782493
L 34 05 25 24 3064178
L 45 06 26 12 0173458
R 04 05 25 407 03781694
R 14 23 23 407 14780596
R 1X 23 23 407 04781596
R 24 05 56 101 21403
R 34 05 25 407 30781694
R 45 06 26 12 0173458
"""
P, X = 12, 13
V = set(range(12))


def decode(s):
    return tuple("0123456789ABPX".index(i) for i in s)


def edge(a, b):
    return (a, b) if a <= b else (b, a)


def clique(U):
    return set(combinations(sorted(U), 2))


def parse(s):
    return {decode(f) for f in s.split()}


def play(pos, s, amount):
    F, d = pos
    a = decode(s)
    assert a in F
    u = d.copy()
    for i in a:
        u[i] += amount
    return F - {a}, u


def prefix():
    moves = "01 02 13 14 03 23 15 45 46 16 17 57 18 2B".split()
    pos = (clique(range(18)), Counter())
    for i, z in enumerate(moves):
        pos = play(pos, z, 1 - 2 * (i % 2))
    F, d = pos
    F.remove((4, 7))
    d.update([4, 7])
    pairs = [(4, 6), (5, 7), (2, 11)]
    assert [d[i] + d[j] for i, j in pairs] == [0, 0, -4]
    u = [1, 0, 3, 8, 9, 10] + list(range(12, 18))
    lab = {a: i for i, a in enumerate(u)}
    for q, pair in enumerate(pairs):
        for a in pair:
            lab[a] = [14, 15, X][q]
    counts = Counter(edge(lab[a], lab[b]) for a, b in F)
    odd = {f for f, v in counts.items() if v % 2}
    assert odd == clique(V) - parse("01 02 12 03") | parse("1X 2X")
    s = Counter({i: d[v] for i, v in enumerate(u)})
    assert [s[i] for i in range(12)] == [3, 1, 1, 1] + [0] * 8
    return odd, s


@lru_cache(None)
def small(slack, free):
    if min(slack) < 0:
        return False

    def add(s, e, t):
        v = list(s)
        for i in e:
            v[i] += t
        return tuple(v)

    for f in free:
        s = add(slack, f, -1)
        if len(free) == 1:
            return min(s) >= 0
        if not any(small(add(s, g, 1), free - {f, g}) for g in free - {f}):
            return False
    return True


def check(pos, row):
    q, f, w, p, j, m = row.split()
    F, d = play(play(pos, f, 1), w, -1)
    a, b = decode(p)
    assert a < b and b < 12
    ten = V - {a, b}
    L = decode(m)
    assert len(set(L)) == len(L) and set(L) <= ten
    special = {
        "407": ("01 04 07 14 45", []),
        "101": ("01 02 03 12 13 14 34", [0, 1]),
        "202": ("01 02 12 13 23 34 24", [0, 2]),
    }
    if j in special:
        holes, reduced = special[j]
    else:
        assert j in ("12", "15", "24")
        holes, reduced = "01 03 13 14 16 45 " + j, [1]
    board = clique(ten) - {edge(L[a], L[b]) for a, b in parse(holes)}
    assert board <= F
    slack = [0] * 14
    slack[P] = -d[a] - d[b]
    slack[X] = -d[X]
    for i in ten:
        need = 3 - (i in {L[t] for t in reduced})
        slack[i] = 3 - d[i] - sum(i in f for f in board) + 2 * need

    def project(i):
        return P if i in (a, b) else i

    counts = Counter(edge(project(i), project(k)) for i, k in F - board)
    rest = frozenset(f for f, k in counts.items() if k % 2)
    assert small(tuple(slack), rest), row
    return len(rest)


O = prefix()
print("O", len(O[0]))
for q, r, b, n in [
    ("O", "", "", 4),
    ("S", "04", "05", 6),
    ("L", "1X", "2X", 4),
    ("R", "13", "2X", 4),
]:
    pos = play(play(O, r, 1), b, -1) if r else O
    F, d = pos

    def swap(f, i, k):
        return edge(*(k if t == i else i if t == k else t for t in f))

    swaps = [(i, i + 1) for i in range(n, 11)]
    if q in ("O", "S"):
        swaps.append((1, 2))
    for i, k in swaps:
        assert {swap(f, i, k) for f in F} == F and d[i] == d[k]

    def orbit(f):
        ans = {f}
        while True:
            new = ans | {swap(e, i, k) for e in ans for i, k in swaps}
            if ans == new:
                return ans
            ans = new

    seen = set()
    sizes = []
    for row in TABLE.strip().splitlines():
        if row[0] != q:
            continue
        z = orbit(decode(row.split()[1]))
        assert seen.isdisjoint(z)
        seen.update(z)
        sizes.append(check(pos, row))
    gap = {"O": parse("04 13 1X"), "R": parse("23")}.get(q, set())
    gap = {g for f in gap for g in orbit(f)}
    assert F - seen == gap, (q, F - seen)
    print(
        q,
        len(sizes),
        "rows",
        len(seen),
        "covered of",
        len(F),
        "largest auxiliary",
        max(sizes),
    )
