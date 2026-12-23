"""Direct checks of the pending orbits for two centers, three interruptions."""

from itertools import combinations, permutations, product
from functools import lru_cache
from collections import Counter


def edge(i, j):
    return min(i, j), max(i, j)


def check(m):
    def p(i):
        return i if i == m - 1 and m % 2 else i ^ 1

    def img(f):
        return edge(*(p(i) for i in f))

    edges = set(combinations(range(m), 2))
    fixed = {e for e in edges if e == img(e)}

    @lru_cache(None)
    def compare(F, G):
        # F contains only uncanceled fixed edges. G are unmatched blues.
        d = Counter()
        for f in F:
            d.update(f + f)
        for g in G:
            d.subtract(g + img(g))
        if not G:
            return not any(d.values())
        # Prescribe a red opening in the first of the linked plays.
        for r in permutations(G):
            for b in permutations(G):
                delta = [
                    [int(i in img(e)) - int(i in f) for i in range(m)]
                    for e, f in zip(r, b)
                ]
                if all(
                    sum(
                        sorted(
                            d[i] + sum(a * x[i] for a, x in zip(signs, delta))
                            for i in range(m)
                        )[-2:]
                    )
                    <= 2
                    for signs in [(1,) + s for s in product((1, -1), repeat=len(G) - 1)]
                ):
                    return True
        return False

    count = Counter()

    def visit(R, B, F, G):
        free = edges - R - B
        assert not R & B and len(R) == len(B) and len(free) >= 2
        assert set(F) <= R & fixed and set(G) <= B
        assert all(img(g) in free for g in G)
        # All other occupied orbits either split or cancel in the paired sum.
        excess = Counter()
        for f in R - set(F):
            excess.update(f + img(f))
        for g in B - set(G):
            excess.subtract(g + img(g))
        assert not any(excess.values())
        assert {img(g) for g in G} == {f for f in free if img(f) not in free}
        assert compare(F, G)
        count[len(R), len(F)] += 1
        if len(R) == 3:
            return
        for f in free:
            T = F
            H = G
            if f in fixed:
                T += (f,)
            elif img(f) in G:
                H = tuple(g for g in G if g != img(f))
            else:
                b = img(f)
                assert b in free - {f}
                visit(R | {f}, B | {b}, F, G)
                continue
            # Find a whole blue orbit completing two fixed edges if possible.
            if len(T) == 2 and any(set(g) <= set(T[0] + T[1]) for g in H):
                (g,) = H
                b = img(g)
                T = H = ()
            else:
                if len(T) == 1:
                    a = T[0][0]
                    b = min(
                        e
                        for e in free - {f}
                        if a in e and all(i != p(i) for i in e) and img(e) in free - {f}
                    )
                elif len(T) == 2:
                    (g,) = H
                    (a,) = set(T[0]) - set(g)
                    b = min(
                        edge(a, i)
                        for i in T[1]
                        if edge(a, i) in free and img(edge(a, i)) in free
                    )
                else:
                    g, h = H
                    (a,) = set(T[1]) - set(h)
                    b = edge(a, min(set(T[2]) - set(g)))
                H += (b,)
            assert b in free - {f}
            visit(R | {f}, B | {b}, T, H)

    visit(frozenset(), frozenset(), (), ())
    print(m, sum(count.values()), count[3, 3], flush=True)


for m in range(6, 11):
    check(m)
