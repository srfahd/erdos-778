"""Verify the reduction from the linked corners in A to two tests on ten."""

from itertools import combinations

from reply03 import X, V, clique, decode, edge, initial, parse, played, scores, verify

TABLE = """
- 14 2X 02 407 14783596 161X 353P
- 15 2X 02 407 14783695 141X 363P
- 1X 2X 02 407 34781596 1415 363P
- 25 05 05 407 32781694 161P 1X2X
- 35 03 02 407 34781695 1416 1XXP
- 45 03 02 24 4365178 1617 1XXP 3538
- 56 03 02 12 3174568 1415 1718 1XXP
R 03 36 26 407 31780594 0P1P XPPP
R 04 2X 12 24 0465378 3637 4548
R 06 2X 12 24 0546378 3537 5658
R 14 56 56 D1 21034 0P2X
R 15 46 46 D2 21305 2X 033P
R 16 25 25 407 30781694 033P 1PXP
R 24 56 56 D1 12034 0P2X
R 25 46 46 D2 12305 2X 033P
R 26 56 56 D1 12034 0P2P 242X
R 2X 06 06 12 1342578 1P2P 3538 575P
R 35 03 02 407 31785694 1556 5PXP
R 36 03 02 24 5147368 1557 1718 5PXP
R 45 2X 12 24 5460378 0448 3637
R 46 2X 12 12 4376058 0336 3738
R 56 2X 12 24 5046378 0337 0608
R 67 2X 12 12 0345678 0335 3638
"""


def position(seq):
    free, d = initial, scores
    for block in seq.split():
        free, d = played(free, d, decode(block[:2]), decode(block[2:]))
    return free, d


def compare(seq, other, swap):
    free, d = position(seq)
    target, q = position(other)
    a, b = decode(swap)
    f = {i: i for i in V | {X}}
    f[a], f[b] = b, a
    assert {edge(f[i], f[j]) for i, j in free} == target
    assert all(d[i] == q[f[i]] for i in f)


def separate(red):
    free, d = position("1323 " + red + "56")
    ten = V - {5, 6}
    assert d[5] + d[6] == -2
    cross = {edge(i, j) for i in ten for j in (5, 6)}
    more = cross | parse("1X 2X")
    assert more <= free and d[X] == -4
    d.update((1, 2))
    board = free - more
    assert board == clique(ten) - parse("01 02 12 13 23 34 " + red)
    assert len(board) == 38
    for i in ten:
        demand = 2 if i in (0, 2) else 3
        assert d[i] + sum(i in f for f in board) - 2 * demand == 3


def check(tag):
    free, d = position("1323" if tag == "-" else "1323 051X")
    first = 5 if tag == "-" else 6
    for a, b in combinations(range(first, 12), 2):
        f = {a: b, b: a}
        assert d[a] == d[b]
        assert {edge(f.get(i, i), f.get(j, j)) for i, j in free} == free

    def orbit(red):
        return tuple(i if i < first or i == X else first for i in red)

    covered = set()
    if tag == "-":
        for red in parse("03 2X 04 24 05"):
            assert red in free
            covered.add(orbit(red))
    n = 0
    for row in TABLE.strip().splitlines():
        name, red, *_ = row.split()
        if tag != name:
            continue
        verify(free, d, row)
        key = orbit(decode(red))
        assert key not in covered
        covered.add(key)
        n += 1
    assert covered == set(map(orbit, free))
    print(tag, n, "terminal rows for", len(free), "moves including continuations")


if __name__ == "__main__":
    compare("", "", "12")
    compare("1323 2X1X", "0313 1X2X", "02")
    compare("1323 0335", "0313 2335", "12")
    separate("04")
    separate("24")
    check("-")
    check("R")
