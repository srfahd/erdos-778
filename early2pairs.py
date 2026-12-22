"""Independent short proof for the residual boards of early2.

Search for a pairing and one blue opening. Verify by checking every
orientation of every other pair, recording only the successful plans.
"""
from itertools import product

if not __debug__:
    raise RuntimeError("Enable assertions")


def partitions(free):
    if not free:
        yield ()
        return
    a = min(free)
    for b in sorted(free - {a}):
        for rest in partitions(free - {a, b}):
            yield ((a, b),) + rest


def result(scores, pair, rest):
    for red in product(*rest):
        d = list(scores)
        for e, f in (pair,) + rest:
            for a in (e, f):
                sign = 1 if a == pair[1] or a in red else -1
                d[a[0]] += sign
                d[a[1]] += sign
        if max(d) + min(d) > 0:
            return False
    return True


def find(scores, free):
    for x in sorted(free):
        for y in sorted(free - {x}):
            for rest in partitions(free - {x, y}):
                if result(scores, (x, y), rest):
                    return (x, y), rest
    raise AssertionError(scores)


for t in (1, 2):
    games = plans = 0
    for triple in product(range(-t, t + 1, 2), repeat=3):
        q = list(triple)
        while sum(q):
            q.append(t if sum(q) < 0 else -t)
        if t == 2 and len(q) % 2 == 0:
            q.append(0)
        q[1] += 1
        q[2] -= 1
        rows = len(q)
        free = {(i, j) for i in range(3, rows)
                for j in (rows, rows + 1)} | {(1, rows + 1), (2, rows + 1)}
        for centers in ([2, 0], [0, 2]):
            pair, rest = find(q + centers, free)
            assert len(free) == 2 * (1 + len(rest))
            assert {e for p in (pair,) + rest for e in p} == free
            assert result(q + centers, pair, rest)
            games += 1
            plans += 2 ** len(rest)
    print(t, games, plans)
