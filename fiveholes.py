"""Audit the list of five-hole games on ten. Print the eight direct tests."""

from collections import Counter
from itertools import combinations


def edge(i, j):
    return min(i, j), max(i, j)


def code(s):
    return frozenset((int(a), int(b)) for a, b in zip(s[::2], s[1::2]))


def encode(H):
    return "".join(f"{i}{j}" for i, j in sorted(H))


def degrees(H):
    a = Counter(i for e in H for i in e)
    return tuple(a[i] for i in range(10))


def same(H, K):
    """Match the nonisolated vertices in decreasing order of degree."""
    d, e = degrees(H), degrees(K)
    if sorted(d) != sorted(e):
        return False
    order = sorted((i for i in range(10) if d[i]), key=lambda i: -d[i])

    def match(p):
        if len(p) == len(order):
            assert {edge(p[i], p[j]) for i, j in H} == K
            return True
        i = order[len(p)]
        for j in range(10):
            if (
                d[i] == e[j]
                and j not in p.values()
                and all((edge(i, k) in H) == (edge(j, l) in K) for k, l in p.items())
            ):
                if match(p | {i: j}):
                    return True
        return False

    return match({})


def generate():
    graphs = [frozenset()]
    for size in range(1, 6):
        new = []
        for H in graphs:
            for a in combinations(range(10), 2):
                K = H | {a}
                if (
                    len(K) == size
                    and max(degrees(K)) <= 3
                    and not any(same(K, T) for T in new)
                ):
                    new.append(K)
        graphs = new
    return graphs


def split(H):
    for e in ("12", "15", "24", "25", "26", "27"):
        K = code("010313141645" + e)
        for f, g in combinations(sorted(K), 2):
            if 1 in f and 1 in g and same(H, K - {f, g}):
                return e, encode(K - {f, g}), encode([f, g])


tests = "0112152324 0112153467 0104122435 0103122434 0112153446 0112344657 0112345678 0123456789".split()
extra = tests + ["0104071445", "0105071445", "0102031213"]
assert all(len(code(t)) == 5 and encode(code(t)) == t for t in extra)
H5 = generate()
assert len(H5) == 22
seen = set()
for H in H5:
    found = [t for t in extra if same(H, code(t))]
    match = split(H)
    assert len(found) + bool(match) == 1
    if found:
        assert found[0] not in seen
        seen.add(found[0])
    else:
        print("test, relabeled holes, split:", *match)
assert seen == set(extra)
print("direct tests:", *tests)
