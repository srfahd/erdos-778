"""Check the mixed triangle and later stars in upto21.md."""
from collections import Counter
from itertools import combinations


def edge(x, y):
    assert x != y
    return tuple(sorted((x, y)))


def play(s, e, c):
    d, used = s
    assert e not in used
    t = d.copy()
    for i in e:
        t[i] += c
    return t, used | {e}


def fresh(s):
    d, used = s
    return [v for v in d if d[v] == 0 and all(v not in e for e in used)]


def free(s):
    d, used = s
    return sorted(set(combinations(d, 2)) - used)


def withdraw(s, x, y, total=0):
    d, used = s
    assert d[x] + d[y] == total and edge(x, y) in used
    t = {i: q for i, q in d.items() if i not in (x, y)}
    for z in t:
        assert (edge(x, z) in used) == (edge(y, z) in used)
    return t, {e for e in used if x not in e and y not in e}


def game(n, *scores):
    return dict(enumerate(scores + (0,) * (n - len(scores)))), set()


def check(s, n, vs, scores, holes):
    d, used = s
    assert len(d) == n and len(set(vs)) == len(vs) == len(scores)
    assert d.keys() >= set(vs)
    target = dict(zip(vs, scores))
    assert all(v == target.get(i, 0) for i, v in d.items())
    assert used == {edge(vs[int(i)], vs[int(j)]) for i, j in holes.split()}


def shifted(s, m, x, y, f):
    assert play(({i: 2 * ((i == x) - (i == y)) for i in s[0]}, set()), f, 1) == s
    assert len(s[0]) == m and {x, y} <= s[0].keys()
    if x in f:
        return 'H01' if y in f else 'H02'
    return 'H12' if y in f else 'H23'


def lift(m):
    n = m + 2
    a, b, c, d = range(4)
    t = play(play(play(game(n, 2), (a, b), 1), (a, c), -1), (b, c), 1)
    z = (game(n, 1, 1)[0], {(a, c), (b, c)})
    assert play(z, (a, b), 1) == t
    cnt = Counter()
    r = play(t, (c, d), -1)
    for f in free(r):
        rr = play(r, f, 1)
        if c not in f:
            x, u = (a, b) if a not in f else (b, a)
            w = withdraw(play(rr, edge(x, d), -1), x, c)
            cnt[shifted(w, m, u, d, f)] += 1
            continue
        e, = set(f) - {c}
        t1 = play(rr, edge(a, e), -1)
        for g in free(t1):
            t2 = play(t1, g, 1)
            if g == (a, d):
                w = withdraw(play(t2, (b, d), -1), b, d)
                check(w, m, [a, c, e], [2, 0, 0], '01 02 12')
                check(withdraw(w, c, e), m-2, [a], [2], '')
                cnt['Z'] += 1
            elif a in g or c in g:
                p, = set(g) - {a, c}
                q = play(t2, edge(b, e), -1)
                if a in g:
                    check(withdraw(q, b, e), m, [a, c, p, d],
                          [2, 0, 1, -1], '01 02 13')
                    cnt['path'] += 1
                else:
                    check(withdraw(q, a, e), m, [c, b, d, p],
                          [1, 1, -1, 1], '01 02 03')
                    cnt['star'] += 1
            else:
                w = withdraw(play(t2, (a, d), -1), a, c)
                cnt[shifted(w, m, b, d, g)] += 1
    print(m, sorted(cnt.items()))


def marked10(s, a, b):
    d, used = s
    assert len(d) == 10 and all(0 in e for e in used)
    assert len(used) == a+b and d[0] == 2+a-b
    assert all(d[i] in (-1, 1) if (0, i) in used else d[i] == 0 for i in d if i)
    assert sum(d[i] == 1 for i in d if i) == a
    assert (a, b) in ((1, 0), (1, 1), (2, 1))
    return 'P' + str(a) + str(b)


def U(s, k, minus):
    d, used = s
    assert len(d) == 12 and d[0] == 4
    pos = {i for i in d if d[i] == 1}
    neg = {i for i in d if d[i] == -1}
    assert len(pos) == k and len(neg) == k - 2*minus
    assert all(d[i] in (-1, 0, 1) for i in d if i and i != minus)
    assert not minus or d[1] == -2
    assert used == {(0, i) for i in pos | neg}
    return pos, neg


def transpositions():
    d, _ = game(12, 2, 0, -1, 1)
    r = d, {(0, 1), (0, 2), (1, 3)}
    check(play(r, (0, 3), 1), 12, [0, 3, 1, 2], [3, 2, 0, -1], '01 02 03 12')
    w = play(play(game(12), (0, 1), 1), (0, 2), 1)
    path = play(w, (1, 3), -1)
    check(play(path, (0, 4), 1), 12, [0, 3, 1, 2, 4],
          [3, -1, 0, 1, 1], '02 03 04 12')


