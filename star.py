"""Finite checks for the marked star construction."""

from itertools import combinations


def edge(x, y):
    assert x != y
    return tuple(sorted((x, y)))


def check(n, t, h):
    vertices = set(range(n))
    free = set(combinations(range(n), 2))
    star = list(range(n - 1, 0, -1))
    red = []
    blue = []
    out = []
    moves = []

    def take(color, x, y):
        e = edge(x, y)
        free.remove(e)
        color.append(e)

    def split(e, f):
        free.remove(e)
        free.remove(f)
        moves.append((e, f))

    s, delta = divmod(t - h, 2)
    extra = h - s - delta
    assert extra >= 0
    for _ in range(s):
        x, y, z, p, q = (star.pop() for _ in range(5))
        take(red, 0, x)
        take(blue, 0, y)
        take(red, 0, z)
        take(blue, x, z)
        take(red, 0, p)
        take(blue, 0, q)
        out.extend([(x, z), (y, q)])
    if delta:
        u, w, v = star.pop(), star.pop(), star.pop()
        take(red, 0, u)
        take(blue, 0, w)
        take(red, 0, v)
        take(blue, w, v)
        out.append((u, w))
        split(edge(u, w), edge(u, v))
    new = []
    beta = n - 1 - 2 * t + h
    assert beta >= 0
    tail = max(0, extra - beta)
    for _ in range(extra - tail):
        x, y = star.pop(), star.pop()
        take(red, 0, x)
        take(blue, 0, y)
        new.append(y)
    if tail:
        assert len(star) == tail
        if s + delta + beta == 0:
            assert h == t == n - 1 and n >= 4
            leafedges = iter(combinations(range(1, n), 2))
            while star:
                take(red, 0, star.pop())
                take(blue, *next(leafedges))
        else:
            keep = sorted({y for x, y in red} - {j for pair in out for j in pair})
            assert len(keep) == s + delta + beta
            pivot = keep[0]
            while star:
                z = star.pop()
                take(red, 0, z)
                take(blue, pivot, z)
    while new and star:
        y, z = new.pop(), star.pop()
        out.append((y, z))
        split(edge(y, z), edge(0, z))
    internal = s + len(new) // 2
    while len(new) >= 2:
        out.append((new.pop(), new.pop()))
    assert len(out) == min((t + h) // 2, (n - 1 - h) // 2)
    assert len(red) == len(blue) == t
    core = vertices - {x for pair in out for x in pair}
    assert 0 in core and sum(y in core for x, y in red) == h
    for i, (x, y) in enumerate(out):
        for v in core:
            e, f = edge(x, v), edge(y, v)
            assert (e in free) == (f in free)
            if e in free:
                split(e, f)
        for u, v in out[:i]:
            split(edge(x, u), edge(y, u))
            split(edge(x, v), edge(y, v))
    remaining = [e for e in free if not set(e) <= core]
    assert len(remaining) == internal
    bounds = [0] * n
    group = dict(zip(vertices, vertices))
    for x, y in out:
        group[y] = x

    def change(e, sign):
        for x in e:
            bounds[group[x]] += sign

    for sign, color in [(1, red), (-1, blue), (1, remaining)]:
        for e in color:
            if not set(e) <= core:
                change(e, sign)
    for e, f in moves:
        for i in {group[x] for x in e + f}:
            bounds[i] += abs(
                sum(group[x] == i for x in e) - sum(group[x] == i for x in f)
            )
    assert max(bounds) <= 0


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Enable assertions")
    count = openings = 0
    for n in range(1, 41):
        a = n - 1
        limit = min((a + 1) // 2, n * a // 4)
        possible = []
        for t in range(min(a, n * a // 4) + 1):
            values = set()
            openings += 1
            for h in range(max((t + 2) // 3, 2 * t + 1 - n), t + 1):
                check(n, t, h)
                count += 1
                values.update(range(t - h, min((t + h) // 2, (a - h) // 2) + 1))
            optimum = min(t, (a + t) // 4, a - t)
            assert values == set(range(optimum + 1))
            for r in values:
                h = min(t, a - 2 * r)
                assert max((t + 2) // 3, 2 * t - a) <= h <= t
                assert t - h <= r <= min((t + h) // 2, (a - h) // 2)
            if t <= limit:
                possible.append(optimum)
        assert max(possible) == possible[-1] == (3 * a + 1) // 8
    print(openings, "star openings checked across", count, "choices of n, t, h")
