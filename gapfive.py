"""Check all choices of the two active red moves in the five-vertex transfer."""

from itertools import combinations


def edge(u, v):
    assert u != v
    return frozenset((u, v))


def check(m):
    assert m >= 5 and m % 2 == 1
    n = m + 5
    x, y, z = 0, m + 3, m + 4
    vertices = set(range(n))
    active = vertices - {y, z}
    board = {edge(i, j) for i, j in combinations(vertices, 2)}
    special = edge(x, z)
    moves = {e for e in board if e <= active} | {special}
    counts = [0, 0, 0]
    for first in moves:
        p, q = sorted(active - first - {x})[:2]
        initial = edge(p, q)
        for second in moves - {first, initial}:
            reds = {first, second}
            w = min(active - first - second - initial - {x})
            if special in reds:
                counts[0] += 1
                v = x
                other = next(iter(reds - {special}))
                pair = initial if other & {v, p, q} else edge(min(other), w)
            elif first & second:
                counts[1] += 1
                v = next(iter(first & second))
                pair = initial if v == x else edge(x, w)
            else:
                counts[2] += 1
                v = x if x in first | second else min(first)
                other = second if v in first else first
                pair = initial if other & initial else edge(min(other), w)
            assert v in active and v not in pair
            core = active - pair - {v}
            assert len(core) == m
            opening = edge(*sorted(core)[:2]) if pair == initial else initial
            assert opening <= core
            red = reds | {edge(x, y)}
            blue = {edge(y, z), pair, opening}
            assert len(red) == len(blue) == 3 and not red & blue
            inside = {e for e in board if e <= core}
            assert inside & (red | blue) == {opening}
            free = board - inside - red - blue
            splits = []

            def split(a, b):
                free.remove(a)
                free.remove(b)
                splits.append((a, b))

            for u in active - {x}:
                split(edge(y, u), edge(z, u))
            i, j = sorted(pair)
            for u in core | {v}:
                a, b = edge(i, u), edge(j, u)
                if a in free and b in free:
                    split(a, b)
            for u in core:
                for t in pair:
                    e = edge(t, u)
                    if e in free:
                        split(e, edge(v, u))
            if x in pair and edge(x, v) in reds:
                split(edge(v, w), special)
            if x in core:
                split(edge(v, x), special)
            spokes = [e for e in free if v in e]
            for a, b in zip(spokes[::2], spokes[1::2]):
                split(a, b)
            assert all(v in e or e == special for e in free)

            def bound(group):
                def weight(e):
                    return len(group & e)

                return (
                    sum(weight(e) for e in red | free)
                    - sum(weight(e) for e in blue - {opening})
                    + sum(abs(weight(a) - weight(b)) for a, b in splits)
                )

            assert bound({y, z}) <= 0
            assert bound(pair) <= 0
            assert bound({v}) <= 3
            assert all(bound({u}) <= 1 for u in core)
    assert sum(counts) == len(moves) * (len(moves) - 2)
    print(m, counts, sum(counts))


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    for order in (5, 7, 9, 11, 13, 15):
        check(order)
