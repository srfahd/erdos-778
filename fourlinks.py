"""Verify the reduction to two 8B moves after 17/57 28/12."""

from collections import Counter
from itertools import combinations


def edge(i, j):
    return tuple(sorted((i, j)))


def edges(s):
    return set(combinations(sorted(s), 2))


def parse(text):
    return [edge(int(a, 18), int(b, 18)) for a, b in text.split()]


def signs(tokens):
    assert set(tokens) <= edges(range(18)) and len(tokens) == len(set(tokens))
    d = Counter()
    for i, f in enumerate(tokens):
        (d.subtract if i % 2 else d.update)(f)
    return d


def check_model(holes, split, test):
    assert len(holes) == 5 and len(split) == 2 and holes.isdisjoint(split)
    assert all(1 in f for f in split)
    assert test in ("12", "24", "25", "26", "27")
    assert set(parse("01 03 13 14 16 45 " + test)) == holes | set(split)


def tables():
    for text, extra, test in (
        ("14 45", "12 16", "12"),
        ("16 45", "12 14", "12"),
        ("24 45", "14 16", "24"),
        ("26 45", "14 16", "26"),
    ):
        check_model(set(parse("01 03 13 " + text)), parse(extra), test)
    shapes = set()
    for text, sixth, image, extra, test in (
        ("23 45 67", "02", "16302745", "01 14", "27"),
        ("23 24 56", "02", "3012645", "01 14", "12"),
        ("23 24 25", "03", "304125", "01 16", "24"),
        ("23 34 45", "02", "301452", "01 16", "25"),
        ("23 24 34", "02", "45103", "12 16", "12"),
    ):
        holes = set(parse(text))
        shapes.add(degrees(holes))
        assert {0, 1}.isdisjoint(set().union(*holes))
        assert len(set(image)) == len(image)
        holes.update(parse("01 " + sixth))
        assert len(holes) == 5 and (0, 1) in holes and sixth[0] == "0"
        target = {edge(int(image[i]), int(image[j])) for i, j in holes}
        check_model(target, parse(extra), test)
    assert len(shapes) == 5
    return shapes


def degrees(holes):
    return tuple(sorted(Counter(i for f in holes for i in f).values()))


T = {0, 1, 3}
triangle = edges(T)
V = set(range(18))
fourteen = V - {4, 5, 6, 7}
twelve = fourteen - {2, 11}
X = 18
links = {(i, X) for i in T}
reply = (8, X)
opening = parse("01 02 13 14 03 23 15 45 46 16 17 57 28 12")
used = edges({0, 1, 2, 3}) | {(2, 8)}


def prefix():
    d = signs(opening)
    assert set(opening) & edges(fourteen) == used
    assert (d[4] + d[6], d[5] + d[7]) == (-1, -1)
    assert all(d[i] == int(i in T | {8}) - 2 * (i == 2) for i in fourteen)
    free = edges(V) - set(opening) - edges(fourteen)
    assert set(parse("47 56 67")) <= free
    free -= set(parse("47 56 67"))
    for i, j in [(4, 6), (5, 7)]:
        for v in fourteen:
            pair = {edge(i, v), edge(j, v)}
            assert not (free & pair) or pair <= free
            free -= pair
    assert not free
    return d


def earlier():
    orbits = Counter()
    for red in edges(fourteen) - used:
        b = set(red) - T
        if not T.intersection(red) and 2 not in red:
            orbits["89" if 8 in red else "9A"] += 1
            continue
        if 8 in red:
            orbits["08"] += 1
            t = next(iter(T & set(red)))
            other = min(T - {t})
            blue = edge(8, other)
            pairs = [(t, 2)]
        else:
            orbits["29" if 2 in red else "09"] += 1
            u = next(iter(b - {2}))
            blue = edge(8, u)
            t = min(T & set(red), default=0)
            pairs = [(t, 2), blue]
        d = signs(opening + [red, blue])
        assert all(d[i] + d[j] == 0 for i, j in pairs)
        label = {v: k for k, p in enumerate(pairs, 18) for v in p}
        left = fourteen - label.keys()
        exterior = edges(fourteen) - used - {red, blue} - edges(left)
        types = Counter(edge(label.get(i, i), label.get(j, j)) for i, j in exterior)
        assert all(z % 2 == 0 for z in types.values())
        holes = edges(left) & (used | {red, blue})
        if 8 in red:
            assert holes == edges(T - {t}) | {blue} and len(left) == 12
            assert all(d[i] == int(i in T - {other} or i == 8) for i in left)
        else:
            assert holes == edges(T - {t}) and len(left) == 10
            assert all(d[i] == int(i in T) for i in left)
    assert orbits == {"08": 3, "09": 27, "29": 9, "89": 9, "9A": 36}
    print(orbits)


