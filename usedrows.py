"""Last moves after ordinary rows have been used twice."""

from lightcore import bob_wins


def check(iii, case, kind, t):
    # 0,1,2 are v,p,q. The special core rows 3,4 are x,y.
    # A retained row of type 'open' has only its v-edge colored.
    # A 'full' row has also had its two edges at p,q split.
    if case == "odd":
        opened = [-1]
        full = [1]
    elif case == "even":
        opened = [-1, -1]
        full = [1, 1]
    else:
        assert case == "equal"
        opened = [-1, 1]
        full = [1, -1]

    split = (t - len(full)) % 2
    fresh = 1 - split
    if kind == "split" and not split:
        split = 2
    if kind == "fresh" and not fresh:
        fresh = 2

    start = 5 + fresh + split
    stop = start + len(opened)
    w = {"x": 3, "y": 4, "fresh": 5, "split": 5 + fresh, "full": stop}[kind]
    d = [0, t, -t] + [0] * (start - 3) + opened + full
    d[w] -= 2
    free = {(0, 1), (0, 2), (1, 2)}
    free.update((i, j) for i in range(3) for j in range(3, 5 + fresh))
    free.update((0, j) for j in range(5 + fresh, start))
    free.update((i, j) for i in (1, 2) for j in range(start, stop))
    for a, b, color in [(0, 3, 1), (int(iii), 4, 1), (1, 2, -1)]:
        free.remove((a, b))
        d[a] += color
        d[b] += color
    assert len(free) in (9, 11, 13, 15)
    assert sum(d) == 0
    assert bob_wins(tuple(d), tuple(sorted(free)), True), (iii, case, kind, t)
    count = bob_wins.cache_info().currsize
    bob_wins.cache_clear()
    return count


if __name__ == "__main__":
    for iii in (False, True):
        for case in ("odd", "even", "equal"):
            kinds = ("x", "y", "fresh", "split", "full") if case == "odd" else ("full",)
            for kind in kinds:
                print(
                    "III" if iii else "II",
                    case,
                    kind,
                    sum(check(iii, case, kind, t) for t in range(-8, 9)),
                    flush=True,
                )
