"""Case III when the core has filled before any new red spoke at v."""

from lightcore import bob_wins


def check(xhit, innerhit, t, kind):
    # The ordinary rows are ordered fresh first, then split.
    split = (t - xhit - innerhit) % 2
    fresh = 1 - split
    if kind == "split" and not split:
        split = 2
    if kind == "fresh" and not fresh:
        fresh = 2
    if kind == "reserve":
        assert xhit
        fresh += 2
    size = 5 + fresh + split
    w = {"x": 3, "y": 4, "fresh": 5, "split": 5 + fresh, "reserve": 3}[kind]

    # v,p,q,x,y are 0,1,2,3,4.
    d = [1, t, -1 - t, 1, 1] + [0] * (fresh + split)
    d[w] -= 2
    free = {(0, 4), (2, 4)}
    if not innerhit:
        free.update(((0, 1), (0, 2)))
    if not xhit:
        free.update(((1, 3), (2, 3)))
    free.update((i, j) for i in range(3) for j in range(5, 5 + fresh))
    free.update((0, j) for j in range(5 + fresh, size))

    assert sum(d) == 0 and len(free) % 2 == 1 and len(free) <= 13
    result = bob_wins(tuple(d), tuple(sorted(free)), True)
    count = bob_wins.cache_info().currsize
    bob_wins.cache_clear()
    return result, count


if __name__ == "__main__":
    for xhit in (False, True):
        for innerhit in (False, True):
            games = count = 0
            failures = []
            kinds = ["x", "y", "fresh", "split"]
            if xhit:
                kinds.append("reserve")
            for kind in kinds:
                for t in range(-2, 2):
                    result, size = check(xhit, innerhit, t, kind)
                    if not result:
                        failures.append((kind, t))
                    games += 1
                    count += size
            expected = []
            if xhit:
                expected = [("x", t) for t in range(-2, 0 if innerhit else 2)]
            assert failures == expected
            print(xhit, innerhit, games, count, failures)
