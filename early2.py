"""Small residual games with two partial rows. Enumerate every play."""

from itertools import product

if not __debug__:
    raise RuntimeError("Enable assertions")


def bob(scores, edges):
    if not edges:
        return min(scores) + max(scores) <= 0
    blue = len(edges) % 2 == 0
    outcomes = []
    for edge in edges:
        child = list(scores)
        for i in edge:
            child[i] += -1 if blue else 1
        outcomes.append(bob(child, edges - {edge}))
    return any(outcomes) if blue else all(outcomes)


for t in (1, 2):
    cases = 0
    for a, b, c in product(range(-t, t + 1, 2), repeat=3):
        d = (a + b + c) // t
        full = [-t] * max(d, 0) + [t] * max(-d, 0)
        if t == 2 and len(full) % 2:
            full.append(0)
        # 0,1 are X,Y. 2,3,4 are i,j,k. Both pending spokes meet Y.
        for x in (0, 2):
            s = [x, 2 - x, a, b + 1, c - 1] + full
            assert sum(s) == 2
            edges = {(1, 3), (1, 4)} | set(product((0, 1), range(5, len(s))))
            assert bob(s, edges)
            cases += 1
    print(t, cases, "verified")
