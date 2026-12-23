"""One round of lookahead in the reduced incidence game with deficit four.

Run with Python 3.10 or later and assertions enabled. Use d = -s.
"""

from itertools import combinations, combinations_with_replacement, permutations, product


def passes(edges, d):
    if any(v < 0 for v in d):
        return False
    used = [0] * len(d)
    for i, j in edges:
        if d[i] == d[j] == 0:
            return False
        if i == j:
            used[i] += 1
        elif d[i] == 0:
            used[j] += 1
        elif d[j] == 0:
            used[i] += 1
        elif d[i] == d[j] == 1 and (i, i) in edges and (j, j) in edges:
            return False
    return all(a <= b for a, b in zip(used, d))


def after(edges, d, red, blue):
    u = list(d)
    for v in red:
        u[v] -= 1
    for v in blue:
        u[v] += 1
    return tuple(e for e in edges if e != red and e != blue), tuple(u)


def solve(edges, d, rounds=None):
    if rounds == 0:
        return passes(edges, d)
    if not edges:
        return all(v >= 0 for v in d)
    if len(edges) == 1:
        return solve(*after(edges, d, edges[0], ()))
    for red in edges:
        if not any(solve(*after(edges, d, red, blue),
                         None if rounds is None else rounds - 1)
                   for blue in edges if blue != red):
            return False
    return True


def subsets(items):
    for size in range(len(items) + 1):
        yield from combinations(items, size)


def representatives(positive):
    n = len(positive)
    internal = list(combinations_with_replacement(range(n), 2))
    neighborhoods = [s for s in subsets(list(range(n))) if s and len(s) % 2 == 0]
    for m in range(3):
        d = positive + (0,) * m
        relabel = [p for p in permutations(range(len(d)))
                   if all(d[i] == d[p[i]] for i in range(len(d)))]
        for sets in product(neighborhoods, repeat=m):
            links = tuple((i, n + j) for j, s in enumerate(sets) for i in s)
            if not passes(links, d):
                continue
            for extra in subsets(internal):
                edges = tuple(sorted(links + extra))
                if not passes(edges, d):
                    continue
                degree = [0] * len(d)
                for i, j in edges:
                    degree[i] += 1
                    degree[j] += 1
                if any((u - v) % 2 for u, v in zip(degree, d)):
                    continue
                if any(tuple(sorted(tuple(sorted((p[i], p[j]))) for i, j in edges))
                       < edges for p in relabel):
                    continue
                yield edges, d


if __name__ == "__main__":
    if not __debug__: raise RuntimeError("Enable assertions")
    for part in [(4,), (1, 3), (2, 2), (1, 1, 2), (1, 1, 1, 1)]:
        total = wins = 0
        for edges, d in representatives(part):
            total += 1
            full = solve(edges, d)
            assert full == solve(edges, d, 1)
            wins += full
        print(part, total, wins)
