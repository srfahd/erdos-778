"""Finite membership checks for the two-interruption transfer in even order."""

from functools import lru_cache
from itertools import combinations, product
from collections import Counter


def edge(x, y):
    return min(x, y), max(x, y)


@lru_cache(None)
def images(m, used):
    # A vertex permutation either preserves the used graph or relocates
    # one endpoint on a single edge. Return actual labeled maps.
    degree = Counter(i for a in used for i in a)
    order = sorted(range(m), key=lambda x: -degree[x])
    targets = [(used, ())]
    for a in used:
        for i, j in (a, a[::-1]):
            for k in range(m):
                if k != i and edge(i, k) not in used:
                    targets.append((used - {a} | {edge(i, k)}, (j, k)))

    def search(f, h, demand, defect):
        if len(f) == m:
            yield tuple(f[i] for i in range(m)), defect
            return
        i = order[len(f)]
        for j in range(m):
            if j in f.values() or degree[i] != demand[j]:
                continue
            if all((edge(i, x) in used) == (edge(j, y) in h) for x, y in f.items()):
                yield from search({**f, i: j}, h, demand, defect)

    results = []
    for h, defect in targets:
        demand = Counter(i for a in h for i in a)
        if sorted(demand.values()) == sorted(degree.values()):
            results.extend(search({}, h, demand, defect))
    return results


def certificate(s, history):
    m = len(s)
    used = frozenset(history)
    assert len(used) == len(history) and 0 not in s and sum(s) == 1
    score = list(s)
    for k, a in enumerate(history):
        for v in a:
            score[v] += 1 - 2 * (k % 2)
    for f, defect in images(m, used):
        if defect:
            if all(score[i] + score[j] == (j in defect) for i, j in enumerate(f)):
                return f, defect
        elif all(score[i] + score[j] in (0, 2) for i, j in enumerate(f)):
            return f, ()
    return None


def splits(remaining):
    if not remaining:
        yield ()
        return
    x = remaining[0]
    for i, y in enumerate(remaining[1:], 1):
        for p in splits(remaining[1:i] + remaining[i + 1 :]):
            yield ((x, y),) + p


def orientations(s, pairs):
    for a in product((1, -1), repeat=len(pairs)):
        t = list(s)
        for (x, y), z in zip(pairs, a):
            t[x], t[y] = z, -z
        yield tuple(t)


def answer(s, red):
    free = [i for i in range(len(s)) if s[i] == 0]
    h = ((0, 1), (2, 3), red)
    for blue in combinations(range(len(s)), 2):
        if blue in h:
            continue
        for solo in (free if len(free) % 2 else [None]):
            u = list(s)
            if solo is not None:
                u[solo] = 1
            for p in splits([i for i in free if i != solo]):
                if all(certificate(t, h + (blue,)) for t in orientations(u, p)):
                    return blue, solo, p
    raise AssertionError((s, red))


def verify(m):
    count = Counter()
    for name in ("++--", "--++", "+-+-", "+o-o", "-o+o", "+-oo"):
        for pairs in range((m - 4) // 2 + 1):
            if name == "+-oo" and pairs:
                continue
            tail = ("+-" * pairs + "+") if name != "+-oo" else ""
            s = tuple({"o": 0, "+": 1, "-": -1}[i] for i in (name + tail).ljust(m, "o"))
            for r in combinations(range(m), 2):
                if r not in ((0, 1), (2, 3)):
                    answer(s, r)
                    count[name] += 1
    print(m, count)


if __name__ == "__main__":
    verify(7)
    verify(9)
