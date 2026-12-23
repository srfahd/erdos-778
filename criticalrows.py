"""Small independent check of the criterion in criticalrows.md."""

from functools import lru_cache
from itertools import combinations


@lru_cache(None)
def wins(p, q, v, special, rows, blue):
    if any(score > 1 and cap and not mask for score, mask, cap in rows):
        return False
    if not special and all(not mask for score, mask, cap in rows):
        scores = (p, q, v, 1) + tuple(score for score, mask, cap in rows)
        return max(scores) + min(scores) <= 0

    sign = -1 if blue else 1
    for bit, x, y in ((1, p + sign, q), (2, p, q + sign)):
        if special & bit:
            if wins(x, y, v + sign, special ^ bit, rows, not blue) == blue:
                return blue
        for i, (score, mask, cap) in enumerate(rows):
            if not (mask & bit) or i and rows[i] == rows[i - 1]:
                continue
            new = list(rows)
            new[i] = score + sign, mask ^ bit, cap
            if wins(x, y, v, special, tuple(sorted(new)), not blue) == blue:
                return blue
    return not blue


def exterior():
    games = failures = states = 0
    for size in range(2, 7):
        for j in range(2):
            for b in range(1, size - j):
                for f in range(1, size - j - b + 1):
                    d = size - j - b - f
                    rows = ((-1, 3, False),) * b + ((1, 3, False),) * f
                    rows += ((1, 3, True),) * d
                    for t in range(size % 2, size + 5, 2):
                        expected = b + t > d
                        assert wins(-1 - t, -1 + t, 3, 3 * j, rows, True) == expected
                        games += 1
                        failures += not expected
                        states += wins.cache_info().currsize
                        wins.cache_clear()
    print("exterior", games, failures, states)


def score(edges, blue, n):
    return tuple(
        sum((1 if j not in blue else -1) for j, edge in enumerate(edges) if i in edge)
        for i in range(n)
    )


def triples(edges, initial):
    heavy, light = set(), set()
    for blue in combinations(range(len(edges)), len(edges) // 2):
        inc = score(edges, blue, len(initial))
        z = tuple(t + x for t, x in zip(initial, inc))
        if max(z) + min(z) <= -2:
            (heavy if min(z) <= -4 else light).add(blue)
    return heavy, light


def forces(g, winning, first):
    def search(blue, free, turn):
        if not free:
            return tuple(sorted(blue)) in winning
        for e in free:
            new = blue | {e} if turn else blue
            if search(new, free - {e}, not turn) == turn:
                return turn
        return not turn

    return search(set(), set(range(g)), first)


def equality():
    # With a given free graph and a prescribed light completion,
    # recover the only possible present scores.
    n = 6
    seen = set()
    for g in (2, 4):
        for edges in combinations(combinations(range(n), 2), g):
            degrees = score(edges, (), n)
            for blue in combinations(range(g), g // 2):
                inc = score(edges, blue, n)
                for w in range(n):
                    initial = tuple(-x - 2 * (i == w) for i, x in enumerate(inc))
                    upper = [(l + x) // 2 for l, x in zip(degrees, initial)]
                    lower = [(l - x) // 2 for l, x in zip(degrees, initial)]
                    count = sum(u >= 1 or t >= 2 for u, t in zip(upper, lower))
                    bound = g - 1 + g // 2 + (-1 in upper)
                    assert count <= bound
                    if count != bound or (edges, initial) in seen:
                        continue
                    seen.add((edges, initial))
                    heavy, light = triples(edges, initial)
                    assert forces(g, heavy, True) or not forces(g, heavy | light, False)
    print("equality", len(seen))


def example():
    edges = ((0, 1), (0, 2), (0, 3), (1, 4), (2, 4), (3, 4))
    a, b = triples(edges, (-1, 0, 0, 0, -1))
    assert a == {(0, 1, 2), (3, 4, 5)}
    assert b == {(0, 1, 5), (0, 2, 4), (1, 2, 3), (0, 4, 5), (1, 3, 5), (2, 3, 4)}
    assert forces(6, a | b, False)
    assert not forces(6, a, True)
    assert not forces(6, b, True)
    print("example", len(a), len(b))


if __name__ == "__main__":
    exterior()
    equality()
    example()
