"""Small independent check of the criterion in lastfight.md."""

from functools import lru_cache


@lru_cache(None)
def wins(p, q, v, special, rows, blue, skip):
    if any(score > 1 and not mask for score, mask in rows):
        return False
    if not special and all(not mask for score, mask in rows):
        scores = (p, q, v, 1) + tuple(score for score, mask in rows)
        return max(scores) + min(scores) <= 0

    if blue and skip and wins(p, q, v, special, rows, False, False):
        return True
    sign = -1 if blue else 1
    for bit, x, y in ((1, p + sign, q), (2, p, q + sign)):
        if special & bit:
            if wins(x, y, v + sign, special ^ bit, rows, not blue, skip) == blue:
                return blue
        for i, (score, mask) in enumerate(rows):
            if not (mask & bit) or i and rows[i] == rows[i - 1]:
                continue
            new = list(rows)
            new[i] = score + sign, mask ^ bit
            if wins(x, y, v, special, tuple(sorted(new)), not blue, skip) == blue:
                return blue
    return not blue


def main():
    cases = failed = total = 0
    for size in range(7):
        for j in range(min(size, 1) + 1):
            for b in range(size - j + 1):
                a, n = size - j - b, b + j
                rows = ((-1, 3),) * b + ((1, 3),) * a
                for t in range(size % 2, size + 5, 2):
                    state = -1 - t, -1 + t, 3, 3 * j, rows
                    goal = n + t > a if n else t >= a if a else t > 0
                    assert wins(*state, True, False) == goal
                    assert wins(*state, True, True) == goal
                    if not goal:
                        assert not wins(*state, False, False)
                        failed += 1
                    cases += 1
                    total += wins.cache_info().currsize
                    wins.cache_clear()
    print(cases, failed, total)


if __name__ == "__main__":
    main()
