"""Finite extension of the two-strategy comparison. Standard Python 3."""

from itertools import combinations, combinations_with_replacement, permutations
from collections import Counter


def size(edges):
    return 1 + max(map(max, edges))


def image(edges, phi):
    return frozenset(tuple(sorted((phi[i], phi[j]))) for i, j in edges)


def boards(bases):
    """Choose two blue edges up to permutations fixing the red graph."""
    for red in bases:
        red = frozenset(red)
        n = size(red)
        group = [p for p in permutations(range(n)) if image(red, p) == red]
        for k in range(5):
            spare = tuple(range(n, n + k))
            choices = set(combinations(range(n + k), 2)) - red
            seen = set()
            for b, c in combinations(sorted(choices), 2):
                blue = frozenset((b, c))
                if blue in seen or set(spare).difference(b, c):
                    continue
                yield red, blue
                for p in group:
                    for q in permutations(spare):
                        seen.add(image(blue, p + q))


def degrees(edges):
    return Counter(i for e in edges for i in e)


def cover(edges, demand):
    if not demand:
        return True
    i, *tail = demand
    return any(i in e and cover(edges - {e}, tail) for e in edges)


def compatible(C, D):
    """Test a fixed alignment of the two colored prefixes."""
    r, b = C
    s, t = D
    extra = degrees((r | s) - (b | t)) - degrees(b & t)
    need = [i for i in extra for _ in range(extra[i] - 1)]
    return cover((r | b) - (s | t), need) and cover((s | t) - (r | b), need)


def align(C, D):
    """Try permutations using just the label ranges of the two prefixes."""
    r, b = C
    s, t = D
    n, m = size(r | b), size(s | t)
    if n < m:
        return align(D, C)
    dr, db, ds, dt = map(degrees, (r, b, s, t))
    choices = [
        [i for i in range(n) if dr[i] <= dt[j] + 1 and ds[j] <= db[i] + 1]
        for j in range(m)
    ]
    order = sorted(range(m), key=lambda j: len(choices[j]))
    phi = [None] * m

    def search(depth):
        if depth == m:
            return compatible(C, (image(s, phi), image(t, phi)))
        j = order[depth]
        for i in choices[j]:
            if i not in phi:
                phi[j] = i
                if search(depth + 1):
                    return True
                phi[j] = None
        return False

    return search(0)


pair = ((0, 1), (0, 2))
matching = ((0, 1), (2, 3))
triangle = pair + ((1, 2),)
forest = [matching + ((4, 5),), pair + ((3, 4),), pair + ((1, 3),)]
star = pair + ((0, 3),)


def is_star(C):
    return C[0] == frozenset(star)


def isolated_triangle(C):
    r, b = C
    return (
        r == frozenset(triangle)
        and len(degrees(b)) == 4
        and set(degrees(r)).isdisjoint(degrees(b))
    )


def all_truncations(C, D):
    r, b = D
    return all(align(C, (r - {e}, b)) for e in r)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Run with assertions enabled.")
    F = list(boards(forest))
    Q = list(boards([pair, matching]))
    for C in F:
        for D in Q:
            assert align(C, D), (C, D)
    print(
        "linear forests", len(F), "short prefixes", len(Q), "checked", len(F) * len(Q)
    )
    others = list(boards([triangle, star]))
    tested = 0
    for C, D in combinations_with_replacement(others, 2):
        if is_star(C) and (is_star(D) or isolated_triangle(D)):
            continue
        if is_star(D) and isolated_triangle(C):
            continue
        assert all_truncations(C, D) or all_truncations(D, C), (C, D)
        tested += 1
    print("other prefixes", len(others), "pairs checked", tested)
