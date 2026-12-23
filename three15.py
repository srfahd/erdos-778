"""Three centers on fifteen after the seventh red edge."""

from collections import Counter
from functools import lru_cache
from itertools import combinations

V = set(range(15))
ROOT = (3, 5, 6)
CASES = (
    ((1, 1, 1), (3, 5, 6) + (7,) * 9, ()),
    ((0, 1, 2), (3, 3, 5) + (7,) * 9, ()),
    ((0, 2, 2), (3, 5) + (7,) * 8, (3, 5)),
)


def shapes(k, start=0, least=(1, False)):
    """Components are paths or cycles ordered by length, paths first at ties."""
    if k == 0:
        yield set()
        return
    for length in range(1, k + 1):
        for cycle in (False, True):
            kind = (length, cycle)
            if kind < least or (cycle and length < 3):
                continue
            end = start + length - int(cycle)
            assert end < 15
            part = {(i, i + 1) for i in range(start, end)}
            if cycle:
                part.add((start, end))
            for rest in shapes(k - length, end + 1, kind):
                yield part | rest


def degrees(h):
    return Counter(i for e in h for i in e)


def edge(i, j):
    return min(i, j), max(i, j)


def classify(h):
    d = degrees(h)
    assert len(h) == 7 and max(d.values()) <= 2
    for t in combinations(range(15), 3):
        t = sorted(t, key=lambda x: d[x])
        c = tuple(d[x] for x in t)
        if c not in [p[0] for p in CASES]:
            continue
        if any(edge(i, j) in h for i, j in combinations(t, 2)):
            continue
        v = V - set(t)
        masks = {i: sum(1 << j for j in range(3) if edge(i, t[j]) not in h) for i in v}
        residual = {e for e in h if set(e) <= v}
        for extra in [None] if sum(c) == 3 else combinations(sorted(v), 2):
            holes = residual if extra is None else residual | {extra}
            if len(holes) != 4:
                continue
            seq = sorted(degrees(holes).values())
            if max(seq) > 3 or seq in ([1, 2, 2, 3], [2, 2, 2, 2]):
                continue
            special = set(extra or ())
            rows = tuple(sorted(masks[i] for i in v - special))
            links = tuple(sorted(masks[i] for i in special))
            if (c, rows, links) in CASES:
                return CASES.index((c, rows, links))
    raise AssertionError(h)


@lru_cache(None)
def fit(c, internal, rows, free, red, links):
    """Bob wants ceiling four at the centers and a blue in every row."""
    if not rows and not free and not internal and not links:
        return max(c) <= 4
    if rows and rows[0] == 0:
        return False
    if sum(m in (1, 2, 4) for m in rows) > int(not red):
        return False
    if max(c) > 4 + int(not red):
        return False
    delta = 1 if red else -1

    # The extra edge, if present, joins the two special rows.
    # Mask 8 indicates a special row that already has blue.
    if links:
        for i, m in enumerate(links):
            for j in range(3):
                b = 1 << j
                if m & b:
                    nc = list(c)
                    nc[j] += delta
                    f = free
                    p = list(links)
                    p[i] = m ^ b if red else 8
                    if not red:
                        f ^= m ^ b
                    if (
                        fit(tuple(nc), internal, rows, f, not red, tuple(sorted(p)))
                        != red
                    ):
                        return not red
        r = list(rows)
        f = free
        for m in links:
            if m == 8:
                continue
            if red:
                r.append(m)
            else:
                f ^= m
        if fit(c, internal, tuple(sorted(r)), f, not red, ()) != red:
            return not red

    for i, m in enumerate(internal):
        nc = tuple(c[j] + delta * ((m >> j) & 1) for j in range(3))
        rest = internal[:i] + internal[i + 1 :]
        if fit(nc, rest, rows, free, not red, links) != red:
            return not red

    for i, m in enumerate(rows):
        if i and rows[i - 1] == m:
            continue
        for j in range(3):
            b = 1 << j
            if m & b:
                nc = list(c)
                nc[j] += delta
                f = free
                r = list(rows)
                r.pop(i)
                if red:
                    r.append(m ^ b)
                    r.sort()
                else:
                    f ^= m ^ b
                if fit(tuple(nc), internal, tuple(r), f, not red, links) != red:
                    return not red

    for j in range(3):
        b = 1 << j
        if free & b:
            nc = list(c)
            nc[j] += delta
            if fit(tuple(nc), internal, rows, free ^ b, not red, links) != red:
                return not red
    return red


if __name__ == "__main__":
    print(Counter(classify(h) for h in shapes(7)))
    for c, rows, links in CASES:
        assert fit(c, ROOT, rows, 0, False, links)
        print(c, fit.cache_info().misses)
        fit.cache_clear()
