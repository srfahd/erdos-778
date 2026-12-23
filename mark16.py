"""One spoke round in P16, reducing to two games on fourteen."""

from collections import Counter
from itertools import combinations
from upto21 import check, edge, free, fresh, game, lift, play, withdraw


def marked(s, i):
    return ({v: 2 * int(v == i) for v in s[0]}, set())


def twelve(s, x, r=None, b=None, g=None):
    assert len(s[0]) == 12 and x in s[0]
    t = marked(s, x)
    name = "mark"
    if r:
        assert r in free(t) and x in b
        t = play(play(t, r, 1), b, -1)
        name = "spoke" if x in r else "near" if set(r) & set(b) else "far"
    if g:
        t = play(t, g, 1)
    assert t == s
    return name


def fours(s):
    d, used = s
    assert len(d) == 12 and len(used) == 4
    deg = Counter(i for e in used for i in e)
    assert all(v <= deg[i] <= 3 for i, v in d.items())


def extra(s):
    d, used = s
    assert len(d) == 12 and len(used) == 2
    a, b = fresh(s)[:2]
    d = d.copy()
    d[a] += 1
    d[b] += 1
    fours((d, used | {(0, a), (0, b)}))


def twin(s, j, w, check_h):
    inner = edge(j, w)
    u = withdraw(play(s, inner, 1), j, w)
    assert len(u[0]) == 12
    v = withdraw(play(s, inner, -1), j, w, -4)
    for h in free(v):
        check_h(play(v, h, 1))
    return u


def table(star):
    if star:
        s = game(14, 1, 1, -1, 1)[0], {(0, 1), (0, 2), (0, 3)}
    else:
        s = game(14, 2, 0, 1, -1)[0], {(0, 1), (0, 2), (1, 3)}
    cnt = Counter()
    for f in free(s):
        t = play(s, f, 1)
        if set(f).isdisjoint((0, 2 if star else 3)):
            i, j = (0, 2) if star else (1, 3)
            w = fresh(t)[0]
            u = twin(play(t, edge(i, w), -1), j, w, fours)
            name = (
                twelve(u, 1, f, (0, 1), (0, 3))
                if star
                else twelve(u, 0, (0, 2), (0, 1), f)
            )
            label = "wait " + name
        elif star:
            if 0 in f:
                u = withdraw(play(t, (1, 3), -1), 1, 3)
                label = twelve(u, 0, f, (0, 2))
            elif f in ((1, 2), (2, 3)):
                (x,) = set(f) - {2}
                (y,) = {1, 3} - {x}
                u = withdraw(play(t, edge(2, y), -1), 0, 2)
                label = twelve(u, x)
            else:
                (x,) = set(f) - {2}
                u = withdraw(play(t, edge(0, x), -1), 2, x)
                label = twelve(u, 1, (0, 3), (0, 1))
        elif f == (0, 3):
            u = withdraw(play(t, (0, 4), -1), 1, 3)
            label = twelve(u, 0, (0, 2), (0, 4))
        elif f == (2, 3):
            u = withdraw(play(t, (0, 3), -1), 0, 3)
            label = twelve(u, 2)
        elif 3 in f:
            (x,) = set(f) - {3}
            u = withdraw(play(t, edge(1, x), -1), 3, x)
            label = twelve(u, 0, (0, 2), (0, 1))
        else:
            assert f[0] == 0
            check(t, 14, [0, 3, 1, 2, f[1]], [3, -1, 0, 1, 1], "02 03 04 12")
            label = "Y2"
        cnt[label] += 1
    print("S" if star else "path", sorted(cnt.items()))


def U(s, k, minus):
    d, used = s
    assert len(d) == 14 and d[0] == 4
    pos = {i for i in d if d[i] == 1}
    neg = {i for i in d if d[i] == -1}
    assert len(pos) == k and len(neg) == k - 2 * minus
    assert all(d[i] in (-1, 0, 1) for i in d if i and i != minus)
    assert not minus or d[1] == -2
    assert used == {(0, i) for i in pos | neg}


