"""Enumerate the two withdrawals, with actual labels, in twins12.md."""

from collections import Counter
from upto21 import check, edge, free, game, play, withdraw


def rounds(s, reds=(), blues=()):
    for f in reds:
        s = play(s, f, 1)
    for f in blues:
        s = play(s, f, -1)
    return s


def core(s, x, y, z, f=None):
    """P10 with mark x, red xy and blue xz, possibly another red."""
    d, used = s
    assert len(d) == 10 and {x, y, z} <= d.keys()
    q = {i: 2 * (i == x) for i in d}, set()
    q = rounds(q, [edge(x, y)], [edge(x, z)])
    if f:
        assert f in free(q)
        q = play(q, f, 1)
    assert q == s


def opening(s, name, x, y=None, z=None, w=None):
    if name == "mark":
        check(s, 10, [x], [2], "")
    elif name == "spoke":
        core(s, x, y, z)
    elif name == "near":
        check(s, 10, [x, y, z], [1, 0, 1], "12 01")
    else:
        assert name == "far"
        check(s, 10, [x, y, z, w], [1, 1, 1, -1], "12 03")
    return name


def fourholes(s):
    d, h = s
    assert len(d) == 10 and len(h) == 4
    for i, t in d.items():
        assert t <= sum(i in e for e in h) <= 3


def short(s, f, stage):
    a = [*range(4), *(i for i in f if i >= 4)]
    i, j = map(a.index, f)
    x = a[4] if len(a) > 4 else None
    if stage == 0:
        data = {
            (0, 4): (0, 3, 1, 3, "spoke", 0, x, 2),
            (1, 2): (2, 3, 1, 2, "mark", 0),
            (1, 4): (1, 2, 0, 2, "near", 3, 1, x),
            (2, 4): (0, 3, 1, 3, "near", 0, 2, x),
            (3, 4): (1, 2, 0, 2, "spoke", 3, x, 1),
            (4, 5): (0, 3, 1, 3, "far", 0, *f, 2),
        }
    else:
        assert stage == 23
        data = {
            (0, 4): (1, 2, 1, 3, "spoke", 0, x, 2),
            (1, 4): (1, 2, 0, 2, "near", 3, 1, x),
            (2, 4): (1, 2, 0, 1, "near", 3, 2, x),
            (3, 4): (1, 2, 0, 1, "spoke", 3, x, 2),
            (4, 5): (1, 2, 0, 1, "far", 3, *f, 2),
        }
    b, c, u, v, name, *order = data[i, j]
    t = withdraw(play(s, edge(b, c), -1), u, v)
    return opening(t, name, *order)


def late(s, f):
    if f == (2, 4):
        core(withdraw(s, 2, 4), 0, 3, 1, (1, 3))
        return "prior"
    if set(f).isdisjoint((2, 4)):
        t = withdraw(play(s, (2, 4), -1), 2, 4, -4)
        fourholes(t)
        return "cap"
    (i,) = set(f) & {2, 4}
    (j,) = {2, 4} - {i}
    (k,) = set(f) - {i}
    if k == 1:
        t = withdraw(play(s, edge(i, 3), -1), 1, i)
        return opening(t, "spoke", 0, 3, j)

    assert k == 3 or k >= 5
    t = play(s, edge(3, j), -1)
    inner = edge(1, j)
    core(withdraw(play(t, inner, 1), 1, j), 0, 3, i, f)
    u = withdraw(play(t, inner, -1), 1, j, -4)
    assert len(free(u)) == 42
    for g in free(u):
        fourholes(play(u, g, 1))
    return "twins"


def special():
    # L from a path in W, either diagonal first.
    for y, z in (((0, 3), (1, 2)), ((1, 2), (0, 3))):
        t = rounds(game(12), [(0, 1), (0, 2), (2, 3)], [y, z])
        check(play(t, (1, 3), 1), 12, range(4), [1] * 4, "01 02 03 12 13 23")
    # Y3 from a star in W, including either age of the touched leaf.
    for v, f, b, q, r in (
        ((3, 4), (0, 5), (0, 6), (1, 2), (0, 2)),
        ((2, 3), (0, 4), (1, 2), (0, 6), (0, 5)),
        ((3, 4), (0, 2), (1, 2), (0, 6), (0, 5)),
    ):
        t = rounds(game(12), [(0, i) for i in v] + [f], [b, q])
        check(play(t, r, 1), 12, range(7), [3, -1, 0, 1, 1, 1, -1], "02 03 04 05 06 12")


def table():
    r = game(12, 2, 0, -1, 1)[0], {(0, 1), (0, 2), (1, 3)}
    counts = Counter()
    for f in free(r):
        t = play(r, f, 1)
        if f == (0, 3):
            u = play(t, (0, 4), -1)
            for g in free(u):
                counts[late(play(u, g, 1), g)] += 1
        elif f == (2, 3):
            u = play(t, (0, 3), -1)
            for g in free(u):
                v = play(u, g, 1)
                if g == (1, 2):
                    check(v, 12, range(4), [1] * 4, "01 02 03 12 13 23")
                    counts["L"] += 1
                else:
                    counts[short(v, g, 23)] += 1
        else:
            counts[short(t, f, 0)] += 1
    assert len(free(r)) == 63 and sum(counts.values()) == 61 + 2 * 61
    print(sorted(counts.items()))


if __name__ == "__main__":
    special()
    table()
