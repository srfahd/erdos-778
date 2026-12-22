"""Two six-edge games for one early spoke. No pruning or memoization."""
from itertools import product

if not __debug__:
    raise RuntimeError("Enable assertions")


def bob(scores, edges):
    if not edges:
        return max(scores) + min(scores) <= 0
    blue = len(edges) % 2 == 1
    outcomes = []
    for edge in edges:
        child = list(scores)
        for i in edge:
            child[i] += -1 if blue else 1
        outcomes.append(bob(child, edges - {edge}))
    return any(outcomes) if blue else all(outcomes)


if __name__ == "__main__":
    for t in (1, 3):
        scores = [2, 0, -t, t, -1, t]
        # 0,1 are centers. 2,3,4 are leaves. 5 is the immovable bound.
        assert bob(scores, set(product(range(2), range(2, 5))))
        print("Bob wins for t =", t)
