"""Four possible defects and triple rows matched by neighborhood.
Run with assertions enabled. Pass the compiled matchedmix.cpp reader as argv[1].
"""
from functools import lru_cache
from itertools import combinations_with_replacement, product
import subprocess
import sys
from matched3 import alice, opposite, stubs, tail
from neutralfour import test


A, B, C = (-1, 1, 2), (0, 0, 2), (0, 1, 1)


def screen():
    expected = {(-4, -2, 2, 2): [2, 3], (-3, -3, 2, 2): [2, 3],
                (-4,) + A: [0, 3], (-4,) + B: [0, 3], (-4,) + C: list(range(4))}
    for u in (0, 1):
        kept = {}
        for c in combinations_with_replacement(range(-4, 3), 4):
            if sum(c) != -2:
                continue
            free = stubs(c) ^ (15 * u)
            rows = [(15, 0)] * u
            if not test(c, free, rows, True, 2) or test(c, free, rows, False, 6):
                continue
            possible = [j for j in range(4) if test(c, free, rows + opposite(j), True, 2)]
            if possible:
                kept[c] = possible
        assert kept == expected


def first_blue(c):
    # Positive rows give pairs or triples. Neutral rows can give triples.
    count = 0
    bound = 8 if c == C else 7
    masks = (3, 5, 6) if c == C else (3,)
    for k in range(4):
        for pairs in combinations_with_replacement(masks, k):
            for t in range(bound - 2*k):
                if c == C and (pairs.count(6) >= 3 or t >= 7):
                    continue
                tail(c, list(pairs) + [7]*t, False)
                count += 1
    return count


def necessary(c, s):
    if not any(s[:4]):
        return False
    # Degree bounds on the main board.
    n, t = sum(s[:4]), s[4]
    for i, score in enumerate((-4,) + c):
        d = 2*(n-s[i]) + t + (score-t) % 2
        if not -d <= score <= d-2:
            return False
    p = sum(s[1:4])
    total = s[0] + (p+t)//2
    weight = total + p//2
    if c == C:
        return weight >= 8 or total >= 7 or s[1] >= 3
    return weight >= 7


# A tuple (n0,n1,n2,n3,t) records the numbers of opposite pairs
# missing a given center and the number of neutral full rows.
CERTIFICATES = {
    (A, 0): [
        (1, 0, 0, 1, 0),
        (3, 0, 0, 0, 0),
        (0, 0, 0, 2, 2),
        (2, 0, 0, 0, 2),
        (1, 0, 0, 0, 4),
        (0, 0, 0, 1, 4),
    ],
    (A, 1): [
        (0, 0, 0, 3, 1),
        (1, 0, 0, 1, 1),
        (2, 0, 0, 0, 1),
        (0, 0, 0, 2, 3),
        (0, 0, 0, 0, 5),
    ],
    (B, 0): [
        (1, 0, 0, 3, 0),
        (3, 0, 0, 1, 0),
        (5, 0, 0, 0, 0),
        (0, 0, 0, 3, 2),
        (2, 0, 0, 1, 2),
        (4, 0, 0, 0, 2),
        (1, 0, 0, 1, 4),
        (3, 0, 0, 0, 4),
        (0, 0, 0, 1, 6),
        (2, 0, 0, 0, 6),
        (1, 0, 0, 0, 8),
    ],
    (B, 1): [
        (0, 0, 0, 4, 1),
        (1, 0, 0, 3, 1),
        (2, 0, 0, 2, 1),
        (3, 0, 0, 1, 1),
        (4, 0, 0, 0, 1),
        (0, 0, 0, 3, 3),
        (1, 0, 0, 2, 3),
        (2, 0, 0, 1, 3),
        (3, 0, 0, 0, 3),
        (0, 0, 0, 2, 5),
        (1, 0, 0, 1, 5),
        (2, 0, 0, 0, 5),
        (0, 0, 0, 1, 7),
        (1, 0, 0, 0, 7),
    ],
    (C, 0): [
        (0, 2, 0, 1, 0),
        (0, 2, 1, 0, 0),
        (0, 3, 0, 0, 0),
        (0, 0, 0, 3, 0),
        (0, 0, 3, 0, 0),
        (1, 0, 1, 2, 0),
        (0, 1, 1, 1, 0),
        (5, 0, 0, 0, 2),
        (4, 0, 0, 0, 4),
        (3, 0, 0, 0, 6),
        (0, 0, 1, 2, 2),
        (2, 0, 0, 0, 8),
        (1, 0, 0, 0, 10),
        (0, 0, 0, 2, 6),
        (0, 0, 0, 0, 12),
    ],
    (C, 1): [
        (0, 0, 0, 3, 1),
        (0, 1, 0, 2, 1),
        (0, 1, 1, 1, 1),
        (0, 0, 3, 0, 1),
        (0, 1, 2, 0, 1),
        (0, 2, 0, 1, 1),
        (0, 2, 1, 0, 1),
        (0, 3, 0, 0, 1),
        (3, 0, 0, 1, 1),
        (3, 0, 1, 0, 1),
        (4, 1, 0, 0, 1),
        (5, 0, 0, 0, 1),
        (0, 0, 2, 2, 1),
        (3, 1, 0, 0, 3),
        (4, 0, 0, 0, 3),
        (2, 0, 0, 0, 7),
        (1, 0, 0, 0, 9),
        (0, 0, 0, 0, 11),
    ],
}


