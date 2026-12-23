"""Exhaust the ordinary star rule, including both directions of redirection."""

from collections import Counter
from itertools import combinations


def edge(i, j):
    return min(i, j), max(i, j)


def img(e):
    return edge(*(i ^ 1 for i in e))


def test(n):
    V = range(n)
    pairs = set(combinations(V, 2))
    internal = {e for e in pairs if img(e) == e}
    seen = set()
    counts = Counter()

    def visit(red, blue, correction, stage):
        key = red, blue, correction, stage
        if key in seen:
            return
        seen.add(key)
        counts[stage] += 1
        free = pairs - red - blue
        assert not red & blue and len(red) == len(blue)
        assert len(free) >= 2 and len(internal - free) <= 1
        diff = {img(e) for e in free} ^ free
        c = Counter()
        for e in red:
            c.update(e)
        for e in blue:
            c.subtract(e)
        d = Counter({i: c[i] + c[i ^ 1] for i in V})
        if correction is None:
            assert not diff and not any(d.values())
        else:
            assert diff == {correction, img(correction)} and img(correction) in free
            for sign in (-1, 1):
                u = d.copy()
                for i in correction:
                    u[i] += sign
                    u[i ^ 1] -= sign
                assert sum(sorted([0, 0, *u.values()])[-2:]) <= 2
        hubs = set(V)
        for f in red:
            hubs.intersection_update(f)
        assert hubs
        for r in free:
            if not set(r) & hubs:
                continue
            g, b, mode = correction, img(r), stage
            if r in internal:
                assert not correction
                a = min(set(r) & hubs)
                w = min(i for i in V if i not in r and edge(a, i) in free)
                g = b = edge(a, w)
                mode = "first fixed" if not red else "later fixed"
            elif not correction and red:
                v, = set(r) & hubs
                w, = set(r) - {v}
                if edge(v, w ^ 1) in red:
                    g, b, mode = r, edge(v, v ^ 1), "prevent"
            elif stage == "first fixed":
                f, = internal & red
                a, w = sorted(correction, key=lambda x: x not in f)
                if r == edge(a ^ 1, w ^ 1):
                    g = b = edge(a ^ 1, w)
                    mode = "switch"
                elif r == edge(a ^ 1, w):
                    g, b, mode = r, edge(a ^ 1, w ^ 1), "reverse"
            assert b in free - {r}
            visit(red | {r}, blue | {b}, g, mode)

    visit(frozenset(), frozenset(), None, "ordinary")
    print(n, len(seen), counts, flush=True)


if __name__ == "__main__":
    for n in (4, 6, 8, 10, 12):
        test(n)
