"""Last moves in the transfer with three exterior vertices, after a light win."""

from functools import lru_cache


@lru_cache(None)
def bob_wins(scores, free, red):
    if not free:
        return min(scores) + max(scores) <= 0
    for i, (a, b) in enumerate(free):
        d = list(scores)
        sign = 1 if red else -1
        d[a] += sign
        d[b] += sign
        if bob_wins(tuple(d), free[:i] + free[i + 1 :], not red) != red:
            return not red
    return red


def check(iii, kind, t):
    # v,p,q are 0,1,2. x,y are 3,4.
    # Retain up to two rows of each kind, always including the exceptional row.
    split = t % 2
    fresh = 1 - split
    if kind == "split" and not split:
        split = 2
    if kind == "fresh" and not fresh:
        fresh = 2
    size = 5 + fresh + split
    w = {"x": 3, "y": 4, "fresh": 5, "split": 5 + fresh}[kind]
    d = [0, t, -t] + [0] * (size - 3)
    d[w] = -2
    free = {(0, 1), (0, 2), (1, 2)}
    free.update((i, j) for i in range(3) for j in range(3, 5 + fresh))
    free.update((0, j) for j in range(5 + fresh, size))
    for a, b, color in [(0, 3, 1), (int(iii), 4, 1), (1, 2, -1)]:
        free.remove((a, b))
        d[a] += color
        d[b] += color
    assert size in (6, 8) and len(free) in (7, 9, 11, 13)
    assert bob_wins(tuple(d), tuple(sorted(free)), True), (iii, kind, t)
    count = bob_wins.cache_info().currsize
    bob_wins.cache_clear()
    return count


if __name__ == "__main__":
    for iii in (False, True):
        for kind in ("x", "y", "fresh", "split"):
            print(
                "III" if iii else "II",
                kind,
                sum(check(iii, kind, t) for t in range(-7, 8)),
            )
