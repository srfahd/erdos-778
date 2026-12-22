"""Potential bound after the blue seven-clique opening, for n up to 56."""
from functools import lru_cache
from itertools import combinations
from math import comb

from six import parts, value


@lru_cache(None)
def on_eight(e):
    """Coefficient bounds for e = 22, 23 edges on 8 vertices with no red K7."""
    best = [0]*8
    for missing in combinations(combinations(range(8), 2), 28-e):
        degree = [0]*8
        for x, y in missing:
            degree[x] += 1
            degree[y] += 1
        # The missing edges cannot all be incident to one vertex.
        if degree[0] == 28-e or degree != sorted(degree, reverse=True):
            continue
        row = [0]*8
        for mask in range(255):  # omit the set of all eight
            k = mask.bit_count()
            lost = sum(1 for x, y in missing if mask >> x & 1 and mask >> y & 1)
            row[k] += 3**(comb(k, 2)-lost)
        best = list(map(max, best, row))
    return tuple(best)


@lru_cache(None)
def marked(v, k, e, y, connected=False):
    """A marked vertex contributes one extra to the exponent."""
    return max(value(v, k, shape, (1,)*y) for shape in parts(e, v-1)
               if not connected or shape[0] == v-1)


def by_min_degree(h, e):
    """Special component bounds for (h, e) = (9, 23) or (10, 24)."""
    best = [0]*8
    v = h-1
    for d in range(1, 2*e//h+1):
        # Remove a minimum-degree vertex. If d>=2, no isolates appear.
        graph = coefficients(e-d)
        possible = [s for s in graph if s <= v and (d == 1 or s == v)]
        # For d>=3, the graph after removal must be connected.
        for j in range(8):
            avoid = max(sum(comb(v-s, j-i)*graph[s][i] for i in range(j+1))
                        for s in possible)
            meet = marked(v, j-1, e-d, d, d >= 3) if j else 0
            best[j] = max(best[j], avoid+meet)
    return tuple(best)


@lru_cache(None)
def components(e):
    """Pairs (order, coefficient bounds) for a component of e edges."""
    result = []
    for shape in parts(e, e):
        h = shape[0]+1
        if (h, e) in ((7, 21), (8, 22), (8, 23), (9, 23), (10, 24)):
            continue
        result.append((h, tuple(value(h, j, shape, ()) for j in range(8))))
    if e in (22, 23):
        result.append((8, on_eight(e)))
    if e in (23, 24):
        result.append((e-14, by_min_degree(e-14, e)))
    return result


@lru_cache(None)
def coefficients(q):
    """Upper bound by support size and degree, retaining no isolates."""
    if q == 0:
        return {0: (1, 0, 0, 0, 0, 0, 0, 0)}
    best = {}
    for e in range(1, q+1):
        for h, row in components(e):
            for r, tail in coefficients(q-e).items():
                product = tuple(sum(row[i]*tail[j-i] for i in range(j+1))
                                for j in range(8))
                best[h+r] = tuple(map(max, best.get(h+r, (0,)*8), product))
    return best


@lru_cache(None)
def nonanchors(q):
    v = 54
    return max(sum(comb(v-h, 7-j)*row[j] for j in range(8))
               for h, row in coefficients(q).items()
               if h <= v and (q <= 23 or h >= 2*q-38))


def weight_bound(t):
    least = max(0, 2*t-18)
    best = 0
    for d in range(1, t+12-least):
        for q in range(least, t+12-d):
            e = q-least
            for y in range(1, d+1):
                bound = (nonanchors(q) + marked(54-t, 6, e, y)
                         + marked(53-t, 6, e, d-y))
                best = max(best, bound)
    return best


if __name__ == '__main__':
    for t in range(9, 17):
        w = weight_bound(t)
        if w >= 3**21:
            raise ArithmeticError((t, w))
        print(f"t = {t}: potential at most {w} < {3**21}")
