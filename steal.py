"""Finite checks for the one-edge simulation in steal.md."""

from functools import lru_cache
from itertools import combinations


def check(ok):
    if not ok:
        raise ValueError("Invalid simulation or comparison")


def schedules(size, coupled=False):
    # Relabel the omitted red move 0, the first blue 1 and the other red 2.
    # Work with edge labels only. Their incidences are immaterial here.
    board = frozenset(range(size))

    @lru_cache(None)
    def walk(red, blue, rstar, bstar):
        left = board - red - blue
        virtual = board - rstar - bstar
        check(not (red & blue or rstar & bstar))
        check(left < virtual and len(virtual) == len(left) + 1)
        (h,) = virtual - left
        check(rstar == red - {0})
        check(bstar == (blue | {0}) - {h})
        if not left:
            if size % 2:
                check(len(rstar) == len(bstar))
                check(bstar | {h} == blue | {0})
            else:
                check(len(bstar) == len(rstar) + 1)
                check(rstar | {h} == (red - {0}) | {h})
            return 1
        if len(blue) == len(red):
            check(len(bstar) == len(rstar) + 1)
            return sum(walk(red | {e}, blue, rstar | {e}, bstar) for e in left)
        check(len(blue) + 1 == len(red) and len(bstar) == len(rstar))
        return sum(
            walk(red, blue | {f}, rstar, bstar | {e})
            for e in virtual
            for f in (left if e == h else {e})
        )

    if coupled:
        return walk(frozenset({0}), frozenset({1}), frozenset(), frozenset({0}))
    return walk(frozenset({0, 2}), frozenset({1}), frozenset({2}), frozenset({1}))


def compare(n):
    # Fix the omitted red edge 01 by symmetry. Include all possible final
    # colorings, whether or not a winning strategy can reach them.
    board = list(combinations(range(n), 2))
    e = board[0]
    odd = len(board) % 2
    total = strict = 0

    def scores(red):
        d = [1 - n] * n
        for i, j in red:
            d[i] += 2
            d[j] += 2
        return d

    for other in combinations(board[1:], (len(board) - 1) // 2):
        red = {e, *other}
        d = scores(red)
        for h in [None] if odd else set(board) - red | {e}:
            total += 1
            s = scores(set(other) | ({h} if h else set()))
            if max(s) + min(s) >= 0 or max(d) + min(d) <= 0:
                continue
            strict += 1
            check(max(s) + min(s) == -2 and max(d) + min(d) == 2)
            check(max(d) == max(s) + 2 and min(d) == min(s) + 2)
            check(d.count(max(d)) == s.count(min(s)) == 1)
            x, y = d.index(max(d)), s.index(min(s))
            check({x, y} == set(e) and d[y] == min(d) and s[x] == max(s))
            check(h is None or not set(e) & set(h))
            check(max(d) == -min(s) and min(d) == -max(s))
    return total, strict


if __name__ == "__main__":
    for n in range(3, 6):
        size = n * (n - 1) // 2
        print("Order", n, "schedules", schedules(size), schedules(size, True))
    for n in range(3, 8):
        print("Order", n, "comparisons and strict reversals", compare(n))
