"""Verification of the isolated-edge comparison and its two optional hub links."""

from itertools import product, combinations
from collections import Counter


def e(i, j):
    return min(i, j), max(i, j)


p = (1, 0, 4, 3, 2, 5, 6)
V = range(7)
whole = set(combinations(V, 2))
for x, A, B in product((-1, 1), (False, True), (False, True)):
    c = Counter(dict(enumerate((x, -x, -1, -1, 1, 1, 1))))
    red = {e(0, 1), e(0, 4), e(2, 3)}
    blue = {e(1, 4), e(0, 2), e(5, 6)}
    for use, i in ((A, 5), (B, 6)):
        if use:
            red.add(e(0, i))
            blue.add(e(1, i))
    for f in red:
        c.update(f)
    for f in blue:
        c.subtract(f)
    free = whole - red - blue
    first = {e(p[i], p[j]) for i, j in free}
    assert first - free == {e(0, 4), e(2, 3)}
    assert free - first == {e(3, 4), e(1, 2)}
    for sign in (-1, 1):
        d = Counter({i: c[i] + c[p[i]] for i in V})
        assert d == Counter({0: 1, 1: 1})
        d.subtract(e(0, 4))
        d.update(e(3, 4))
        for i in e(2, 3):
            d[i] += sign
        for i in e(1, 2):
            d[i] -= sign
        assert sorted(d.values())[-2:] == [0, 2]
print("verified 16 combinations")
