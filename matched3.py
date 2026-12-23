from itertools import combinations_with_replacement
from functools import lru_cache
from neutralfour import test


def stubs(c):
    return sum((v % 2) << i for i, v in enumerate(c))


def opposite(i):
    return [(15 ^ (1 << i), s) for s in (1, -1)]


def screen():
    for c in combinations_with_replacement(range(-4, 3), 4):
        if sum(c) != -2:
            continue
        free = stubs(c)
        if not test(c, free, [], True, 2) or test(c, free, [], False, 6):
            continue
        kept = [j for j in range(4) if test(c, free, opposite(j), True, 2)]
        if kept:
            print(c, kept)
    c = (-4, -1, 1, 2)
    assert not test(c, stubs(c), opposite(0) + opposite(3), True, 2)


def outgoing(c, history, kinds):
    """history records the rows at column zero before the proposed blue."""
    count = 0
    for extra in [None] + list(kinds):
        rows = []
        for i in kinds:
            h = [s for j, s in history if j == i]
            positives = h.count(1)
            negatives = h.count(-1)
            pairs = max(positives, negatives)
            rows.extend((14 ^ (1 << i), s + (-1 if pos == 1 else 1))
                        for pos, (j, s) in enumerate(history) if j == i)
            for s, used in ((1, positives), (-1, negatives)):
                rows.extend([(15 ^ (1 << i), s)] * (pairs - used))
        n = len(rows)
        if extra is not None:
            rows.extend(opposite(extra))
        for x in range(1, 4):
            scores = list(c)
            scores[0] += 1
            scores[x] -= 1
            for i in (range(-1, n) if extra is None else range(n, n+2)):
                free = stubs(c)
                new = rows.copy()
                if i < 0:
                    if not free >> x & 1:
                        continue
                    free ^= 1 << x
                else:
                    m, v = new[i]
                    if not m >> x & 1:
                        continue
                    new[i] = m ^ (1 << x), v - 1
                # Cancel opposite rows on the same pair of columns.
                for mask in (6, 10, 12):
                    while (mask, 2) in new and (mask, -2) in new:
                        new.remove((mask, 2))
                        new.remove((mask, -2))
                    while (mask, 0) in new:
                        new.remove((mask, 0))
                        free ^= mask
                count += 1
                assert not test(tuple(scores), free, new, True, 2), (c, history, x, new)
    return count


@lru_cache(None)
def alice(c, rows, free, red, hit=False):
    if not rows and not free:
        return min(-4, *c) + max(4 if hit else -4, *c) >= 0
    delta = 1 if red else -1
    for i, m in enumerate(rows):
        if i and rows[i-1] == m:
            continue
        for x in range(3):
            if m >> x & 1:
                a = list(c)
                a[x] += delta
                new = list(rows)
                new.pop(i)
                other = m ^ (1 << x)
                f, ready = free, hit
                if red and other:
                    new.append(other)
                    new.sort()
                elif red:
                    ready = True
                    for rest in new:
                        f ^= rest
                    new.clear()
                else:
                    f ^= other
                if alice(tuple(a), tuple(new), f, not red, ready) == red:
                    return red
    for x in range(3):
        if free >> x & 1:
            a = list(c)
            a[x] += delta
            if alice(tuple(a), rows, free ^ (1 << x), not red, hit) == red:
                return red
    return not red


def tail(c, masks, alice_first):
    free = stubs(c)
    for mask in masks:
        free ^= mask
    assert alice(c, tuple(sorted(masks)), free, alice_first) == alice_first


def main():
    screen()
    c, d = (0, 0, 2), (0, 1, 1)
    first = outgoing((-4,) + c, [(3, 1)], (0, 3))
    second = sum(outgoing((-4,) + c, [(3, 1), (3, s), (3, 1)], (0, 3)) for s in (-1, 1))
    other = sum(outgoing((-4,) + d, [(i, 1)], range(4)) for i in (1, 2, 3))
    print(first, second, other)
    for pairs in (0, 1):
        for triples in (0, 1, 2):
            tail(c, [3]*pairs + [7]*triples, False)
    tail(c, [3, 7, 7, 7], True)
    tail(c, [3, 3, 7], True)
    for k in range(3):
        for pairs in combinations_with_replacement((3, 5, 6), k):
            for triples in range(4):
                tail(d, list(pairs) + [7]*triples, False)
    for mask in (3, 5, 6):
        tail(d, [mask] + [7]*4, True)
    print(alice.cache_info().misses)


if __name__ == "__main__":
    main()
