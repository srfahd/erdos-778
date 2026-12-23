"""Four defect centers and neutral rows of degrees two and four."""
from functools import lru_cache
from itertools import product


def test(centers, stubs, scores, alice_first, depth):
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
            for j in (3, 0, 1, 2):
                if mask >> j & 1:
                    a = list(c)
                    a[j] += step
                    b = list(rows)
                    b[i] = mask ^ (1 << j), z + step
                    if win(tuple(a), tuple(sorted(b)), free, not red) != red:
                        return not red
        for j in range(4):
            if free >> j & 1:
                a = list(c)
                a[j] += step
                if win(tuple(a), rows, free ^ (1 << j), not red) != red:
                    return not red
        return red

    rows = tuple(sorted(scores))
    result = win(centers, rows, stubs, alice_first)
    win.cache_clear()
    return result


def candidates(k):
    # Keep one full row in odd size and two in even size.
    rows = [(15, 0)] * k
    for q in (0, 2, 4):
        tried = passed = 0
        kept = []
        free = (1 << q) - 1
        for c in product(range(-6, 5), repeat=4):
            if sum(c) != -2 or any((c[j] - k) % 2 != int(j < q) for j in range(4)):
                continue
            if c[:q] != tuple(sorted(c[:q])) or c[q:] != tuple(sorted(c[q:])):
                continue
            tried += 1
            if not test(c, free, rows, True, 2):
                continue
            passed += 1
            if not test(c, free, rows, False, 6):
                kept.append(c)
        print(k, q, tried, passed, kept)
        for c in kept:
            yield c, free


def replies(c, free, k):
    # A red z in a new row has just been chosen. Try every blue outside z.
    z = c.index(-4)
    m = 15 ^ (1 << z)
    for extra in range(1 + ((free >> z) & 1)):
        stubs = free ^ (extra << z)
        parity = (k - extra) % 2
        for x in range(4):
            if x == z:
                continue
            a = list(c)
            a[z] += 1
            a[x] -= 1
            for kind in ('same', 'other', 'stub', 'old+', 'old-', 'extra'):
                rows = [(m, 1)]
                if extra and kind != 'extra':
                    rows.append((m, 1))
                f = stubs
                left = parity - 1
                if kind == 'same':
                    rows[0] = m ^ (1 << x), 0
                elif kind == 'other':
                    rows.append((15 ^ (1 << x), -1))
                    left -= 1
                elif kind == 'stub':
                    if not (f >> x & 1):
                        continue
                    f ^= 1 << x
                elif kind == 'old+':
                    rows.extend([(m ^ (1 << x), 0), (m, -1)])
                elif kind == 'old-':
                    rows.extend([(m ^ (1 << x), -2), (m, 1)])
                else:
                    if not extra:
                        continue
                    rows.append((m ^ (1 << x), 0))
                if left % 2:
                    rows.append((15, 0))
                yield tuple(a), f, rows


def main():
    cases = checked = survivors = 0
    for k in (1, 2):
        for c, free in candidates(k):
            if c.count(2) == 2:
                continue
            assert -4 in c and max(c) <= 2
            cases += 1
            for scores, stubs, rows in replies(c, free, k):
                checked += 1
                if test(scores, stubs, rows, True, 2):
                    survivors += 1
    print(cases, checked, survivors)
    assert cases == 6 and survivors == 0


if __name__ == "__main__":
    main()
