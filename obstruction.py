"""Small exact minimax checks for obstruction.md, independent of the proof."""

from functools import lru_cache
from itertools import combinations_with_replacement


def oriented(a, b):
    # A witness hitting itself is allowed.
    return any(all(x + v >= 2 for v in a + b) for x in b) or any(
        all(x + v >= 2 for v in a) and all(x + v >= 4 for v in b) for x in a
    )


def failure(a, b):
    fa, fb = max(a) + min(a), max(b) + min(b)
    return (
        (fa >= 2 and fb >= 2)
        or (fa >= 2 and max(a) + min(b) >= 4)
        or (fb >= 2 and max(b) + min(a) >= 4)
    )


@lru_cache(None)
def force(goal, left, a, b):
    if goal == oriented and oriented(a, b):
        return True
    if left == 0:
        return goal(a, b)
    n = len(a)
    scores = a + b

    @lru_cache(None)
    def visit(free, red):
        if not free:
            t = [x + (1 if red & (1 << j) else -1) for j, x in enumerate(scores)]
            return force(goal, left - 1, tuple(sorted(t[:n])), tuple(sorted(t[n:])))
        bits = [1 << j for j in range(len(scores)) if free & (1 << j)]
        if len(bits) % 2:
            return all(visit(free - bit, red) for bit in bits)
        return any(visit(free - bit, red + bit) for bit in bits)

    result = visit((1 << len(scores)) - 1, 0)
    visit.cache_clear()
    return result


def vectors(n, bound, goal):
    for na in range(n + 1):
        nb = n - na
        if goal == failure and na * nb == 0:
            continue
        for parity in [0, 1]:
            values = [i for i in range(-bound, bound + 1) if i % 2 == parity]
            for a in combinations_with_replacement(values, na):
                for b in combinations_with_replacement(values, nb):
                    s = sum(a) + sum(b)
                    if s > 0 and (s == 4 or goal == oriented):
                        yield a, b


def check(n, bound, goal):
    todo = list(vectors(n, bound, goal))
    total = len(todo)
    for left in range(16):
        todo = [(a, b) for a, b in todo if not force(goal, left, a, b)]
        if not todo:
            break
    assert not todo, todo[:1]
    assert all(force(goal, left, a, b) for a, b in vectors(n, bound, goal))
    force.cache_clear()
    return total, left


if __name__ == "__main__":
    cases = [
        (2, 4, (36, 3), (5, 0)),
        (4, 4, (454, 8), (90, 4)),
        (6, 2, (230, 12), (58, 7)),
    ]
    for n, bound, one, two in cases:
        for goal, expected in [(oriented, one), (failure, two)]:
            pair = check(n, bound, goal)
            assert pair == expected
            print(goal.__name__, n, bound, *pair, flush=True)
