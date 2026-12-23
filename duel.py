"""Finite schedule and extremal-score checks for duel.md."""

from collections import Counter
from functools import lru_cache
from itertools import product


def schedule(r, singleton):
    # One free spoke in each play. Track the first board's free links,
    # other free leaf edges and free spoke, the second board's unmatched
    # free edges D and free spoke, and a bound on further red links in I.
    # After the first spoke is taken in I, all edges become interchangeable.
    L = 4 * (r - 1) + 2 * singleton
    m = 2 * r + singleton
    M = m * (m - 1) // 2 - L - 1   # the internal red edge is occupied
    events = Counter()

    @lru_cache(None)
    def play(turn, links, other, S, D, T, cap):
        # turn is the next red turn (0 in I or 1 in II).
        assert min(links, other, D, cap) >= 0
        n = links + other
        assert D + T - S == 1
        if not S:
            assert links == cap == 0
        elif turn == 0:
            assert D == 2 - T
        if n + S == 0:
            # At most one move remains in II, a spoke or opposite blue.
            events["finished"] += 1
            return
        if turn == 0:
            if other:
                play(1, links, other - 1, S, D, T, cap)
            if links and cap:
                play(1, links - 1, other, S, D, T, cap - 1)
            if S:
                assert D > 0
                events["matched blue"] += 1
                play(1, 0, n, 0, D - 1, T, 0)
            return
        # A red choice in II. Once S is taken, a difference edge
        # captured in red can be replaced by any remaining common edge.
        if other:
            play(0, links, other - 1, S, D, T, cap)
        if links:
            play(0, links - 1, other, S, D, T, min(cap, links - 1))
        for captured in (0, 1):
            if not (D if captured else T):
                continue
            d, t = D - captured, T - (1 - captured)
            events["capture" if captured else "spoke II"] += 1
            if not S:
                play(0, 0, n - 1, 0, d + 1, t, 0)
            elif links:
                play(0, links - 1, other, 1, d + 1, t, min(cap, links - 1))
            else:
                events["saturated"] += 1
                assert 2 - 2 * (r - 1) + 2 * singleton < 2
                play(0, 0, n, 0, d, t, 0)

    # Every old ordinary response at A occupied one red and one blue,
    # and every other old leaf edge is a nonlink.
    for old in range(r + singleton):
        for other in range(M + 1):
            links = L - 2 * old
            assert links > 0
            cap = r - 1 + 2 * singleton - old
            play(0, links - 1, other, 1, 1, 1, cap)
    assert min(events.values()) > 0 and len(events) == 5
    return play.cache_info().currsize, events


def equality():
    # A has coordinates 0,1. To test the upper bound u+v <= 2*1_A,
    # the largest F(v) is attained at v=2*1_A-u.
    count = 0
    for parity in (0, 1):
        for u in product(range(-6 + parity, 7, 2), repeat=5):
            if min(u) + max(u) < 2:
                continue
            v = tuple(2 * (i < 2) - x for i, x in enumerate(u))
            if min(v) + max(v) < 2:
                continue
            assert u[0] + u[1] == v[0] + v[1] == 2
            assert {u[0], u[1]} == {min(u), max(u)}
            assert {v[0], v[1]} == {min(v), max(v)}
            count += 1
    return count


if __name__ == "__main__":
    for singleton in (0, 1):
        print("Schedule", 10 + singleton, schedule(5, singleton))
    print("Equality", equality())
