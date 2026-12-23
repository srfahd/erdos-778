"""Check the S and P transitions on twelve, separating Y2."""
from collections import Counter
from itertools import combinations
from upto21 import check, edge, free, fresh, game, play, withdraw


def ten(s, x, r=None, b=None, g=None):
    assert len(s[0]) == 10 and x in s[0]
    t = {i: 2 * (i == x) for i in s[0]}, set()
    name = 'mark'
    if r:
        assert r in free(t) and x in b
        t = play(play(t, r, 1), b, -1)
        name = 'spoke' if x in r else 'near' if set(r) & set(b) else 'far'
    if g:
        assert g in free(t)
        t = play(t, g, 1)
    assert t == s
    return name


def fours(s):
    d, used = s
    assert len(d) == 10 and len(used) == 4
    for i, v in d.items():
        assert v <= sum(i in e for e in used) <= 3


def twins(t, f, star, cnt):
    w = fresh(t)[0]
    i, j = (0, 2) if star else (1, 3)
    v = play(t, edge(i, w), -1)
    inner = edge(j, w)
    u = withdraw(play(v, inner, 1), j, w)
    if star:
        label = ten(u, 1, f, (0, 1), (0, 3))
    else:
        label = ten(u, 0, (0, 2), (0, 1), f)
    cnt['wait ' + label] += 1
    h = withdraw(play(v, inner, -1), j, w, -4)
    assert len(free(h)) == 42
    for g in free(h):
        fours(play(h, g, 1))
        cnt['four'] += 1


def table(star):
    if star:
        s = game(12, 1, 1, -1, 1)[0], {(0, 1), (0, 2), (0, 3)}
    else:
        s = game(12, 2, 0, 1, -1)[0], {(0, 1), (0, 2), (1, 3)}
    cnt = Counter()
    assert len(free(s)) == 63
    for f in free(s):
        t = play(s, f, 1)
        if set(f).isdisjoint((0, 2 if star else 3)):
            twins(t, f, star, cnt)
            continue
        if star:
            if 0 in f:
                u = withdraw(play(t, (1, 3), -1), 1, 3)
                label = ten(u, 0, f, (0, 2))
            elif f in ((1, 2), (2, 3)):
                x, = set(f) - {2}
                y, = {1, 3} - {x}
                u = withdraw(play(t, edge(2, y), -1), 0, 2)
                label = ten(u, x)
            else:
                x, = set(f) - {2}
                u = withdraw(play(t, edge(0, x), -1), 2, x)
                label = ten(u, 1, (0, 3), (0, 1))
        elif f == (0, 3):
            u = withdraw(play(t, (0, 4), -1), 1, 3)
            label = ten(u, 0, (0, 2), (0, 4))
        elif f == (2, 3):
            u = withdraw(play(t, (0, 3), -1), 0, 3)
            label = ten(u, 2)
        elif 3 in f:
            x, = set(f) - {3}
            u = withdraw(play(t, edge(1, x), -1), 3, x)
            label = ten(u, 0, (0, 2), (0, 1))
        else:
            assert f[0] == 0
            check(t, 12, [0, 3, 1, 2, f[1]], [3, -1, 0, 1, 1], '02 03 04 12')
            label = 'Y2'
        cnt[label] += 1
    print('S' if star else 'P', sorted(cnt.items()))


if __name__ == '__main__':
    table(True)
    table(False)
