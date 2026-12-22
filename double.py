"""Illustrations for double.md. Keep assertions enabled."""

from itertools import combinations, product
from functools import lru_cache


@lru_cache(None)
def timing(fresh, pending, used):
    # Alice to move with one pending blue spoke before an interruption,
    # two after it. An interruption on the internal edge is the only one.
    assert pending == 1 + used
    paths = 0
    if fresh:
        # Alice on either spoke of any fresh pair. Bob answers on its mate.
        paths += 2 * fresh * timing(fresh - 1, pending, used)
        # Alice on a pending mate. Bob opens a new pair.
        paths += pending * timing(fresh - 1, pending, used)
    else:
        # One pending mate is taken by Alice. When two were pending,
        # Bob plays between leaves before she takes the last.
        assert pending - 1 == used
        paths += pending
    if not used:
        # An internal interruption now. Either open a new pair or
        # defer until now if only the pending red spoke is left.
        paths += timing(fresh - 1, 2, 1) if fresh else 1
    return paths


def unequal(m, first):
    # Rename u,v,w,z as 0 through 3. In the second case the zero,
    # if present, is last. Check both choices of comparison game winner.
    s = (
        [2, -2] + [0] * (m - 2)
        if first
        else [0, 0] + [2, -2] * ((m - 2) // 2) + [0] * (m % 2)
    )
    goal = s[2:]
    assert sorted(goal) == sorted(-i for i in goal)
    free = set(combinations(range(m), 2))

    def move(e, c):
        free.remove(tuple(sorted(e)))
        for i in e:
            s[i] += c

    move((0, 1), 1)
    move((0, 2 if first else 3), -1)
    q = 2 if first else 3
    assert s[1] + s[q] == -2
    assert sorted(s[i] - 2 * (i == 0) for i in range(m) if i not in (1, q)) == sorted(
        goal
    )
    assert (1, q) in free
    for i in range(m):
        if i not in (1, q):
            assert all((tuple(sorted((i, j))) in free) == bool(i) for j in (1, q))
    # Restart for the other branch. In both cases the blue path is 02,23.
    s = (
        [2, -2] + [0] * (m - 2)
        if first
        else [0, 0] + [2, -2] * ((m - 2) // 2) + [0] * (m % 2)
    )
    free = set(combinations(range(m), 2))
    move((0, 1), 1)
    move((0, 2), -1)
    move((2, 3), -1)
    assert s[0] + s[2] == 0
    splits = [((1, 2), (0, 3))] + [((0, i), (2, i)) for i in range(4, m)]
    for a, b in splits:
        assert len(set(a) & {0, 2}) == len(set(b) & {0, 2}) == 1
        free.remove(a)
        free.remove(b)
    assert free == set(combinations([1] + list(range(3, m)), 2))
    for sign in (-1, 1):
        gap = [a - b for a, b in zip(goal, [s[1] + sign, s[3] - sign] + s[4:])]
        assert sorted(gap) == [0] * (m - 3) + [2]


def obstruction(s):
    # Test the earlier direct symmetry attempt on two occupied pairs.
    # Every automorphism permutes the two pairs and may flip each.
    c = [s[0] + 1, s[1] + 1, s[2] - 1, s[3] - 1]
    best = 100
    for a, b, r in product(range(2), repeat=3):
        p = [a, 1 - a, 2 + b, 3 - b]
        if r:
            p = p[2:] + p[:2]
        best = min(best, sum(sorted(c[i] + c[j] for i, j in enumerate(p))[-2:]))
    return best


if __name__ == "__main__":
    for m in range(4, 101):
        for first in (False, True):
            unequal(m, first)
    for a, b in product((-2, 0, 2), repeat=2):
        bound = obstruction((a, -a, b, -b))
        assert bound == (0 if abs(a) == abs(b) else 4)
    print("97 sizes, both cases and both comparison outcomes, nine symmetry tests")
    print(
        "Spoke schedules through 10 leaves",
        sum(timing(m - 1, 1, 0) for m in range(4, 11)),
    )
