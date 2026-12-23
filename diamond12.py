"""Verify the high spokes and withdrawals before the diamond12.cpp tests."""

from functools import lru_cache
from itertools import combinations, product
from pathlib import Path

cases = set(Path(__file__).with_suffix(".txt").read_text().splitlines())
assert len(cases) == 180
outside = range(8)


def canon(rows):
    # The two vertices of degree three can exchange roles.
    return min(tuple(sorted(zip(*order))) for order in (rows, rows[::-1]))


def labels(rows, survivors, touched):
    def as_string(order):
        digits = [str(3 * a + b) for a, b in zip(*order)]
        first = sorted(digits[x] for x in touched)
        other = sorted(digits[x] for x in survivors if x not in touched)
        return str(2 - len(touched)) + "".join(first + other)

    return min(as_string(rows), as_string(rows[::-1]))


def reserved(row, pair, survivors):
    # Pair a lone free spoke into the withdrawn pair with a surviving spoke.
    if sum(row[x] == 0 for x in pair) != 1:
        yield row
        return
    for y in survivors:
        if row[y] == 0:
            changed = list(row)
            changed[y] = 1  # Charge red to this endpoint.
            yield tuple(changed)


def settle(rows, touched):
    for pair in combinations([v for v in outside if v not in touched], 2):
        # At least one of the four spokes must be blue.
        if not any(
            2 in (row[a], row[b]) or row[a] == row[b] == 0
            for row in rows
            for a, b in [pair]
        ):
            continue
        survivors = [v for v in outside if v not in pair]
        for after in product(*(reserved(row, pair, survivors) for row in rows)):
            if labels(after, survivors, touched) in cases:
                return True
    return False


@lru_cache(None)
def verify(position):
    rows = tuple(zip(*position))
    assert all(row.count(1) == row.count(2) for row in rows)
    # First red outside the two rows. A single touched vertex means
    # the other endpoint is 2 or 3, which are interchangeable.
    for size in (1, 2):
        for touched in combinations(outside, size):
            if not settle(rows, touched):
                return False
    for i, row in enumerate(rows):
        for red in outside:
            if row[red]:
                continue
            for blue in outside:
                if blue == red or row[blue]:
                    continue
                changed = list(row)
                changed[red] = 1
                changed[blue] = 2
                if verify(canon((changed, rows[1 - i]))):
                    break
            else:
                return False
    return True


if __name__ == "__main__":
    if not __debug__ or not verify(((0, 0),) * 8):
        raise SystemExit("unverified")
    print(
        "Verified",
        len(cases),
        "target codes,",
        verify.cache_info().currsize,
        "states visited",
    )
