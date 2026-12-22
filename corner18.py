"""Verify the corner withdrawal and the eight- and six-move strategies."""

from collections import Counter
from itertools import combinations


def edge(u, v):
    return tuple(sorted((u, v)))


P, X = 12, 13
board = set(combinations(range(12), 2)) | {(0, X), (1, X), (3, X)}
ten = set(range(12)) - {2, 3}
common = {(0, P), (1, P), (P, X), (0, X), (1, X)}


def check(name, more):
    r = (len(more) + 1) // 2
    holes = {
        (0, 1),
        (0, 3),
        (1, 3),
        (4, 5),
        (1, 6 if name == "B06" else 4),
        (0, int(name[-1])),
    }
    scores = Counter(v for f in holes for v in f)
    scores.subtract([0, 1, 3])
    scores[X] = -5
    scores[P] = scores[2] + scores[3] - 2
    assert scores[P] == -1
    free = board - holes - {(2, 3)}
    for v in ten - {0, 1}:
        for i in [2, 3]:
            free.remove(edge(i, v))
    moves = {edge(*(P if i in (2, 3) else i for i in f)) for f in free}
    assert len(free) == len(moves) == 46
    assert {f for f in moves if f[1] >= P} == common
    game = common | {(0, w) for w in more}
    core = moves - game
    assert len(core) == 42 - 2 * r
    if name == "B06":
        # Relabel the successful 12 test.
        relabel = [1, 0, 8, 6, 4, 5, 7, 9, 10, 11]
        assert set(relabel) == ten
        missing = {
            edge(relabel[e // 10], relabel[e % 10]) for e in [1, 3, 13, 14, 16, 45, 12]
        }
        assert core == set(combinations(sorted(ten), 2)) - missing
    elif more == [7]:
        assert core == set(combinations(sorted(ten), 2)) - {
            (0, 1),
            (0, int(name[-1])),
            (0, 7),
            (1, 4),
            (4, 5),
        }
    else:
        assert core == set(combinations(sorted(ten), 2)) - {
            (0, 1),
            (0, 4),
            (0, 5),
            (1, 4),
            (4, 5),
        }
    demand = {0: r, 1: 1, P: 1, X: 1}
    for v in ten | {P, X}:
        inside = 0 if v not in ten else 4 - r if v == 0 else 3
        value = scores[v] + sum(v in f for f in moves) - 2 * (inside + demand.get(v, 0))
        assert value == {P: 0, X: -4}.get(v, 3)
    total = 0
    for red in game:
        for blue in {(1, P), (1, X)} - {red}:
            rest = game - {red, blue}
            q = X if P in blue else P
            h = {f for f in rest if q in f}
            n = {f for f in rest if 0 in f}
            assert len(h) >= 2 and len(n) >= 2 * r and h | n == rest
            selected = next(a for a in combinations(h, 2) if rest - set(a) <= n)
            assert len(rest - set(selected)) == 2 * r
            total += 1
    print(name, len(game), "moves", total, "opening pairs")
    return core


check("B06", [4, 7, 8])
assert check("A04", [5]) == check("A05", [4])
check("A04", [7])
check("A05", [7])
