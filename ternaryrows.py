"""Reduced games with three centers and one, two or three row pairs."""
from functools import lru_cache
from itertools import product


def test(centers, stubs, pairs, alice_first, depth):
    """Can Bob force the reduced test with minimum at most -depth?"""
    @lru_cache(None)
    def win(c, rows, free, red):
        if not (free or any(mask for mask, z in rows)):
            scores = c + tuple(z for mask, z in rows)
            lo = min(scores)
            if lo > -depth or lo + max(scores) > -2:
                return False
            return lo <= -4 or all(z == 0 for mask, z in rows)

        # Try the largest scores first for red and the smallest for blue.
        step = 1 if red else -1
        for i, (mask, z) in sorted(enumerate(rows), key=lambda p: -step * p[1][1]):
            if i and rows[i] == rows[i-1]:
                continue
            for j in (2, 0, 1):
                if mask >> j & 1:
                    a = list(c)
                    a[j] += step
                    b = list(rows)
                    b[i] = mask ^ (1 << j), z + step
                    if win(tuple(a), tuple(sorted(b)), free, not red) != red:
                        return not red
        for j in range(3):
            if free >> j & 1:
                a = list(c)
                a[j] += step
                if win(tuple(a), rows, free ^ (1 << j), not red) != red:
                    return not red
        return red

    rows = tuple(sorted(((7, 1), (7, -1)) * pairs))
    result = win(centers, rows, (1 << stubs) - 1, alice_first)
    states = win.cache_info().misses
    win.cache_clear()
    return result, states


def main():
    survivors = []
    for q in (0, 2):
        tried = passed = 0
        for c in product(range(-7, 6), repeat=3):
            if sum(c) != -2 or c[0] > c[1] or (q == 0 and c[1] > c[2]):
                continue
            if any(c[j] % 2 != int(j < q) for j in range(3)):
                continue
            tried += 1
            if not test(c, q, 1, True, 2)[0]:
                continue
            passed += 1
            if not test(c, q, 1, False, 6)[0]:
                survivors.append((q, c))
        print(q, tried, passed)
    print(survivors)
    assert survivors == [(2, (1, 1, -4))]
    for pairs in (1, 2, 3):
        q, c = survivors[0]
        result, states = test(c, q, pairs, pairs == 3, 2 if pairs == 3 else 4)
        print(pairs, result, states)
        assert result == (pairs < 3)


if __name__ == "__main__":
    main()