def covers(c, u):
    # Cap each pair count at 8 and t at 16 (even) or 17 (odd).
    dim = range(9) if c == C else range(1)
    count = 0
    for s in product(range(9), dim, dim, range(9), range(2-u, 18, 2)):
        if not necessary(c, s):
            continue
        count += 1
        assert any(all(x <= y for x, y in zip(v, s)) for v in CERTIFICATES[c, u]), (c, s)
    return count


def initial(c, s):
    c = (-4,) + c
    rows = [(15, 0)] * s[4]
    for i in range(4):
        rows.extend(opposite(i) * s[i])
    return c, tuple(sorted(rows)), stubs(c) ^ (15 * (s[4] % 2))


def options(c, rows, free, red):
    # Alice may use column 0 only on positive or neutral fresh rows.
    # Bob may take any legal move, including a stub.
    step = 1 if red else -1
    for i, (m, v) in enumerate(rows):
        if i and rows[i-1] == rows[i]:
            continue
        if red and v < 0:
            continue
        for x in range(1 if red else 4):
            if m >> x & 1:
                a = list(c)
                a[x] += step
                r = list(rows)
                r[i] = m ^ (1 << x), v + step
                yield x, (tuple(a), tuple(sorted(r)), free)
    if not red:
        for x in range(4):
            if free >> x & 1:
                a = list(c)
                a[x] -= 1
                yield x, (tuple(a), rows, free ^ (1 << x))


@lru_cache(None)
def disproves(c, rows, free):
    global calls
    assert len(rows) <= 11
    print(len(rows), free, *c, *(y for r in rows for y in r), file=reader.stdin, flush=True)
    result, nodes = map(int, reader.stdout.readline().split())
    calls += nodes
    return result == 0


@lru_cache(None)
def departure(c, rows, free):
    # Reduce bounded rows to singles and omit opposite rows on equal supports.
    kept = []
    for m, v in rows:
        if abs(v) + m.bit_count() <= 2:
            free ^= m
        elif (m, -v) in kept:
            kept.remove((m, -v))
        else:
            kept.append((m, v))
    kept = tuple(kept)
    if disproves(c, kept, free):
        return True
    # Optionally restore a row of score zero with two free moves or an omitted pair.
    omitted = list(rows)
    for row in kept:
        omitted.remove(row)
    for m, v in sorted(set(omitted)):
        if v == 0 and m.bit_count() == 2:
            if disproves(c, tuple(sorted(kept + ((m, 0),))), free ^ m):
                return True
        if v > 0 or (v == 0 and omitted.count((m, v)) < 2):
            continue
        if (m, -v) in omitted:
            extra = ((m, v), (m, -v))
            if disproves(c, tuple(sorted(kept + extra)), free):
                return True
    return False


@lru_cache(None)
def safe(c, rows, free):
    # Split the remaining positions in column 0 and try the three-column finish.
    assert c[0] == -4
    marked = tuple(sorted(m >> 1 for m, v in rows if not m & 1 and v + m.bit_count() == 4))
    f = stubs(c[1:])
    for mask in marked:
        f ^= mask
    if alice(c[1:], marked, f, True):
        return True
    for _, after in options(c, rows, free, True):
        if all(safe(*child) if x == 0 else departure(*child)
               for x, child in options(*after, False)):
            return True
    return False


def main():
    global calls, reader
    calls = 0
    screen()
    print('blue', *(first_blue(c) for c in (A, B, C)))
    with subprocess.Popen([sys.argv[1]], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                          text=True) as reader:
        for (c, u), boards in CERTIFICATES.items():
            n = covers(c, u)
            for s in boards:
                assert len(s) == 5 and min(s) >= 0 and s[4] % 2 == u
                assert safe(*initial(c, s)), (c, s)
            print(c, u, n, len(boards))
        reader.stdin.close()
        assert reader.wait() == 0
    print(safe.cache_info().misses, departure.cache_info().misses, disproves.cache_info().misses, calls)


if __name__ == '__main__':
    main()
