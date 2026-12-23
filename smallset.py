"""Small independent checks of the commitment bound for pairs."""

from itertools import combinations
from functools import lru_cache


def near_regular(p, d):
    edges = set()
    for h in range(1, 1 + d // 2):
        for i in range(p):
            edges.add(tuple(sorted((i, (i + h) % p))))
    if d % 2:
        edges.update((i, i + p // 2) for i in range(p // 2))
    assert len(edges) == p * d // 2
    assert all(sum(i in e for e in edges) <= d for i in range(p))
    return edges


@lru_cache(None)
def maximum_pairs(vertices, allowed):
    if len(vertices) < 2:
        return 0
    x, *rest = vertices
    best = maximum_pairs(tuple(rest), allowed)
    for y in rest:
        if (x, y) in allowed:
            best = max(
                best, 1 + maximum_pairs(tuple(i for i in rest if i != y), allowed)
            )
    return best


def check(n, p, d, r):
    V = tuple(range(n))
    edges = frozenset(combinations(V, 2))
    allowed = near_regular(p, d)
    assert 0 < r <= (len(allowed) + 1) // 2
    total = 0
    for R in combinations(sorted(allowed), r):
        available = edges.difference(R)
        for B in combinations(sorted(available), r):
            L = available.difference(B)
            eligible = set()
            for pair in edges:

                def weight(e):
                    return int(e[0] in pair) + int(e[1] in pair)

                current = sum(map(weight, R)) - sum(map(weight, B))
                moves = sorted(map(weight, L), reverse=True)
                gain = sum(moves[::2]) - sum(moves[1::2])
                if current + gain <= 0:
                    eligible.add(pair)
            j = n - 2 * maximum_pairs(V, frozenset(eligible))
            assert n <= 2 * p + (2 * d - 1) * j
            total += 1
    return total


if __name__ == "__main__":
    for n in range(5, 81):
        for k in range(n):
            if k == 0:
                p = (n - 1) // 2
                d = p - 1
            elif k == 1:
                p = n // 3
                d = n // 6 - 1
            else:
                p = n // 4
                d = n // (4 * k) - 1
            if d < 1:
                continue
            assert d < p and 2 * p + (2 * d - 1) * k < n
            near_regular(p, d)
            if k:
                assert 2 * d < p
                near_regular(p, 2 * d)
    for case in [
        (6, 2, 1, 1),
        (7, 3, 2, 2),
        (8, 3, 2, 2),
        (9, 3, 2, 2),
        (10, 4, 1, 1),
        (11, 4, 2, 2),
    ]:
        print(*case, check(*case))


def simulate(p, d, seed):
    from random import Random

    rng = Random(seed)
    R = [0] * p
    delta = [0] * p
    virtual = near_regular(p, 2 * d)
    actual = set(virtual)
    n = 0
    skipped = 0

    def phi():
        return sum(max(0, x) ** 2 for x in delta)

    while virtual:
        before = phi()
        edge = max(virtual, key=lambda e: sum(max(0, delta[i]) for i in e))
        assert edge in actual
        virtual.remove(edge)
        for i in edge:
            delta[i] -= 1
        blue = None
        if all(R[i] < d for i in edge):
            n += 1
            actual.remove(edge)
            for i in edge:
                R[i] += 1
            if actual and rng.randrange(3):
                blue = rng.choice(sorted(actual))
                actual.remove(blue)
        else:
            skipped += 1
        if virtual:
            if blue not in virtual:
                blue = rng.choice(sorted(virtual))
            virtual.remove(blue)
            for i in blue:
                delta[i] += 1
        assert phi() <= before + 4
        assert virtual <= actual and max(R) <= d
    assert phi() <= 2 * p * d and sum(delta) in (0, -2)
    assert 2 * skipped <= sum(max(0, -x) for x in delta)
    assert max(0, p * d - 2 * n - 2) ** 2 <= 2 * d * p * p
    return skipped


if __name__ == "__main__":
    print(
        "Omitted turns",
        sum(simulate(2 * d + 5, d, i) for d in range(1, 10) for i in range(6)),
    )
