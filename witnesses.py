"""Verify the explicit opening and the delayed minimum on paths."""

from itertools import combinations, product
from triangle import board


def edge(x, y):
    assert x != y
    return tuple(sorted((x, y)))


def check_opening(n):
    k = (n - 1) // 2
    delta = n * (n - 1) // 2 % 2
    t = k - delta
    q = (k + 1) // 2
    x = list(range(k))
    b = list(range(k, 2 * k - 1))
    p = 2 * k - 1
    y = 2 * k
    z = 2 * k + 1
    path = [w for pair in zip(x, b) for w in pair] + [x[-1]]
    free = {edge(i, j) for i, j in zip(path, path[1:])}
    red = {
        edge(v, x[(i + j) % k]) for i, v in enumerate(b + [y]) for j in range(2, q + 2)
    }
    red.update(combinations(b, 2))
    if k % 2:
        for i in range(0, len(b), 2):
            red.remove(edge(b[i], b[i + 1]))
    red.update(edge(v, p) for v in b + [y])
    if n % 2 == 0:
        red.update(edge(v, z) for v in (b if k % 2 else x) + [y])
    if delta:
        red.remove(edge(p, y))
        free.add(edge(p, y))
    blue = set(combinations(range(n), 2)) - free - red
    assert len(red) == len(blue) and not red & free
    scores = [0] * n
    for moves, sign in ((red, 1), (blue, -1)):
        for i, j in moves:
            scores[i] += sign
            scores[j] += sign
    assert len(free) == 2 * k - 2 + delta
    assert sum(scores) == 0
    assert scores[:p] == [1 - t] + [2 - t] * (k - 2) + [1 - t] + [t] * (k - 1)
    scores[p] += delta
    scores[y] += delta
    assert (
        scores[p:] == ([-1, 4 - t, -1], [0, 2 - t], [-1, 2 - t, 1], [0, 2 - t])[n % 4]
    )
    assert all(2 - t <= s <= t for s in scores[p:])


def check_paths(k):
    # A partial orientation has entries -1 (left), 0 (free), 1 (right).
    # At a given prefix a witness set must hit all possible final sink sets.
    largest = [0] * k
    for prefix in product((-1, 0, 1), repeat=k - 1):
        free = [i for i, a in enumerate(prefix) if not a]
        possibilities = []
        for tail in product((-1, 1), repeat=len(free)):
            signs = list(prefix)
            for i, a in zip(free, tail):
                signs[i] = a
            d = [-2] + [-1] * (k - 2) + [-2]
            for i, a in enumerate(signs):
                d[i] += a
                d[i + 1] -= a
            assert min(d) == -3 and max(d) <= 1
            possibilities.append(sum(1 << i for i in range(k) if d[i] == -3))
        size = min(
            bin(mask).count("1")
            for mask in range(1, 1 << k)
            if all(mask & p for p in possibilities)
        )
        r = k - 1 - len(free)
        largest[r] = max(largest[r], size)
    assert largest == list(range(k, 0, -1))


def check_d():
    prefix = (
        "34 56 35 68 06 69 36 03 89 16 67 78 59 45 49 39 79 29 57 "
        "28 47 27 58 19 48 17 18 15 25 14 38 09 37 08 46 07 26 05"
    )
    free, d = board(prefix.split())
    assert free == {"04", "24", "13", "23"}
    assert d == [-2, -2, -1, 3, 3, 1, 1, 1, 1, -1]


if __name__ == "__main__":
    check_d()
    for n in range(9, 161):
        check_opening(n)
    for k in range(3, 9):
        check_paths(k)
    print(
        "Checked the D example, openings for n = 9..160 and all partial orientations through k = 8."
    )
