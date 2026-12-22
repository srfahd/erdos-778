"""Odd incidence types with total slack four and even move count."""

from collections import Counter
from functools import lru_cache
from itertools import combinations, permutations, product


def test(edges, budget):
    vertices = range(len(budget))
    vectors = [tuple(e.count(v) for v in vertices) for e in edges]
    change = {(i, j): tuple(a - b for a, b in zip(x, y))
              for i, x in enumerate(vectors)
              for j, y in enumerate(vectors) if i != j}

    @lru_cache(None)
    def win(left, h, adaptive):
        if min(h) < 0:
            return False
        for i in left:
            for j in left:
                if i == j:
                    continue
                d = change[i, j]
                if not adaptive:
                    d = tuple(map(abs, d))
                new = tuple(a - b for a, b in zip(h, d))
                if win(tuple(v for v in left if v not in (i, j)), new, adaptive):
                    break
            else:
                return False
            if not adaptive:
                break
        return True

    moves = tuple(range(len(edges)))
    fixed = win(moves, budget, False)
    adaptive = fixed or win(moves, budget, True)
    return fixed, adaptive


def graphs(budget, extra):
    p = len(budget)
    h = budget + (0,) * extra
    v = range(len(h))
    possible = [(i, j) for i in range(p) for j in range(i, len(h))]
    reorderings = [s for s in permutations(v) if all(h[s[i]] == h[i] for i in v)]
    for k in range(0, len(possible) + 1, 2):
        for edges in combinations(possible, k):
            degree = Counter(i for e in edges for i in e)
            if any(degree[i] == 0 for i in range(p, len(h))):
                continue
            if any((degree[i] - h[i]) % 2 for i in v):
                continue
            if any(sum(a == i and b >= p for a, b in edges) > h[i] for i in range(p)):
                continue
            if any(tuple(sorted(tuple(sorted((s[i], s[j]))) for i, j in edges)) < edges
                   for s in reorderings):
                continue
            yield edges, h


def main():
    counter = Counter()
    for h, z in product(((4,), (3, 1), (2, 2), (2, 1, 1), (1, 1, 1, 1)), range(3)):
        for edges, budget in graphs(h, z):
            a, b = test(edges, budget)
            counter[a, b] += 1
            if b and not a:
                print(' '.join(map(str, budget)), '  ', ' '.join(f'{i}{j}' for i, j in edges))
    print(counter)


if __name__ == '__main__':
    main()
