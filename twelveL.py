"""Check all choices and both orders of the last split in twelveL.md."""
from collections import Counter
from itertools import combinations
from upto21 import check, edge, free, fresh, game, play, withdraw


def ten(s, leaf):
    check(s, 10, [0, 1, 2, 3, leaf], [0, 1, 1, 1, 1],
          '01 02 03 04 12 13 23')


def nine(s, leaf, f):
    ten(s, leaf)
    t = play(s, f, 1)
    d, used = t
    g = [e for e in free(t) if 0 in e]
    assert len(g) in (4, 5)
    assert d[0] + len(g) - 2 <= 3
    assert {e for e in used if 0 not in e} == (
        {(1, 2), (1, 3), (2, 3)} | ({f} if 0 not in f else set()))
    for i, v in d.items():
        if i:
            demand = 2 if i <= 3 else 3
            assert v + sum(i in e for e in free(t)) - 2*demand <= 3
    return 'full' if 0 in f else 'corner' if min(f) <= 3 else 'other'


def center(t, f, cnt):
    leaf = f[1]
    v = fresh(t)[0]
    t = play(t, edge(0, v), -1)
    pair = edge(4, v)
    for g in free(t):
        u = play(t, g, 1)
        if g == pair:
            ten(withdraw(u, *pair), leaf)
            cnt['direct'] += 1
        elif set(pair).intersection(g):
            j, = set(pair) - set(g)
            k, = set(g) - set(pair)
            w = play(u, edge(j, k), -1)
            ten(withdraw(play(w, pair, 1), *pair), leaf)
            q = withdraw(play(w, pair, -1), *pair, -4)
            assert len(free(q)) == 38
            cnt['wait'] += 1
            for h in free(q):
                cnt[nine(q, leaf, h)] += 1
        else:
            q = withdraw(play(t, pair, -1), *pair, -4)
            cnt[nine(q, leaf, g)] += 1


def marked(s, y, e, b, final=None):
    # Marked ten after e/b, optionally followed by another red.
    z, = set(b) - {y}
    assert b == edge(y, z) and e != b and y not in e
    q = {i: 2 * (i == z) for i in s[0]}, set()
    q = play(play(q, e, 1), b, -1)
    if final:
        assert final in free(q)
        q = play(q, final, 1)
    assert q == s
    return ('spoke' if z in e else 'far') + ('+' if final else '')


def others(t, f, cnt):
    x = min({1, 2, 3} - set(f))
    e = tuple(sorted({1, 2, 3} - {x}))
    u = withdraw(play(t, edge(x, 4), -1), 0, x)
    if 4 in f:
        cnt[marked(u, 4, e, f)] += 1
        return
    assert len(free(u)) == 43
    for g in free(u):
        v = play(u, g, 1)
        if 4 in g:
            cnt[marked(v, 4, e, g, f)] += 1
        else:
            w = fresh(v)[0]
            d, h = withdraw(play(v, edge(4, w), -1), 4, w, -4)
            assert len(d) == 8 and len(h) == 3 and h == {e, f, g}
            assert all(i == sum(a in b for b in h) for a, i in d.items())
            cnt['eight'] += 1


def shape(edges):
    return tuple(sorted(sum(i in e for e in edges) for i in range(8)))


def main():
    all_shapes = {shape(h) for h in combinations(combinations(range(8), 2), 3)}
    cases = ['010203', '010212', '011223', '010234', '012345']
    assert len(all_shapes) == 5
    assert all_shapes == {shape([tuple(map(int, q[i:i + 2]))
                                 for i in range(0, 6, 2)]) for q in cases}

    l = game(12, 1, 1, 1, 1)[0], set(combinations(range(4), 2))
    t = play(l, (0, 4), -1)
    assert len(free(t)) == 59
    for yes, routine in [(True, center), (False, others)]:
        cnt = Counter()
        for f in free(t):
            if (0 in f) == yes:
                cnt['first'] += 1
                routine(play(t, f, 1), f, cnt)
        print(sorted(cnt.items()))


if __name__ == '__main__':
    main()
