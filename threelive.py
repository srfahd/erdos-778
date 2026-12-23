"""Enumerate the immediate policy up to four pairs, including all captures."""

from functools import lru_cache
from collections import Counter
from itertools import combinations, product


def edge(x, y):
    assert x != y
    return min(x, y), max(x, y)


def image(e):
    return edge(*(i ^ 1 for i in e))


def pair(i):
    return edge(i, i ^ 1)


def orbit(e):
    return frozenset((e, image(e)))


def link(e, f):
    return {edge(x, y) for x in e for y in f}


@lru_cache(None)
def compare(T, H):
    # T is the ordered list of active fixed edges and H the corrections.
    assert len(T) == len(H) <= 3
    d = Counter()
    for e in T:
        d.update(e + e)
    for e in H:
        d.subtract(e + image(e))
    if not H:
        return
    g, *tail = H
    if tail:
        f, *tail = tail
        A, B, *rest = T
        (a,) = set(g) & set(A)
        (w,) = set(g) - set(A)
        (b,) = set(f) & set(B)
        assert f == edge(a ^ 1, b) and w not in B
        if tail:
            (h,) = tail
            (c,) = set(h) & set(rest[0])
            assert h == edge(b ^ 1, c)
            targets = (g, h, f) if w == c else (h, g, f)
        else:
            targets = (f, g)
    else:
        targets = H
    assert set(targets) == set(H)
    for signs in product((-1, 1), repeat=len(H)):
        if len(H) > 1 and signs[0] < 0:
            continue
        z = d.copy()
        for e, v, s in zip(H, targets, signs):
            for i in image(e):
                z[i] += s
            for i in v:
                z[i] -= s
        assert sum(max(0, v) for v in z.values()) <= 2


def test():
    # The named pairs can always be relabeled in activation order.
    A, B, C, W = [pair(i) for i in range(0, 8, 2)]
    counts = Counter()

    def renew(a, Y, captured=None):
        # Both, or either one, of the two orbits may be intact.
        links = link(pair(a), Y)
        cases = {orbit(e) for e in links} | {frozenset()}
        if captured is not None:
            cases = {orbit(captured)}
        for blocked in cases:
            moves = {edge(a, y) for y in Y} - blocked
            assert moves
            for b in moves:
                assert orbit(b).isdisjoint(blocked)
                yield b

    def close(T, H, paid):
        assert len(T) == len(H) + 1
        assert image(paid) not in H
        # The mate of this correction and the two internal reds cancel.
        U = tuple(pair(i) for i in paid)
        assert len(set(U)) == 2 and set(U) <= set(T)
        d = Counter()
        for e in U:
            d.update(e + e)
        for e in orbit(paid):
            d.subtract(e + image(e))
        assert not any(d.values())
        survivors = tuple(e for e in T if e not in U)
        balance = tuple(e for e in H if e != paid)
        if survivors:
            assert len(survivors) == 1
            assert len(set(balance[0]) & set(survivors[0])) == 1
        compare(survivors, balance)

    def capture(T, H, i):
        # The captured image now forms an ordinary orbit in opposite colors.
        R = H[:i] + H[i + 1 :]
        assert all(orbit(H[i]).isdisjoint(orbit(v)) for v in R)
        counts[len(T), i] += 1
        if len(T) == 1:
            for e in renew(0, pair(H[0][1]), H[0]):
                compare((A,), (e,))
        elif i == len(T) - 1:
            (previous,) = set(R[-1]) & set(T[-2])
            for e in renew(previous ^ 1, T[-1], H[-1]):
                compare(T, R + (e,))
        else:
            close(T, R, R[-1])

    for Y in (W, B, C):
        for g in set(renew(0, Y)):
            compare((A,), (g,))
            capture((A,), (g,), 0)
            if Y == B:
                close((A, B), (g,), g)
                continue
            for f in set(renew(1, B)):
                compare((A, B), (g, f))
                for i in range(2):
                    capture((A, B), (g, f), i)
                (b,) = set(f) & set(B)
                for h in set(renew(b ^ 1, C)):
                    T, H = (A, B, C), (g, f, h)
                    compare(T, H)
                    for i in range(3):
                        capture(T, H, i)
    print("Capture tests by active count and index", sorted(counts.items()))
    print("Comparisons", compare.cache_info().currsize)


if __name__ == "__main__":
    test()