def ordinary(holes):
    unused = twelve - set().union(*holes)
    assert len(unused) >= 2
    i, j = sorted(unused)[:2]
    ten = twelve - {i, j}
    assert len(ten) == 10 and holes <= edges(ten)
    assert all(edge(i, w) not in holes and edge(j, w) not in holes for w in ten)
    outside = holes - triangle
    assert triangle <= holes and len(outside) == 2
    assert sum(bool(T & set(f)) for f in outside) <= 1
    # The two extra edges meet or are disjoint, and either zero or one touches T.
    assert len(set().union(*outside)) in (3, 4)


def mixed(e, spoke, further=None):
    assert set(e).isdisjoint(T) and len(T & set(spoke)) == 1
    assert {e, spoke} <= edges(twelve) - triangle
    if further is not None:
        assert further in edges(twelve) - triangle - {e, spoke}
    return "A" if set(e) & set(spoke) else "B"


def check(e, shapes):
    played = opening + [e, (2, 11)]
    d = signs(played)
    assert d[2] + d[11] == -4
    holes = triangle | {e}
    assert set(played) & edges(twelve) == holes
    assert all(d[i] == sum(i in f for f in holes) - (i in T) + (i == 8) for i in twelve)
    free = edges(fourteen) - set(played) - edges(twelve)
    assert free == {edge(11, i) for i in twelve} | {
        edge(2, i) for i in twelve - T - {8}
    }
    moves = (edges(twelve) - holes) | links | {reply}
    assert len(moves) == 66
    counts, later = Counter(), Counter()
    for red in moves:
        if red == reply:
            counts["open"] += 1
            continue
        if red in links:
            counts["first link"] += 1
            assert len(links - {red}) == 2
            for g in edges(twelve) - holes:
                ordinary(holes | {g})
            continue
        more = holes | {red}
        if T & set(red):
            counts[mixed(e, red)] += 1
            continue
        counts["outside"] += 1
        for g in (edges(twelve) - more) | links:
            if g in links:
                ordinary(more)
                later["link"] += 1
            elif T & set(g):
                later[mixed(e, g, red)] += 1
            else:
                extra = {e, red, g}
                assert len(extra) == 3 and degrees(extra) in shapes
                assert len(twelve - T - set().union(*extra)) >= 3
                later["corner"] += 1
    assert counts == {"open": 1, "first link": 3, "A": 6, "B": 21, "outside": 35}
    assert sum(later.values()) == 35 * 64
    print(e, counts, later)


if __name__ == "__main__":
    prefix()
    earlier()
    shapes = tables()
    for e in parse("89 9A"):
        check(e, shapes)


def decode(s):
    return tuple("0123456789ABXP".index(c) for c in s)


