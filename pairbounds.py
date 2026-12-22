"""Bounds for a pair of exceptions in the twelve-vertex game."""

from collections import Counter
from itertools import combinations

V = set(range(12))
missing = {(0, 1), (0, 3), (1, 3), (1, 4), (4, 5), (1, 6)}
neighbors = {v: {u for u in V if tuple(sorted((u, v))) in missing} for v in V}
symbol = "0123456789AB"


def rep(i, j):
    a, b = sorted(0 if v == 3 else v if neighbors[v] else 2 for v in (i, j))
    if a == b:
        a, b = (0, 3) if a == 0 else (10, 11)
    return symbol[a] + symbol[b]


bounds = {}
sizes = Counter()
for i, j in combinations(range(12), 2):
    r = rep(i, j)
    sizes[r] += 1
    bound = sum(len(neighbors[v]) - 2 * (v == 1) for v in (i, j))
    bound += 2 * ((i, j) not in missing)
    for k in V - {i, j}:
        bound += (k in neighbors[i]) != (k in neighbors[j])
    assert bound <= 8
    assert bounds.setdefault(r, bound) == bound
assert len(bounds) == 17 and sum(sizes.values()) == 66
for r in sorted(bounds):
    print(r, sizes[r], bounds[r])
