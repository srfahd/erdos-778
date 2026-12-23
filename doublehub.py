"""Interruptions of two stars. Keep every pairwise intersecting prefix."""

from collections import Counter
from itertools import combinations


def edge(i, j):
    return min(i, j), max(i, j)


def check(n):
    v = set(range(n))
    pairs = set(combinations(range(n), 2))

    def p(i):
        return i if i == n - 1 and n % 2 else i ^ 1

    def img(e):
        return edge(*(p(i) for i in e))

    fixed = {e for e in pairs if img(e) == e}
    seen = set()
    counts = Counter()

    def visit(R, B, unmatched, stage):
        key = R, B, unmatched, stage
        if key in seen:
            return
        seen.add(key)
        free = pairs - R - B
        assert not R & B and len(R) == len(B)
        assert len(free) >= 2
        diff = {img(e) for e in free} ^ free
        c = Counter(i for e in R for i in e)
        c.subtract(i for e in B for i in e)
        d = [c[i] + c[p(i)] for i in range(n)]
        if unmatched is None:
            assert not diff and not any(d)
        else:
            assert img(unmatched) in free and diff == {unmatched, img(unmatched)}
            for sign in (-1, 1):
                u = d.copy()
                for i in unmatched:
                    u[i] += sign
                    u[p(i)] -= sign
                assert sorted(u)[-2:] == [0, 2] and min(u) == -2
        H = v.intersection(*R)
        if not H:
            assert len(R) == 3
            counts["triangle"] += 1
            return
        for f in free:
            if not all(set(e) & set(f) for e in R):
                continue
            g, b, t = unmatched, img(f), stage
            hub = H & set(f)
            if not hub:
                if f in fixed or f == img(unmatched or f):
                    if f in fixed:
                        assert not unmatched
                    else:
                        assert unmatched in B
                    a = min((R | {f}) & fixed)[0]
                    b = g = min(
                        e for e in free - {f} if a in e and img(e) in free - {f}
                    )
                    t = "triangle repair"
            elif f in fixed:
                assert unmatched is None
                a = min(hub)
                w = min(
                    i
                    for i in v - set(f)
                    if edge(a, i) in free
                    and img(edge(a, i)) in free
                    and (R or i != p(i))
                )
                b = g = edge(a, w)
                t = "later fixed" if R else "first fixed"
            elif unmatched is None and len(R) == n - 3:
                (a,) = hub
                if a != p(a):
                    b, g, t = edge(a, p(a)), f, "prevention"
            elif stage == "first fixed":
                (e,) = R & fixed
                a, w = sorted(unmatched, key=lambda x: x not in e)
                if f == edge(p(a), p(w)):
                    b = g = edge(p(a), w)
                    t = "switch"
                elif f == edge(p(a), w):
                    b, g, t = edge(p(a), p(w)), f, "reverse"
            assert b in free - {f}
            if stage != t:
                counts[t] += 1
            visit(R | {f}, B | {b}, g, t)

    visit(frozenset(), frozenset(), None, "ordinary")
    print(n, len(seen), dict(counts), flush=True)


for m in range(5, 12):
    check(m)
