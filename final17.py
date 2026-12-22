"""The transition from 78/19 to W on nine vertices in Erdős 778(iii)."""

from itertools import combinations, permutations, product

LABELS = "0123456789tuvwxyz"
OPENING = "01 02 13 14 03 23 15 45 16 12 06 56 07 05 78 19"
WITHDRAWN = "02 19 34 56"
MIXED = "27 7t  34 35"
EQUAL = """
04 24  08 28  09 29  0t 2t  0u 2u  0v 2v
0w 2w  0x 2x  0y 2y  0z 2z  17 79  18 89
1t 9t  1u 9u  1v 9v  1w 9w  1x 9x  1y 9y
1z 9z  25 26  36 46  37 47  38 48  39 49
3t 4t  3u 4u  3v 4v  3w 4w  3x 4x  3y 4y
3z 4z  57 67  58 68  59 69  5t 6t  5u 6u
5v 6v  5w 6w  5x 6x  5y 6y  5z 6z
"""
VERTICES = set(range(17))
BOARD = set(combinations(range(17), 2))


def check(ok):
    if not ok:
        raise ValueError("Invalid transition to W")


def verify(names):
    def edge(s):
        u, v = map(names.__getitem__, s)
        return (u, v) if u < v else (v, u)

    def splits(s):
        moves = list(map(edge, s.split()))
        check(len(moves) % 2 == 0)
        return list(zip(moves[::2], moves[1::2]))

    played = list(map(edge, OPENING.split()))
    withdrawn = list(map(edge, WITHDRAWN.split()))
    outside = {x for p in withdrawn for x in p}
    core = sorted(VERTICES - outside)
    check(len(withdrawn) == 4 and len(core) == 9)
    mixed, equal = splits(MIXED), splits(EQUAL)
    check(len(mixed) == 2 and len(equal) == 41)

    # Root W has two missing red edges with a common center.
    wedge = [edge("78"), edge("7t")]
    check(all(v in core for e in wedge for v in e))
    remaining = set(combinations(core, 2)) - set(wedge)
    moves = played + [e for p in mixed + equal for e in p]
    check(len(played) == 16 and len(remaining) == 34)
    check(len(moves) == len(set(moves)) and set(moves) == BOARD - remaining)

    # In a split of equal type, either orientation has net contribution
    # zero at each outside pair and each individual inside vertex.
    coordinate = list(range(17))
    for j, (a, b) in enumerate(withdrawn, 1):
        coordinate[a] = coordinate[b] = -j
    for (a, b), (c, d) in equal:
        check(
            sorted((coordinate[a], coordinate[b]))
            == sorted((coordinate[c], coordinate[d]))
        )

    scores = [0] * 17
    for i, (a, b) in enumerate(played):
        sign = 1 if i % 2 == 0 else -1
        scores[a] += sign
        scores[b] += sign
    cap = [sum(v in e for e in wedge) for v in core]
    for choices in product((0, 1), repeat=2):
        result = scores.copy()
        for p, red in zip(mixed, choices):
            for v in p[red]:
                result[v] += 1
            for v in p[1 - red]:
                result[v] -= 1
        check(all(result[a] + result[b] <= 0 for a, b in withdrawn))
        check(all(result[v] <= b for v, b in zip(core, cap)))


def main():
    count = 0
    for swap in (False, True):
        for fresh in permutations(range(6, 17), 5):
            rest = sorted(VERTICES - set(range(6)) - set(fresh))
            names = dict(zip(LABELS, [*range(6), *fresh, *rest]))
            if swap:
                names["0"], names["3"] = names["3"], names["0"]
            verify(names)
            count += 1
    check(count == 110880)
    print("78/19 to W on nine, 43 splits, 4 mixed orientations,", count, "labelings")


if __name__ == "__main__":
    main()
