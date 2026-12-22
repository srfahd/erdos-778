"""Terminal examples satisfying the opening pairs and score bounds in cap.md.

These are not claimed to be plays against the certified blue replies.
Run with Python 3.10+ without -O.
"""

from collections import Counter
from itertools import combinations


def realize(degrees):
    remaining = dict(enumerate(degrees))
    result = set()
    while remaining:
        i, *others = sorted(remaining, key=lambda a: (-remaining[a], a))
        d = remaining.pop(i)
        assert 0 <= d <= len(others)
        for j in others[:d]:
            remaining[j] -= 1
            result.add(tuple(sorted((i, j))))
    return result


for k in (1, 2, 3):
    # The first ten vertices form the core, vertex zero is marked.
    degrees = [4] * (4 + k) + [5] * (6 - 2 * k) + [6] * k
    red = realize(degrees)
    assert len(red) == 23
    for i, d in enumerate(degrees):
        assert sum(i in e for e in red) == d
        assert 2 * d - 9 + 2 * (i == 0) <= 3

    # First row of the transfer table. Opening red ux, blue uv,
    # red vx, blue xb. Choose the orientations of the remaining pairs.
    u, v, x, b = 10, 11, 12, 13
    red.update([(u, x), (v, x)])
    for i in [*range(10), b]:
        red.add(tuple(sorted((i, u if i < 5 else v))))
    for i in range(10):
        red.add((i, x if i < 5 else b))
    blue = set(combinations(range(14), 2)) - red
    assert len(red) == 46 and len(blue) == 45
    assert (u, v) in blue and (x, b) in blue
    for i in [*range(10), b]:
        assert sum(tuple(sorted((i, j))) in red for j in (u, v)) == 1
    for i in range(10):
        assert sum((i, j) in red for j in (x, b)) == 1

    counts = Counter(sum(i in e for e in red) for i in range(14))
    assert counts == {8: k, 7: 8 - 2 * k, 6: 6 + k}
    print(k, sorted(counts.items()))
