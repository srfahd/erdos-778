"""The large even-row case with four centers."""
from functools import lru_cache

# Center vectors and the exclusive limits R from evenfour.md.
CASES = {
    (-6,-2,2,4): 9, (-6,-2,3,3): 9, (-6,-1,1,4): 11, (-6,-1,2,3): 12,
    (-6,0,0,4): 11, (-6,0,1,3): 12, (-6,0,2,2): 12, (-6,1,1,2): 13,
    (-5,-1,1,3): 10, (-5,0,0,3): 10, (-5,0,1,2): 11, (-5,1,1,1): 12,
}


def grouped(c, rows, merged):
    """Can Alice prevent strictness with the indicated columns merged?"""
    single = next(x for x in (1, 2, 3) if x not in merged)
    initial = c[0], c[single], sum(c[x] for x in merged)
    index = tuple(2 if x in merged else int(x != 0) for x in range(4))

    @lru_cache(None)
    def win(a, rows, stubs, red):
        if not (stubs or any(mask for mask, v in rows)):
            low = min(a[0], a[1], -4, *(v for mask, v in rows))
            high = max(a[0], a[1], 2*((a[2]+3)//4), *(v for mask, v in rows))
            return a[2] >= 0 and low + high >= 0
        step = 1 if red else -1
        for i, (mask, v) in enumerate(rows):
            if i and rows[i-1] == rows[i]:
                continue
            for x in range(4):
                if mask >> x & 1:
                    b = list(a)
                    b[index[x]] += step
                    new = list(rows)
                    new[i] = mask ^ (1 << x), v + step
                    if win(tuple(b), tuple(sorted(new)), stubs, not red) == red:
                        return red
        for j in range(3):
            if stubs >> j & 1:
                b = list(a)
                b[j] += step
                if win(tuple(b), rows, stubs ^ (1 << j), not red) == red:
                    return red
        return not red

    free = sum((v % 2) << j for j, v in enumerate(initial))
    for mask, v in rows:
        for i in range(4):
            if mask >> i & 1:
                free ^= 1 << index[i]
    result = win(initial, tuple(sorted(rows)), free, True)
    win.cache_clear()
    return result


def group_works(c, rows):
    return any(grouped(c, rows, m) for m in ((2, 3), (1, 3), (1, 2)))


def histories(c):
    yield ()
    if c[1] >= 0 or c[0] == -5:
        for x in (1, 2, 3):
            yield (x,)
    if c == (-6,0,0,4):
        yield (3, 3)
    if c == (-6,0,2,2):
        yield (2, 3)


def update(c, previous):
    a = list(c)
    rows = []
    for x in previous:
        a[0] += 1
        a[x] -= 1
        rows.append((14 ^ (1 << x), 2))
    return a, rows


def off_column(c, previous):
    for x in (1, 2, 3):
        a, old = update(c, previous)
        a[0] += 1
        a[x] -= 1
        # The blue move blocks a marked row. With no other mark left,
        # only the first four starts use this test for an immediate block.
        first = not previous and c[0] == -6 and c[1] < 0
        for left in range(0 if first else 1, 3):
            rows = old + [(14 ^ (1 << x), 2)] + [(14, 3)] * left
            if left < 2:
                rows.append((15, 2))
            yield a, rows
        # At least one mark survives if the blue was elsewhere.
        for left in (1, 2):
            rows = old + [(14, 3)] * left
            if left == 1 and not previous:
                rows.append((15, 2))
            yield a, rows
            for mask, score in ((15, -2), (14, -3)):
                yield a, rows + [(mask ^ (1 << x), score - 1)]
            for j, (mask, v) in enumerate(old):
                if mask >> x & 1:
                    changed = rows.copy()
                    changed[j] = mask ^ (1 << x), v - 1
                    yield a, changed


def tail(c, r):
    """Center 0 stays at -6. Track r surviving triples."""
    @lru_cache(None)
    def win(a, rows, free, red, hit):
        if not rows and not free:
            return min(-6, *a) + max(6 if hit else -6, *a) >= 0
        step = 1 if red else -1
        for i, mask in enumerate(rows):
            if i and rows[i-1] == mask:
                continue
            for x in (2, 1, 0):
                if mask >> x & 1:
                    b = list(a)
                    b[x] += step
                    rest = mask ^ (1 << x)
                    new = list(rows)
                    new.pop(i)
                    f, made = free, hit
                    if red and rest:
                        new.append(rest)
                        new.sort()
                    elif red:
                        made = True
                        for pending in new:
                            f ^= pending
                        new.clear()
                    else:
                        f ^= rest
                    if win(tuple(b), tuple(new), f, not red, made) == red:
                        return red
        for x in (2, 1, 0):
            if free >> x & 1:
                b = list(a)
                b[x] += step
                if win(tuple(b), rows, free ^ (1 << x), not red, hit) == red:
                    return red
        return not red

    free = sum(((c[j]+r) % 2) << j for j in range(3))
    result = win(c, (7,) * r, free, True, False)
    states = win.cache_info().misses
    win.cache_clear()
    return result, states


def main():
    checks = ends = 0
    for c, r in CASES.items():
        for previous in histories(c):
            for scores, rows in off_column(c, previous):
                checks += 1
                assert group_works(scores, rows), (c, previous, scores, rows)
            a, rows = update(c, previous)
            if previous or c[0] == -5:
                ends += 1
                assert group_works(a, rows + [(14, 3)]*2)
            else:
                result, states = tail(c[1:], r)
                print(c, r, result, states)
                assert result
    print(checks, ends)


if __name__ == "__main__":
    main()
