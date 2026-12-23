"""Linked games in the 26 and 46 branches at orders nineteen and twenty."""

from itertools import combinations
from collections import Counter

ROWS = """
:26
04 05 04 15 23 L
05 56 02 14 56 L
06 36 02 14 J
07 05 15 23 46 Q
16 67 12 45 67 Q
17 07 07 14 23 L
24 56 12 56 J
25 56 02 14 56 L
27 56 12 47 56 Q
46 47 12 46 57 Q
47 05 15 23 47 L
56 67 02 45 67 Q
57 06 06 14 23 Q
67 56 12 47 56 Q
78 05 15 23 46 Q
:alt
04 35 02 15 J
05 36 02 14 36 L
06 67 02 45 67 Q
07 05 15 23 46 Q
16 47 12 46 57 Q
17 57 12 46 57 Q
24 05 15 23 J
25 06 06 14 23 L
26 47 12 46 57 Q
27 05 15 23 46 L
47 67 02 45 67 Q
56 67 02 45 67 Q
57 06 06 14 23 Q
67 ?
78 05 15 23 46 Q
:start
04 05 05 23 46 L
05 06 06 23 45 L
07 05 15 23 46 Q
12 04 14 23 K
17 ?
24 04 14 23 K
25 ?
27 17 02 17 B
47 57 02 46 57 Q
56 05 05 23 46 L
57 06 06 14 23 Q
78 05 05 14 23 Q
:25
04 05 14 23 J
05 06 06 23 45 L
06 56 02 14 56 L
07 06 16 23 45 Q
12 17 02 45 67 Q
17 07 07 14 23 L
26 56 02 14 56 L
27 05 05 27 34 Q
47 07 07 14 23 L
56 06 06 23 45 L
57 67 02 45 67 Q
67 05 05 14 23 Q
78 05 05 14 23 Q
:12
04 05 05 23 46 Q
05 06 06 23 45 Q
07 57 02 46 57 Q
08 37 02 14 37 L
18 78 12 45 78 Q
24 05 05 23 46 Q
25 05 05 23 46 Q
27 57 02 46 57 Q
28 07 07 14 23 L
47 57 02 46 57 Q
48 ?
56 05 05 23 46 Q
57 67 02 45 67 Q
58 07 07 14 23 Q
78 ?
89 07 07 14 23 Q
"""
paths = {
    "26": "2612",
    "alt": "4612",
    "start": "4616",
    "25": "4616 2524",
    "12": "4616 1712",
}


def edge(i, j):
    return tuple(sorted((i, j)))


def dec(t):
    return tuple(map(int, t))


def clique(S):
    return set(combinations(sorted(S), 2))


def play(free, d, red, blue):
    for f, sign in ((red, 1), (blue, -1)):
        assert f in free
        free.remove(f)
        for i in f:
            d[i] += sign


def terminal(free, d, pairs, tag, m):
    n = len(d)
    rep = list(range(n))
    for j, p in enumerate(pairs, n):
        for i in p:
            assert rep[i] == i
            rep[i] = j
    V = set(range(n)) - set().union(*pairs)
    holes = clique(V) - free
    t = Counter()
    for i, v in enumerate(d):
        t[rep[i]] += v
    types = Counter(edge(rep[u], rep[v]) for u, v in free - clique(V))
    odd = [f for f, v in types.items() if v % 2]
    assert all(f[1] >= n for f in types)
    if tag in ("K", "Q"):
        if odd:
            a, b = odd
            for i in set(a + b):
                t[i] += abs(a.count(i) - b.count(i))
        if tag == "K":
            assert len(V) == m + 4 and not holes and all(t[i] <= 0 for i in V)
        else:
            assert len(V) == m + 2
            (g,) = holes
            assert all(t[i] <= int(i in g) for i in V)
    elif tag in ("J", "L"):
        ((b, X),) = odd
        assert b in V and t[X] <= -1
        t[b] += 1
        if tag == "J":
            assert len(V) == m + 4
            (g,) = holes
            assert all(t[i] <= int(i in g) for i in V)
        else:
            assert len(V) == m + 2 and not holes
            assert any(all(t[i] <= 2 * int(i == a) for i in V) for a in V)
    else:
        assert tag == "B" and len(V) == m + 4
        assert holes == {(4, 5), (4, 6)}
        assert set(odd) == {(i, n + 1) for i in (3, 4, 5, 6)}
        assert all(t[i] == int(i == 3) - int(i == 4) for i in V)
    assert all(t[i] <= 0 for i in range(n, n + len(pairs)))


def table(m, key):
    n = m + 8
    V = set(range(n))
    free, d = clique(V), [0] * n
    for p in ("0102 1314 0323 1545 " + paths[key]).split():
        play(free, d, dec(p[:2]), dec(p[2:]))
    start = min(i for i in V if all(i not in f for f in clique(V) - free))
    assert start == (8 if key == "12" else 7)
    rows = {}
    for line in ROWS.split(":" + key + "\n")[1].split(":")[0].strip().splitlines():
        red, *data = line.split()
        assert dec(red) not in rows
        rows[dec(red)] = data
    count, seen = Counter(), set()
    for f in sorted(free):
        p = list(range(n))

        def swap(i, j):
            p[i], p[j] = p[j], p[i]

        if 3 in f:
            swap(0, 3)
        if key in ("start", "12") and 6 in f and 5 not in f:
            swap(5, 6)
        for j, i in enumerate((v for v in f if v >= start), start):
            swap(j, p.index(i))
        image = lambda e: edge(*(p[i] for i in e))
        assert free == set(map(image, free)) and d == [d[i] for i in p]
        red = edge(*(p.index(i) for i in f))
        seen.add(red)
        data = rows[red]
        if data == ["?"]:
            if key == "start":
                nxt = {(1, 7): ("12", "12"), (2, 5): ("25", "24")}[red]
                assert (
                    paths[nxt[0]] == paths[key] + " " + "".join(map(str, red)) + nxt[1]
                )
                assert image(dec(nxt[1])) in free - {f}
                count[nxt[0]] += 1
            else:
                assert (key, red) in {("alt", (6, 7)), ("12", (4, 8)), ("12", (7, 8))}
                count["open"] += 1
            continue
        blue, *labels, tag = data
        moves, scores = free.copy(), d.copy()
        play(moves, scores, f, image(dec(blue)))
        terminal(moves, scores, [image(dec(p)) for p in labels], tag, m)
        count[tag] += 1
    assert seen == set(rows)
    print(n, key, len(free), dict(count))


if __name__ == "__main__":
    for m in (2, 11, 12):
        for key in paths:
            table(m, key)
