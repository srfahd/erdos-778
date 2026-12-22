"""Simultaneous withdrawals in the two residual cases of after15.md."""

from collections import Counter
from itertools import combinations


def check(ok):
    if not ok:
        raise ValueError("Invalid transition")


def edges(vertices):
    return set(combinations(sorted(vertices), 2))


def verify(tail, withdrawn, mixed, red_edge, mark, rename):
    def move(s):
        return tuple(sorted(rename[int(i)] for i in s))

    prefix = "01 02 13 14 03 23 15 45 " + tail
    played = [move(t) for t in prefix.split()]
    check(len(played) == len(set(played)) == 12)
    vertices = set(range(17))
    occupied = set(played)
    check(occupied <= edges(vertices))
    scores = Counter()
    for i, e in enumerate(played):
        for u in e:
            scores[u] += (-1)**i

    # Collapse each withdrawn pair to one coordinate, keeping every
    # surviving vertex separate. Negative keys name the collapsed pairs.
    pairs = [move(t) for t in withdrawn.split()]
    group = {v: -i for i, p in enumerate(pairs, 1) for v in p}
    check(len(group) == 6)
    core = vertices - group.keys()

    def coordinate(v):
        return group.get(v, v)

    def incidences(e):
        return tuple(sorted(coordinate(v) for v in e))

    bounds = Counter()
    for v in vertices:
        bounds[coordinate(v)] += scores[v]
    unplayed = edges(vertices) - occupied
    exterior = unplayed - edges(core)
    e, f = map(move, mixed.split())
    check(e != f and e in exterior and f in exterior)

    # Every other exterior edge can be split with an edge having
    # the same incidence vector. The mixed split has two orientations.
    types = Counter(incidences(g) for g in exterior - {e, f})
    check(all(value % 2 == 0 for value in types.values()))
    first, second = Counter(incidences(e)), Counter(incidences(f))
    for k in first.keys() | second.keys():
        bounds[k] += abs(first[k] - second[k])
    check(all(bounds[i] <= 0 for i in set(group.values())))

    check(len(core) == 11)
    r = move(red_edge)
    check(occupied & edges(core) == {r})
    check(rename[mark] in core)
    for v in core:
        check(bounds[v] == int(v in r) + 2 * int(v == rename[mark]))


def main():
    counts = Counter()
    for x in range(6, 17):
        for y in range(6, 17):
            if x == y:
                continue
            for other in (0, 3):
                names = {i: i for i in range(6)}
                names.update({0: other, 3: 3 - other, 6: x, 7: y, 8: y})
                verify("16 12 06 67", "02 45 67", "17 26", "13", 1, names)
                counts["A"] += 1
                verify("46 12 68 05", "04 15 23", "04 06", "68", 6, names)
                counts["B"] += 1
            for z in range(6, 17):
                if z == x or z == y:
                    continue
                names = {i: i for i in range(6)}
                names.update({6: x, 7: z, 8: y})
                verify("46 12 68 67", "02 45 67", "56 78", "13", 8, names)
                counts["alternative B"] += 1

    check(counts == {"A": 220, "B": 220, "alternative B": 990})
    print("Verified withdrawals", dict(counts))


if __name__ == "__main__":
    main()
