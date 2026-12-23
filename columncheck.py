"""Independent finite checks for columnheat.md and columnexact.md."""

from functools import lru_cache
from itertools import combinations_with_replacement


def read(d):
    return int(d > tuple(-x for x in reversed(d)))


@lru_cache(None)
def minimax(fixed, free, turns):
    """Fixed contains the labels used in the current column."""
    if not free:
        if turns == 1:
            return read(fixed), fixed[0] + fixed[-1]
        return minimax((), fixed, turns - 1)
    red = len(free) % 2 == 0
    choose = max if red else min
    values = []
    for i, a in enumerate(free):
        if i and free[i-1] == a:
            continue
        scores = tuple(sorted(fixed + (a + (1 if red else -1),)))
        values.append(minimax(scores, free[:i] + free[i+1:], turns))
    # Separate optimizations for separate objectives.
    return tuple(map(choose, zip(*values)))


def initial(d):
    def tail(x, j):
        return max(0, 1 + (x-j)//2)

    h, g = {}, {}
    for j in range(2 - d[0] % 2, max(map(abs, d))+1, 2):
        neg = sum(tail(-x, j) for x in d)
        g[j] = sum(tail(x, j+2) for x in d) - neg
        if j >= 2:
            h[j] = sum(tail(x, j) for x in d) - neg
    return h, g


def step(a, left, bound):
    return {i+1: (a.get(i, 0) + a.get(i+2, 0) + 1)//2
            for i in range(left, bound+1, 2)}

def run(d, turns):
    h, g = initial(d)
    s = sum(d)
    odd = d[0] % 2
    for m in range(max(map(abs, d)), max(map(abs, d)) + turns):
        h = step(h, 2+odd, m)
        g = step(g, 2-odd, m)
        odd ^= 1
        if odd:
            g[1] = (s-len(d))//2
        else:
            h[2] = s//2
    last = max((i for i in h if h[i]), default=0)
    red = h.get(last, 0) > 0
    danger = max((i for i in g if g[i] < 0), default=0)
    strict = (s > 0 and not danger) or any(
        h[i] > 0 and i > danger for i in h)
    return red, strict


def decision(d):
    assert sum(d) == 0
    h, _ = initial(d)
    v = [max(0, -x) for x in h.values()]
    bound = min(sum(x*x for x in v), sum(v) * max(v, default=0).bit_length())
    for t in range(bound+1):
        if all(x >= 0 for x in h.values()):
            return t, any(h.values())
        h = step(h, 2 + ((d[0] + t) % 2), max(h))
    raise AssertionError("decision bound")


def check(k, r, steps):
    total = zero = flips = 0
    for start in [-r, -r+1]:
        for d in combinations_with_replacement(range(start, r+1, 2), k):
            for t in range(1, steps+1):
                lex, f = minimax((), d, t)
                red, strict = run(d, t)
                assert strict == (f > 0), (d, t)
                assert not run(tuple(x-f//2 for x in d), t)[1]
                assert run(tuple(x-f//2+1 for x in d), t)[1]
                total += 1
                if sum(d) == 0:
                    assert lex == red, (d, t)
                    zero += 1
            if sum(d) == 0:
                t, result = decision(d)
                assert run(d, t)[0] == result
                flips += int(not read(d) and result)
    print(k, r, steps, total, zero, flips)
    minimax.cache_clear()


if __name__ == "__main__":
    for params in [(2, 8, 6), (4, 6, 5), (6, 8, 3), (8, 4, 3)]:
        check(*params)
    x = (-8, -2, -2, 0, 6, 6)
    assert not read(x)
    assert decision(x) == (1, True)
    for t in (1, 2, 3):
        print(x, t, minimax((), x, t), run(x, t))
