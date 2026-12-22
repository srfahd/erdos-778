"""Check the exact exterior sum test and the two-bonus strategy."""

from collections import Counter
from functools import lru_cache
from itertools import combinations, product


@lru_cache(None)
def future(ones, twos, red=True):
    """Minimax of the signed sum from the free exterior edges."""
    if not ones and not twos:
        return 0
    values = []
    sign = 1 if red else -1
    if ones:
        values.append(sign + future(ones - 1, twos, not red))
    if twos:
        values.append(2 * sign + future(ones, twos - 1, not red))
    return max(values) if red else min(values)


def check_splits(m, red, blue):
    outside = range(4)
    clique = range(4, m + 4)
    free = {(x, y) for x in outside for y in range(x + 1, m + 4)} - red - blue
    left = set(free)
    split = []
    first = None
    spare = []
    for y in clique:
        row = {(x, y) for x in outside}
        available = sorted(row & free)
        assert len(available) >= 2
        while len(available) >= 2:
            pair = available.pop(), available.pop()
            split.append(pair)
            left.difference_update(pair)
        if available:
            e = available.pop()
            left.remove(e)
            if row & blue:
                assert first is None and not row & red
                first = e
            else:
                assert row & red
                spare.append(e)
    assert len(spare) in (3, 4)
    if len(spare) == 3:
        assert first is None
        first = spare.pop()
    elif first is None:
        first = left.pop()
        assert first[1] < 4
    while spare:
        split.append((spare.pop(), spare.pop()))
    while left:
        split.append((left.pop(), left.pop()))
    flat = [first] + [e for pair in split for e in pair]
    assert set(flat) == free and len(flat) == len(free)
    fixed = red | {first}
    choices = []
    for e, f in split:
        if e[1] == f[1] or max(e[1], f[1]) < 4:
            fixed.add(e)
        else:
            choices.append((e, f))
    for picks in product(*choices):
        chosen = fixed | set(picks)
        counts = Counter(j for _, j in chosen)
        assert sorted(counts[j] for j in clique) == [2] * (m - 2) + [3, 3]


def openings(m):
    outside = set(range(4))
    counts = Counter()
    for s in range(1, 5):
        for inside in range(3):
            for matching in combinations(combinations(range(4), 2), inside):
                used = {u for e in matching for u in e}
                if len(used) != 2 * inside or inside > s:
                    continue
                for crossing in combinations(sorted(outside - used), s - inside):
                    red = set(matching) | {(x, 4 + j) for j, x in enumerate(crossing)}
                    limit = 4 + min(m, len(crossing) + s - 1)
                    board = {(i, j) for i in outside for j in range(i + 1, limit)}
                    for moves in combinations(sorted(board - red), s - 1):
                        # A permutation of unused clique labels puts the
                        # new blue endpoints into an initial interval.
                        base = 4 + len(crossing)
                        fresh = {j for i, j in moves if j >= base}
                        if fresh != set(range(base, base + len(fresh))):
                            continue
                        blue = set(moves)
                        k = sum(j >= 4 for i, j in blue)
                        current = sum(1 + (j < 4) for i, j in red) - sum(
                            1 + (j < 4) for i, j in blue
                        )
                        free1 = 4 * m - len(crossing) - k
                        free2 = 6 - inside - (s - 1 - k)
                        value = current + future(free1, free2)
                        assert (value <= 0) == (inside + k <= s - 3)
                        if value <= 0:
                            counts[s, inside, k] += 1
                            check_splits(m, red, blue)
    assert counts == {(3, 0, 0): 60, (4, 0, 0): 20, (4, 0, 1): 240}
    return dict(sorted(counts.items()))


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Enable assertions")
    for m in range(6, 10):
        print(m, openings(m))
