"""Enumerate the reductions in q13.md. Checks no search certificates."""

from collections import Counter
from itertools import combinations


def check(ok):
    if not ok:
        raise ValueError("Invalid transition")


def edge(u, v):
    return min(u, v), max(u, v)


def edges(vertices):
    return set(combinations(sorted(vertices), 2))


def start(n, mark=None):
    return {i: 2 * (i == mark) for i in range(n)}, set()


def play(state, red=None, blue=None):
    scores, occupied = state
    d, used = scores.copy(), occupied.copy()
    for e, value in ((red, 1), (blue, -1)):
        if e is None:
            continue
        u, v = e
        check(u != v and edge(u, v) not in used)
        used.add(edge(u, v))
        d[u] += value
        d[v] += value
    return d, used


def withdraw(state, u, v):
    d, used = state
    keep = {i: value for i, value in d.items() if i not in (u, v)}
    check(u != v and d[u] + d[v] <= 0 and edge(u, v) in used)
    for i in keep:
        check((edge(i, u) in used) == (edge(i, v) in used))
    return keep, {e for e in used if set(e) <= keep.keys()}


def expect(state, n, nonzero, missing=()):
    d, used = state
    check(len(d) == n and {i: value for i, value in d.items() if value} == nonzero)
    check(used == {edge(u, v) for u, v in missing})


def q(state, n, e):
    expect(state, n, {i: 1 for i in e}, [e])


def leaves():
    count = Counter()
    base = play(play(start(11), (0, 1)), (0, 2))
    base[0][0] = 0
    for red in sorted(edges(base[0]) - base[1]):
        hits = {1, 2}.intersection(red)
        if not hits:
            q(withdraw(play(base, red, (1, 2)), 1, 2), 9, red)
            count["Q9"] += 1
        else:
            u, v = sorted(base[0].keys() - set(red) - {0, 1, 2})[:2]
            s = withdraw(play(base, red, (u, v)), u, v)
            if len(hits) == 2:
                expect(s, 9, {1: 2, 2: 2}, [(0, 1), (0, 2), red])
                count["T9"] += 1
            else:
                (i,) = hits
                (j,) = set(red) - hits
                expect(s, 9, {3 - i: 1, i: 2, j: 1}, [(0, 1), (0, 2), red])
                count["J"] += 1
    check(sum(count.values()) == 53)
    print("Two leaves", count)


def q13():
    count = Counter()
    initial = play(start(13), (0, 1))
    for red in sorted(edges(initial[0]) - initial[1]):
        if 0 in red or 1 in red:
            x, v = red
            y = 1 - x
            expect(withdraw(play(initial, red, (y, v)), y, v), 11, {x: 2})
            count["Meeting"] += 1
        else:
            count["Disjoint"] += 1
    check(count == {"Meeting": 22, "Disjoint": 55})
    print("Second red", count)

    # After disjoint red edges, rename them 01 and 23.
    base = play(initial, (2, 3), (0, 2))
    count.clear()
    for red in sorted(edges(base[0]) - base[1]):
        i, j = red
        if red in ((0, 3), (1, 2)):
            other = (1, 2) if i == 0 else (0, 3)
            expect(withdraw(play(base, red, other), 0, 2), 11, {3 if i == 0 else 1: 2})
            count["03"] += 1
        elif red == (1, 3):
            expect(withdraw(play(base, red, (0, 3)), 0, 3), 11, {1: 2})
            count["13"] += 1
        elif i < 4:
            a = 0 if i < 2 else 2
            s = withdraw(play(base, red, (a, 3 - a)), 2 - a, 3 - a)
            if i == a:
                expect(s, 11, {a + 1: 1, j: 1}, [(a, a + 1), red])
                count["04"] += 1
            else:
                expect(s, 11, {i: 2, a: -1, j: 1}, [(i, a), red])
                count["14"] += 1
        else:
            for r, b in [((0, 3), (1, 2)), ((1, 2), (0, 3))]:
                s = play(play(base, red, (1, 3)), r, b)
                q(withdraw(withdraw(s, 0, 2), 1, 3), 9, red)
            count["45"] += 1
    check(sum(count.values()) == 75)
    print("Third red after disjoint edges", count)


