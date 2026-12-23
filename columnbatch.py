"""Independent exact end tests for small interleaved and sequential games."""
from functools import lru_cache


def solve(scores, turns, interleave):
    labels = range(len(scores))

    @lru_cache(None)
    def red_wins(d, columns):
        if not columns:
            return min(d) + max(d) > 0
        # Identical columns are interchangeable. A partial column always
        # sorts before a fresh one, so for sequential play take the first.
        for u, mask in enumerate(columns):
            if u and (not interleave or columns[u-1] == mask):
                continue
            assert bin(mask).count("1") % 2 == 0
            for i in labels:
                if not (mask >> i & 1):
                    continue
                for j in labels:
                    if i == j or not (mask >> j & 1):
                        continue
                    new = list(d)
                    new[i] += 1
                    new[j] -= 1
                    rest = mask - (1 << i) - (1 << j)
                    other = columns[:u] + columns[u+1:]
                    if rest:
                        other = tuple(sorted(other + (rest,)))
                    if not red_wins(tuple(new), other):
                        break
                else:
                    return True
        return False

    result = red_wins(scores, ((1 << len(scores)) - 1,) * turns)
    count = red_wins.cache_info().currsize
    red_wins.cache_clear()
    return int(result), count


if __name__ == "__main__":
    for d in [(-3, 1, 1, 1), (-5, 1, 1, 1, 1, 1),
              (-3, -1, 1, 1, 1, 1), (-4, -2, 0, 2, 2, 2)]:
        for t in range(1, len(d)//2 + 1):
            a, x = solve(d, t, False)
            b, y = solve(d, t, True)
            assert not a and b == int(t == len(d)//2)
            print(d, t, a, b, x, y)
