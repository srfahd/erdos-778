"""Degree lists realized by a board and its complement off the red opening."""

from functools import lru_cache
from itertools import combinations

edges = tuple(combinations(range(6), 2))[1:]
full = (1 << len(edges)) - 1


def degrees(a):
    d = [1, 1, 0, 0, 0, 0]
    for i, (u, v) in enumerate(edges):
        if a & (1 << i):
            d[u] += 1
            d[v] += 1
    return tuple(sorted(d))


def wins(t):
    return t[0] + t[-1] >= 6


def test():
    selfdual = set()
    lists = set()
    for c in combinations(range(len(edges)), 7):
        a = sum(1 << i for i in c)
        t = degrees(a)
        lists.add(t)
        if not wins(t) and t == degrees(full ^ a):
            selfdual.add(t)
    print(len(lists), sorted(selfdual))
    assert not any(wins(t) for t in selfdual)

    @lru_cache(None)
    def solve(a, b):
        f = full ^ a ^ b
        if not f:
            return degrees(a) in selfdual
        while f:
            h = f & -f
            choices = full ^ a ^ b ^ h
            while choices:
                k = choices & -choices
                if not solve(a | k, b | h):
                    break
                choices -= k
            else:
                return True
            f -= h
        return False

    assert solve(0, 0)
    print("Bob can force one of these lists", solve.cache_info())


if __name__ == "__main__":
    test()
