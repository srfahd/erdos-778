"""Sharp early-spoke limits for independent play on the core and the spokes."""

from functools import lru_cache
from itertools import combinations


def early_game(m):
    # The prescribed opening is 01. At a stopping point Alice is
    # allowed any favorable core outcome compatible with that opening.
    edges = list(combinations(range(m), 2))
    M = len(edges)
    scores = set()
    for reds in combinations(edges[1:], M // 2):
        c = tuple(2 * sum(i in e for e in reds) - m + 1 for i in range(m))
        if any(c) and sorted(c, reverse=True) <= sorted(-z for z in c)[::-1]:
            scores.add(c)
    assert scores
    full = (1 << (2 * m)) - 1

    def choices(s):
        while s:
            e = s & -s
            s ^= e
            yield e

    @lru_cache(None)
    def finish(c, red, blue):
        free = full ^ (red | blue)
        if not free:
            d = [1, 1, *c]
            for j in range(2 * m):
                a = 1 if red & (1 << j) else -1
                d[j % 2] += a
                d[2 + j // 2] += a
            return max(d) + min(d) > 0
        if (M + free.bit_count()) % 2:
            return any(finish(c, red | e, blue) for e in choices(free))
        return all(finish(c, red, blue | e) for e in choices(free))

    @lru_cache(None)
    def stop_or_play(red, blue, remaining):
        if any(finish(c, red, blue) for c in scores):
            return True
        if not remaining:
            return False
        free = full ^ (red | blue)
        return any(
            all(
                stop_or_play(red | a, blue | b, remaining - 1)
                for b in choices(free ^ a)
            )
            for a in choices(free)
        )

    answer = [stop_or_play(0, 0, j) for j in range(min(m, 4) + 1)]
    print("Leaves", m, "score vectors", len(scores), "Alice succeeds by budget", answer)
    finish.cache_clear()
    stop_or_play.cache_clear()
    return answer


def edge(x, y):
    return min(x, y), max(x, y)


def board(m, u, others, high):
    # b = 01. For high, u is the red double and 'others' are the blue
    # rows to protect. For low, the two attacked rows are 0 and 1.
    k = m // 2
    vertices = set(range(m))
    if m == 6 and high:
        (v,) = others
        rest = sorted(vertices - {u, v})
        p = 1 - u if 1 - u in rest else rest[0]
        q = next(a for a in rest if a != p)
        red = {edge(u, i) for i in rest if i != p}
        red |= {edge(v, i) for i in rest if i != q}
        red.add(edge(p, q))
    elif high:
        A = [0, 1] + sorted(vertices - {0, 1} - set(others))[: k - 2]
        B = sorted(vertices - set(A))
        assert len(A) == k and len(B) == m - k
        red = {edge(i, j) for i in A for j in B}
        safe_a = {u} | (set(others) if m % 2 == 0 else set())
        p = sorted(set(A) - safe_a)
        q = sorted(set(B) - set(others))
        for i in range((k + 1) // 2):
            red.remove(edge(p[i], q[i]))
    elif m % 2 == 0:
        A, B = list(range(k)), list(range(k, m))
        red = {edge(i, j) for i in A for j in B}
        for i in range((k + 1) // 2):
            red.remove(edge(A[i], B[i]))
    else:
        B, A = list(range(k + 1)), list(range(k + 1, m))
        red = {edge(i, j) for i in A for j in B}
        for i in range(k):
            red.remove(edge(A[i], B[i]))
        if k % 2:
            red.remove(edge(A[0], B[k]))
            red.add(edge(A[0], A[1]))
            red.add(edge(A[0], A[2]))
        for i in range(3 if k % 2 else 0, k, 2):
            red.add(edge(A[i], A[i + 1]))
    assert (0, 1) not in red and len(red) == m * (m - 1) // 4
    values = [1 - m] * m
    for i, j in red:
        values[i] += 2
        values[j] += 2
    t = 1 + m % 2
    assert any(values)
    assert sorted(values, reverse=True) <= sorted(-z for z in values)[::-1]
    assert max(values) <= t and min(values) >= -t
    if high:
        assert values[u] == t and all(values[w] >= 2 - t for w in others)
    else:
        assert values[0] == values[1] == -t
        assert values.count(t) == k - (m % 4 == 2)
        assert values.count(0) == (m % 4 == 1)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Enable assertions")
    assert early_game(3) == [False] * 4
    assert early_game(4) == [False] * 4 + [True]
    assert early_game(5) == [False] * 3 + [True, True]
    tests = 0
    for m in range(5, 33):
        board(m, None, (), False)
        tests += 1
        for u in (0, 1):
            for r in range(1, 2 + (m % 4 < 2)):
                for s in combinations(sorted(set(range(m)) - {u}), r):
                    board(m, u, s, True)
                    tests += 1
    print("Core constructions on five through 32 leaves", tests)
