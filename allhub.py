"""Small payment tests for the two flags in the even star plus matching rule."""

from itertools import combinations, product
from flagmore import edge, parse, rows, check

# Initial signs on 0,1,2 are x,-x,1. For the last row x=1.
# For the hub-tail rows signs on 3,4 are y,-y, as specified.
# For matching rows signs on 3,4,5,6 are y,-y,z,-z.
cases = (
    # positive unpaid hub contact before the flag
    ("02 03", "12", "24", "13", "10243", "04 14", "03 24"),
    # negative unpaid hub contact
    ("02 03", "12", "13", "13", "10324", "", ""),
    # unpaid matching edge before the flag
    ("02 45", "12", "23", "04", "1024365", "13 36", "45 23"),
    # unpaid matching edge after the flag
    ("01 02 45", "12", "16 23", "05 16", "1024365", "36 05", "23 45"),
    # captured image, both replacement payments unpaid
    ("01 02 45 36", "12", "24 15 03", "04 15 06", "1024365", "13 06", "24 03"),
    # positive tail with no exterior hub contacts
    ("01 02 45", "12 36", "24", "23", "1420365", "05 14", "01 45"),
)


def audit(i, x, y, z):
    red, blue, g, h, p, source, target = cases[i]
    red, blue = parse(red), parse(blue)
    g, h = parse(g), parse(h)
    P = tuple(map(int, p))
    n = len(P)
    assert sorted(P) == list(range(n))
    if i != 5:
        assert P[:2] == (1, 0)
    if n == 7:
        assert P[5:] == (6, 5)
    M = (blue | g, blue | h)
    for pay in (g, h):
        assert len(blue | pay) == len(red)
        assert not pay & (red | blue)
        touched = set().union(*red)
        assert all((set(e) & touched) - {0} for e in pay)
    assert not blue & red

    def scores(B):
        d = [x, -x, 1, y, -y, z, -z][:n]
        for group, k in ((red, 1), (B, -1)):
            for e in group:
                for v in e:
                    d[v] += k
        return d

    E = set(combinations(range(n), 2))
    F = E - red - M[0]
    G = {edge([P[a], P[b]]) for a, b in E - red - M[1]}
    X, Y = [edge(e) for e in source.split()], [edge(e) for e in target.split()]
    assert len(F) == len(G) and len(X) == len(Y)
    assert set(X) == F - G and set(Y) == G - F
    T = scores(M[0])
    for j, a in enumerate(scores(M[1])):
        T[P[j]] += a
    results = []
    for signs in product((-1, 1), repeat=len(X)):
        if signs and signs[0] < 0:
            continue
        d = T.copy()
        for e, f, k in zip(X, Y, signs):
            for j in e:
                d[j] += k
            for j in f:
                d[j] -= k
        assert sorted(d) == [0] * (n - 1) + [2], (i, x, y, z, d)
        results.append(d.index(2))
    return T, results


if __name__ == "__main__":
    for row in rows:
        for x, y in product((-1, 1), repeat=2):
            check(*row, x, y)
    for i, row in enumerate(cases):
        out = []
        for x, y, z in product((-1, 1), repeat=3):
            if (i == 0 and y != 1) or (i == 1 and y != -1):
                continue
            if i == 5 and (x != 1 or y != -1):
                continue
            out.append(audit(i, x, y, z))
        assert all(v == out[0] for v in out)
        print(i, len(out), out[0])
