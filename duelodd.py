"""Final-turn tests in the odd single-center comparison, with no imported solver."""

from itertools import combinations, product
from collections import Counter

V = tuple(range(8))
E = set(combinations(V, 2))
A = (0, 1)
links = [frozenset(product(A, (i, i + 1))) for i in range(2, 8, 2)]
L = set().union(*links)


def F(v):
    return min(v) + max(v)


def move(d, e, s):
    return tuple(x + s * (i in e) for i, x in enumerate(d))


def test():
    # Up to three nonmarked pairs can be touched by two edges when one meets A.
    # When neither touches A, an exchange is independent of the labels and
    # only incidence matters.
    cases = Counter()
    for maximum in A:
        for orientations in product(range(2), repeat=len(links)):
            red = {
                (a, v)
                for B, sign in zip(links, orientations)
                for a, v in B
                if a ^ (v % 2) == sign
            }
            assert all(len(red & B) == 2 for B in links)
            d = tuple(2 * (i == maximum) for i in V)
            # Original last three moves are blue b, red e, blue xt.
            for b in E - red - {A}:
                for e in E - (L - red) - {A, b}:
                    alternative = move(d, e, -2)
                    assert F(alternative) <= 0  # Red chooses xt.
                    if b in L:
                        other = next(B for B in links if b in B)
                        assert any(
                            (i ^ (v % 2)) != (b[0] ^ (b[1] % 2))
                            for i, v in (red & other) - {e}
                        )
                        cases["blocked"] += 1
                        continue
                    if e in L:
                        cases["last red link"] += 1
                    else:
                        assert F(move(alternative, b, 2)) <= 0
                        cases["exchange"] += 1
    for e, f in combinations(E, 2):
        exchanged = move(move((0,) * len(V), e, -2), f, 2)
        assert (min(exchanged), max(exchanged)) == (-2, 2)
        cases["zero exchange"] += 1
    print(cases)


if __name__ == "__main__":
    test()
