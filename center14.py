"""Lifting the second and third center interruptions from twelve to fourteen."""

from collections import Counter
from upto21 import check, edge, free, fresh, game, play, withdraw


def mixed(s, i, j, singles=None):
    d, used = s
    pair = edge(i, j)
    assert pair in used
    t = {z: u for z, u in d.items() if z not in pair}
    extra = set()
    for z in t:
        row = {edge(i, z), edge(j, z)} - used
        if len(row) == 1:
            extra.update(row)
            t[z] += 1
    if singles is not None:
        assert extra == set(singles)
    assert d[i] + d[j] + len(extra) % 2 == (-4 if len(t) == 12 else 0)
    return t, {e for e in used if set(e).isdisjoint(pair)}


def profile(s):
    d, used = s
    assert len(d) in (10, 12) and 0 in d
    h = sum(0 in e for e in used)
    assert d[0] + (len(d) - 1 - h) % 2 <= 3
    f = [e for e in used if 0 not in e]
    assert len(f) <= 1
    ext = {i: d[i] + ((0, i) not in used) - sum(i in e for e in f) for i in d if i}
    high = {i for i in ext if ext[i] > 1}
    reduced = {i for i in ext if ext[i] <= -1}
    assert max(ext.values()) <= 3
    if len(d) == 10:
        assert len(high) + len(f) <= 1
        return "nine-high" if high else "nine"
    if high:
        return (
            "high",
            h,
            d[0],
            tuple(sorted((0, i) in used for i in high)),
            len(reduced),
        )
    if not f:
        return "empty"
    if h <= 3:
        return "four"
    if len(reduced) >= 2:
        return "two"
    if h == 5 and reduced:
        return "five"
    if h == 4:
        return "star4"
    return "other", h, d[0], len(reduced)


def end3(s, cnt):
    if len(s[1]) == 6 and all(0 in e or e == (1, 2) for e in s[1]):
        cnt[profile(s)] += 1
    else:
        cnt[profile(mixed(s, 1, 2))] += 1


def finish(t, cnt):
    q = play(withdraw(t, 6, 7), (0, 1), -1)
    check(q, 12, range(6), [1, -2, 0, 1, 1, 1], "01 02 03 04 05 12")
    cnt["C"] += 1


def third():
    s = (game(14, 3, -1, 0, 1, 1, 1, -1)[0], {(0, i) for i in range(2, 7)} | {(1, 2)})
    t = play(s, (0, 7), -1)
    assert len(free(t)) == 84
    cnt = Counter()
    for f in free(t):
        u = play(t, f, 1)
        if f == (6, 7):
            finish(u, cnt)
        elif f in ((1, 6), (1, 7)):
            (w,) = {6, 7} - set(f)
            v = play(u, edge(1, w), -1)
            finish(play(v, (6, 7), 1), cnt)
            outside = [g for g in free(v) if set(g).isdisjoint((6, 7))]
            assert len(outside) == 61
            for g in outside:
                a = play(play(v, g, 1), (6, 7), -1)
                end3(withdraw(a, 6, 7, -4), cnt)
        elif set(f).isdisjoint((6, 7)):
            end3(withdraw(play(u, (6, 7), -1), 6, 7, -4), cnt)
        else:
            (q,) = {6, 7} & set(f)
            (w,) = {6, 7} - {q}
            r = play(u, (1, w), -1)
            cnt[profile(mixed(r, 1, w, [(0, 1), (2, w)]))] += 1
    print(sorted(cnt.items()))


def extras(q, z, t, count, two):
    d, used = q
    assert len(d) == 12 and d[0] == 2 + two
    h = sum(0 in e for e in used)
    assert h == len(used)
    assert t <= set(d) and all(edge(0, i) in used and d[i] == 1 for i in t)
    assert len(t) == 1 + two
    ext = {i: d[i] + ((0, i) not in used) for i in d if i}
    if ext[z] <= 1:
        assert max(ext.values()) <= 1
        count["empty"] += 1
        return
    assert ext[z] == 3 and all(ext[i] <= 1 for i in ext if i != z)
    assert h == (5 if two else 4) + 2 * sum(v == -1 for v in ext.values())
    key = ("triple" if two else "double") + str(h)
    count[key + (" played" if (0, z) in used else " free")] += 1


def spoke(s, a, b, blue, cnt):
    assert s[0][0] == 3 and sum(0 in e for e in free(s)) % 2 == 0
    assert all(s[0][z] == -1 for z in blue)
    for h in free(s):
        t = play(s, h, 1)
        if 0 in h:
            w = fresh(t)[0]
            cnt["later"] += 1
            spoke(play(t, edge(0, w), -1), a, b, blue + [w], cnt)
        elif 1 not in h:
            z = min({3, 4, a} - set(h))
            q = mixed(play(t, (1, z), -1), 1, z, [edge(2, z), edge(b, z)])
            cnt[profile(q)] += 1
        elif set(blue) - set(h):
            z = min(set(blue) - set(h))
            q = mixed(
                play(t, (1, z), -1), 1, z, [edge(2, z), edge(b, z), edge(h[1], z)]
            )
            extras(q, h[1], {2, b}, cnt, True)
        else:
            assert blue == [h[1]]
            q = withdraw(play(t, (3, 4), -1), 3, 4)
            check(
                q,
                12,
                [0, 1, 2, a, b, h[1]],
                [3, -2, 0, 1, 0, 0],
                "01 02 03 04 05 12 14 15",
            )
            cnt["B"] += 1


def after(s, a, b, cnt, third):
    for g in free(s):
        t = play(s, g, 1)
        if g == edge(0, b):
            w = fresh(t)[0]
            cnt["spoke"] += 1
            spoke(play(t, edge(0, w), -1), a, b, [w], third)
            continue
        u = play(t, edge(0, b), -1)
        pair = edge(1, b)
        links = [edge(2, b)]
        if g == edge(2, b):
            links.clear()
        elif not set(g).isdisjoint(pair):
            (i,) = set(pair) - set(g)
            (j,) = set(g) - set(pair)
            links.append(edge(i, j))
        q = mixed(u, 1, b, links)
        if len(links) == 2:
            extras(q, j, {2}, cnt, False)
        else:
            cnt[profile(q)] += 1


def second():
    y = (game(14, 3, -1, 0, 1, 1)[0], {(0, 2), (0, 3), (0, 4), (1, 2)})
    s = play(y, (0, 1), -1)
    first, second, third = Counter(), Counter(), Counter()
    assert len(free(s)) == 86
    for f in free(s):
        t = play(s, f, 1)
        if 0 in f:
            w = fresh(t)[0]
            v = play(t, edge(1, w), -1)
            assert len(free(v)) == 84
            after(v, f[1], w, second, third)
            first["wait"] += 1
        elif f in ((1, 3), (1, 4)):
            x = f[1]
            (z,) = {3, 4} - {x}
            q = withdraw(play(t, edge(2, x), -1), 1, x)
            check(q, 12, [0, z, 2], [2, 1, -1], "01 02")
            first["spoke"] += 1
        elif 1 in f:
            q = withdraw(play(t, (3, 4), -1), 3, 4)
            check(q, 12, [0, 1, 2, f[1]], [2, -1, 0, 1], "01 02 12 13")
            first["A"] += 1
        else:
            w = fresh(t)[0]
            q = mixed(play(t, (1, w), -1), 1, w, [(0, w), (2, w)])
            first[profile(q)] += 1
    print(sorted(first.items()), sorted(second.items()), sorted(third.items()))


if __name__ == "__main__":
    third()
    second()
