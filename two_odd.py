"""Finite membership checks for the two-interruption transfer in odd order."""

from functools import lru_cache
from itertools import combinations
from collections import Counter
from two_even import edge, splits, orientations


@lru_cache(None)
def automorphisms(graph):
    degree = Counter(i for a in graph for i in a)
    order = sorted(degree, key=lambda x: -degree[x])

    def search(f):
        if len(f) == len(order):
            yield tuple(f.items())
            return
        i = order[len(f)]
        for j in order:
            if j in f.values() or degree[i] != degree[j]:
                continue
            if all(
                (edge(i, x) in graph) == (edge(j, y) in graph) for x, y in f.items()
            ):
                yield from search({**f, i: j})

    return tuple(search({}))


def certificate(s, history):
    used = frozenset(history)
    assert len(used) == len(history) and 0 not in s
    score = list(s)
    for k, a in enumerate(history):
        for v in a:
            score[v] += 1 if k in (0, 2) else -1
    assert sum(score) == 0
    # Off the occupied graph all scores are unit signs. Once the active
    # scores are paired by opposites, the other signs must balance.
    return any(all(score[i] + score[j] == 0 for i, j in f) for f in automorphisms(used))


def answer(s, red):
    free = [i for i in range(len(s)) if s[i] == 0]
    h = ((0, 1), (2, 3), red)
    choices = [p for p in combinations(range(len(s)), 2) if p not in h]
    for nblue in (1, 2):
        for moves in combinations(choices, nblue):
            for solo in combinations(free, 2 * (nblue - 1)):
                u = list(s)
                for i in solo:
                    u[i] = 1
                for p in splits([i for i in free if i not in solo]):
                    if all(certificate(t, h + moves) for t in orientations(u, p)):
                        return moves, solo, p
    raise AssertionError((s, red))


def verify(m):
    count = Counter()
    types = Counter()
    for name in ("++--", "--++", "+-+-", "+o-o", "-o+o", "oo+-", "+-oo"):
        for pairs in range((m - 4) // 2 + 1):
            s = tuple(
                {"o": 0, "+": 1, "-": -1}[i]
                for i in (name + "+-" * pairs).ljust(m, "o")
            )
            if not s.count(0):
                continue
            for r in combinations(range(m), 2):
                if r not in ((0, 1), (2, 3)):
                    b, solo, p = answer(s, r)
                    count[name] += 1
                    types[len(b)] += 1
    print(m, count, types, flush=True)


if __name__ == "__main__":
    verify(8)
    verify(10)
