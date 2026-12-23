"""Illustrations of the uniform fourth-root strategy on a clique.

All inequalities below use integers. The argument in allclock.md is
independent of these examples.
"""

from itertools import combinations


def game(n, policy):
    assert n >= 224
    edges = list(combinations(range(n), 2))
    real = set(edges)
    b = [0] * n
    time = 0

    def take(e, sign):
        real.remove(e)
        for i in e:
            b[i] += sign

    def blue(e):
        nonlocal time
        take(e, 1)
        time += 1
        assert sum(b) == 0 and max(b) >= 1
        assert (1000 * max(b)) ** 4 >= time

    def red(inside):
        # Either fill future groups or attack the present one.
        if policy == "hole" and (time == 0 or 59 <= time < 115):
            i = 48 if time == 0 else 50 + 2 * (time - 59)
            e = (i, i + 1)
        elif policy == "matching" and time < 88:
            i = (16 if time < 59 else 48) + 2 * time
            e = (i, i + 1)
        elif policy in ("present", "hole", "matching") and inside:
            e = min(inside)
        else:
            while edges[-1] not in real:
                edges.pop()
            e = edges.pop()
        take(e, -1)
        return e

    used = set()
    r = 16
    while 2 * (len(used) + r) <= n:
        old = sum(max(0, b[i]) for i in used)
        v = sorted(set(range(n)) - used, key=lambda i: (-b[i], i))[:r]
        debt = -sum(b[i] for i in v)
        assert 0 <= 2 * debt <= old
        used.update(v)
        board = set(combinations(sorted(v), 2)) & real
        m = len(board)
        rounds = 59 if r == 16 else m // 2
        if r == 16:
            for _ in range(rounds):
                red(board & real)
                target = {i for i in v if b[i] == -1}
                blue(next(e for e in sorted(board & real) if set(e) != target))
        elif (80 * debt) ** 2 >= r**3:
            for _ in range(rounds):
                red(board & real)
                blue(min(board & real))
        else:
            assert 100 * m >= 48 * r**2
            assert 100 * (2 * rounds - 2) >= 47 * r**2
            d = [0] * n
            j = [0] * n
            degree = r - 1

            def value(t, c):
                return 6 * (degree + c) * t * t - t**4

            def counted(e, sign):
                for i in e:
                    d[i] += sign
                    j[i] += 1

            for k in range(rounds):
                e = red(board & real)
                f = e if e in board else min(board)
                board.remove(f)
                if k:
                    counted(f, -1)
                    assert sum(d) == 0
                    assert sum(value(d[i], j[i]) for i in v) >= 12 * k * degree
                price = {i: value(d[i] + 1, j[i] + 1) - value(d[i], j[i]) for i in v}
                move = max(board, key=lambda e: (price[e[0]] + price[e[1]], e))
                board.remove(move)
                blue(move)
                if k + 1 < rounds:
                    counted(move, 1)
                assert sum(max(0, b[i]) for i in used) >= old - debt
        total = sum(max(0, b[i]) for i in used)
        assert (80 * total) ** 2 >= r**3
        print(
            policy, "size", r, "free", m, "rounds", rounds, "debt", debt, "mass", total
        )
        last = r
        r *= 2

    chosen = {i for i in used if b[i] > 0}
    ordered = sorted(real, key=lambda e: (len(chosen.intersection(e)), e))
    while len(real) >= 2:
        red(set())
        while ordered[-1] not in real:
            ordered.pop()
        blue(ordered.pop())
        assert sum(b[i] for i in chosen) >= total - 2
    assert (160 * (total - 2)) ** 2 >= last**3
    assert time == n * (n - 1) // 4
    print(policy, "checked", time, "times")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    for mode in ("present", "future", "hole", "matching"):
        game(224, mode)
