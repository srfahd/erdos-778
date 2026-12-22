"""Balanced odd exteriors. A numerical counterexample, not a game strategy."""

from itertools import combinations


core = {
    tuple(map(int, e))
    for e in "05 06 07 08 09 02 34 35 36 37 89 18 28 48 56 57 59 12 14 67 69 24 79".split()
}


def check_exterior(w):
    assert w >= 1 and w % 2 == 1
    n = 10 + w
    q = w // 2

    def scores(edges, m):
        return [2 * sum(i in e for e in edges) - m + 1 for i in range(m)]

    d = scores(core, 10)
    d[4] += 2
    assert len(core) == 23 and d == [3, -3, -1, -1, 1, 1, 1, 1, 1, 1]
    assert max(d) == 3 and d[1] + d[2] == -4
    red = set(core)
    for x, y in combinations(range(w), 2):
        if min(y - x, w - y + x) <= q // 2:
            red.add((10 + x, 10 + y))
    if q % 2:
        for i in range(0, w, 2):
            red.add(tuple(sorted((10 + i * q % w, 10 + (i + 1) * q % w))))
    for x in range(w):
        if q % 2:
            neighbors = list(range(4)) if x <= q else list(range(4, 8))
            if x:
                neighbors.append(8 if x <= q else 9)
        else:
            neighbors = list(range(5)) if x <= q else list(range(5, 10))
        for i in neighbors:
            red.add((i, 10 + x))
    assert len(red) == (n * (n - 1) // 2 + 1) // 2
    d = scores(red, n)
    assert d[10:] == [0] * w
    assert d[:10] == [4, -2, 0, 0, -2 * (q % 2), 0, 0, 0, 0, 0]
    assert all(abs(d[i] - scores(core, 10)[i]) == 1 for i in range(10))
    print(n, len(red), d[:10])


V = range(10)
base = [2 * sum(i in e for e in core) - 9 for i in V]


def check_signs(k):
    tot = 0
    for P in map(set, combinations(V, k)):
        N = set(V) - P
        for m in V:
            # choose a role for m, then assign other roles according to sign
            role = 4 if ((4 < k) == (m in P)) else (5 if k == 5 else 3)
            p = iter(sorted(P - {m}))
            n = iter(sorted(N - {m}))
            idx = [m if r == role else next(p if r < k else n) for r in V]
            assert sorted(idx) == list(V)
            raw = [base[idx.index(i)] for i in V]
            modified = [v + 2 * (i == m) for i, v in enumerate(raw)]
            final = [v + 2 * (i in P) - 1 for i, v in enumerate(raw)]
            assert max(modified) <= 3 and modified[idx[1]] + modified[idx[2]] <= -4
            assert max(final) == 4 and min(final) == -2
            tot += 1
    print(k, tot)


for w in range(1, 38, 2):
    check_exterior(w)
for k in (4, 5):
    check_signs(k)
