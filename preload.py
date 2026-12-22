"""One more pair withdrawal on eleven vertices after the order-seventeen opening."""

from collections import Counter
from itertools import combinations

V = frozenset(range(11))
E = frozenset(combinations(range(11), 2))
sources = {
    "Q": "01",
    "S": "01 02 03B",
    "P": "01 02 13B",
    "R": "+0 -1 01 02B 13",
    "F": "+0 -1 01 02B 03",
    "H01": "+0 -1 01",
    "H02": "+0 -1 02",
    "H12": "+0 -1 12",
    "H23": "+0 -1 23",
}


def check(test):
    if not test:
        raise ValueError("Invalid pair reduction")


def edge(i, j):
    return min(i, j), max(i, j)


def initial(spec):
    d = [0] * 11
    occupied = set()
    for move in spec.split():
        if move[0] in "+-":
            d[int(move[1])] += 2 if move[0] == "+" else -2
            continue
        i, j = map(int, move[:2])
        check((i, j) in E - occupied)
        occupied.add((i, j))
        for x in (i, j):
            d[x] += -1 if move[2:] == "B" else 1
    return d, occupied


def match(vertices, occupied, scores):
    # A missing edge is a preplayed edge. Lower scores are harmless.
    M = [p for p in occupied if set(p) <= vertices]
    used = {v for p in M for v in p}
    if (
        len(M) == 1
        and sorted(scores[i] for i in vertices - used) == [0] * 6 + [2]
        and all(scores[i] <= 1 for i in used)
    ):
        return "D"
    if any(scores[i] > 0 for i in vertices - used):
        if (
            not M
            and all(scores[i] <= 2 for i in vertices)
            and sum(scores[i] > 0 for i in vertices) == 1
        ):
            return "P9"
        return None
    if len(M) == 2:
        if all(scores[i] <= sum(i in p for p in M) for i in used):
            return "W" if len(used) == 3 else "M"
    if len(M) == 3 and len(used) == 3 and sorted(scores[i] for i in used) == [0, 2, 2]:
        return "T9"
    if len(M) == 3 and len(used) == 4:
        profile = sorted((sum(i in p for p in M), scores[i]) for i in used)
        if profile == [(1, 1), (1, 1), (2, 0), (2, 2)]:
            return "J"
    if len(M) == 6 and len(used) == 4 and all(scores[i] <= 1 for i in used):
        return "L"
    return None


def reduce(d, occupied, red):
    for blue in sorted(E - occupied - {red}):
        used = occupied | {red, blue}
        score = [d[i] + (i in red) - (i in blue) for i in range(11)]
        for x, y in sorted(E):
            W = V - {x, y}
            if score[x] + score[y] + 2 * ((x, y) not in used) > 0:
                continue
            if any((edge(x, i) in used) != (edge(y, i) in used) for i in W):
                continue
            name = match(W, used, score)
            if name:
                return name
    return "?"


def coverage():
    failed = {"F": 7, "H01": 9, "H02": 1}
    for name, spec in sources.items():
        d, used = initial(spec)
        covered = Counter()
        for r in sorted(E - used):
            if name == "R" and r == (2, 3):
                answer = (0, 3)
                check(answer not in used | {r})
                at23 = used | {r, answer}
                d23 = [d[i] + (i in r) - (i in answer) for i in range(11)]
                result = Counter(reduce(d23, at23, z) for z in sorted(E - at23))
                check("?" not in result and sum(result.values()) == 50)
                print("R 23/03", sum(result.values()), dict(result))
                covered["23/03"] += 1
                continue
            if name == "H02" and 0 in r and 1 not in r:
                other = r[1]
                blue = (0, 1)
                check(blue not in used | {r} and other not in {0, 1, 2})
                occupied = used | {r, blue}
                score = [d[i] + (i in r) - (i in blue) for i in range(11)]
                check(occupied == {(0, 1), (0, 2), (0, other)})
                check(score == [3, -3, 1] + [int(i == other) for i in range(3, 11)])
                covered["two pending edges"] += 1
                continue
            terminal = reduce(d, used, r)
            if terminal == "?":
                check(
                    0 in r and (name in {"F", "H01"} or (name == "H02" and r == (0, 1)))
                )
                v = [d[i] + (i in r) for i in range(11)]
                count = 2 if name == "F" else 1
                check(
                    v[0] == 4
                    and sorted(v[1:])
                    == [-1] * count + [0] * (10 - 2 * count) + [1] * count
                )
                check(used | {r} == {(0, i) for i in range(1, 11) if v[i]})
            covered[terminal] += 1
        check(covered["?"] == failed.get(name, 0))
        print(name, sum(covered.values()), dict(covered))


if __name__ == "__main__":
    coverage()
