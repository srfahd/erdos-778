"""Finite reductions for Q12, Q14, N14 and M16 in Erdős 778(iii)."""

from collections import Counter
from itertools import permutations

from q13 import check, edge, edges, expect, play, q, start, withdraw


def marked_opening(s, n, mark, red, blue):
    # The blue edge meets the mark. On ten vertices the three opening
    # shapes are checked separately by extra12.cpp.
    check(mark in blue)
    expected = {mark: 2}
    for p, sign in ((red, 1), (blue, -1)):
        for v in p:
            expected[v] = expected.get(v, 0) + sign
    expect(s, n, {a: b for a, b in expected.items() if b}, [red, blue])
    if mark in red:
        return "spoke"
    return "near" if set(red) & set(blue) else "far"


def one_red(n):
    initial = play(start(n), (0, 1))
    count = Counter()
    for red in sorted(edges(initial[0]) - initial[1]):
        if 0 in red or 1 in red:
            x, v = red
            y = 1 - x
            expect(withdraw(play(initial, red, (y, v)), y, v), n - 2, {x: 2})
            count["Meeting"] += 1
        else:
            count["Disjoint"] += 1
    check(sum(count.values()) == n * (n - 1) // 2 - 1)
    print("Q", n, "second red", dict(count))
    base = play(initial, (2, 3), (0, 2))
    count.clear()
    for red in sorted(edges(base[0]) - base[1]):
        i, j = red
        if red in ((0, 3), (1, 2)):
            other = (1, 2) if i == 0 else (0, 3)
            t = withdraw(play(base, red, other), 0, 2)
            expect(t, n - 2, {3 if i == 0 else 1: 2})
            name = "P"
        elif red == (1, 3):
            expect(withdraw(play(base, red, (0, 3)), 0, 3), n - 2, {1: 2})
            name = "P"
        elif i < 4:
            a = 0 if i < 2 else 2
            s = withdraw(play(base, red, (a, 3 - a)), 2 - a, 3 - a)
            if i != a:
                name = marked_opening(s, n - 2, i, red, (a, i))
            elif n == 12:
                name = marked_opening(s, 10, a + 1, red, (a, a + 1))
            else:
                expect(s, 12, {a + 1: 1, j: 1}, [(a, a + 1), red])
                name = "two leaves"
        elif n == 12:
            s = withdraw(play(base, red, (1, 2)), 0, 1)
            name = marked_opening(s, 10, 3, red, (2, 3))
        else:
            for r, b in [((0, 3), (1, 2)), ((1, 2), (0, 3))]:
                s = play(play(base, red, (1, 3)), r, b)
                q(withdraw(withdraw(s, 0, 2), 1, 3), 10, red)
            name = "Q10"
        count[name] += 1
    check(sum(count.values()) == n * (n - 1) // 2 - 3)
    print("Q", n, "third red", dict(count))


def leaf_roots():
    # The center 0 and the leaves 1,2. Move strings below use fresh
    # representatives. In each table enumerate all their assignments.
    s = play(play(start(12), (0, 1)), (0, 2))
    s[0][0] = 0
    check_leaves(s, True, """
    13 12 02 Q
    03 12 12 Q
    34 12 01 Q
    12 03 -- next
    """)
    s = play(s, (1, 2), (0, 3))
    check_leaves(s, True, """
    14 23 02 H 13
    13 23 02 H 13
    45 13 01 H 23
    34 13 01 H 23
    04 14 -- next
    """)
    s = play(s, (0, 4), (1, 4))
    check_leaves(s, False, """
    24 13 01 H 23
    25 13 01 H 23
    23 13 01 H 23
    15 24 24 P 1053
    13 23 23 Z 104
    05 24 14 S 0253
    45 13 01 H 23
    56 13 01 H 23
    34 13 01 H 23
    35 13 01 H 23
    """)


def check_leaves(s, symmetric, rows):
    d, used = s
    initial = {v for e in used for v in e}
    seen = set()
    count = Counter()
    for line in rows.strip().splitlines():
        red, blue, pair, name, *order = line.split()
        slots = {int(i) for t in (red, blue) for i in t} - initial
        for labels in permutations(sorted(d.keys() - initial), len(slots)):
            for swap in range(1 + symmetric):
                f = {i: i for i in initial}
                f.update(zip(sorted(slots), labels))
                if swap:
                    f[1], f[2] = 2, 1

                def named(t):
                    return tuple(f[int(x)] for x in t)

                r = edge(*named(red))
                if r in seen:
                    continue
                seen.add(r)
                t = play(s, r, named(blue))
                count[name] += 1
                if name == "next":
                    continue
                h = withdraw(t, *named(pair))
                if name == "Q":
                    (e,) = h[1]
                    q(h, 10, e)
                elif name == "H":
                    u, v = named(order[0])
                    expected = {u: 2, v: -2}
                    for w in r:
                        expected[w] = expected.get(w, 0) + 1
                    expect(h, 10, expected, [r])
                else:
                    scores, missing = {
                        "P": ([2, 0, 1, -1], ["01", "02", "13"]),
                        "S": ([1, 1, 1, -1], ["01", "02", "03"]),
                        "Z": ([2, 0, 0], ["01", "02", "12"]),
                    }[name]
                    p = named(order[0])
                    moves = [edge(p[int(i)], p[int(j)]) for i, j in missing]
                    expect(h, 10, {a: b for a, b in zip(p, scores) if b}, moves)
    check(seen == edges(d) - used)
    print("Two leaves", len(used), "occupied", len(seen), dict(count))


def marked16():
    x, y = 0, 1
    base = play(start(16, x), blue=(x, y))
    count = Counter()
    for red in sorted(edges(base[0]) - base[1]):
        i, j = red
        w = min(base[0].keys() - {x, y, i, j})
        if i == x:
            s = play(play(base, red, (x, w)), (y, w))
            q(withdraw(s, y, w), 14, red)
            count["xz"] += 1
        elif i == y:
            expect(withdraw(play(base, red, (x, j)), y, j), 14, {})
            count["yz"] += 1
        else:
            s = play(play(base, red, (x, w)), (y, w))
            q(withdraw(s, x, y), 14, red)
            count["uv"] += 1
    check(sum(count.values()) == 119)
    print("M16 incident", dict(count))
    base = play(start(16, x), blue=(1, 2))
    count.clear()
    for red in sorted(edges(base[0]) - base[1]):
        y, z = (2, 1) if 2 in red else (1, 2)
        if x not in red:
            w = min(base[0].keys() - set(red) - {x, y, z})
            s = withdraw(play(base, red, (x, w)), x, w)
            if y in red:
                (v,) = set(red) - {y}
                expect(withdraw(play(s, (z, v)), y, z), 12, {v: 2})
                count["P12"] += 1
            else:
                q(withdraw(s, y, z), 12, red)
                count["Q12"] += 1
        elif y in red:
            expect(withdraw(play(base, red, (x, z)), x, z), 14, {})
            count["K14"] += 1
        else:
            count["Pending"] += 1
    check(sum(count.values()) == 119)
    print("M16 disjoint", dict(count))
    y, z, b = 1, 2, 3
    s = play(base, (x, b), (x, y))
    p = (y, b)
    r = (x, z)
    zero = withdraw(play(s, r, p), x, y)
    shifted = withdraw(play(s, p, r), x, y)
    expect(zero, 14, {})
    expect(shifted, 14, {b: 2, z: -2})
    count.clear()
    for red in sorted(edges(zero[0])):
        if red == edge(b, z):
            q(withdraw(play(play(s, red, p), r), x, y), 14, red)
            c = 4
            t = play(play(shifted, red, (b, c)), (z, c))
            expect(withdraw(t, z, c), 12, {b: 2})
            count["bz"] += 1
            continue
        touches = {b, z}.intersection(red)
        for orientation in (zero, shifted):
            t = play(orientation, red, (b, z))
            if touches:
                (v,) = set(red) - touches
                (w,) = {b, z} - touches
                expect(withdraw(play(t, (w, v)), b, z), 12, {v: 2})
            else:
                q(withdraw(t, b, z), 12, red)
        count["One" if touches else "Neither"] += 1
    check(sum(count.values()) == 91)
    print("N14 first clique edge", dict(count))


if __name__ == "__main__":
    leaf_roots()
    for n in (12, 14):
        one_red(n)
    marked16()
