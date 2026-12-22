"""Count the covered pairs of red edges for a two-point score transfer."""

from collections import Counter
from itertools import combinations


V = set(range(12))
x, y = 0, 1
edges = set(combinations(sorted(V), 2))


def solve(red):
    d = Counter({x: 2, y: -2})
    for f in red:
        d.update(f)
    touched = set().union(*red)
    degree = Counter(i for f in red for i in f)
    for a in sorted(V - {x, y}):
        f = (y, a)
        if f not in red:
            continue
        d = Counter({x: 2, y: -2})
        d.update(f)
        assert d[y] + d[a] == 0
        left = V - set(f)
        assert sorted(d[v] for v in left) == [0] * 9 + [2]
        (other,) = red - {f}
        if set(other) <= left:
            assert other in edges - {f}
        else:
            mate = tuple(sorted(set(f) ^ set(other)))
            assert len(mate) == 2 and mate in edges - red
            d.update(other)
            d.subtract(mate)
            assert d[y] + d[a] == 0
            assert sorted(d[v] for v in left) == [0] * 9 + [2]
        return "marked ten"
    if y in touched:
        return "xy"
    if degree[x] == 2:
        return "two at x"
    t = min(V - touched - {x, y})
    pair = {y, t}
    left = V - pair
    assert (y, t) in edges - red and not touched.intersection(pair)
    d.subtract(pair)
    assert sum(d[v] for v in pair) == -4
    reserve = {(x, v) for v in sorted(left - touched - {x})[:2]}
    assert len(reserve) == 2 and reserve.isdisjoint(red)
    assert max(Counter(v for f in red | reserve for v in f).values()) <= 3
    assert all(d[v] == degree[v] + 2 * (v == x) for v in left)
    return "negative pair"


counts = Counter(solve({a, b}) for a, b in combinations(sorted(edges), 2))
print(counts)
assert counts == {
    "negative pair": 1440,
    "marked ten": 605,
    "xy": 55,
    "two at x": 45,
}
