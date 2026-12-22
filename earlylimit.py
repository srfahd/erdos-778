"""Concrete core completions and small spoke endings in earlylimit.md."""

from itertools import combinations
from functools import lru_cache


def edge(x, y):
    return min(x, y), max(x, y)


def board(m, b, targets, high):
    k = m // 2
    chosen = sorted(set(b) | set(targets))
    order = chosen + sorted(set(range(m)) - set(chosen))
    if m % 2 == 0 or high:
        A = order[:k]
        B = order[k:]
    else:
        B = order[: m - k]
        A = order[m - k :]
    red = {edge(i, j) for i in A for j in B}
    if m % 2 == 0 or high:
        rows = sorted(A, key=lambda x: (x in targets) == high)
        for i in range((k + 1) // 2):
            red.remove(edge(rows[i], B[i]))
    else:
        B = sorted(B, key=lambda x: x not in targets)
        for i in range(k):
            red.remove(edge(A[i], B[i]))
        if k % 2:
            red.remove(edge(A[0], B[k]))
            red.add(edge(A[0], A[1]))
            red.add(edge(A[0], A[2]))
        for i in range(3 if k % 2 else 0, k, 2):
            red.add(edge(A[i], A[i + 1]))
    assert b not in red and len(red) == m * (m - 1) // 4
    s = [1 - m] * m
    for i, j in red:
        s[i] += 2
        s[j] += 2
    t = 1 + m % 2
    assert any(s) and max(s) <= t and min(s) >= -t
    assert sorted(s, reverse=True) <= sorted(-x for x in s)[::-1]
    assert all(s[v] == (t if high else -t) for v in targets)
    return s


@lru_cache(None)
def alice(x, y, lo, hi, rows, blue):
    # Each tuple contains the current score and the set of free spokes.
    if not rows:
        return min(lo, x, y) + max(hi, x, y) > 0
    d = 1 - 2 * blue
    for i, (v, s) in enumerate(rows):
        if i and rows[i] == rows[i - 1]:
            continue
        for bit in (1, 2):
            if bit & s:
                a, b = x + d * (bit == 1), y + d * (bit == 2)
                r = rows[:i] + rows[i + 1 :]
                if s != bit:
                    win = alice(
                        a, b, lo, hi, tuple(sorted(r + ((v + d, s ^ bit),))), not blue
                    )
                else:
                    win = alice(a, b, min(lo, v + d), max(hi, v + d), r, not blue)
                if win != blue:
                    return win
    return blue


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Enable assertions")
    cases = 0
    for m in range(12, 41):
        for b in combinations(range(m), 2):
            for r in range(1, 4):
                board(m, b, range(r), True)
            s = board(m, b, (0, 1), False)
            cases += 4
        if m <= 15:
            rows = tuple(sorted((v, 3) for v in s[2:]))
            assert alice(3, -1, s[0], s[0], rows, m % 4 < 2)
            print("spoke ending", m, "leaves")
            alice.cache_clear()
    print(cases, "compatible core completions")