def continue_after_8B():
    # tag, red, blue, withdrawal, test, images of model 0..6, outstanding splits
    strategy = """
    B 03 46 46 24 1072385 055P 1X2X 3738
    B 04 67 67 26 1082453 0338 1X2X
    B 06 67 67 25 1042358 0335 080P 1X2X
    B 13 2X 02 12 1367458 171X 3436 3738
    B 14 2X 02 12 4165378 1337 1516 181X
    B 16 2X 02 12 1376458 131X 3436 3738
    B 1X 2X 02 12 1367458 1317 3436 3738
    B 34 1X 01 12 4365278 2335 272X 3638
    B 36 1X 01 12 4365278 2334 272X 3538
    B 46 1X 01 12 4526378 252X 3537 5658
    B 67 1X 01 12 3452678 2334 242X 4648
    A 05 67 67 24 1042385 0338 1X2X
    A 14 2X 02 24 1456378 161X 3537 4648
    A 15 2X 02 24 1465378 141X 3637 4548
    A 1X 2X 02 24 1456378 1416 3537 4648
    A 45 1X 01 12 4365278 2335 272X 3638
    A 56 1X 01 12 4372568 2335 242X 3738
    C 03 23 12 12 0345678 0567 3638
    C 04 23 12 12 3405678 4546 4867
    C 06 67 67 24 0142358 0P18 1X2X
    C 14 2X 02 12 4351678 1X67 3638
    C 16 2X 02 12 1346578 1X57 3638
    C 1X 2X 02 12 1345678 1567 3638
    C 23 03 01 407 34782695 2426 2XXP
    C 24 1X 01 24 2456378 262X 373P 4648
    C 26 1X 01 24 2456378 242X 373P 4648
    C 2X 1X 01 24 2456378 2426 373P 4648
    C 36 03 01 24 2457368 2427 2XXP 4748
    C 45 1X 01 12 4365278 2336 272X 383P
    C 46 1X 01 12 4356278 2336 272X 383P
    C 67 1X 01 12 4352678 2336 242X 383P
    """
    C = set(range(12))
    x, p = 12, 13
    for tag in ("A", "B", "C"):
        former = decode("45" if tag == "B" else "34")
        holes = edges({0, 1, 2}) | {former}
        root = edges(C) - holes | {(1, x), (2, x)}
        assert len(root) == 64
        classes = [
            {0},
            {1, 2},
            {3},
            set(former) - {3},
            C - set(range(4)) - set(former),
            {x},
        ]

        def orbit(f):
            return tuple(len(set(f) & part) for part in classes)

        initial = Counter({1: 1, 2: 1, 3: 2, x: -4})
        initial.update(former)
        if tag == "C":
            root -= {(3, 5), (1, 3)}
            initial.update((3, 5))
            initial.subtract((1, 3))
            classes = [{0}, {1}, {2}, {3}, {4, 5}, set(range(6, 12)), {x}]
            assert len(root) == 62
        done = set()
        for row in strategy.strip().splitlines():
            kind, red, blue, pair, test, images, *splits = row.split()
            if kind != tag:
                continue
            r, b, (u, v), m = map(decode, (red, blue, pair, images))
            assert r in root and b in root - {r} and edge(u, v) in {r, b} | holes
            assert orbit(r) not in done
            done.add(orbit(r))
            ten = C - {u, v}
            assert len(ten) == 10 and set(m) <= ten and len(set(m)) == len(m)
            assert test in ("12", "24", "25", "26", "407")
            model = "01 04 07 14 45" if test == "407" else "01 03 13 14 16 45 " + test
            target = {edge(m[i], m[j]) for i, j in parse(model)}
            free = root - {r, b}
            board = edges(ten) - target
            assert len(board) == (40 if test == "407" else 38) and board <= free

            def project(f):
                return edge(*(p if j in (u, v) else j for j in f))

            d = initial.copy()
            d.update(r)
            d.subtract(b)
            d[p] = d[u] + d[v]
            ext = Counter(map(project, free - board))
            rest = {f for f, n in ext.items() if n % 2}
            for tok in splits:
                a, b = decode(tok[:2]), decode(tok[2:])
                assert a != b and {a, b} <= rest
                rest -= {a, b}
                for i in ten | {x, p}:
                    d[i] += abs(a.count(i) - b.count(i))
            assert not rest and d[p] <= 0 and d[x] <= -4
            for i in ten:
                demand = 2 if i == m[1] and test != "407" else 3
                assert d[i] + sum(i in f for f in board) - 2 * demand <= 3
        left = {f for f in root if orbit(f) not in done}
        expected = set() if tag != "A" else {(0, 4)} | {f for f in root if 3 in f}
        assert left == expected
        print(
            tag,
            len(done),
            "rows,",
            len(root) - len(left),
            "covered,",
            len(left),
            "others",
        )


if __name__ == "__main__":
    continue_after_8B()
