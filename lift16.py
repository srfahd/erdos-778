"""Check the labeled construction in lift.md. The proof for general m is analytic."""

from itertools import combinations, permutations
from branches import A, board


def endings():
    """Enumerate both choices for Alice when possible, and every blue reply."""
    for tail in permutations("va wa vx uw vw".split()):
        s = ("ua",) + tail
        if s[2] not in ("va", "wa"):
            continue
        if max(s.index("va"), s.index("wa")) >= 4:
            continue  # Alice could exceed the mark on her third move.
        avoid = "uw" if s[2] == "wa" else "vx"
        if s[4] != avoid:
            yield s


def check(m, end):
    a, b, c = range(3)
    d, e, u, v, x, w = range(m, m + 6)
    labels = dict(zip("adeuvxw", (a, d, e, u, v, x, w)))
    moves = [(u, x), (u, v), (x, a), (x, w)]
    for i, j in ((u, v), (x, w)):
        for y in range(1, m + 2):
            for z in ((i, j) if y <= m // 2 else (j, i)):
                moves.append((z, y))
    moves.extend((labels[i], labels[j]) for i, j in end)
    moves.extend([(a, b), (a, c), (b, c), (d, e)])
    for y in range(m):
        for z in ((d, e) if y < m // 2 else (e, d)):
            moves.append((z, y))
    free = set(combinations(range(m + 6), 2))
    score = [0] * (m + 6)

    def play(i, j, turn):
        free.remove(tuple(sorted((i, j))))
        for z in (i, j):
            score[z] += (-1) ** turn

    for r, (i, j) in enumerate(moves):
        play(i, j, r)
    assert len(moves) == 6 * m + 18
    assert score[:m] == [2, 2] + [0] * (m - 2)
    assert score[d : e + 1] == [-1, -1]
    assert sorted(score[u:]) == [-1, -1, -1, 1]
    assert free == set(combinations(range(m), 2)) - {(a, b), (b, c), (a, c)}
    assert 0 < sum(score[:m]) + 2 * (len(free) % 2) < m
    if m == 10:
        for r, (i, j) in enumerate(A, start=len(moves)):
            play(int(i), int(j), r)
        assert r + 1 == 87 and len(free) == 33
        assert ({"%d%d" % edge for edge in free}, score[:m]) == board(A)


if __name__ == "__main__":
    assert len(list(endings())) == 16
    for m in range(6, 103, 2):
        for order in endings():
            check(m, order)
    print("49 even sizes, 16 endings each. K16 reaches A on move 87.")
