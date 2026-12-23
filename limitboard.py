"""Small instances of the incidence obstructions in limitboard.md."""

from functools import lru_cache


def read(edges):
    return [frozenset(map(int, token)) for token in edges.split()]


def check(moves, demand, maximum):
    n = len(demand)
    assert len(set(m for m in moves if len(m) == 2)) == sum(len(m) == 2 for m in moves)
    slack = tuple(sum(i in m for m in moves) - 2 * d for i, d in enumerate(demand))
    for x in range(1 << n):
        subset = {i for i in range(n) if (x >> i) & 1}
        d = sum(2 * demand[i] for i in subset) - sum(bool(subset & m) for m in moves)
        if len(subset) == n:
            assert d == maximum
        else:
            assert d < maximum
    return slack


def can_meet(moves, demand):
    @lru_cache(None)
    def visit(free, need, red):
        if not any(need):
            return True
        if not free:
            return False
        for j, move in enumerate(moves):
            if (free >> j) & 1:
                reduced = (
                    tuple(max(0, d - (i in move)) for i, d in enumerate(need))
                    if red
                    else need
                )
                if visit(free ^ (1 << j), reduced, not red) == red:
                    return red
        return not red

    # The first listed move is Bob's prescribed blue opening.
    result = visit((1 << len(moves)) - 2, demand, True)
    visit.cache_clear()
    return result


boards = [
    (read("01 02 03 12 13 0 2 3"), (2, 1, 1, 1)),
    (read("01 03 14 25 36 46 56 07 17 27 3 4 5 7"), (1,) * 8),
]
for moves, b in boards:
    t = check(moves, b, 2)
    assert t.count(0) == 1 and not can_meet(moves, b)
    print(len(b), len(moves), t)

for i, (left, b) in enumerate(boards):
    for right, c in boards[i:]:
        u = check(left, b, 2).index(0)
        v = check(right, c, 2).index(0)
        second = [frozenset(len(b) + x for x in m) for m in right]
        bridge = frozenset((u, len(b) + v))
        moves = [bridge] + left + second
        t = check(moves, b + c, 3)
        assert min(t) == 1
        assert all(m.isdisjoint(s) for m in left for s in second)
        # Each red reply leaves a previously checked side untouched.
        assert moves[1:] == left + second
        print(len(t), len(moves), t.count(2))
