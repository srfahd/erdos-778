"""Check the Y2 reduction, using the withdraw and signed-game helpers."""
from collections import Counter
from upto21 import check, edge, free, fresh, game, play, withdraw


def cap(s, pair, singles, cnt):
    d, used = s
    i, j = pair
    assert pair in used
    t = {z: u for z, u in d.items() if z not in pair}
    extra = set()
    for z in t:
        row = {edge(i, z), edge(j, z)} - used
        if len(row) == 1:
            extra.update(row)
            t[z] += 1
    assert extra == set(singles) and len(extra) <= 3
    assert d[i] + d[j] + len(extra) % 2 == -4
    q = t, {e for e in used if set(e).isdisjoint(pair)}
    assert len(t) == 10 and 0 in t
    assert t[0] + sum(0 in e for e in free(q)) % 2 <= 3
    holes = [e for e in q[1] if 0 not in e]
    targets = sorted(t[i] + sum(i in e for e in free(q)) for i in t if i)
    assert len(holes) <= 1
    if holes:
        assert targets[-1] <= 9
        cnt['one'] += 1
    else:
        assert targets[-2] <= 9 and targets[-1] <= 11
        cnt['none'] += 1


def spoke(s, a, b, blue, cnt):
    assert s[0][0] == 3 and sum(0 in e for e in free(s)) % 2 == 0
    assert all(s[0][z] == -1 for z in blue)
    for h in free(s):
        t = play(s, h, 1)
        if 0 in h:
            w = fresh(t)[0]
            cnt['later'] += 1
            spoke(play(t, edge(0, w), -1), a, b, blue + [w], cnt)
        elif 1 not in h:
            z = min({3, 4, a} - set(h))
            cap(play(t, edge(1, z), -1), edge(1, z),
                [edge(2, z), edge(b, z)], cnt)
        elif set(blue) - set(h):
            z = min(set(blue) - set(h))
            cap(play(t, edge(1, z), -1), edge(1, z),
                [edge(2, z), edge(b, z), edge(h[1], z)], cnt)
        else:
            assert blue == [h[1]]
            q = withdraw(play(t, (3, 4), -1), 3, 4)
            check(q, 10, [0, 1, 2, a, b, h[1]], [3, -2, 0, 1, 0, 0],
                  '01 02 03 04 05 12 14 15')
            cnt['ten'] += 1


def after(s, a, b, cnt, third):
    for g in free(s):
        t = play(s, g, 1)
        if g == edge(0, b):
            w = fresh(t)[0]
            cnt['spoke'] += 1
            spoke(play(t, edge(0, w), -1), a, b, [w], third)
            continue
        u = play(t, edge(0, b), -1)
        pair = edge(1, b)
        links = [edge(2, b)]
        if g == edge(2, b):
            links.clear()
        elif not set(g).isdisjoint(pair):
            i, = set(pair) - set(g)
            j, = set(g) - set(pair)
            links.append(edge(i, j))
        cap(u, pair, links, cnt)


def main():
    y = (game(12, 3, -1, 0, 1, 1)[0], {(0, 2), (0, 3), (0, 4), (1, 2)})
    s = play(y, (0, 1), -1)
    first, second, third = Counter(), Counter(), Counter()
    assert len(free(s)) == 61
    for f in free(s):
        t = play(s, f, 1)
        if 0 in f:
            w = fresh(t)[0]
            v = play(t, edge(1, w), -1)
            assert len(free(v)) == 59
            after(v, f[1], w, second, third)
            first['wait'] += 1
        elif f in ((1, 3), (1, 4)):
            x = f[1]
            z, = {3, 4} - {x}
            q = withdraw(play(t, edge(2, x), -1), 1, x)
            check(q, 10, [0, z, 2], [2, 1, -1], '01 02')
            first['spoke'] += 1
        elif 1 in f:
            q = withdraw(play(t, (3, 4), -1), 3, 4)
            check(q, 10, [0, 1, 2, f[1]], [2, -1, 0, 1], '01 02 12 13')
            first['ten'] += 1
        else:
            w = fresh(t)[0]
            cap(play(t, edge(1, w), -1), edge(1, w),
                [edge(0, w), edge(2, w)], first)
    print(sorted(first.items()), sorted(second.items()), sorted(third.items()))


if __name__ == '__main__':
    main()
