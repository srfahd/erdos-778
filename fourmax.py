"""Small exterior-only opening check for the four-vertex obstruction."""

from collections import Counter
from functools import lru_cache
from itertools import combinations, permutations, product

V = tuple(range(4))
inside = set(combinations(V, 2))


def play(d, e, sign):
    return tuple(x + sign * (i in e) for i, x in enumerate(d))


@lru_cache(None)
def alice_wins(free, d, sign):
    if not free:
        return max(d) + min(d) > 0
    choose = any if sign == 1 else all
    return choose(alice_wins(free[:j] + free[j+1:], play(d, edge, sign), -sign)
                  for j, edge in enumerate(free))


def canon(free, d):
    return min((tuple(sorted(tuple(sorted(p[i] for i in e)) for e in free)),
                tuple(d[p.index(i)] for i in V)) for p in permutations(V))


def openings(m):
    """Only q <= 0. Repeat blue crossing endpoints as needed."""
    for s in range(1, 5):
        for ell in range(min(s, 4-s) + 1):
            for k in range(s):
                if s - ell - k > 0:
                    continue
                for red in combinations(sorted(inside), ell):
                    hit = {i for e in red for i in e}
                    if len(hit) != 2 * ell:
                        continue
                    left = inside - set(red)
                    for blue in combinations(sorted(left), s-1-k):
                        for r in combinations(sorted(set(V) - hit), s-ell):
                            for b in product(V, repeat=k):
                                d = (0,) * 4
                                for e in red:
                                    d = play(d, e, 1)
                                for e in blue:
                                    d = play(d, e, -1)
                                for i in r:
                                    d = play(d, (i,), 1)
                                for i in b:
                                    d = play(d, (i,), -1)
                                free = left - set(blue)
                                free.update((i,) for i in V
                                            if (m - r.count(i) - b.count(i)) % 2)
                                yield (s, ell, k), canon(free, d)


def check(m):
    counts, games = Counter(), set()
    for opening, state in openings(m):
        counts[opening] += 1
        games.add(state)
    assert all(alice_wins(free, d, 1) for free, d in games)
    print(m, sum(counts.values()), len(games), counts)


if __name__ == '__main__':
    check(18)
    check(19)
