"""Verify the additional comparisons for an even-order star and matching."""

from itertools import combinations, product


def edge(ij):
    return tuple(sorted(map(int, ij)))


def parse(text):
    return {edge(x) for x in text.split()}


def check(red, blue, g, h, p, source, target, x, y):
    red, blue = parse(red), parse(blue)
    g, h = edge(g), edge(h)
    first, second = blue | {g}, blue | {h}
    P = tuple(map(int, p))
    n = len(P)
    assert sorted(P) == list(range(n))
    assert len(first) == len(second) == len(red)
    assert not red & (first | second)
    touched = set().union(*red)
    assert all((set(e) & touched) - {0} for e in [g, h])

    def image(e):
        return edge([P[i] for i in e])

    def scores(B):
        d = [x, -x, 1, -1, 1, y, -y][:n]
        for group, k in ((red, 1), (B, -1)):
            for e in group:
                for i in e:
                    d[i] += k
        return d

    E = set(combinations(range(n), 2))
    F = E - red - first
    G = {image(e) for e in E - red - second}
    X, Y = [edge(e) for e in source.split()], [edge(e) for e in target.split()]
    assert len(F) == len(G) and len(X) == len(Y)
    assert set(X) == F - G and set(Y) == G - F
    T = scores(first)
    for i, a in enumerate(scores(second)):
        T[P[i]] += a
    results = []
    for signs in product((-1, 1), repeat=len(X)):
        if signs and signs[0] < 0:
            continue
        d = T.copy()
        for e, f, k in zip(X, Y, signs):
            for i in e:
                d[i] += k
            for i in f:
                d[i] -= k
        assert sorted(d) == [0] * (n - 1) + [2]
        results.append(d.index(2))
    assert P[:2] == (1, 0) and (n == 5 or P[5:] == (6, 5))
    return T, results


rows = (
    ("01 02 03", "12 14", "13", "13", "10324", "04", "14"),
    ("01 02 35", "12 46", "14", "03", "1042365", "26 04", "02 46"),
    ("01 02 03 45", "12 14 36", "04", "13", "1042365", "25", "45"),
    ("01 02 04 35", "12 13 46", "14", "03", "1042365", "26", "46"),
)

if __name__ == "__main__":
    for row in rows:
        outcomes = [check(*row, x, y) for x, y in product((-1, 1), repeat=2)]
        assert all(out == outcomes[0] for out in outcomes)
        print(row[0], outcomes[0])
