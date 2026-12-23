"""A single open negative row and a two-center core after the last spoke."""
from itertools import combinations
from lightcore import bob_wins


def positions(kind, a, t):
    # v,p,q, A (positive center), B (second center), remaining open rows
    # and optionally one column with an already completed row.
    j = (a + 1 + t) % 2
    z = {'positive': 1, 'negative': -1, 'completed': 1}[kind]
    d = [3, -1 - t, -1 + t, 1, z] + [1] * (a - 1 - (kind == 'positive'))
    if kind != 'negative':
        d.append(-1)
    rows = [3, *range(4 + (kind == 'completed'), len(d))]
    E = [(v, u) for v in (1, 2) for u in rows]
    if j:
        E += [(0, 1), (0, 2)]
    indices = range(5, len(d))
    for k in range(len(indices) + 1):
        for part in combinations(indices, k):
            for extra in (0, 1):
                cols = part + ((len(d),) if extra else ())
                F = E + [(v, u) for u in cols for v in (3, 4)]
                for h in ([-1] if len(cols) % 2 else [-2, 0]):
                    D = d + [1] * extra
                    D[3] += h
                    D[4] -= 2 + h
                    yield tuple(D), tuple(F)


def play(d, E, e, delta):
    assert e in E
    return (tuple(s + delta * (v in e) for v, s in enumerate(d)),
            tuple(f for f in E if f != e))


def test(d, E):
    assert all((s + sum(i in e for e in E)) % 2 for i, s in enumerate(d))
    ok = bob_wins(d + (3,), E, False)
    bob_wins.cache_clear()
    return ok


def exception():
    d = (3, -1, -1, 1, -1, 1, -1)
    E = tuple((v, u) for v in (1, 2) for u in (3, 5, 6)) + ((0, 1), (0, 2))
    n = 0
    for extra in (0, 2):
        F = E + tuple((v, u) for u in range(7, 7 + extra) for v in (3, 4))
        s, G = play(d + (1,) * extra, F, (0, 1), -1)
        for e in G:
            if e == (1, 6) or (e not in E) != bool(extra):
                continue
            assert test(*play(s, G, e, 1))
            n += 1
    print('exception', n)


if __name__ == '__main__':
    assert __debug__
    for kind in ('positive', 'negative', 'completed'):
        n = bad = 0
        for t in range(1 + (kind == 'positive')):
            for a in range(1 + (kind == 'positive'), 4):
                for d, E in positions(kind, a, t):
                    if not test(d, E):
                        assert kind == 'completed' and d == (3, -1, -1, 1, -1, 1, -1)
                        assert len(E) == 8
                        bad += 1
                    n += 1
        print(kind, n, bad)
    exception()

