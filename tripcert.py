"""Small certificates at a positive singleton in the even single-star game."""

from itertools import combinations, product


def edge(ij):
    return tuple(sorted(map(int, ij)))


def parse(text):
    return {edge(x) for x in text.split()}


def check(red, blue, g, h, p, source, target):
    red, blue = parse(red), parse(blue)
    first, second = blue | parse(g), blue | parse(h)
    P = tuple(map(int, p))
    assert sorted(P) == list(range(5))
    assert len(first) == len(second) == len(red)
    assert not red & (first | second)

    def image(e):
        return edge([P[i] for i in e])

    def scores(B):
        d = [1, -1, 1, 1, -1]
        for group, k in ((red, 1), (B, -1)):
            for e in group:
                for i in e:
                    d[i] += k
        return d

    E = set(combinations(range(5), 2))
    F = E - red - first
    G = {image(e) for e in E - red - second}
    x, y = [edge(e) for e in source.split()], [edge(e) for e in target.split()]
    assert len(F) == len(G) and len(x) == len(y)
    assert set(x) == F - G and set(y) == G - F
    T = scores(first)
    for i, a in enumerate(scores(second)):
        T[P[i]] += a
    results = []
    for signs in product((-1, 1), repeat=len(x)):
        if signs and signs[0] < 0:
            continue
        d = T.copy()
        for e, f, k in zip(x, y, signs):
            for i in e:
                d[i] += k
            for i in f:
                d[i] -= k
        assert sorted(d) == [0, 0, 0, 0, 2]
        results.append(d.index(2))
    print(p, T, 'two at', results)


if __name__ == "__main__":
    check('01 12', '02', '04', '13', '10423', '14', '12')
    check('01 12 14', '02 03', '04', '13', '10423', '', '')
    check('01 12 03', '02 14', '04', '13', '40123', '24', '12')
    check('01 34', '02 12', '', '', '13420', '14 13', '01 12')
