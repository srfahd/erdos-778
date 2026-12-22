"""Verify the continuation after 03/13 in branch A of fourlinks."""

from collections import Counter
from itertools import combinations

TABLE = """
- 04 56 56 D1 10234 1X2X
- 05 46 46 D1 10235 1X2X 353P
- 14 56 56 D1 01234 1X2X
- 15 46 46 D1 01235 1X2X 353P
- 24 1X 01 24 2456378 262X 3537 4648
- 25 1X 01 24 2465378 242X 3637 4548
- 2X 1X 01 24 2456378 2426 3537 4648
- 35 23 12 12 0345678 0567 3638
- 45 56 56 D1 01234 144P 1X2X
- 56 23 12 12 3074568 0405 0708
L 04 56 56 D1 10234
L 05 26 26 407 31780594 0P1P
L 24 05 05 507 34782196 1P2P 363P
L 25 04 04 24 2165378 1518 1P2P 3637
L 35 23 02 12 1345678 1567 3638
L 45 23 02 12 3451678 1446 4867
L 56 23 02 12 3174568 1415 1718
S 04 36 56 D2 10234 PP 1X2X
S 05 15 15 407 30782694 262P 2XXP
S 06 1X 15 407 32780694 0PPP 2X2P
S 14 36 56 D2 03214 PP 1X2X
S 15 05 05 407 31782694 1X2X 262P
S 16 25 05 407 32781694 1X2X 1PPP
S 24 1X 01 407 34782695 262X
S 25 1X 01 407 35782694 262X
S 26 1X 01 407 34782695 242X
S 2X 1X 01 407 34782695 2426
S 36 37 57 W9 012346 PP 1X2X
S 45 1X 01 12 4365278 272X 3638
S 46 1X 01 12 4356278 272X 3638
S 56 1X 01 12 2347568 272X 3738
S 67 1X 01 12 2345678 252X 3638
LS 04 15 15 D1 20634 060P 262P
LS 05 15 15 12 0342678 2P67 3638
LS 06 14 14 407 32780695 0P2P
LS 36 37 57 W9 012346 PP
LS 45 06 06 15 4385127 1P2P 373P
LS 46 05 05 12 1372468 1P2P 3738
LS 56 04 04 12 1372568 1P2P 3738
LS 67 04 04 12 1352678 1P2P 3638
"""


def edge(i, j):
    return tuple(sorted((i, j)))


def clique(vertices):
    return set(combinations(sorted(vertices), 2))


def decode(token):
    return tuple("0123456789ABXP".index(c) for c in token)


def parse(text):
    return {decode(f) for f in text.split()}


def model(test):
    base = "01 02 03 12 13 14 34"
    if test == "D1":
        return parse(base), {0, 1}
    if test == "D2":
        return parse(base + " 23"), {0, 1, 3}
    if test == "W9":
        return parse("01 02 03 12 13 23 34 35"), {0, 1, 3}
    if test in ("407", "507"):
        return parse("01 07 14 45 " + ("04" if test == "407" else "05")), set()
    assert test in ("12", "15", "24")
    return parse("01 03 13 14 16 45 " + test), {1}


V = set(range(12))
X, P = 12, 13
initial = clique(V) - parse("01 02 12 34") | parse("1X 2X")
scores = Counter({1: 1, 2: 1, 3: 3, 4: 1, X: -4})
assert len(initial) == 64


def played(free, d, red, blue):
    assert red in free and blue in free - {red}
    q = d.copy()
    q.update(red)
    q.subtract(blue)
    return free - {red, blue}, q


def verify(free, d, row):
    _, red, blue, pair, test, labels, *extras = row.split()
    r, b, (u, v), m = map(decode, (red, blue, pair, labels))
    assert u in V and v in V and u < v
    remaining, q = played(free, d, r, b)
    ten = V - {u, v}
    q[P] = q[u] + q[v]
    assert set(m) <= ten and len(set(m)) == len(m)
    holes, reduced = model(test)
    board = clique(ten) - {edge(m[i], m[j]) for i, j in holes}
    assert board <= remaining
    types = Counter(
        edge(*(P if i in (u, v) else i for i in f)) for f in remaining - board
    )
    for token in extras:
        a, b = decode(token[:2]), decode(token[2:])
        assert len(a) == 2 and len(b) in (0, 2)
        types[a] -= 1
        if b:
            types[b] -= 1
        for i in ten | {X, P}:
            q[i] += abs(a.count(i) - b.count(i))
    assert all(n >= 0 and n % 2 == 0 for n in types.values()), (row, types)
    assert q[X] <= -4 and q[P] <= 0
    for i in ten:
        demand = 2 if i in {m[j] for j in reduced} else 3
        assert q[i] + sum(i in f for f in board) - 2 * demand <= 3


def check(tag):
    free, d = played(initial, scores, decode("03"), decode("13"))
    actions = {"L": ("1X", "2X"), "S": ("23", "35")}
    for code in tag.replace("-", ""):
        free, d = played(free, d, *map(decode, actions[code]))
    groups = []
    if "L" in tag:
        groups.append({0, 1, 2} if "S" in tag else {0, 1})
    groups.append(set(range(6 if "S" in tag else 5, 12)))
    for group in groups:
        for i, j in combinations(sorted(group), 2):
            assert d[i] == d[j]
            swap = {i: j, j: i}
            assert free == {edge(swap.get(a, a), swap.get(b, b)) for a, b in free}

    def orbit(f):
        return tuple(sorted(next((min(g) for g in groups if i in g), i) for i in f))

    covered = set()
    for code, (red, blue) in actions.items():
        if code not in tag:
            r, b = decode(red), decode(blue)
            assert r in free and b in free - {r}
            assert sum(orbit(f) == orbit(r) for f in free) == 1
            covered.add(orbit(r))
    count = 0
    for line in TABLE.strip().splitlines():
        name, red, *_ = line.split()
        if name != tag:
            continue
        verify(free, d, line)
        k = orbit(decode(red))
        assert k not in covered
        covered.add(k)
        count += 1
    assert covered == set(map(orbit, free))
    print(tag, count, "terminal rows for", len(free), "moves including continuations")


if __name__ == "__main__":
    for tag in ("-", "L", "S", "LS"):
        check(tag)