def shift12():
    s = game(12, 2, -2)
    cnt = Counter()
    for e, f in combinations(free(s), 2):
        t = play(play(s, e, 1), f, 1)
        if any(1 in h and 0 not in h for h in (e, f)):
            cnt['old2'] += 1
        elif (0, 1) in (e, f):
            z = f if e == (0, 1) else e
            if 0 in z:
                U(t, 1, False)
                cnt['U1'] += 1
            else:
                a, b = z
                check(play(t, (0, a), -1), 12, [0, a, 1, b],
                      [2, 0, -1, 1], '01 02 13')
                cnt['R'] += 1
        elif 0 in e and 0 in f:
            U(t, 2, True)
            cnt['U-2'] += 1
        else:
            assert 1 not in e+f and e.count(0)+f.count(0) <= 1
            cnt['old1'] += 1
    print('H', sorted(cnt.items()))


def nine(s, f):
    d, used = s
    assert len(d) == 10 and d[0] == 3 and f in used
    assert all(0 in e for e in used - {f})
    spokes = [i for i in d if i and (0, i) not in used]
    assert len(spokes) % 2 == 0
    assert all(d[i] - (i in f) + (i in spokes) <= 1 for i in d if i)
    return 'nine'


def leaf(s, k, minus, f):
    d = s[0]
    t = play(s, f, 1)
    pos = {i for i in d if d[i] == 1}
    neg = {i for i in d if d[i] == -1}
    new = set(fresh(s))
    if len(neg - set(f)) >= 2:
        i, j = sorted(neg - set(f))[:2]
        return nine(withdraw(play(t, edge(i, j), -1), i, j, -4), f)
    if minus:
        assert d[1] == -2
        if 1 not in f:
            j = min(new - set(f))
            return nine(withdraw(play(t, edge(1, j), -1), 1, j, -4), f)
        j, = set(f) - {1}
        if j in neg:
            assert k in (2, 3)
            check(t, 12, [0, 1, j] + sorted(pos) + sorted(neg - {j}),
                  [3, -1, 0] + [1]*k + [-1]*(k-2), '12 02 03 04' +
                  (' 05 06' if k == 3 else ''))
            return 'Y' + str(k)
        assert k == 2
        if j in pos:
            return marked10(withdraw(play(t, (0, 1), -1), 1, j), 1, 1)
        assert j in new
        return marked10(withdraw(t, 1, j), 2, 1)
    i = min(neg.intersection(f))
    j, = set(f) - {i}
    if j in neg:
        return marked10(withdraw(t, i, j), k, k-1)
    assert k == 1
    if j in new:
        return marked10(withdraw(play(t, (0, j), -1), i, j), 1, 1)
    l, = neg - {i}
    check(t, 12, [0, j, i, l], [3, 2, 0, -1], '01 02 03 12')
    return 'V'


def last():
    d = game(12, 3, -1, 0, 1, 1, 1, -1)[0]
    h = {(0, i) for i in range(2, 7)} | {(1, 2)}
    s = play((d, h), (0, 1), -1)
    count = Counter()
    for f in free(s):
        r = play(s, f, 1)
        if f == (1, 6):
            w = withdraw(play(r, (2, 6), -1), 2, 6, -2)
            check(w, 10, [0, 1, 3, 4, 5], [2, -1, 1, 1, 1], '01 02 03 04')
            count['ten'] += 1
            continue
        if not {1, 6}.intersection(f):
            a, b = 1, 6
            label = 'neither'
        elif 6 in f:
            a, b = 1, fresh(r)[0]
            label = 'six'
        else:
            a, b = 1, 6
            label = 'one'
        count[label] += 1
        d, used = play(r, edge(a, b), -1)
        outside = {a, b}
        vs = sorted(d.keys() - outside)
        unmatched = {i for i in vs if ((edge(a, i) in used) != (edge(b, i) in used))}
        exp = {'neither': {2}, 'six': {0, 2}, 'one': {2, f[1]}}
        assert unmatched == exp[label]
        assert d[a] + d[b] + len(unmatched) % 2 == -4
        spokes = {j for j in vs[1:] if (0, j) not in used}
        assert d[0] + (0 in unmatched) + len(spokes) % 2 <= 3
        inside = {e for e in used if set(e) <= set(vs[1:])}
        assert not inside or (label != 'one' and inside == {f})
        for i in vs[1:]:
            ext = d[i] + (i in unmatched) + (i in spokes) - sum(i in e for e in inside)
            assert ext <= (3 if label == 'one' and i == f[1] else 1)
    print('Y3', sorted(count.items()))


def star(k, minus):
    cnt = Counter()
    d = game(12, 4, -2 if minus else 0)[0]
    q = 1 + minus
    for i in range(q, q + 2*k - 2*minus):
        d[i] = 1 if i < q+k else -1
    s = d, {(0, i) for i in d if abs(d[i]) == 1}
    U(s, k, minus)
    z = fresh(s)[0] if fresh(s) else 1
    r = play(s, (0, z), -1)
    for f in free(r):
        if 0 in f:
            if minus and 1 in f:
                U(play(r, f, 1), k, False)
                label = 'ordinary'
            else:
                U(play(r, f, 1), k+1, minus)
                label = 'advance'
        else:
            label = leaf(r, k, minus, f)
        cnt[label] += 1
    print('U-' if minus else 'U', k, sorted(cnt.items()))


if __name__ == '__main__':
    for m in (12, 13):
        lift(m)
    transpositions()
    shift12()
    last()
    for minus in (False, True):
        for k in range(1+minus, 6+minus):
            star(k, minus)
