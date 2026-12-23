"""Case II of the three-vertex transfer, before the last ordinary spoke."""

from lightcore import bob_wins


def check(fresh, positive, negative, internal, t, lone=False):
    # v,p,q are 0,1,2. A positive or negative row is open only at p,q.
    d = [2, t, -2 - t] + [0] * fresh + [1] * positive + [-1] * negative
    # Cover all discarded rows by scoring an extra 1. Its presence does not
    # lower the true minimum if the final test succeeds.
    free = {(0, 1), (0, 2)} if internal else set()
    for i in range(3, len(d)):
        free.update((j, i) for j in range(0 if i < 3 + fresh else 1, 3))
    if lone:
        free.add((0, len(d)))
        d.append(0)
    assert (t + fresh + positive + negative + internal) % 2 == 1
    assert bob_wins(tuple(d + [1]), tuple(sorted(free)), True), d
    n = bob_wins.cache_info().currsize
    bob_wins.cache_clear()
    return n


if __name__ == "__main__":
    groups = [(3, a, 0) for a in range(3)] + [(1, a, 1) for a in range(4)] + [(1, 0, 2)]
    for f, a, b in groups:
        games = [
            check(f, a, b, j, t)
            for j in range(2)
            for t in range(-10, 9)
            if (t + f + a + b + j) % 2
        ]
        print(f, a, b, len(games), sum(games))
