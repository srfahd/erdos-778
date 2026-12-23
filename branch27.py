"""Erdos 778(iii), K18. Replace the whole 27 branch after 46/16."""

from collections import Counter
from itertools import combinations, permutations

V = set(range(18))
F = V - {0, 1, 2, 7}
OUT = V - set(range(8))
PAIRS = ((0, 2), (1, 7))
A, B = (3, 5), (4, 6)
C, D = (3, 6), (4, 5)
counts = Counter()


def clique(S):
    return set(combinations(sorted(S), 2))


def play(free, d, move, sign):
    assert sign in (1, -1) and move in free
    free.remove(move)
    for i in move:
        d[i] += sign


def round_on(free, d, red, blue):
    play(free, d, red, 1)
    play(free, d, blue, -1)


def contract(free, d, pairs, keep):
    """Split all exterior moves of even types. Sums are exact."""
    rep = {i: i for i in V}
    for j, p in enumerate(pairs):
        for i in p:
            assert rep[i] == i
            rep[i] = 18 + j
    assert keep <= free
    types = Counter(tuple(sorted(rep[i] for i in m)) for m in free - keep)
    assert all(t[1] >= 18 and v % 2 == 0 for t, v in types.items())
    assert all(sum(d[i] for i in p) <= 0 for p in pairs)
    return sum(types.values()) // 2


def finish(free, d, pairs, task, special=None, *, split=None, give=None):
    """Check all orientations and compare to ordinary, Q or P on the survivors."""
    core = F - set().union(*pairs)
    full, scores = free.copy(), d.copy()
    if give is not None:
        play(full, scores, give, 1)
    for order in permutations(split) if split else [()]:
        moves, ds = full.copy(), scores.copy()
        if order:
            round_on(moves, ds, *order)
        target = [0] * 18
        keep = clique(core)
        if task == "Q":
            keep.remove(special)
            for i in special:
                target[i] = 1
        elif task == "P":
            assert special in core
            target[special] = 2
        else:
            assert task == "ordinary"
        assert moves & clique(core) == keep
        assert all(ds[i] <= target[i] for i in core)
        contract(moves, ds, PAIRS + pairs, keep)
    counts[task + str(len(core))] += 1


def after47(free, d):
    assert all(d[i] == 0 for i in F) and d[1] + d[7] == 0
    assert free == (clique(F) - {B, D}) | {(5, 7), (6, 7)}
    for red in sorted(free):
        moves, scores = free.copy(), d.copy()
        if red in {(5, 7), (6, 7), (5, 6)}:
            u = 6 if red == (5, 7) else 5
            v = 11 - u
            blue = (u, 7)
            round_on(moves, scores, red, blue)
            (give,) = {(5, 7), (6, 7), (5, 6)} - {red, blue}
            finish(moves, scores, ((4, u),), "P", v, give=give)
        else:
            round_on(moves, scores, red, (5, 6))
            pair = (5, 6) if 4 in red else (4, 6 if 5 in red else 5)
            finish(moves, scores, (pair,), "Q", red, split=((5, 7), (6, 7)))


def first(free, d, red):
    if 7 in red:
        blue = (5, 7) if red == (3, 7) else (3, 7)
        round_on(free, d, red, blue)
        if red == (4, 7):
            after47(free, d)
        else:
            finish(free, d, (D if red == (6, 7) else B,), "P", red[0], give=(5, 6))
        return
    round_on(free, d, red, C if red == A else A)
    if set(red).isdisjoint(OUT):
        finish(free, d, (C, D) if red == A else (A, B), "ordinary")
    elif set(red) <= OUT:
        finish(free, d, (A, B), "Q", red, give=(5, 6))
    else:
        i, x = red
        (j,) = set(A if i in A else B) - {i}
        finish(free, d, (A, B), "P", x, split=((j, x), (5, 6)))


def main():
    free, d = clique(V), [0] * 18
    for red, blue in [
        ("01", "02"),
        ("13", "14"),
        ("03", "23"),
        ("15", "45"),
        ("46", "16"),
        ("27", "17"),
    ]:
        round_on(free, d, tuple(map(int, red)), tuple(map(int, blue)))
    assert [d[i] for i in sorted(F)] == [1, -1] + [0] * 12
    active = (clique(F) - {B, D}) | {(i, 7) for i in (3, 4, 5, 6)}
    assert contract(free, d, PAIRS, active) == 24
    for red in sorted(active):
        first(active.copy(), d.copy(), red)
    assert counts == {"ordinary10": 4, "P10": 40, "Q10": 45, "P12": 6, "Q12": 88}
    print(len(active), "first moves,", sum(counts.values()), "terminals", dict(counts))


if __name__ == "__main__":
    main()
