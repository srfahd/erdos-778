"""Small exact checks for exterior.md and rows.md. Run with Python 3.10+ without -O."""

from itertools import combinations
from itertools import combinations_with_replacement as cwr
from collections import Counter
from functools import lru_cache


@lru_cache(None)
def force(M, t):
    if not M:
        return all(x >= 0 for x in t)
    # no pruning
    for i, a in enumerate(M):
        rest = M[:i] + M[i + 1 :]
        if not any(
            force(
                rest[:j] + rest[j + 1 :], tuple(x - y + z for x, y, z in zip(t, a, b))
            )
            for j, b in enumerate(rest)
        ):
            return False
    return True


for d, n in [(3, 6), (4, 6), (5, 4)]:
    V = tuple(tuple(p.count(i) for i in range(d)) for p in cwr(range(d), 2))
    k = 0
    for h in range(2, n + 1, 2):
        for M in cwr(V, h):
            U = [a for a, m in Counter(M).items() if m % 2]
            for t in V:
                predicted = not U or (
                    len(U) == 2 and all(abs(x - y) <= z for x, y, z in zip(*U, t))
                )
                if force(M, t) != predicted:
                    print("fail", M, t, predicted)
                    raise ArithmeticError
                k += 1
    print("Dimension", d, "length through", n, "checked", k, "vector games")
    force.cache_clear()


def round_robin(r):
    size = 2 * r - 1
    pairs = set()
    for i in range(size):
        row = {tuple(sorted(((i - j) % size, (i + j) % size))) for j in range(1, r)}
        assert len(row) == r - 1 and {v for e in row for v in e} == set(range(size)) - {
            i
        }
        assert not pairs & row
        pairs.update(row)
    assert pairs == set(combinations(range(size), 2))

    # From zero scores, distribute the points in all possible ways.
    # A sorted state suffices only after ALL tournament pairs have been played.
    possible = {(0,) * size}
    for a, b in sorted(pairs):
        possible = {
            tuple(c + (i == v) for i, c in enumerate(p))
            for p in possible
            for v in (a, b)
        }
    states = {tuple(sorted(p)) for p in possible}
    for _ in range(2):
        states = {
            tuple(sorted(x + y for x, y in zip(p, h)))
            for p in states
            for h in choices(size)
        }
    for c in states:
        b = tuple(sorted((c[0] + 1,) + c[1:]))
        demand = sorted((max(0, r + 1 - x) for x in b), reverse=True)
        lengths = [2 * a for a in demand]
        if lengths[0]:
            lengths[0] -= 1
        lengths.sort(reverse=True)
        for k in range(size + 1):
            if k:
                assert 4 * sum(b[:k]) >= k * (k + 5) - 2
            for extra in (0, 1):
                q = k + extra
                assert sum(lengths[:k]) + extra <= q * (4 * r - q - 1) // 2
    print("Exterior", 2 * r, "checked", len(states), "final sorted row profiles")


@lru_cache(None)
def choices(size):
    # Bob deletes any remaining member, Alice takes the first available.
    def visit(rest, red):
        if len(rest) == 1:
            yield tuple(int(i in red) for i in range(size))
            return
        for b in rest:
            other = rest - {b}
            a = min(other)
            yield from visit(other - {a}, red | {a})

    return set(visit(set(range(size)), set()))


for r in (2, 3, 4):
    round_robin(r)
