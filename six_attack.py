"""Local check of the four-attack lemma. Graph moves start with Bob."""
from functools import lru_cache
from itertools import combinations


@lru_cache(None)
def force(edges, scores, depth, extra):
    if min(scores) <= -2:
        return True
    if not depth:
        return False
    for u, v in sorted(edges, key=lambda e: scores[e[0]] + scores[e[1]]):
        after = list(scores)
        after[u] -= 1
        after[v] -= 1
        rest = edges - {(u, v)}
        replies = rest
        if extra:
            # Give Alice the additional ability to touch one vertex or
            # pass, even if the actual board has no such move.
            replies = rest | {(i,) for i in range(len(scores))} | {()}
        for edge in sorted(replies, key=lambda e: sum(after[i] for i in e)):
            new = after[:]
            for i in edge:
                new[i] += 1
            if not force(rest - {edge}, tuple(new), depth - 1, extra):
                break
        else:
            return True
    return False


if __name__ == "__main__":
    graph = frozenset(combinations(range(6), 2))
    if force(graph, (0,) * 6, 3, False):
        raise SystemExit("unexpected three-attack strategy")
    if not force(graph, (0,) * 6, 4, True):
        raise SystemExit("four-attack check failed")
    print("Three attacks insufficient on K6, four suffice even with extra replies.")
