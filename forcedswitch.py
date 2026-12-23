"""Exact minimax on the four retained vertices. Run with assertions enabled."""

from itertools import combinations
from collections import Counter
import math


def change(c, e, sign):
    return tuple(x + sign * (i in e) for i, x in enumerate(c))


def value(c, g, sign):
    if not g:
        return c[0] + min(c[1:])
    choose = max if sign == 1 else min
    return choose(value(change(c, e, sign), g - {e}, -sign) for e in g)


def check(g, goal):
    results = []
    for e in sorted(e for e in g if len(e) == 2) + [(i,) for i in range(4)] + [()]:
        h = g ^ {e} if e else g
        c = change((0, 1, 2, 2), e, 1)
        result = value(c, h, -1)
        assert (result > 0) == (e == goal)
        if e != goal:
            assert goal in h and value(change(c, goal, -1), h - {goal}, 1) <= 0
        results.append(result)
    return results


def degrees(edges):
    return Counter(i for e in edges for i in e)


def sample(delta, n=16384, k=601):
    assert 4 * k + 6 <= n and (n - 1 - k) % 2 == 0
    assert k >= max(18, math.sqrt(2 * (n - 1) * math.log(n + 2)) + 16)
    active = {(0, 4 + i) for i in range(k + 1 - 2 * delta)}
    active.update((4 + 2 * i, 5 + 2 * i) for i in range(2 * k - 8 + 2 * delta))
    other = {(0, 1), (1, 2), (2, 3)}
    other.update((j, 4 + i) for j in (1, 2, 3) for i in range(k - 4))
    other.update([(1, k), (3, k)])
    if delta:
        other.add((n - 2, n - 1))
    alt = other ^ {(1, 2), (1, 3), (2, k), (3, k)}
    assert degrees(other) == degrees(alt)
    a = degrees(active)
    for opp, z in ((other, 2), (alt, 3)):
        assert len(active) == 3 * k - 7 == len(opp) - delta and active.isdisjoint(opp)
        b = degrees(opp)
        assert [a[i] - b[i] for i in range(4)] == [k - 2 * delta, 1 - k, 2 - k, 2 - k]
        assert max(abs(a[i] - b[i]) for i in range(4, n)) <= 4
        assert max(degrees(e for e in active | opp if min(e) >= 4).values()) == 1
        g = set(combinations(range(4), 2)) - active - opp
        inside = degrees(g)
        g.update((i,) for i in range(4) if (n - 1 - a[i] - b[i] - inside[i]) % 2)
        assert g == {(0, 2), (0, 3), (1, 5 - z), (z,)}
        print("delta", delta, "goal", (0, z), check(g, (0, z)))


if __name__ == "__main__":
    sample(0)
    sample(1)
