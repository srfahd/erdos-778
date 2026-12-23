"""Finite checks for the last-link restriction in the even two-center game."""

from functools import lru_cache
from itertools import product


def blocks(r):
    # Bits 0 and 1 are at a, bits 2 and 3 at its partner.
    # The complete orbits are 1001 and 0110.
    n = closed = 0
    for red in product((0, 1, 2, 4, 8, 9, 6), repeat=r - 1):
        n += 1
        high = sum((x & 3).bit_count() for x in red)
        low = sum((x >> 2).bit_count() for x in red)
        assert high <= r - 1 and low <= r - 1
        assert 2 + 2 * (high + low) - 4 * (r - 1) <= 2
        if high + low == 2 * r - 3:
            partial = [x for x in red if x not in (6, 9)]
            a, = partial
            assert a.bit_count() == 1
            choices = [j for j in (1, 2, 4, 8) if (a | j) in (9, 6)]
            assert len(choices) == 1
        if high + low == 2 * r - 2:
            closed += 1
            assert all(x in (6, 9) for x in red)
            assert high == low == r - 1
    assert closed == 2 ** (r - 1)
    return n


def priority(r):
    # Project the two-board schedule onto the links and S. Free links
    # in I are counted by the endpoint of their image in II. An exterior
    # red leaf move leaves this projection unchanged and passes the turn.
    def both(*state):
        for turn in (0, 1):
            walk(turn, *state)

    @lru_cache(None)
    def walk(turn, high, low, dh, dl, spoke, switched):
        assert min(high, low, dh, dl) >= 0
        assert dh + dl + spoke == 2
        if high:
            assert dh > 0
        if turn == 0:
            # S red now guarantees a double blue at a unless high=0.
            assert dh or not high
            if high:
                both(high - 1, low, dh, dl, spoke, switched)
                if low and not switched:
                    # az is played, and the still free a'z now maps to a.
                    both(high, low - 1, dh, dl, spoke, True)
            if low:
                both(high, low - 1, dh, dl, spoke, switched)
        else:
            if high:
                both(high - 1, low, dh, dl, spoke, switched)
            if low:
                both(high, low - 1, dh, dl, spoke, switched)
            for x, y, s in ((1, 0, 0), (0, 1, 0), (0, 0, 1)):
                if x > dh or y > dl or s > spoke:
                    continue
                if high:
                    both(high - 1, low, dh - x + 1, dl - y, spoke - s, switched)
                elif low:
                    both(0, low - 1, dh - x, dl - y + 1, spoke - s, switched)
                # With neither kind of link free, S is blue in I.

    # A pass at either red turn permits either side to make the next
    # link move. Explore both choices at each state, with no pass loops.
    both(2 * r - 3, 2 * r - 2, 1, 0, 1, False)
    return walk.cache_info().currsize


def bounds():
    count = 0
    for u0 in (1, 3):
        for other in product(range(-5, 6, 2), repeat=5):
            u = (u0,) + other
            if sum(u) > 2 or min(u) + max(u) < 2:
                continue
            # Every second vector lies under v. A strict win requires
            # a maximum of at least three since the leaf sum is <=2.
            v = (4 - u0,) + tuple(-x for x in other)
            assert min(v) + max(v) < 2 or max(v) < 3
            count += 1
    return count


if __name__ == "__main__":
    print("Link patterns", sum(blocks(r) for r in range(3, 7)))
    print("Priority states", sum(priority(r) for r in range(3, 10)))
    print("Score vectors", bounds())
