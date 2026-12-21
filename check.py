"""Integer certificates for Bob's (1:2) strategy. Standard library only."""

from functools import lru_cache
from itertools import combinations
from math import comb

EDGES = list(combinations(range(11), 2))


def small(template):
    blue = set(combinations((0, 1, 3, 4), 2)) | {(1, 2)}
    red = {(0, 2)}
    if template == 2:
        blue.update([(0, 5), (1, 5)])
        red.add((3, 5))
    free = sorted(set(EDGES) - red - blue)
    # Index the still-free edges. Cache base weights of live four-sets.
    index = {e: i for i, e in enumerate(free)}
    alive = []
    for vertices in combinations(range(11), 4):
        edges = set(combinations(vertices, 2))
        if edges.isdisjoint(blue):
            alive.append((3 ** len(edges & red), [index[e] for e in edges - red]))
    best = count = 0
    for extra in combinations(range(len(free)), 3):
        loads = [0] * len(free)
        total = 0
        for weight, edges in alive:
            for e in edges:
                if e in extra:
                    weight *= 3
            total += weight
            for e in edges:
                loads[e] += weight
        for e in extra:
            loads[e] = 0
        d, m = sorted(loads)[-2:]
        best = max(best, total - m + 2*d)
        count += 1
    print(f"Template {template}: {count} completions, maximum {best}")
    if best >= 3**6:
        raise ArithmeticError(template)


def no_book_minimum(t):
    # Every four vertices must have at least two red edges.
    edges = list(combinations(range(t), 2))
    blocks = [set(combinations(v, 2)) for v in combinations(range(t), 4)]
    for m in range(len(edges)+1):
        for red in combinations(edges, m):
            if all(len(block.intersection(red)) >= 2 for block in blocks):
                return m


def partitions(m, upper):
    if not m:
        yield ()
    for a in range(1, min(m, upper) + 1):
        for tail in partitions(m - a, a - 1):
            yield (a,) + tail


@lru_cache(None)
def maximum(n, size, edges, spokes=0):
    """Shifted maximum with 'edges' ordinary red edges and 'spokes' marked vertices."""
    best = 0
    for shape in partitions(edges, n-1):
        red = [(i, i+j+1) for i, a in enumerate(shape) for j in range(a)]
        total = 0
        for q in combinations(range(n), size):
            inside = sum(x in q and y in q for x, y in red)
            total += 3 ** (inside + sum(x < spokes for x in q))
        best = max(best, total)
    return best


def on_support(h):
    """Nine edges with exactly h nonisolated vertices in an 18-vertex graph."""
    best = 0
    for red in combinations(combinations(range(h), 2), 9):
        degree = [0] * h
        for u, v in red:
            degree[u] += 1
            degree[v] += 1
        # Every graph admits a relabeling with degrees in decreasing order.
        if not degree[-1] or degree != sorted(degree, reverse=True):
            continue
        total = 0
        for size in range(6):
            w = comb(18-h, 5-size)
            for block in combinations(range(h), size):
                total += w * 3 ** sum(i in block and j in block for i, j in red)
        best = max(best, total)
    return best


def large():
    six, seven = on_support(6), on_support(7)
    shifted = 0
    for shape in partitions(9, 17):
        if shape[0] < 6:
            continue
        red = [(i, i+j+1) for i, a in enumerate(shape) for j in range(a)]
        total = sum(3 ** sum(x in q and y in q for x, y in red)
                    for q in combinations(range(18), 5))
        shifted = max(shifted, total)
    print("Nine-edge cases:", six, seven, shifted)
    lost = 3 * comb(16, 3) - 2 * comb(15, 2)
    for t in (4, 5, 6):
        need = no_book_minimum(t)
        if need != {4: 2, 5: 4, 6: 6}[t]:
            raise ArithmeticError((t, need))
        least = {4: 0, 5: 2, 6: 4}[t]
        best = 0
        for d in range(1, t + 5 - least):
            q = t + 4 - d
            options = [(maximum(18, 5, q), q-least)] if q < 9 else [
                (six, 1), (max(seven, shifted), q-least)]
            for main, inside in options:
                for d0 in range(1, d + 1):
                    link0 = maximum(18-t, 4, inside, d0)
                    link1 = maximum(17-t, 4, inside, d-d0)
                    best = max(best, main - lost + link0 + link1)
        print(f"t = {t}: book obstruction needs {need}, potential at most {best}")
        if best >= 3**10:
            raise ArithmeticError((t, best))


if __name__ == "__main__":
    small(1)
    small(2)
    large()
