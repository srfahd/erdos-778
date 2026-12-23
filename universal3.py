"""Five rows suffice to obstruct a uniform exterior comparison."""

from functools import lru_cache
from itertools import combinations

OUT = range(3)
INTERNAL = set(combinations(OUT, 2))


@lru_cache(None)
def alice(d, internal, rows, red):
    """Each row contains two three-bit masks, red first."""
    if not internal and all((r | b) == 7 for r, b in rows):
        return min(d) >= -1 and (
            any(r == 7 for r, b in rows)
            or (all(b != 7 for r, b in rows) and max(d) >= 3)
        )

    sign = 1 if red else -1
    for j, edge in enumerate(internal):
        v = tuple(a + sign * (i in edge) for i, a in enumerate(d))
        rest = internal[:j] + internal[j + 1 :]
        if alice(v, rest, rows, not red) == red:
            return red

    for j, (r, b) in enumerate(rows):
        if j and rows[j - 1] == (r, b):
            continue
        for i in OUT:
            bit = 1 << i
            if (r | b) & bit:
                continue
            v = tuple(a + sign * (i == k) for k, a in enumerate(d))
            new = (r | bit, b) if red else (r, b | bit)
            rest = tuple(sorted(rows[:j] + (new,) + rows[j + 1 :]))
            if alice(v, internal, rest, not red) == red:
                return red
    return not red


def check(red, blue):
    d = tuple(sum(i in e for e in red) - sum(i in e for e in blue) for i in OUT)
    internal = tuple(sorted(INTERNAL - red - blue))
    rows = []
    for y in range(3, 8):
        rows.append(
            tuple(sum(1 << x for x in OUT if (x, y) in color) for color in (red, blue))
        )
    assert alice(d, internal, tuple(sorted(rows)), True), (red, blue)


def main():
    for s, ell in [(1, 0), (1, 1), (2, 0), (2, 1), (3, 0)]:
        red = {(i, i + 3) for i in range(s - ell)}
        if ell:
            red.add((1, 2))
        edges = INTERNAL | {(x, y) for x in OUT for y in range(3, 3 + s - ell + 2)}
        n = 0
        for blue in combinations(sorted(edges - red), s - 1):
            check(red, set(blue))
            n += 1
        print(s, ell, n)
    print(alice.cache_info().currsize, "positions")


if __name__ == "__main__":
    main()
