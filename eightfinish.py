"""Small incidence games in eightfinish.md."""
from functools import lru_cache
from itertools import combinations


def check(n, needs):
    edges = list(combinations(range(n), 2))
    if n % 2:
        edges += [(i,) for i in range(n)]
    if len(edges) % 2:
        edges += [()]

    @lru_cache(None)
    def alice(remaining, need):
        if not remaining:
            return not any(need)
        red = len(remaining) % 2 == 0
        for e in remaining:
            after = tuple(max(x - int(red and i in e), 0) for i, x in enumerate(need))
            if alice(tuple(f for f in remaining if f != e), after) == red:
                return red
        return not red

    residual = tuple(t - (8 - n)//2 for t in needs)
    assert min(residual) >= 0
    assert alice(tuple(edges), residual)
    print(n, residual, alice.cache_info().currsize)


if __name__ == '__main__':
    check(5, (4,4,2,2,2))
    check(5, (4,3,3,2,2))
    check(4, (4,3,3,3))
