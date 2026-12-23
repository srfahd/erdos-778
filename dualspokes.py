"""Red strategy in the finite lemma of dualspokes.md. No external dependencies."""

from functools import lru_cache as memo
from itertools import permutations


def target(r, p=0, T=7):
    a, b, c, d = r
    return (
        (a + b >= 2 and c + d >= 2 and min(max(a, b), max(c, d)) >= T)
        or (a + b >= 2 and max(a, b) >= T and max(a, b) + min(c, d) >= 4 - 2 * p)
        or (c + d >= 2 and max(c, d) >= T and max(c, d) + min(a, b) >= 4 - 2 * p)
    )


def add(u, i, q=1):
    return tuple(a + q * (i == j) for j, a in enumerate(u))


@memo(None)
def terminal(u, ls, red):
    if not sum(ls):
        return target(u, 1)
    for i, c in enumerate(ls):
        if c and terminal(add(u, i, 1 if red else -1), add(ls, i, -1), not red) == red:
            return red
    return not red


def take(u, h):
    return tuple(x + (1 if h >> i & 1 else -1) for i, x in enumerate(u))


choices = [
    [[1 << i | 1 << j for j in range(4) if j not in (i, b)] for b in range(4) if b != i]
    for i in range(4)
]


@memo(None)
def force(u, t, ls):
    if not t:
        return terminal(u, ls, True)
    return any(
        all(any(force(take(u, h), t - 1, ls) for h in hs) for hs in group)
        for group in choices
    )


# handle departure. The new positive is guaranteed after 3 reds. Until then red in that same row, blue anywhere. l is reserve moves per label. t pristine rows.
L = (0, 1, 1, 1)


def bit(i):
    return tuple(0 if i == j else 1 for j in range(4))


def plus(a, b):
    return tuple(x + y for x, y in zip(a, b))


@memo(None)
def pre(u, t, row, l, reds, red):
    if red and reds == 3:
        return force(u, t, plus(l, row))
    if red:
        return any(
            x and pre(add(u, i), t, add(row, i, -1), l, reds + 1, False)
            for i, x in enumerate(row)
        )
    for i, x in enumerate(row):
        if x and not pre(add(u, i, -1), t, add(row, i, -1), l, reds, True):
            return False
    return departed(u, t, row, l, reds)


def departed(u, t, row, l, reds):
    for i, x in enumerate(l):
        if x and not pre(add(u, i, -1), t, row, add(l, i, -1), reds, True):
            return False
        if t and not pre(add(u, i, -1), t - 1, row, plus(l, bit(i)), reds, True):
            return False
    return True


@memo(None)
def local(u, rows, pos, red):
    if pos >= 2:
        return True
    if not rows:
        return target(u, pos)
    for i, (r, z) in enumerate(rows):
        if i and rows[i - 1] == (r, z):
            continue
        for j in range(4):
            if r >> j & 1:
                f = r ^ (1 << j)
                w = z + (1 if red else -1)
                if (
                    local(
                        add(u, j, 1 if red else -1),
                        tuple(
                            sorted(rows[:i] + rows[i + 1 :] + (((f, w),) if f else ()))
                        ),
                        pos + (not f and w > 0),
                        not red,
                    )
                    == red
                ):
                    return red
    return not red


@memo(None)
def safe(u, t):
    if t <= 2:
        return local(add(u, 0, -1), ((14, -1),) + ((15, 0),) * t, 0, True)
    for i in range(4):
        if not departed(add(add(u, i), 0, -1), t - 1, bit(i), L, 1):
            continue
        for b in range(4):
            if b == i:
                continue
            v = add(add(u, i), b, -1)
            row = add(bit(i), b, -1)
            for j, x in enumerate(row):
                if not x or not safe(take(u, 1 << i | 1 << j), t - 1):
                    continue
                if departed(add(add(v, j), 0, -1), t - 1, add(row, j, -1), L, 2):
                    break
            else:
                break
        else:
            return True
    return False


def check():
    roots = 0
    for w in [(1, 1, 1, 1), (0, 0, 2, 2), (-1, 1, 1, 3)]:
        for u in sorted(set(permutations(w))):
            if u[2] > u[3]:
                continue
            if not safe(u, 14):
                raise ValueError(u)
            roots += 1
    print(roots, "roots")
    for f in [safe, local, pre, force, terminal]:
        print(f.__name__, f.cache_info().currsize)


if __name__ == "__main__":
    check()
