"""Finite illustrations of the elementary bounds in broadgroups.md."""
from collections import Counter
from itertools import product
from random import Random


def contest(rows, cols):
    """The side with the missed candidate is listed first."""
    assert min(rows, cols) >= 4 and rows % 2 == cols % 2 == 0
    count = 0
    for hit, j, k in product(range(1, rows), range(cols), range(1, cols)):
        seen = {(0, 0), (hit, j), (0, k)}
        score = [0] * rows
        score[0], score[hit] = 2, -1
        singles = []
        for i in range(rows):
            free = [(i, u) for u in range(cols) if (i, u) not in seen]
            if len(free) % 2:
                e = free.pop()
                singles.append(e)
                seen.add(e)
                score[i] -= 1
            for x, y in zip(free[::2], free[1::2]):
                assert x[0] == y[0]
                seen.update((x, y))
        assert len(singles) == 1 and singles[0][0] == hit
        assert len(seen) == rows * cols
        assert score == [2 * ((i == 0) - (i == hit)) for i in range(rows)]
        count += 1
    return count


def split(x, y, g):
    """Exterior of an active x by y inside a g by g crossing."""
    assert g % 4 == 0 and x % 2 == y % 2 == 0 and max(x, y) <= g
    def coords(t):
        return list(range(t)) + [t + (i-t)//2 for i in range(t, g)]
    cx, cy = coords(x), coords(y)
    mult = Counter((cx[i], cy[j]) for i in range(g) for j in range(g)
                   if i >= x or j >= y)
    assert all(v in (2, 4) for v in mult.values())
    assert sum(mult.values()) + x*y == g*g


def interior(g):
    coords = list(range(4)) + [4 + (i-4)//2 for i in range(4, g)]
    blocks = Counter((coords[i], coords[j]) for j in range(4, g)
                     for i in range(j))
    assert sum(blocks.values()) + 6 == g*(g-1)//2
    assert all(v == 1 if i == j else v in (2, 4)
               for (i, j), v in blocks.items())
    assert sum(v == 1 for v in blocks.values()) == (g-4)//2
    assert (g-4)//2 % 2 == 0


def sample(g, style, damage, rng):
    """Sample winning programs with worst-case temporary drift."""
    R = 24*(g+4)
    C = R+2*g
    Z = 4*g+4*C*(1+(g-1).bit_length())
    P = 4*Z+2*C+4
    D = P+2*Z
    d = dict.fromkeys(range(1, g), 0)
    a = S = T = wins = triples = 0
    frozen = False
    while len(d) > 3:
        s = len(d)-1
        assert 0 <= S <= R and sum(d.values())+a == -T
        if not frozen:
            b = min(d, key=d.get)
            assert S == a+d[b] and 0 <= a <= P
            if style == 'spike' and S < R:
                d[b] -= P-a
                wins += P-a
                a = P
            while S < R and a < P:
                i = rng.choice(list(d)) if style == 'random' else max(d, key=d.get)
                d[i] -= 1
                wins += 1
                a += 1
                b = min(d, key=d.get)
                S = a+d[b]
            frozen = S < R
        pool = sorted(set(d) - {b}, key=d.get)
        E = S + T
        assert len(pool) == s >= 4 and E <= C
        assert sum(d[i] for i in pool) == -E <= 0
        c = pool[-1]
        r = 0
        while sum(sorted(d[i] for i in pool)[-2:]) < 2:
            r += 1
            d[c] += 1
            other = [i for i in pool if i != c]
            if damage == 'a' and not frozen:
                a -= 1
            elif damage == 'b' and not frozen:
                d[b] -= 1
            elif damage == 'flat':
                d[max(other, key=d.get)] -= 1
            else:
                d[rng.choice(other)] -= 1
            if frozen:
                a -= 2
                d[b] += 2
                rng.shuffle(other)
                for i, j in zip(other[::2], other[1::2]):
                    d[i] += 1
                    d[j] -= 1
        while len(pool) > 2:
            pool.sort(key=d.get)
            i, j = pool[-2:]
            retired = d[i]+d[j]
            if retired < 2:
                break
            assert retired in (2, 3)
            triples += (retired == 3)
            del d[i], d[j], pool[-2:]
            T += retired
        assert r <= (7*E+7)//8 + 3 and s*r <= 4*(s+C)
        if frozen:
            assert S == a+d[b]
        else:
            assert r <= R-g-4
            S = a+min(d.values())
            assert g+4 <= S <= R
        wins += r
    assert wins <= D and sum(d.values())+a == -T and 2*T <= 3*g
    u, v, w = sorted(d.values())
    assert a >= w and a+u >= 0 and a+v >= 2
    return frozen, triples


def main():
    n = 0
    for x, y in product(range(4, 17, 2), repeat=2):
        n += contest(x, y)
        split(x, y, 16)
    print('contests', n)
    rng = Random(778)
    counts = Counter()
    triples = 0
    for g in range(8, 65, 4):
        interior(g)
        for style, damage in product(('spike', 'flat', 'random'),
                                     ('a', 'b', 'flat', 'random')):
            frozen, k = sample(g, style, damage, rng)
            counts[frozen] += 1
            triples += k
    print('samples', sorted(counts.items()), 'sum three', triples)


if __name__ == '__main__':
    main()