def shift():
    s = game(14, 2, -2)
    cnt = Counter()
    for e, f in combinations(free(s), 2):
        t = play(play(s, e, 1), f, 1)
        r = [h for h in (e, f) if 1 in h and 0 not in h]
        if r:
            g = next(h for h in (e, f) if h != r[0])
            u = withdraw(play(s, r[0], 1), *r[0])
            twelve(u, 0)
            if set(g).isdisjoint(r[0]):
                assert g in free(u)
            else:
                mate = edge(*(set(g) ^ set(r[0])))
                v = withdraw(play(t, mate, -1), *r[0])
                twelve(v, 0)
            cnt["outside"] += 1
        elif (0, 1) in (e, f):
            z = f if e == (0, 1) else e
            if 0 in z:
                U(t, 1, False)
                cnt["U1"] += 1
            else:
                w = fresh(t)[0]
                u = twin(play(t, (0, w), -1), 1, w, extra)
                assert u == play(marked(u, 0), z, 1)
                cnt["wait"] += 1
        elif 0 in e and 0 in f:
            U(t, 2, True)
            cnt["U-2"] += 1
        else:
            assert 1 not in e + f and e.count(0) + f.count(0) <= 1
            w = fresh(t)[0]
            extra(withdraw(play(t, (1, w), -1), 1, w, -4))
            cnt["ordinary"] += 1
    print("H", sorted(cnt.items()))


def bound(s, f):
    d, used = s
    assert len(d) == 12 and d[0] == 3 and f in used
    assert all(0 in e for e in used - {f})
    spokes = {j for j in d if j and (0, j) not in used}
    assert len(spokes) % 2 == 0
    ext = [d[i] - (i in f) + (i in spokes) for i in d if i]
    assert max(ext) <= 1
    if len(used) == 2:
        extra(s)
        return "first"
    if len(used) == 4:
        fours(s)
        return "three"
    assert sum(t <= -1 for t in ext) >= 2
    return "many"


def leaf(s, k, minus, f):
    d = s[0]
    t = play(s, f, 1)
    pos = {i for i in d if d[i] == 1}
    neg = {i for i in d if d[i] == -1}
    new = set(fresh(s))
    if len(neg - set(f)) >= 2:
        i, j = sorted(neg - set(f))[:2]
        return bound(withdraw(play(t, edge(i, j), -1), i, j, -4), f)
    if minus:
        assert d[1] == -2
        if 1 not in f:
            j = min(new - set(f))
            return bound(withdraw(play(t, (1, j), -1), 1, j, -4), f)
        (j,) = set(f) - {1}
        if j in neg:
            assert k in (2, 3)
            check(
                t,
                14,
                [0, 1, j] + sorted(pos) + sorted(neg - {j}),
                [3, -1, 0] + [1] * k + [-1] * (k - 2),
                "12 02 03 04" + (" 05 06" if k == 3 else ""),
            )
            return "Y" + str(k)
        assert k == 2
        if j in pos:
            u = withdraw(play(t, (0, 1), -1), 1, j)
            (a,) = pos - {j}
            (z,) = neg
            return twelve(u, 0, (0, a), (0, z))
        assert j in new
        a, b = sorted(pos)
        (z,) = neg
        return twelve(withdraw(t, 1, j), 0, (0, a), (0, z), (0, b)) + "+"
    i = min(neg.intersection(f))
    (j,) = set(f) - {i}
    if j in neg:
        u = withdraw(t, i, j)
        a = min(pos)
        red = play(marked(u, 0), (0, a), 1)
        if k == 1:
            assert red == u
            return "red"
        (b,) = pos - {a}
        (z,) = neg - {i, j}
        return twelve(u, 0, (0, a), (0, z), (0, b)) + "+"
    assert k == 1
    if j in new:
        u = withdraw(play(t, (0, j), -1), i, j)
        (a,) = pos
        (z,) = neg - {i}
        return twelve(u, 0, (0, a), (0, z))
    (z,) = neg - {i}
    check(t, 14, [0, j, i, z], [3, 2, 0, -1], "01 02 03 12")
    w = fresh(t)[0]
    u = twin(play(t, (0, w), -1), z, w, fours)
    check(u, 12, [0, j, i], [2, 2, 0], "01 02 12")
    return "V"


def star(k, minus):
    cnt = Counter()
    d = game(14, 4, -2 if minus else 0)[0]
    q = 1 + minus
    for i in range(q, q + 2 * k - 2 * minus):
        d[i] = 1 if i < q + k else -1
    s = d, {(0, i) for i in d if abs(d[i]) == 1}
    U(s, k, minus)
    z = fresh(s)[0] if fresh(s) else 1
    r = play(s, (0, z), -1)
    for f in free(r):
        if 0 in f:
            if minus and 1 in f:
                U(play(r, f, 1), k, False)
                label = "ordinary"
            else:
                U(play(r, f, 1), k + 1, minus)
                label = "advance"
        else:
            label = leaf(r, k, minus, f)
        cnt[label] += 1
    print("U-" if minus else "U", k, sorted(cnt.items()))


if __name__ == "__main__":
    lift(14)
    table(True)
    table(False)
    shift()
    for minus in (False, True):
        for k in range(1 + minus, 7 + minus):
            star(k, minus)
