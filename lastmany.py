"""Finite local checks for paying grouped links before the last spoke."""

from collections import Counter
from itertools import combinations, product


def edge(x, y):
    return min(x, y), max(x, y)


def image(e):
    return edge(*(i ^ 1 for i in e))


def orbits(i, j):
    return tuple(frozenset((e, image(e))) for e in
                 (edge(2*i, 2*j), edge(2*i, 2*j+1)))


def local():
    # An ordinary move across this group before its formation would
    # already have been mirrored. Include that case among the starts.
    first, second = orbits(0, 1)
    E = first | second
    counts = Counter()
    seen = set()

    def visit(red, blue, chosen):
        state = red, blue, chosen
        if state in seen:
            return
        seen.add(state)
        assert not red & blue
        assert chosen in (first, second)
        assert red <= E - chosen and len(red) <= 1
        assert blue - chosen == {image(r) for r in red}
        due = chosen - blue
        assert len(due) == 2 + len(red) - len(blue)
        for g in due:
            counts["payment"] += 1
            visit(red, blue | {g}, chosen)
        for r in E - red - blue:
            if red and not red <= {r, image(r)}:
                continue
            b = image(r)
            new = chosen
            if r in chosen:
                new = E - chosen
                assert not new & (red | blue)
                if b in blue:
                    counts["paid mirror"] += 1
                    b = min(new)
                else:
                    counts["unpaid mirror"] += 1
            else:
                counts["ordinary"] += 1
            assert b in E - red - blue - {r}
            assert len(new - blue - {b}) == len(due)
            visit(red | {r}, blue | {b}, new)

    for part in (first, second):
        visit(frozenset(), frozenset(), part)
        for f in E - part:
            visit(frozenset((f,)), frozenset((image(f),)), part)
    return len(seen), counts


def timing(r):
    # Immediately before a payment, with all spoke pairs decided.
    seen = set()

    def visit(marked, owed, spokes):
        state = marked, owed, spokes
        if state in seen:
            return
        seen.add(state)
        loose = marked % 2
        assert spokes == owed + loose
        assert 0 <= owed <= marked - loose
        if owed:
            visit(marked, owed - 1, spokes - 1)
            if marked < r:
                visit(marked + 1, owed - 1 + 2 * loose, spokes)
        else:
            assert spokes == loose

    for k in range(r + 1):
        visit(k, k - k % 2, k)
    return len(seen)


def terminal():
    # The loose pair is 01. The next fixed pair, if any, is 23.
    # A previous completed group is 45,67. The auxiliary end of the
    # loose correction can lie in any of the other three pairs.
    V = range(8)
    E = set(combinations(V, 2))
    blocks = list(combinations(range(4), 2))
    count = 0

    def check(red, blue, loose):
        assert len(red) == len(blue) and not red & blue
        free = E - red - blue
        assert len(free) >= 2
        assert free ^ {image(e) for e in free} == set(loose) | {image(e) for e in loose}
        d = Counter()
        for e in red:
            d.update(e)
        for e in blue:
            d.subtract(e)
        for sign in (-1, 1):
            t = Counter({i: d[i] + d[i ^ 1] for i in V})
            if len(loose) == 2:
                g, f = loose
                t.update(image(g))
                t.subtract(f)
                for i in image(f):
                    t[i] += sign
                for i in g:
                    t[i] -= sign
            elif loose:
                g, = loose
                for i in image(g):
                    t[i] += sign
                for i in g:
                    t[i] -= sign
            assert sum(sorted(t.values())[-2:]) <= 2

    for statuses in product(range(3), repeat=len(blocks)):
        red = {min(orbits(i, j)[s - 1]) for (i, j), s in zip(blocks, statuses) if s}
        blue = {image(e) for e in red}
        red.update({(0, 1), (4, 5), (6, 7)})
        blue.update(next(o for o in orbits(2, 3) if not o & red))
        for j in (1, 2, 3):
            for part in orbits(0, j):
                if part & red:
                    continue
                g = min(part)
                check(red, blue | {g}, [g])
                if j == 1:
                    check(red | {(2, 3)}, blue | part, [])
                else:
                    f = max(next(o for o in orbits(0, 1) if not o & red))
                    check(red | {(2, 3)}, blue | {g, f}, [g, f])
                count += 2
    return count


if __name__ == "__main__":
    print("Local states and transitions", local())
    print("Payment states", sum(timing(r) for r in range(3, 31)))
    print("Leaf comparisons", terminal())
