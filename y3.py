"""Reduce Y3 to one position after red 67 and fixed nine-vertex tests."""
from collections import Counter
from upto21 import check, edge, free, fresh, game, play


def remove(s, i, j, singles):
    d, used = s
    assert edge(i, j) in used
    t = {z: u for z, u in d.items() if z not in (i, j)}
    extra = {}
    for z in t:
        row = {edge(i, z), edge(j, z)} - used
        if len(row) == 1:
            e, = row
            extra[e] = z
            t[z] += 1
    assert set(extra) == set(singles)
    assert d[i] + d[j] + len(extra) % 2 == -4
    return t, {e for e in used if i not in e and j not in e}


def leaf(s, cnt):
    d, used = s
    assert len(d) == 10 and 0 in d
    assert d[0] + sum(0 in e for e in free(s)) % 2 <= 3
    holes = [e for e in used if 0 not in e]
    demands = {i: (v + sum(i in e for e in free(s)) - 3) // 2
               for i, v in d.items() if i}
    assert all((v + sum(i in e for e in free(s))) % 2 for i, v in d.items())
    if not holes:
        values = sorted(demands.values())
        assert values[-1] <= 4 and values[-2] <= 3
        cnt['fresh'] += 1
    elif len(holes) == 1:
        assert max(demands.values()) <= 3
        cnt['one'] += 1
    else:
        assert len(holes) == 2 and (1, 2) in holes
        assert all(1 in e for e in holes)
        assert all(v <= 3 - (i in (1, 2)) for i, v in demands.items())
        cnt['two'] += 1


def first(t, f):
    u = play(t, (0, 1), -1)
    if f == (2, 6):
        return remove(u, 1, 6, [])
    links = [(2, 6)]
    if not set(f).isdisjoint((1, 6)):
        a, = {1, 6} - set(f)
        b, = set(f) - {1, 6}
        links.append(edge(a, b))
    return remove(u, 1, 6, links)

def after(t, neg, cnt):
    assert set(fresh(t)) == {i for i in t[0] if i and edge(0, i) in free(t)}
    assert len(fresh(t)) % 2 == 0
    for g in free(t):
        u = play(t, g, 1)
        if 0 in g:
            w = fresh(u)[0]
            cnt['spoke'] += 1
            after(play(u, edge(0, w), -1), neg | {w}, cnt)
        elif 1 in g:
            if neg == {7} and g == (1, 7):
                leaf(remove(play(u, (6, 7), -1), 6, 7, []), cnt)
            else:
                w = min(neg - set(g))
                leaf(remove(play(u, edge(6, w), -1), 6, w, [edge(1, w)]), cnt)
        elif 6 in g:
            if neg == {7} and g == (6, 7):
                check(u, 12, range(8), [3, -1, 0, 1, 1, 1, -1, 0],
                      '01 02 03 04 05 06 07 12 16 67')
                cnt['last'] += 1
            else:
                w = min(neg - set(g))
                leaf(remove(play(u, edge(1, w), -1), 1, w,
                            [edge(2, w), edge(6, w)]), cnt)
        else:
            leaf(remove(play(u, (2, 6), -1), 1, 6, []), cnt)


if __name__ == '__main__':
    y = (game(12, 3, -1, 0, 1, 1, 1, -1)[0],
         {(0, i) for i in range(2, 7)} | {(1, 2)})
    s = play(y, (1, 6), -1)
    left, right = Counter(), Counter()
    for f in free(s):
        t = play(s, f, 1)
        if f == (0, 1):
            after(play(t, (0, 7), -1), {7}, right)
        else:
            leaf(first(t, f), left)
    print(sorted(left.items()), sorted(right.items()))
