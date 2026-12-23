"""Arithmetic of the first-player core test, including both opening types."""

from collections import Counter


def verify(limit):
    counts = Counter()
    for b in range(4, limit + 1, 2):
        for j in (0, 1):
            for c in range(b + 4):
                a = b + 3 - c
                for shift in range(-c - 1 + j, c + 2 - j, 2):
                    t = abs(shift)
                    assert (t + a + b + j) % 2 == 0
                    # The greatest allowed number protected is hardest.
                    f = max(0, a - (b + t - 3 - j))
                    for delta in (0, 1):
                        if not delta and not f:
                            continue
                        k = max(0, (5 - c - t + j + 2 * delta) // 2)
                        if k:
                            assert f - (1 - delta) - (k - 1) >= k
                        assert -1 - t + j - b + 2 * delta + a - 2 * k <= -3
                        cap = 2 if j == 1 and not c + t else 1
                        for moves in (2, 1 - delta + max(k - 1, 0)):
                            assert (moves + 1) // 2 <= cap
                        counts[cap, k] += 1
    return counts


if __name__ == "__main__":
    print(verify(100))
