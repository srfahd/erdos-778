"""Light outcomes after Bob starts with one extra move."""

from collections import Counter
from functools import lru_cache
from itertools import permutations
from lastsix import check, expand, gen, shape, summarize


def prevent(edges):
    """Can Alice prevent a heavy result after each prescribed prefix?"""
    n = 1 + max(v for e in edges for v in e)
    d = [-2] + [0] * (n - 1)
    for i, e in enumerate(edges):
        for v in e:
            d[v] += 1 if i % 2 == 0 else -1

    @lru_cache(None)
    def good(blue, red):
        free = 63 ^ blue ^ red
        if not free:
            final = d[:]
            for i, e in enumerate(edges):
                for v in e:
                    final[v] += -1 if blue >> i & 1 else 1
            return max(final) + min(final) >= 0 or min(final) >= -2
        if bin(free).count("1") % 2 == 0:
            return all(good(blue | (1 << i), red) for i in range(6) if free >> i & 1)
        return any(good(blue, red | (1 << i)) for i in range(6) if free >> i & 1)

    return good(5, 10) and good(1, 2) and good(0, 0)


def linked(e):
    r, s, t = e[::2]
    for u, v, p in permutations(e[1::2]):
        # A request for the spare p is replaced by the real blue u.
        if e[1] not in (u, p):
            continue
        for a in [p, *expand(e)]:
            yield [a, r, u, s, v, t]


if __name__ == "__main__":
    choices = tested = together = 0
    outcomes = Counter()
    for e in gen([]):
        red, blue = summarize(e)
        if blue == 0:
            continue
        if not check(e):
            continue
        choices += 1
        passed = False
        for f in linked(e):
            tested += 1
            if prevent(f):
                passed = True
                assert (red, blue) in ((0, 3), (1, 2), (2, 1))
                outcomes[red, shape(e)] += 1
        together += passed
    print(choices, tested, together, sum(outcomes.values()))
    for red in range(3):
        print(red, outcomes[red, "complete"], outcomes[red, "chord"])
