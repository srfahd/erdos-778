"""The last crossing of case III. Run with the path to the compiled reader."""

import subprocess
import sys
from functools import lru_cache
from itertools import permutations
from beforegate import move, outside


def step(d, e, a):
    return tuple(x + a * (i in e) for i, x in enumerate(d))


@lru_cache(None)
def strict(d, E, red=True):
    if not E:
        return max(d) + min(d) <= -2
    for i, e in enumerate(E):
        if strict(step(d, e, 1 if red else -1), E[:i] + E[i + 1 :], not red) != red:
            return not red
    return red


def add_edge(n, E):
    for i in range(n + 1):
        for j in range(i + 1, n + 1 + (i == n)):
            if (i, j) not in E:
                yield (i, j), max(n, j + 1)


def extensions(d, E):
    for r, n in add_edge(len(d), E):
        for b, k in add_edge(n, E + (r,)):
            D = step(step(d + (0,) * (k - len(d)), r, -1), b, 1)
            F = tuple(sorted(E + (r, b)))
            if strict(D, F):
                yield r, b, D, F
    strict.cache_clear()


def columns(k):
    return tuple((i, j) for i in range(2) for j in range(2, k + 2))


def extension_test():
    for k in range(1, 6):
        E = columns(k)
        d = ((-1, -1) if k % 2 else (-2, 0)) + (0,) * k
        new = extra = 0
        for r, b, D, F in extensions(d, E):
            if r == (0, 1):
                assert min(b) >= 2
                extra += 1
            else:
                assert set((r, b)) == {(0, k + 2), (1, k + 2)}
                new += 1
        print("columns", k, "new", new, "exceptional", extra)


def placements(n):
    # Ordered x,y. Include at most two new zero isolates.
    for x, y in permutations(range(n + 2), 2):
        if x <= n and y <= max(n, x + 1):
            yield x, y


def from_two():
    for E in [((0, 1), (0, 2)), ((0, 1), (2, 3))]:
        n = 1 + max(max(e) for e in E)
        for r, b in permutations(E):
            for w in set(r) - set(b):
                d = tuple(-2 * (i == w) - (i in r) + (i in b) for i in range(n))
                for x, y in placements(n):
                    yield d, E, x, y


def from_centers():
    # h = -1 denotes the ordinary case with unequal odd scores.
    for h in [-1, 0, 1, 2]:
        for k in ([3] if h == -1 else range(1, 7)):
            if h > k:
                continue
            n = k + 2 + max(2 - h, 0) if h >= 0 else k + 2
            e = () if h < 0 else tuple(range(2, 2 + h)) + tuple(range(k + 2, n))
            centers = (-3, 1) if h < 0 else (-2, -2) if k % 2 else (-3, -1)
            d = centers + tuple(int(i in e) for i in range(2, n))
            E = tuple((i, j) for j in range(2, 2 + k) for i in [0, 1]) + (
                ((0, 1), e) if e else ()
            )
            for x, y in placements(n):
                u = set(range(2, 2 + k)) - set(e) - {x, y}
                if len(u) > 2 and (e or k > 3):
                    continue
                if len(u) == 2 and len(u) < k and e and k > 3:
                    continue
                yield d, E, x, y


def grow(rows):
    for d, E, x, y in rows:
        d = d + (0,) * (max(len(d), x + 1, y + 1) - len(d))
        for _, _, D, F in extensions(d, tuple(sorted(tuple(sorted(e)) for e in E))):
            yield D, F, x, y


def encode(t, d, E, x, y):
    n = max(len(d), x + 1, y + 1)
    n += 1 - n % 2
    return (t, x, y, n, *d, *([0] * (n - len(d))), len(E), *(z for e in E for z in e))


def tests(rows, types):
    games = [(t, row) for row in rows for t in types]
    data = "".join(" ".join(map(str, encode(t, *r))) + "\n" for t, r in games)
    out = subprocess.run(
        [sys.argv[1]], input=data, text=True, capture_output=True, check=True
    )
    ans = list(map(int, out.stdout.split()))
    assert len(ans) == len(games) and set(ans) <= {0, 1}
    bad = []
    for (t, row), value in zip(games, ans):
        if not value:
            assert t == 1
            bad.append(row)
    print("tests", len(games), "unsettled X", len(bad), flush=True)
    return bad


def exterior():
    # Keep one ordinary split row at 5. The other spokes split in pairs.
    base = [(0, 1), (0, 2), (0, 5)]
    at_x = [(1, 3), (2, 3)]
    at_y = [(0, 4), (2, 4)]
    for v, p, q, edges, skip in [
        (1, 1, -2, base + at_x + at_y, [(0, 2), (2, 3), (0, 4)]),
        (1, 0, -1, base + at_y, [(0, 4)]),
        (2, 1, -3, base + at_x, [(2, 3)]),
        (2, 0, -2, base, [(0, 2)]),
    ]:
        d = (v, p, q, 1, 1, 0)
        for e in edges:
            if e not in skip:
                assert outside(move(d, e, 1), tuple(h for h in edges if h != e), False)
    print("exterior", outside.cache_info().currsize)


if __name__ == "__main__":
    assert __debug__
    exterior()
    extension_test()
    A = tests(from_two(), range(3))
    B = tests(from_centers(), range(3))
    assert all(len(d) == len(E) == 4 and x in (2, 3) and y in (2, 3) for d, E, x, y in B)
    assert not tests(grow(A + B), [1])
    assert not tests(A + B, [3])
