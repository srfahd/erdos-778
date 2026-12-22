"""Check comparisons between full colorings on every graph through order five.

Labels 0, 1, 2 mean absent, red, blue. A possible final extra edge is
either blue in reality, or equal to the omitted edge, or absent for odd N.
"""
from itertools import product, combinations
from collections import Counter

for n in range(2, 6):
    E = list(combinations(range(n), 2))
    stats = Counter()
    for lab in product([0, 1, 2], repeat=len(E)):
        if lab.count(1) - lab.count(2) not in [0, 1] or not lab.count(1):
            continue
        A = [p for p, t in zip(E, lab) if t == 1]
        B = [p for p, t in zip(E, lab) if t == 2]
        red = [sum(i in t for t in A) for i in range(n)]
        blue = [sum(i in t for t in B) for i in range(n)]
        R = max(red)
        U = max(blue)
        if R <= U:
            continue
        d = [x + y for x, y in zip(red, blue)]
        hi = max(d)
        top = {i for i in range(n) if d[i] == hi}
        for e in A:
            for h in ([()] if len(A) != len(B) else B + [e]):
                r = [red[v] - (v in e) + (v in h) for v in range(n)]
                b = [d[v] - r[v] for v in range(n)]
                if max(r) >= max(b):
                    continue
                stats["reversals"] += 1
                X = {v for v in range(n) if red[v] == R}
                Y = {v for v in range(n) if b[v] == R}
                assert R == U + 1 == max(r) + 1 == max(b)
                assert X and Y and X | Y <= set(e) - set(h)
                assert X & Y == {v for v in range(n) if d[v] == 2 * R - 1}
                if hi % 2 and top <= set(e):
                    stats["exceptional"] += 1
                else:
                    assert (
                        len(X) == len(Y) == 1
                        and X.isdisjoint(Y)
                        and not set(e) & set(h)
                    )
                    assert all(blue[v] == U for v in Y)
                    assert min(d[v] for v in e) >= R >= (hi + 1) // 2 + 1
                    assert all(d[v] <= 2 * R - 3 for v in h)
                    stats["covered"] += 1
    print(n, stats)
