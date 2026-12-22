"""Two withdrawals on eighteen and the four-hole table on ten."""

from collections import Counter
from itertools import combinations


def edges(vertices):
    return set(combinations(sorted(vertices), 2))


def parse(line):
    return [tuple(int(i, 18) for i in w) for w in line.split()]


def key(missing):
    # The degree lists by connected component distinguish the ten rows.
    d = Counter(i for f in missing for i in f)
    unseen = set(d)
    parts = []
    while unseen:
        part = {min(unseen)}
        while True:
            bigger = part.union(*(f for f in missing if part.intersection(f)))
            if bigger == part:
                break
            part = bigger
        parts.append(tuple(sorted(d[i] for i in part)))
        unseen -= part
    return tuple(sorted(parts))


def table():
    rows = """
    01 03 13 16   12 12 14 45
    01 05 14 45 0507       07
    03 13 14 45   12 01 12 16
    03 13 14 16   12 01 12 45
    03 13 16 45   12 01 12 14
    01 03 13 45   12 12 14 16
    12 13 16 45   12 01 14 03
    13 16 24 45   24 01 14 03
    03 12 16 45   12 01 14 13
    03 16 27 45   27 01 14 13
    """
    tests = {}
    for row in rows.strip().splitlines():
        a, b, c, d, test, *extras = row.split()
        missing = set(parse(" ".join([a, b, c, d])))
        reserved = parse(" ".join(extras))
        assert (
            len(missing) == 4
            and max(Counter(i for e in missing for i in e).values()) <= 3
        )
        if test == "0507":
            target = set(parse("01 05 07 14 45"))
            assert len(reserved) == 1
        else:
            assert test in ("12", "24", "27") and len(reserved) == 3
            target = set(parse("01 03 13 14 16 45 " + test))
            assert all(1 in e for e in reserved[:2])
        assert len(set(reserved)) == len(reserved)
        assert not missing.intersection(reserved)
        assert missing.union(reserved) == target
        assert target <= edges(range(10))
        tests[key(missing)] = test
    assert len(tests) == 10
    return tests


def check(last, x, tests, representative):
    opening = parse("01 02 13 14 03 23 15 45 16 12 06 56 07 05")
    played = opening + [last, (4, x)]
    assert len(set(played)) == len(played) == 16
    assert set(played) <= edges(range(18))
    score = Counter()
    for i, f in enumerate(played):
        (score.subtract if i % 2 else score.update)(f)
    pairs = [(1, 5), (2, 3), (4, x)]
    assert [score[i] + score[j] for i, j in pairs] == [0, -2, -4]
    label = {v: k for k, p in enumerate(pairs, 18) for v in p}
    core = set(range(18)) - label.keys()
    free = edges(range(18)) - set(played)
    outside = free - edges(core)
    types = Counter(tuple(sorted(label.get(v, v) for v in f)) for f in outside)
    assert all(not m % 2 for m in types.values())
    assert len(outside) == 74 and len(core) == 12
    missing = edges(core) - free
    assert missing == {(0, 6), (0, 7), last}
    assert all(score[v] == sum(v in f for f in missing) <= 2 for v in core)
    if representative:
        counts = Counter()
        for red in edges(core) - missing:
            four = missing | {red}
            unused = sorted(core - set().union(*four))
            u, v = unused[:2]
            ten = core - {u, v}
            assert len(ten) == 10 and four <= edges(ten)
            assert all(
                tuple(sorted((i, j))) in free - {red} for i in (u, v) for j in ten
            )
            counts[tests[key(four)]] += 1
        assert sum(counts.values()) == 63
        print(last, counts)


if __name__ == "__main__":
    tests = table()
    fresh = set(range(8, 18))
    for last in sorted({(7, i) for i in fresh} | edges(fresh)):
        check(last, min(fresh - set(last)), tests, last in ((7, 8), (8, 9)))
    print("Verified 55 prefixes and 10 four-hole rows")
