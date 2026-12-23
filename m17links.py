"""Signed checkpoints for M17. The last three C games on eleven are hypotheses."""

from collections import Counter
from itertools import combinations


def edge(u, v):
    assert u != v
    return tuple(sorted((u, v)))


def K(V):
    return set(combinations(sorted(V), 2))


def play(d, free, f, sign):
    assert sign in (1, -1) and f in free
    free.remove(f)
    for i in f:
        d[i] += sign


def check(d, free, pairs, keep, links=(), *, mixed=(), give=()):
    names = {i: i for i in range(len(d))}
    reps = set()
    for j, p in enumerate(pairs):
        rep = len(d) + j
        reps.add(rep)
        for i in p:
            assert names[i] == i
            names[i] = rep
    S = {v for v in names if names[v] == v}
    assert keep <= K(S) and free & K(S) == keep
    held = keep | set(links) | set(give) | set(mixed)
    assert len(held) == len(keep) + len(links) + len(give) + len(mixed)
    assert held <= free
    types = Counter(tuple(sorted(names[i] for i in f)) for f in free - held)
    assert all(f[1] in reps and k % 2 == 0 for f, k in types.items())
    t = Counter()
    for i in names:
        t[names[i]] += d[i]
    for f in give:
        t.update(names[i] for i in f)
    if mixed:
        g, h = [tuple(names[i] for i in f) for f in mixed]
        for x in S | reps:
            t[x] += abs(g.count(x) - h.count(x))
    if links:
        (X,) = {names[i] for f in links for i in f if names[i] in reps}
        assert t[X] <= -(len(links) == 1)
        assert all(len(set(f) & S) == 1 for f in links)
    assert all(t[x] <= 0 for x in reps)
    return {i: t[i] for i in S}


def sectors(k):
    V = set(range(15))
    a = 0
    N = set(range(1, k + 3))
    P = set(range(k + 3, 2 * k + 3))
    R = V - N - P - {a}
    initial = [2] + [-1] * len(N) + [1] * len(P) + [0] * len(R)
    board = K(V) - {edge(a, i) for i in N | P}
    counts = Counter()
    for f in sorted(board):
        d, free = initial.copy(), board.copy()
        play(d, free, f, 1)
        n = sorted(N, key=lambda i: (i not in f, i))
        p = sorted(P, key=lambda i: (i not in f, i))
        t = min(R - set(f))
        extras, special, holes = {}, {}, set()
        links = ()
        if a in f and k < 2:
            play(d, free, edge(a, t), -1)
            assert d[a] == 2 and sorted(d[1:]) == [-1] * (k + 3) + [0] * (
                len(R) - 2
            ) + [1] * (k + 1)
            assert free == K(V) - {edge(a, i) for i in V - {a} if d[i]}
            counts["next"] += 1
            continue
        if k == 0:
            if len(set(f) & N) == 2:
                blue = edge(a, t)
                pairs = [f, blue]
                tag = "ordinary11"
            elif set(f) & N:
                blue = edge(*n)
                pairs = [(a, n[1]), f]
                tag = "ordinary11"
            else:
                blue = edge(*n)
                pairs = [(a, n[0]), (n[1], t)]
                extras = {"give": [edge(n[1], t)]}
                tag, holes, special = "Q11", {f}, Counter(f)
        elif len(set(f) & N) == 2 or (set(f) & N and set(f) & P):
            nn = len(set(f) & N) == 2
            i, j = (n[1], n[0]) if nn else (n[0], n[1])
            blue = edge(j, p[0])
            pairs = [(i, n[2]), (j, p[0] if k == 2 or nn else a)]
            extras = {"mixed": [edge(i, n[2]), edge(n[2], n[0] if nn else p[0])]}
            if k == 1:
                tag, special = "P11", {a if nn else p[0]: 2}
            else:
                tag = "spoke11"
                holes = {edge(a, p[1]), edge(a, n[3])}
                special = {a: 2, p[1]: 1, n[3]: -1}
        elif set(f) & N:
            if k == 1:
                blue = edge(n[0], n[1])
                pairs = [(a, n[1]), f]
                links = (edge(n[1], p[0]), edge(n[1], n[2]))
                tag, special = "N11", {p[0]: 1, n[2]: -1}
            else:
                blue = edge(*p)
                pairs = [blue, (n[1], n[2])]
                extras = {"give": [edge(n[1], n[2])]}
                (v,) = set(f) - N
                tag, special = "R11", {a: 2, n[3]: -1, v: 1}
                holes = {edge(a, n[0]), edge(a, n[3]), f}
        elif k == 1:
            blue = edge(n[0], p[0])
            pairs = [(a, n[0]), (n[1], n[2])]
            extras = {"give": [edge(n[1], n[2])]}
            tag, holes, special = "Q11", {f}, Counter(f)
        else:
            assert k == 2
            pairs = [(n[0], n[1]), (n[2], n[3])]
            extras = {"give": [edge(*u) for u in pairs]}
            if set(f) <= R:
                blue = edge(*p)
                pairs.append(blue)
                tag, holes, special = "D9", {f}, Counter(f)
                special[a] = 2
            else:
                blue = None
                holes = {edge(a, u) for u in p} | {f}
                special = Counter(i for h in holes for i in h)
                tag = "C11-" + (
                    "star" if a in f else "triangle" if set(f) <= P else "path"
                )
        if blue is not None:
            play(d, free, blue, -1)
        S = V - set().union(*pairs)
        assert len(S) == (9 if tag == "D9" else 11)
        assert holes <= K(S) and set(special) <= S
        ds = check(d, free, pairs, K(S) - holes, links, **extras)
        assert all(ds[i] <= special.get(i, 0) for i in S), (k, f, tag, ds, special)
        counts[tag] += 1
    print(k, sum(counts.values()), dict(counts))


if __name__ == "__main__":
    for k in range(3):
        sectors(k)
