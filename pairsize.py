"""Check the ten-move base and the finite permutations in pairsize.md."""

from functools import lru_cache
from itertools import product


def base():
    seeds = (
        31,
        47,
        55,
        61,
        109,
        110,
        115,
        171,
        181,
        182,
        186,
        188,
        229,
        230,
        233,
        234,
        241,
        242,
        248,
        355,
        358,
        362,
        369,
        376,
        482,
        496,
        992,
    )
    full = (1 << 10) - 1
    family = set()
    for x in seeds:
        assert 0 < x <= full and x.bit_count() == 5
        for offset in range(5):
            family.add(
                sum(
                    1 << (5 * (i // 5) + (i + offset) % 5)
                    for i in range(10)
                    if x >> i & 1
                )
            )
    assert {x for x in family if full ^ x in family} == {31, 992}

    @lru_cache(None)
    def win(red, blue):
        free = full ^ (red | blue)
        if not free:
            return red in family
        for i in range(10):
            x = 1 << i
            if free & x:
                if not any(
                    win(red | (1 << j), blue | x)
                    for j in range(10)
                    if (free ^ x) >> j & 1
                ):
                    return False
        return True

    assert win(0, 0)
    print("base", len(family), "complementary", 2)


choices = {
    5: ("20413", "43021"),
    6: ("204135 205143", "320514 543021"),
    7: ("2041635", "4562301"),
    8: ("20416357 20417365", "56023174 67125034"),
}


def compose(p, q):
    return tuple(p[j] for j in q)


def inverse(p):
    return tuple(p.index(i) for i in range(len(p)))


def cycle(p):
    result = {0}
    i = p[0]
    while i:
        assert i not in result
        result.add(i)
        i = p[i]
    return result


def transfers(n, strings):
    identity = tuple(range(n))
    shift = identity[1:] + (0,)
    left, right = [[tuple(map(int, s)) for s in group.split()] for group in strings]
    for p in left + right:
        assert sorted(p) == list(identity)
    for p, q in product([identity] + left, [shift] + right):
        assert len(cycle(compose(inverse(p), q))) == n

    # Store each opening with its half, matching and exposed a-index.
    moves = [("A", False, identity, 0), ("B", False, shift, n - 1)]
    for i in identity:
        p = next(p for p in left if i in cycle(p))
        q = next(q for q in right if i in cycle(compose(q, inverse(shift))))
        moves.append(("A", True, p, i))
        moves.append(("B", True, q, q.index(i)))

    same = opposite = 0
    for (s, inner, p, i), (t, other, q, j) in product(moves, repeat=2):
        if s == t and inner and other:
            continue  # Both plays would have the very same outside Red reply.
        # Each retained edge connects an a label to a b label.
        adj = [set() for _ in range(2 * n)]
        for perm, omit in [(p, i), (q, j)]:
            for v, w in enumerate(perm):
                if v != omit:
                    adj[v].add(n + w)
                    adj[n + w].add(v)

        def component(v):
            seen, todo = {v}, [v]
            while todo:
                for w in adj[todo.pop()] - seen:
                    todo.append(w)
                    seen.add(w)
            return seen

        first = component(i)
        second = component(n + p[i])
        assert j in first and n + q[j] in second and not first & second
        if s == t:
            same += 1
        else:
            assert len(first | second) == 2 * n
            opposite += 1
    print(n, "same", same, "opposite", opposite)


if __name__ == "__main__":
    base()
    for size, data in choices.items():
        transfers(size, data)
