"""Obstruction on the exterior edges and one fixed virtual opening."""

from functools import lru_cache
from itertools import combinations, permutations

OUT = range(3)
INTERNAL = set(combinations(OUT, 2))
FREE, BLUE, RED = -1, 0, 1


def marked_win(rows, red, edge):
    """If the virtual edge is free, try taking it immediately in red."""
    if edge == FREE and red:
        red = False
    elif edge != RED:
        return False
    a, b = [r.bit_count() - t.bit_count() for r, t, mark in rows if mark]
    if red:
        return max(a, b) >= 0
    return max(a, b) > 0 or min(a, b) >= 0


@lru_cache(350000)
def alice(d, internal, rows, edge):
    # The reduced game starts and ends with Red.
    left = len(internal) + (edge == FREE)
    left += sum(3 - (r | b).bit_count() for r, b, mark in rows)
    red = left % 2 == 1
    if marked_win(rows, red, edge):
        return True
    if any(r == 7 or (red and not b and r.bit_count() == 2) for r, b, mark in rows):
        return True
    if not left:
        return max(d) >= 3 and min(d) + max(d) > 0

    if edge == FREE and alice(d, internal, rows, int(red)) == red:
        return red

    sign = 1 if red else -1
    # Try rows with red but no blue first.
    order = sorted(
        range(len(rows)), key=lambda j: (rows[j][1] == 0, rows[j][0] > 0), reverse=True
    )
    for j in order:
        r, b, mark = rows[j]
        if j and rows[j] == rows[j - 1]:
            continue
        for i in OUT:
            bit = 1 << i
            if (r | b) & bit:
                continue
            v = tuple(a + sign * (i == k) for k, a in enumerate(d))
            new = (r | bit, b, mark) if red else (r, b | bit, mark)
            rest = tuple(sorted(rows[:j] + (new,) + rows[j + 1 :]))
            if alice(v, internal, rest, edge) == red:
                return red

    for j, pair in enumerate(internal):
        v = tuple(a + sign * (i in pair) for i, a in enumerate(d))
        rest = internal[:j] + internal[j + 1 :]
        if alice(v, rest, rows, edge) == red:
            return red
    return not red


def model(red, blue, marked):
    d = tuple(sum(i in e for e in red) - sum(i in e for e in blue) for i in OUT)
    internal = tuple(sorted(INTERNAL - red - blue))
    keep = {y for x, y in red | blue if y >= 3} | set(marked)
    rows = []
    for y in keep:
        r, b = (sum(1 << i for i in OUT if (i, y) in color) for color in (red, blue))
        rows.append((r, b, y in marked))
    if marked_win(rows, True, FREE):
        return None
    if len(rows) % 2 == 0:
        rows.append((0, 0, False))
    assert len(rows) <= 7
    return d, internal, tuple(sorted(rows))


def relabel(d, internal, rows, p):
    masks = [sum(1 << p[i] for i in OUT if a & (1 << i)) for a in range(8)]
    return (
        tuple(d[p.index(i)] for i in OUT),
        tuple(sorted(tuple(sorted((p[x], p[y]))) for x, y in internal)),
        tuple(sorted((masks[r], masks[b], mark) for r, b, mark in rows)),
    )


def check(s, ell):
    red = {(i, i + 3) for i in range(s - ell)}
    if ell:
        red.add((1, 2))
    edges = INTERNAL | {(x, y) for x in OUT for y in range(3, 3 + s - ell + s)}
    total = direct = 0
    checked = set()
    for choices in combinations(sorted(edges - red), s):
        blue = set(choices)
        touched = {y for x, y in red | blue if y >= 3}
        for marked in combinations(sorted(touched) + [10, 11], 2):
            total += 1
            state = model(red, blue, marked)
            if state is None:
                direct += 1
                continue
            key = min(relabel(*state, p) for p in permutations(OUT))
            if key not in checked:
                assert alice(*key, FREE), (red, blue, marked)
                checked.add(key)
    print(s, ell, total, direct, len(checked), flush=True)


if __name__ == "__main__":
    for s, ell in [(1, 0), (1, 1), (2, 0), (2, 1), (3, 0)]:
        check(s, ell)
