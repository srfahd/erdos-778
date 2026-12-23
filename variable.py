"""Variable exterior comparison in the three-vertex transfer."""

from collections import Counter
from functools import lru_cache
from itertools import combinations, product

OUT = range(3)
INTERNAL = set(combinations(OUT, 2))
# In the reduced game -1 denotes a spoke in a row already containing
# blue, -2 a spoke of the one remaining untouched row.
PLAIN, ROW = -1, -2


@lru_cache(None)
def alice(d, free, blue_in_row):
    if not blue_in_row and all(y != ROW for x, y in free):
        return True
    if not free:
        return max(d) >= 3 and max(d) + min(d) > 0
    red = len(free) % 2 == 1
    for j, (x, y) in enumerate(free):
        e = tuple(a + (1 if red else -1) * (i in (x, y)) for i, a in enumerate(d))
        rest = free[:j] + free[j + 1 :]
        hit = blue_in_row or (not red and y == ROW)
        if alice(e, rest, hit) == red:
            return red
    return not red


def check(red, blue):
    d = tuple(sum(i in e for e in red) - sum(i in e for e in blue) for i in OUT)
    pending = []
    count = [0] * 3
    touched = {y for x, y in red | blue if y >= 3}
    for y in sorted(touched):
        free = [x for x in OUT if (x, y) not in red | blue]
        if any((x, y) in blue for x in OUT):
            for x in free:
                count[x] += 1
        else:
            assert len(free) == 2
            pending.append(free)
    # m is odd. Pair off untouched rows and like plain spokes.
    extra = len(touched) % 2 == 0
    edges = INTERNAL - red - blue
    edges.update((i, PLAIN) for i in OUT if count[i] % 2)
    if extra:
        edges.update((i, ROW) for i in OUT)
    assert len(edges) in (1, 3, 5, 7, 9)
    for signs in product((-1, 1), repeat=len(pending)):
        e = list(d)
        for (x, y), sign in zip(pending, signs):
            e[x] += sign
            e[y] -= sign
        if alice(tuple(e), tuple(sorted(edges)), not extra):
            return len(edges)
    raise AssertionError((red, blue))


def main():
    lengths = Counter()
    for s, ell in [(1, 0), (1, 1), (2, 0), (2, 1), (3, 0)]:
        red = {(i, i + 3) for i in range(s - ell)}
        if ell:
            red.add((1, 2))
        edges = INTERNAL | {(x, y) for x in OUT for y in range(3, 3 + s - ell + 2)}
        n = 0
        for blue in combinations(sorted(edges - red), s - 1):
            lengths[check(red, set(blue))] += 1
            n += 1
        print(s, ell, n)
    print(sorted(lengths.items()))
    assert lengths == {1: 5, 3: 30, 5: 25, 7: 58, 9: 12}


if __name__ == "__main__":
    main()
