"""Labeled transitions for the three twelve-vertex games."""

from collections import Counter
from upto21 import check, edge, free, fresh, game, play, withdraw


def start(d, holes):
    return game(12, *d)[0], {tuple(map(int, e)) for e in holes.split()}


def family(s, p):
    d, h = s
    common = set(d) - {0, 1, p} - set(fresh(s))
    k = len(common)
    assert 1 <= k <= 9 and len(d) == 12
    assert d == game(12, 2, -1)[0] | {p: 1}
    assert h == {(0, 1), (k % 2, p)} | {(i, j) for i in (0, 1) for j in common}
    return sorted(common)


def test_t(s, k, c):
    d, h = s
    a = 3 - k % 2
    assert (
        len(d) == 10
        and 0 <= k <= 8
        and d == {i: (a if i == 0 else 2 - a if i == 1 else 0) for i in d}
    )
    common = set(d) - {0, 1} - set(fresh(s))
    assert len(common) == k and h == {(0, 1)} | {(i, j) for i in (0, 1) for j in common}
    c["T" + str(k)] += 1


def to_q(s, f, b, c):
    q = withdraw(play(s, b, -1), 0, 1)
    check(q, 10, list(f), [1, 1], "01")
    c["Q"] += 1


def alternating():
    c = Counter()
    for k in range(1, 10):
        p = k + 2
        u = k % 2
        v = 1 - u
        s = game(12, 2, -1)[0] | {p: 1}, {(0, 1), (u, p)} | {
            (i, j) for i in (0, 1) for j in range(2, p)
        }
        leaves = family(s, p)
        for f in free(s):
            t = play(s, f, 1)
            if f[0] > 1:
                to_q(t, f, (v, p), c)
            elif p in f:
                j = leaves[0]
                test_t(withdraw(play(t, edge(j, p), -1), j, p), k - 1, c)
            elif f[0] == u:
                test_t(withdraw(play(t, edge(f[1], p), -1), f[1], p), k, c)
            else:
                assert len(family(play(t, (v, p), -1), f[1])) == k + 1
                c["next"] += 1
    print("family", sorted(c.items()))


def cap(t, w, c):
    pair = (1, w)
    d, h = play(t, pair, -1)
    left = set(d) - set(pair)
    outside = {i for i in left if ((edge(1, i) in h) != (edge(w, i) in h))}
    assert d[1] + d[w] + len(outside) % 2 <= -4
    holes = {e for e in h if set(e) <= left}
    surviving = ({i: d[i] + int(i in outside) for i in sorted(left)}, holes)
    remaining = free(surviving)
    assert surviving[0][0] + sum(0 in e for e in remaining) % 2 <= 3
    targets = sorted(
        surviving[0][i] + sum(i in e for e in remaining) for i in left - {0}
    )
    m = sum(0 not in e for e in holes)
    assert m <= 1 and targets[-2] <= 9 and targets[-1] <= 11 - 2 * m
    c["one" if m else "none"] += 1


def more(s, positives, negatives, c):
    for h in free(s):
        t = play(s, h, 1)
        if 0 in h:
            w = fresh(t)[0]
            c["spoke"] += 1
            more(play(t, (0, w), -1), positives + [h[1]], negatives + [w], c)
        elif len(negatives) == 1 and h == (1, negatives[0]):
            b = edge(*positives)
            test_t(withdraw(play(t, b, -1), *b), 4, c)
        else:
            w = next(i for i in negatives if (1, i) != h)
            cap(t, w, c)


def game_b():
    s = start([3, -2, 0, 1], "01 02 03 04 05 12 14 15")
    c = Counter()
    for f in free(s):
        t = play(s, f, 1)
        if f[0] > 1:
            to_q(t, f, (1, 3), c)
        elif f == (1, 3):
            test_t(withdraw(play(t, (2, 3), -1), 2, 3), 2, c)
        elif 1 in f:
            assert len(family(play(t, (0, f[1]), -1), 3)) == 4
            c["family"] += 1
        else:
            w = fresh(t)[0]
            more(play(t, (0, w), -1), [3, f[1]], [w], c)
    print("B", sorted(c.items()))


def game_c():
    s = start([1, -2, 0, 1, 1, 1], "01 02 03 04 05 12")
    c = Counter()
    for f in free(s):
        t = play(s, f, 1)
        if 1 not in f:
            cap(t, fresh(t)[0], c)
        elif f[1] in (3, 4, 5):
            z = f[1]
            a, b = sorted({3, 4, 5} - {z})
            q = withdraw(play(t, (2, z), -1), 1, z)
            check(q, 10, [0, a, 2, b], [1, 1, -1, 1], "01 02 03")
            c["S"] += 1
        else:
            q = withdraw(play(t, (3, 4), -1), 3, 4)
            check(q, 10, [0, 1, 2, 5, f[1]], [1, -1, 0, 1, 1], "01 02 03 12 14")
            c["C"] += 1
    print("C", sorted(c.items()))


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("enable assertions")
    family(start([2, -1, 0, 1], "01 02 12 13"), 3)
    alternating()
    game_b()
    game_c()
