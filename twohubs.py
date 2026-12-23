"""Finite payment and comparison tests for twohubs.md."""

from collections import Counter
from itertools import combinations
from random import Random


def edge(x, y):
    assert x != y
    return tuple(sorted((x, y)))


def twin(x):
    return x ^ 1


def pair(x):
    return edge(x, twin(x))


def image(e):
    return edge(*map(twin, e))


def legal(red):
    return sum(d > 1 for d in Counter(x for e in red for x in e).values()) <= 2


def check(m, runs=0):
    rng = Random(541 + m)
    vertices = set(range(m))
    edges = set(combinations(vertices, 2))
    ans = Counter()
    seen = set()

    def compare(red, blue, owed, exchange=None, fixed=None):
        def p(x):
            return x if fixed is not None and x in pair(fixed) else twin(x)

        def mirror(e):
            return edge(*map(p, e))

        assert all(not legal(red | {e}) for e in owed)
        assert not owed & (red | blue)
        blue = blue | owed
        assert not red & blue and red | blue <= edges
        assert len(blue) == len(red)
        free = edges - red - blue
        assert len(free) >= 5
        T = [0] * m
        if fixed is not None:
            T[fixed], T[twin(fixed)] = 2, -2
        for sign, group in [(1, red), (-1, blue)]:
            for e in group:
                for v in e:
                    T[v] += sign
                    T[p(v)] += sign
        exceptional = {e for e in free if mirror(e) not in free}
        redirect = {e: mirror(e) for e in free}
        if exchange:
            u, v = exchange
            assert exceptional == {u, v}
            redirect[u], redirect[v] = v, u
        else:
            assert len(exceptional) <= 1
            for u in exceptional:
                redirect[u] = u
        assert set(redirect.values()) == free
        for last in (-1, 1):
            t = T.copy()
            for u in exceptional:
                sign = 1 if exchange and u == exchange[0] else last
                for x in u:
                    t[x] += sign
                for x in mirror(redirect[u]):
                    t[x] -= sign
            assert sorted(t) in ([0] * m, [-2] + [0] * (m-2) + [2])
        ans['compare'] += 1
        if exchange:
            ans['two links'] += 1

    def isolate(red, blue, a):
        free = edges - red - blue
        assert len(free) >= 2 and not any(a in e for e in free)
        assert len(red) == len(blue) + 1
        scores = [0] * m
        scores[a], scores[twin(a)] = 1, -1
        for sign, group in [(1, red), (-1, blue)]:
            for e in group:
                for v in e:
                    scores[v] += sign
        assert scores[a] == 2 and scores[twin(a)] == 0
        for v in vertices - set(pair(a)):
            assert scores[v] + scores[twin(v)] == 0
        for x, y in free:
            assert edge(x if x == twin(a) else twin(x),
                        y if y == twin(a) else twin(y)) in free
        ans['isolated'] += 1

    def start_fixed(red, blue, a):
        options = [e for e in edges - red - blue if a in e]
        if not options:
            isolate(red, blue, a)
            return
        g = min(options)
        z = next(v for v in g if v != a)
        play(red, blue | {g}, 0, 'fixed', a, z)

    def pay(red, blue, mode, a, z):
        marks = sorted(e for e in red if image(e) == e)
        if mode == 'balanced':
            assert marks == [pair(a)]
            if len(red) == 1:
                b = min(vertices - set(pair(a)))
                # Either reassignment of opposite signs relabels to one
                # ordinary orbit with no intact pairs and no debts.
                r = edge(a, b)
                play(frozenset({r}), frozenset({image(r)}), 0, 'before')
                ans['reassigned'] += 1
            else:
                for v in ([rng.choice(pair(a))] if runs else pair(a)):
                    start_fixed(red, blue, v)
                ans['change partners'] += 1
            return
        if mode == 'settled':
            marks.remove(pair(a))
        owed = set()
        for (c, cc), (d, dd) in zip(marks[::2], marks[1::2]):
            owed.update({edge(c, d), edge(cc, dd)})
        swap = None
        if len(marks) % 2:
            b, bb = marks[-1]
            if mode == 'settled':
                aa = twin(a)
                if z in (b, bb):
                    owed.add(edge(aa, z))
                else:
                    if edge(aa, b) in red | blue or edge(a, bb) in red | blue:
                        b, bb = bb, b
                    owed.add(edge(aa, b))
                    swap = (edge(aa, z), edge(a, bb))
            else:
                assert mode in ('prevent', 'canceled')
                owed.add(edge(b, z))
                if mode == 'prevent':
                    swap = (edge(twin(a), z), edge(bb, twin(z)))
        compare(red, blue, owed, swap)

    def play(red, blue, intact, mode, a=None, z=None, debt=None):
        key = (red, blue, intact, mode, a, z, debt)
        if key in seen:
            return
        seen.add(key)
        ans[mode] += 1
        assert red | blue <= edges and not red & blue
        assert legal(red) and len(red) <= m - 1
        promises = 1 + len(red) - len(blue)
        assert 1 <= promises <= m//2 + 1 - intact
        if debt is not None:
            assert debt not in red | blue and promises == 2
        if mode == 'settled':
            g = edge(twin(a), z)
            assert g not in red | blue and not legal(red | {g})
        choices = [None] + sorted(edges - red - blue)
        if runs:
            rng.shuffle(choices)
            choices = [next(e for e in choices if e is None or legal(red | {e}))]
        if intact and (not runs or rng.randrange(5) == 0):
            play(red, blue, intact-1, mode, a, z, debt)
            if runs:
                return
        for e in choices:
            r = red if e is None else red | {e}
            if not legal(r):
                continue
            mark = e is not None and image(e) == e
            if mode == 'fixed':
                assert not intact and promises == 1
                g = edge(a, twin(z))
                if e is None:
                    compare(r, blue, set(), fixed=a)
                elif mark:
                    if z in e:
                        compare(r, blue, {g}, fixed=a)
                    else:
                        compare(r, blue, {edge(a, e[0])},
                                (g, edge(a, e[1])), a)
                elif e == g:
                    start_fixed(r, blue, a)
                else:
                    f = edge(*(v if v in pair(a) else twin(v) for v in e))
                    assert f not in r | blue
                    play(r, blue | {f}, 0, mode, a, z)
                continue
            if mode == 'pending':
                f = edge(twin(a), twin(z))
                if e == f:
                    play(r, blue | {edge(twin(a), z)}, intact, 'balanced', a)
                else:
                    d = image(e) if e and not mark else None
                    play(r, blue | {f}, intact, 'settled', a, z, d)
                continue
            if debt and (not e or mark):
                play(r, blue | {debt}, intact, mode, a, z)
                continue
            if debt and e == debt:
                i, j = e
                f, d = edge(i, twin(j)), edge(twin(i), j)
                assert {f, d}.isdisjoint(r | blue)
                assert not legal(r | {f}) and not legal(r | {d})
                play(r, blue | {f}, intact, mode, a, z, d)
                ans['repaired'] += 1
                continue
            if mode == 'balanced' and e:
                if set(pair(a)).isdisjoint(e):
                    # From here use grouped payments and the linked proof.
                    ans['return to duel'] += 1
                else:
                    u, v = e if e[0] in pair(a) else e[::-1]
                    play(r, blue | {edge(u, twin(v))}, intact, 'pending', u, v)
                continue
            if mode == 'before' and mark:
                if any(set(e).isdisjoint(f) for f in red):
                    ans['return to duel'] += 1
                elif red:
                    f = min(red)
                    u, v = f if f[0] in e else f[::-1]
                    play(r, blue | {edge(u, twin(v))}, intact, 'settled', u, v)
                elif intact:
                    play(r, blue, intact-1, 'balanced', e[0])
                else:
                    pay(r, blue, 'balanced', e[0], None)
                continue
            if not e or mark:
                if intact:
                    play(r, blue, intact-1, mode, a, z)
                else:
                    pay(r, blue, mode, a, z)
                continue
            if mode == 'before':
                x, y = e
                double = next(((u, twin(v)) for u, v in ((x,y),(y,x))
                               if edge(u, twin(v)) in red), None)
                if double:
                    u, v = double
                    play(r, blue | {pair(u)}, intact, 'prevent', u, v)
                    continue
            if mode == 'prevent' and e == edge(twin(a), z):
                play(r, blue | {pair(z)}, intact, 'canceled', a, z)
                continue
            assert image(e) not in r | blue
            play(r, blue | {image(e)}, intact, mode, a, z, debt)

    for _ in range(runs or 1):
        seen.clear()
        play(frozenset(), frozenset(), m//2, 'before')
    return ans


if __name__ == '__main__':
    print(check(6))
    for m in (8, 10, 12, 14):
        print(m, check(m, 200))
