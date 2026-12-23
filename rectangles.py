"""Checks for the two-list and deadline lemmas in rectangles.md."""

from itertools import product
from math import log, sqrt


def lists(q):
    # Number columns in nonincreasing order of weight. Omit the last
    # column for odd q. The vertically paired moves cancel in each column.
    m = q - q % 2
    full = tuple(range(m))

    def run(a, b, red):
        if not a:
            # Even remainder of the second list. Test every split.
            assert len(b) % 2 == 0
            count = 0
            for extra in product(*zip(b[0::2], b[1::2])):
                end = red + tuple((1, j) for j in extra)
                assert len(end) == len(set(end)) == m
                assert sum(r == 0 for r, j in end) == m // 2
                changes = [2 * (sum(i == j for r, j in end) - 1) for i in full]
                assert sum(changes) == 0
                assert all(sum(changes[:k]) >= 0 for k in range(m + 1))
                count += 1
            return count
        assert len(a) % 2 == 1 and len(b) % 2 == 0
        count = 0
        for row, remaining in enumerate((a, b)):
            for blue in remaining:
                left = tuple(j for j in remaining if j != blue)
                nxt = red
                if left:
                    nxt = red + ((row, left[0]),)
                    left = left[1:]
                count += run(a, left, nxt) if row else run(left, b, nxt)
        return count

    return run(full[1:], full, ((0, 0),) if full else ())


def parameters(n, k):
    t = (n - 24 - 7 * k) // 28
    if k == 0:
        p, d = t, t - 1
    elif k == 1:
        p, d = 2 * t // 3, t // 3 - 1
    else:
        p, d = t // 2, t // (2 * k) - 1
    assert 1 <= d < p < n // 2
    assert k == 0 or 2 * d <= p - 1
    q = 4 * (p + k * d) + k
    assert 7 * q <= n - 24
    # Uniform bound on the error term, even if fewer vertices are left.
    least = (n - q + 3) // 4
    assert 3 * (q + 4) <= 2 * least
    assert least >= 72 * log(q)
    assert q + 4 + 2 * sqrt(2 * least * log(q)) <= least
    return (p, d)


if __name__ == "__main__":
    for q in range(8):
        print("columns", q, lists(q))
    cases = 0
    for n in (40000, 40001, 40002, 40003, 100000, 1000000):
        for k in range(1 + int(sqrt(n))):
            parameters(n, k)
            cases += 1
    print("parameters", cases)
