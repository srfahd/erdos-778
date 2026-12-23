"""Case III up to a single state with no fresh row."""
from itertools import product
from beforegate import move, outside


def board(f, a, b, t):
    # v,p,q,x,y,z, then one further fresh and one split when f=2
    d = (1, t, -1-t, 1, 1) + (0,) * (f + 1 - f%2)
    E = [(0, 4), (2, 4)]
    if not a:
        E.extend([(1, 3), (2, 3)])
    if not b:
        E.extend([(0, 1), (0, 2)])
    E.extend((i, j) for j in range(5, 5+f) for i in range(3))
    if f == 2:
        E.append((0, 7))
    assert len(E) % 2 == 1
    assert all((s + sum(i in e for e in E)) % 2 for i, s in enumerate(d))
    return d, tuple(E)


def passes(d, E, first):
    assert first in E
    rest = tuple(e for e in E if e != first)
    return outside(move(d, first, 1), rest, False)


if __name__ == "__main__":
    assert __debug__
    assert passes(*board(2, 1, 0, 0), (2, 5))
    print("two fresh", outside.cache_info().currsize)
    outside.cache_clear()

    failures = set()
    states = games = 0
    for a, b in product(range(2), repeat=2):
        for t in range(2-a-b, 6, 2):
            d, E = board(1, a, b, t)
            states += 1
            for first in E:
                games += 1
                if not passes(d, E, first):
                    failures.add((a, b, t, first))

    qv, qx, qz = (0, 2), (2, 3), (2, 5)
    assert failures == {
        (0, 0, 2, qv), (0, 0, 2, qx), (0, 0, 2, qz),
        (0, 1, 1, qz), (1, 0, 1, qz)
    }
    print("one fresh", states, games, len(failures), outside.cache_info().currsize)
