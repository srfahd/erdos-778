"""Check the alternative 48/68 and 58/78 and the 08/2B continuation."""

from early18 import X, check, clique, Counter, decode, edge, parse, play, O

TABLE48 = """
U 04 05 56 407 02781394
U 24 05 56 407 10782493
U 34 05 56 12 0172348
U 45 06 67 12 0132458
V 03 1X 56 101 21403
V 04 1X 56 101 21304
V 05 25 25 407 13780694
V 06 03 35 407 02781496
V 16 17 57 12 0132486
V 1X 2X 25 407 13780694
V 23 05 05 407 13782694
V 24 05 05 407 14782693
V 25 05 05 407 13782694
V 26 03 35 407 10782694
V 2X 1X 56 12 0132478
V 34 05 05 12 3164278
V 35 06 67 15 0182354
V 36 04 45 12 0172368
V 45 06 67 15 0182453
V 46 03 35 12 0172468
V 56 07 78 12 0132564
V 67 03 35 12 0142678
W 03 04 45 202 62103
W 04 05 56 407 02781394
W 14 05 05 407 13782694
W 23 04 45 202 60123
W 24 05 56 407 10782493
W 34 05 05 24 3164278
W 45 06 06 12 1273458
T 04 05 56 101 21304
T 14 45 45 202 60213
T 1X 04 45 202 60213
T 24 05 05 407 23781694
T 34 05 05 407 32781694
T 45 06 06 12 2173458
"""


def line(pos, moves):
    for i, f in enumerate(moves.split()):
        pos = play(pos, f, 1 - 2 * (i % 2))
    return pos


def retire(pos, a, b):
    F, d = pos
    assert edge(a, b) not in F and d[a] + d[b] <= 0
    for i in set().union(*F) - {a, b}:
        assert (edge(a, i) in F) == (edge(b, i) in F)
    return {f for f in F if a not in f and b not in f}, Counter(
        {i: s for i, s in d.items() if i not in (a, b)}
    )


def root(moves):
    F, d = line(
        (clique(range(18)), Counter()), "01 02 13 14 03 23 15 45 46 16 17 57 " + moves
    )
    assert d[4] + d[6] == d[5] + d[7] == -1
    F.remove((4, 7))
    d.update((4, 7))
    F.remove((5, 6))
    F.remove((6, 7))
    pos = retire(retire((F, d), 4, 6), 5, 7)
    assert pos[0] == clique(set(range(18)) - {4, 5, 6, 7}) - parse("01 02 03 13 23")
    assert pos[1] == Counter({0: 1, 1: 2, 2: -2, 3: 1})
    return pos


base = root("48 68")
assert base == root("58 78")
h, d28 = line(base, "28 12")
assert h == base[0] - parse("28 12")
assert d28 == Counter({0: 1, 1: 1, 2: -2, 3: 1, 8: 1})
U = clique(range(12)) - parse("01 02 12 13") | parse("1X 2X"), Counter(
    {0: 2, 1: 2, 2: 1, 3: 1}
)

F, d = retire(line(base, "12 18"), 0, 2)
assert d == Counter({1: 2, 3: 1, 8: -1}) and F == clique(
    {1, 3} | set(range(8, 18))
) - parse("13 18")
for red, pos in [("08", U), ("18", O), ("89", None)]:
    F, d = line(base, red + " 2B")
    assert d[2] + d[11] == -4
    keep = [1, 0, 3, 8, 9, 10] + list(range(12, 18))
    lab = {v: i for i, v in enumerate(keep)}
    lab[2] = lab[11] = X
    cnt = Counter(edge(lab[i], lab[j]) for i, j in F)
    odd = {f for f, n in cnt.items() if n % 2}
    t = Counter({lab[i]: d[i] for i in keep})
    if pos:
        assert (odd, t) == pos
    else:
        assert odd == clique(range(12)) - parse("01 02 12 34") | parse("1X 2X")
        assert t == Counter({0: 2, 1: 1, 2: 1, 3: 1, 4: 1})


def swap(f, i, k):
    return edge(*(k if t == i else i if t == k else t for t in f))


F, d = line(U, "1X 2X")
assert (
    {swap(f, 0, 1) for f in F},
    Counter({(1 - i if i < 2 else i): v for i, v in d.items()}),
) == line(O, "1X 2X")
assert line(U, "03 2X") == line(O, "13 2X")
assert line(U, "23 2X 03") == line(O, "13 2X 23")

for q, moves, n in [
    ("U", "", 4),
    ("V", "14 15", 6),
    ("W", "2X 1X", 4),
    ("T", "23 2X", 4),
]:
    pos = line(U, moves)
    F, d = pos
    for i in range(n, 11):
        assert d[i] == d[i + 1] and {swap(f, i, i + 1) for f in F} == F

    def orb(f):
        return tuple(min(i, n) for i in f if i != X) + ((X,) if X in f else ())

    seen = set()
    for row in TABLE48.strip().splitlines():
        if row[0] != q:
            continue
        f = decode(row.split()[1])
        assert orb(f) not in seen
        seen.add(orb(f))
        assert check(pos, row) <= 6
    gap = {f for f in F if orb(f) not in seen}
    assert gap == {
        f
        for f in F
        if orb(f)
        in {orb(e) for e in parse({"U": "03 14 1X 23 2X", "T": "03"}.get(q, ""))}
    }
    print(q, len(seen), "rows", len(F) - len(gap), "of", len(F))