def incident():
    x, y = 0, 1
    base = play(start(15, x), blue=(x, y))
    count = Counter()
    for red in sorted(edges(base[0]) - base[1]):
        i, j = red
        w = min(base[0].keys() - {x, y, i, j})
        if i == x:
            s = play(play(base, red, (x, w)), (y, w))
            q(withdraw(s, y, w), 13, red)
            count["xz"] += 1
        elif i == y:
            expect(withdraw(play(base, red, (x, j)), y, j), 13, {})
            count["yz"] += 1
        else:
            s = play(play(base, red, (x, w)), (y, w))
            q(withdraw(s, x, y), 13, red)
            count["uv"] += 1
    check(sum(count.values()) == 104)
    print("M15 incident", count)


def m15():
    x = 0
    base = play(start(15, x), blue=(1, 2))
    count = Counter()
    for red in sorted(edges(base[0]) - base[1]):
        y, z = (2, 1) if 2 in red else (1, 2)
        if x not in red:
            w = min(base[0].keys() - set(red) - {x, y, z})
            s = withdraw(play(base, red, (x, w)), x, w)
            if y in red:
                (v,) = set(red) - {y}
                expect(withdraw(play(s, (z, v)), y, z), 11, {v: 2})
                count["P11"] += 1
            else:
                q(withdraw(s, y, z), 11, red)
                count["Q11"] += 1
        elif y in red:
            expect(withdraw(play(base, red, (x, z)), x, z), 13, {})
            count["K13"] += 1
        else:
            count["Pending"] += 1
    check(sum(count.values()) == 104)
    print("M15 disjoint", count)

    # Rename the fresh vertex 3 and the blue endpoints 1,2.
    y, z, b = 1, 2, 3
    s = play(base, (x, b), (x, y))
    p = (y, b)
    r = (x, z)
    zero = withdraw(play(s, r, p), x, y)
    shifted = withdraw(play(s, p, r), x, y)
    expect(zero, 13, {})
    expect(shifted, 13, {b: 2, z: -2})
    count.clear()
    for red in sorted(edges(zero[0])):
        if red == edge(b, z):
            # If still pending, take yb now and concede xz.
            q(withdraw(play(play(s, red, p), r), x, y), 13, red)
            # If already shifted, use bc and concede zc.
            c = 4
            t = play(play(shifted, red, (b, c)), (z, c))
            expect(withdraw(t, z, c), 11, {b: 2})
            count["bz"] += 1
            continue
        touches = {b, z}.intersection(red)
        for orientation in (zero, shifted):
            t = play(orientation, red, (b, z))
            if touches:
                (v,) = set(red) - touches
                (w,) = {b, z} - touches
                expect(withdraw(play(t, (w, v)), b, z), 11, {v: 2})
            else:
                q(withdraw(t, b, z), 11, red)
        count["One" if touches else "Neither"] += 1
    check(sum(count.values()) == 78)
    print("M15 first clique edge", count)


def opening():
    s = play(start(17), (0, 1), (2, 3))
    count = 0
    for u in (0, 1):
        for w in range(4, 17):
            t = withdraw(play(s, (u, w), (1 - u, w)), 1 - u, w)
            expect(t, 15, {u: 2, 2: -1, 3: -1}, [(2, 3)])
            count += 1
    for y in (2, 3):
        z = 5 - y
        for w in range(4, 17):
            f = min(set(range(4, 17)) - {w})
            t = withdraw(play(s, (y, w), (z, w)), y, w)
            q(withdraw(play(t, (z, f)), z, f), 13, (0, 1))
            count += 1
    check(count == 52)
    print("Disjoint opening", count)
    s = play(start(17), (0, 1), (0, 2))
    count = 0
    for w in range(3, 17):
        t = withdraw(play(s, (0, w), (1, w)), 1, w)
        expect(t, 15, {0: 1, 2: -1}, [(0, 2)])
        count += 1
    t = withdraw(play(s, (1, 2), (1, 3)), 0, 2)
    expect(t, 15, {1: 1, 3: -1}, [(1, 3)])
    count += 1
    for w in range(3, 17):
        t = withdraw(play(s, (2, w), (1, 2)), 0, 1)
        expect(t, 15, {2: -1, w: 1}, [(2, w)])
        count += 1
    for red in combinations(range(3, 17), 2):
        f = min(set(range(3, 17)) - set(red))
        t = withdraw(play(s, red, (1, 2)), 0, 1)
        q(withdraw(play(t, (2, f)), 2, f), 13, red)
        count += 1
    check(count == 120)
    print("Incident opening", count)


if __name__ == "__main__":
    leaves()
    q13()
    incident()
    m15()
    opening()
