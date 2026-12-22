"""Small cases for three early red spokes, even allowing blue core moves."""

from functools import lru_cache
from itertools import combinations


def favorable(c):
    return any(c) and sorted(c, reverse=True) <= sorted((-x for x in c), reverse=True)


@lru_cache(maxsize=180000)
def finish(turn, x, y, full, x_only, y_only, lo, hi):
    # The lists give current scores of leaves by the set of free spokes.
    # Among completed rows only the two extremes matter.
    if not (full or x_only or y_only):
        return max(x, y, hi) + min(x, y, lo) > 0
    red = turn == 1
    for a, b, same, other in ((x, y, x_only, y_only), (y, x, y_only, x_only)):
        for i, t in enumerate(same):
            rest = same[:i] + same[i + 1 :]
            if (
                finish(
                    -turn,
                    a + turn,
                    b,
                    full,
                    rest,
                    other,
                    min(lo, t + turn),
                    max(hi, t + turn),
                )
                == red
            ):
                return red
        for i, t in enumerate(full):
            rest = full[:i] + full[i + 1 :]
            opened = tuple(sorted(other + (t + turn,)))
            if finish(-turn, a + turn, b, rest, same, opened, lo, hi) == red:
                return red
    return not red


def state(rows, c, turn):
    x = y = 1
    lo, hi = 100, -100
    full, x_only, y_only = [], [], []
    for (a, b), value in zip(rows, c):
        x += a
        y += b
        t = value + a + b
        if not (a or b):
            full.append(t)
        elif not a:
            x_only.append(t)
        elif not b:
            y_only.append(t)
        else:
            lo, hi = min(lo, t), max(hi, t)
    return (
        turn,
        x,
        y,
        tuple(sorted(full)),
        tuple(sorted(x_only)),
        tuple(sorted(y_only)),
        lo,
        hi,
    )


def check(m):
    edges = list(combinations(range(m), 2))
    M = len(edges)
    # Index zero is the prescribed blue opening 01.
    allowed = []
    for red in combinations(range(1, M), M // 2):
        c = [1 - m] * m
        for j in red:
            a, b = edges[j]
            c[a] += 2
            c[b] += 2
        if favorable(c):
            allowed.append((sum(1 << j for j in red), red, tuple(c)))

    @lru_cache(None)
    def stop(rows, blue):
        d = len(blue)
        prescribed = sum(1 << i for i in blue)
        # Red starts the remaining M-1-d core edges.
        turn = 1 if (M - 1 - d) % 2 == 0 else -1
        extra = M // 2 - (M - d) // 2
        seen = set()
        for mask, red, c in allowed:
            if mask & prescribed:
                continue
            for change in combinations(red, extra):
                final = list(c)
                for j in change:
                    a, b = edges[j]
                    final[a] -= 2
                    final[b] -= 2
                assert favorable(final)
                p = state(rows, final, turn)
                if p in seen:
                    continue
                seen.add(p)
                if finish(*p):
                    return True
        return False

    def spokes(rows, color):
        for i, (a, b) in enumerate(rows):
            if not a:
                yield rows[:i] + ((color, b),) + rows[i + 1 :]
            if not b:
                yield rows[:i] + ((a, color),) + rows[i + 1 :]

    def replies(rows, blue):
        for choice in spokes(rows, -1):
            yield choice, blue
        for i in range(1, M):
            if i not in blue:
                yield rows, tuple(sorted(blue + (i,)))

    @lru_cache(None)
    def adaptive(rows, blue, budget):
        if stop(rows, blue):
            return True
        if budget == 0:
            return False
        return any(
            all(
                adaptive(after, used, budget - 1)
                for after, used in replies(choice, blue)
            )
            for choice in spokes(rows, 1)
        )

    if m == 5:
        assert adaptive(((0, 0),) * m, (), 3)
    else:
        # First attack 0, then 1 if the first row was split.
        # Double the first missed row and stop after the reply.
        for u in (0, 1):
            rows = ((1, -1),) * u + ((1, 0),) + ((0, 0),) * (m - u - 1)
            for s, moves in replies(rows, ()):
                if s[u] == (1, -1):
                    if u == 1:
                        assert stop(s, moves)
                    continue
                assert s[u] == (1, 0)
                doubled = s[:u] + ((1, 1),) + s[u + 1 :]
                for final, blue in replies(doubled, moves):
                    assert stop(final, blue)
    print(m, "leaves verified")
    stop.cache_clear()
    adaptive.cache_clear()
    finish.cache_clear()


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Enable assertions")
    for leaves in (5, 6, 7):
        check(leaves)
