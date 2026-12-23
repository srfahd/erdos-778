"""Last five reduced moves in the odd one-center comparison."""

from collections import Counter
from itertools import combinations, permutations

V = tuple(range(7))
A = (0, 1)
g, h = (0, 2), (1, 2)  # g blue, h red, maximum at 1
S = ()
links = {(i, j) for i in A for j in V[2:]}
others = set(combinations(V, 2)) - {A, g, h}
end = (0, 2, 0, 0, 0, 0, 0)


def score(d, e, r):
    return tuple(x + r * (i in e) for i, x in enumerate(d))


def main():
    counts = Counter()
    for c, d in permutations(others, 2):
        counts["windows"] += 1
        for first in (c, g, h, S):
            if first != c:
                second_blue = c
            elif c in links:
                if d not in links or c[1] != d[1]:
                    # The other link at c[1] is already red.
                    counts["triangle at c"] += 1
                    continue
                second_blue = (d[0], 2)
            else:
                second_blue = (d[0], 2) if d in links else g
            for second, third_blue in permutations({c, g, h, S} - {first, second_blue}):
                if first in (g, h) and second in (g, h):
                    counts["triangle at 2"] += 1
                    continue
                total = end
                for e in (d, h):
                    total = score(total, e, -2)
                for e in (first, second):
                    total = score(total, e, 2)
                # The empty tuple S has no incidence in the leaf vector.
                if first == c and c in links and second != S:
                    assert third_blue == S
                    assert sorted(total[:2]) == [-2, 4]
                    counts["degree test"] += 1
                    continue
                assert max(total) + min(total) <= 0
                counts["exchange"] += 1
    print(counts)


if __name__ == "__main__":
    main()
