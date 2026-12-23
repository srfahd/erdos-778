"""Small direct checks for the correction orientation and type 2 row 221."""

from collections import Counter
from itertools import combinations, product


def edge(u, v):
    return min(u, v), max(u, v)


def check_signs():
    # Opposite outcomes in each of two spoke pairs, seen from one endpoint.
    # A zero denotes a still unopened pair.
    for seen in product((-1, 0, 1), repeat=2):
        committed = seen if seen != (0, 0) else (1, 0)
        a = next(s for s in committed if s)
        for t in product((-1, 1), repeat=2):
            s = sum(c or z for c, z in zip(committed, t))
            assert a * s >= 0
    # Upper bound on pairs used by a prefix, counting the provisional one.
    for moves in range(1, 4):
        used = 2 * moves
        assert used - 1 + 2 < 8


def check_saturated(red, blue, singles, p):
    # singles contains all corrections created when the fixed list had length one.
    degrees = Counter(i for e in red for i in e)
    assert sorted(degrees.values()) == [1, 2, 2, 3]
    hub, = (i for i in degrees if degrees[i] == 3)
    pendant = p(hub)
    assert degrees[pendant] == 1
    other = set(degrees) - {hub, pendant}
    assert {p(i) for i in other} == other
    assert {edge(pendant, i) for i in other} <= blue
    g, = blue - {edge(pendant, i) for i in other}
    assert g in singles
    a, = set(g) & set(degrees)
    w, = set(g) - set(degrees)
    assert p(w) not in degrees and w != p(w)
    return 0 if a == hub else 1 if a == pendant else 2


def check_221(m):
    def p(i):
        return i if i == 16 else i ^ 1

    V = set(range(m))
    score = [2, -2, 2, -2, 0, 0]
    # The proof only needs symbolic cancellation at all remaining vertices.
    score += [0 if p(i) == i else 2 if i < p(i) else -2 for i in range(6, m)]
    R = {(0, 1), (0, 2), (0, 3), (2, 3)}
    B = {(1, 2), (1, 3), (2, 4), (0, 4)}
    assert not R & B and (1, 4) not in R | B
    for e in R | B:
        for i in e:
            score[i] += 1 if e in R else -1
    assert score[:6] == [4, -3, 2, -1, -2, 0]

    def cut(sign, i, j):
        d = score.copy()
        d[1] += sign
        d[4] += sign
        free = set(combinations(range(m), 2)) - R - B - {(1, 4)}
        assert d[i] + d[j] == 0 and edge(i, j) not in free
        W = V - {i, j}
        for v in W:
            assert (edge(i, v) in free) == (edge(j, v) in free)
        G = {e for e in free if set(e) <= W}
        for v in W:
            assert (d[v] + sum(v in e for e in G)) % 2 == (m + 1) % 2
        return W, G, d

    A, F, a = cut(-1, 0, 1)
    C, G, b = cut(1, 1, 2)
    q = {0: 4, 3: 2, 4: 3, 5: 5}
    q.update({v: p(v) for v in C if v >= 6})
    assert set(q) == C and set(q.values()) == A
    H = {edge(q[i], q[j]) for i, j in G}
    assert F - H == {(3, 4)} and H - F == {(2, 3)}
    D = {q[v]: b[v] + a[q[v]] for v in C}
    assert [D[i] for i in sorted(A)] == [1, -2, 1, 0] + [0] * (m - 6)
    for sign in (-1, 1):
        final = D.copy()
        final[4] += sign
        final[2] -= sign
        assert sum(sorted(final.values())[-2:]) == 2


if __name__ == "__main__":
    check_signs()
    for m in (16, 17):
        check_221(m)
    print("Both endpoint signs and row 221 verified.")
