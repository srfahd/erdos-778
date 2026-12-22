"""Finite illustrations of the signed symmetry and exchange arguments."""

from itertools import combinations as C


def ext(m, j, red):
    A = set(range(j))
    B = set(range(j, 2 * j))
    U = set(range(2 * j, m))
    X = set(red)
    if len(U) == 1:
        A |= U
        U = set()
    f = X & U
    if len(f) == 2:
        blue = {min(A), min(B)}
        pair = f
    elif len(f) == 1:
        fresh = min(U - X)
        fixed = min(X - f)
        blue = {fresh, min(A if fixed in B else B)}
        pair = f | {fresh}
    elif X <= A:
        blue = set(sorted(B)[:2])
        pair = set()
    elif X <= B:
        blue = set(sorted(A)[:2])
        pair = set()
    elif A - X and B - X:
        blue = {min(A - X), min(B - X)}
        pair = set()
    else:
        blue = set(sorted(U)[:2])
        pair = blue
    assert len(blue) == 2 and not blue & X and len(pair) in [0, 2]
    for i in pair or {None}:
        a = A | ({i} if i != None else set())
        b = B | (pair - {i})
        left = U - pair
        s = list(sorted(left))
        a.update(s[::2])
        b.update(s[1::2])
        assert a | b == set(range(m)) and not a & b
        assert len(a) - len(b) == m % 2
        assert len(a & X) == len(b & blue) and len(b & X) == len(a & blue)
        assert len(a - X - blue) - len(b - X - blue) == m % 2
    return blue, pair


def classes():
    total = 0
    for n in range(6, 61):
        m = n - 1
        c = 0
        for j in range(1, (m - 1) // 2 + 1):
            for red in C(range(m), 2):
                ext(m, j, red)
                c += 1
        total += c
    print("Interruption choices", total)


def allorders(m, j, red):
    blue, pair = ext(m, j, red)
    red = frozenset(red)
    blue = frozenset(blue)

    def step(A, B, left, split):
        if not left:
            Aminus = A - red - blue
            Bminus = B - red - blue
            perm = {}
            for X, Y in [(A & red, B & blue), (B & red, A & blue), (Aminus, Bminus)]:
                for x, y in zip(X, Y):
                    perm[x] = y
                    perm[y] = x
            untied = set(range(m)) - set(perm)
            assert len(untied) == m % 2 and untied <= Aminus
            for x in untied:
                perm[x] = x
            score = [
                (1 if i in A else -1)
                + int(i in red)
                - int(i in blue)
                - int(i in untied)
                for i in range(m)
            ]
            assert set(perm) == set(range(m)) == set(perm.values())
            assert {perm[i] for i in red} == blue and {perm[i] for i in blue} == red
            assert all(score[perm[i]] == -s for i, s in enumerate(score))
            assert len(A) - len(B) == m % 2
            return 1
        moves = 0
        for a in left:
            remaining = left - {a}
            if not remaining:
                assert m % 2 == 1 and not split
                moves += step(A | {a}, B, remaining, split)
                continue
            if a in split:
                choices = split - {a}
                assert len(choices) == 1
            else:
                choices = (remaining - split) or split
            for b in choices:
                assert b in remaining
                moves += step(
                    A | {a}, B | {b}, remaining - {b}, set() if b in split else split
                )
        return moves

    return step(set(range(j)), set(range(j, 2 * j)), set(range(2 * j, m)), pair)


def exchange(m, k):
    total = 0
    for edges in C(list(C(range(m), 2)), k):
        for red in edges:
            initial = [
                sum((-1 if e == red else 1) for e in edges if v in e) for v in range(m)
            ]
            for a in edges:
                if a == red:
                    continue
                fin = [
                    d + sum((1 if e == a else -1) for e in edges if v in e)
                    for v, d in enumerate(initial)
                ]
                assert min(fin) == -2 and max(fin) == 2
                total += 1
    return total


def verify(E, actual, sim, turn):
    assert set(sim) <= set(actual)
    assert all(v == actual[k] for k, v in sim.items())
    A = E - actual.keys()
    S = (E - {-1}) - sim.keys()
    if not A:
        assert len(S) <= 1
        assert all(actual[x] == "B" for x in S)
        return 1
    count = 0
    if turn == "B":
        if not S:
            assert A == {-1}
            return 1
        for edge in S:
            legal = {edge} if edge in A else A
            for x in legal:
                count += verify(E, actual | {x: "B"}, sim | {edge: "B"}, "A")
    else:
        for x in A:
            if x == -1:
                if len(A) == 1:
                    assert not S
                    count += 1
                for extra in A - {x}:
                    count += verify(E, actual | {x: "A", extra: "B"}, sim, "A")
            else:
                assert x in S
                count += verify(E, actual | {x: "A"}, sim | {x: "A"}, "B")
    return count


if __name__ == "__main__":
    classes()
    print(
        "Spoke continuations",
        sum(
            allorders(n - 1, j, e)
            for n in range(6, 12)
            for j in range(1, (n - 2) // 2 + 1)
            for e in C(range(n - 1), 2)
        ),
    )
    for k in (2, 3):
        print(
            "Exchanges with", k, "edges", sum(exchange(n - 1, k) for n in range(6, 12))
        )
    print(
        "Concession simulations",
        sum(verify(frozenset(range(-1, m)), {}, {}, "B") for m in range(1, 9)),
    )
