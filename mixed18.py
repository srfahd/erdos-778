"""Count legal first moves and compare reduced graphs. No game solver."""

from collections import Counter
from itertools import combinations, permutations
from functools import lru_cache


def edge(u, v):
    return tuple(sorted((u, v)))


V = set(range(12))
T = {0, 1, 3}
triangle = set(combinations(sorted(T), 2))
F = set(combinations(sorted(V), 2))
special = {(0, 12), (1, 12), (3, 12)}


def holes(kind):
    return triangle | {(4, 5), (1, 4) if kind == "A" else (1, 6)}


@lru_cache(None)
def form(edges, mark=None):
    # The triangle maps to itself in this comparison. All other
    # supported vertices can be permuted. Isolated vertices extend the map.
    rest = sorted({u for e in edges for u in e} - T)
    return min(
        tuple(sorted(edge(f[u], f[v]) for u, v in edges))
        for p in permutations(sorted(T))
        for q in permutations(range(4, len(rest) + 4))
        for f in [dict(zip(sorted(T) + rest, p + q))]
        if mark is None or f[mark] == 1
    )


base = triangle | {(1, 4), (1, 6), (4, 5)}
good = {form(frozenset(base | {divmod(j, 10)}), 1): j for j in (12, 15, 24, 25, 26, 27)}
assert len(good) == 6


def single_split(missing):
    # Split the two links on T other than x, and split the link at x with xw.
    for x in sorted(T):
        for w in sorted(V - T):
            if edge(x, w) in missing:
                continue
            k = form(frozenset(missing | {edge(x, w)}), x)
            if k in good:
                return good[k]


def uniform(missing, unused=frozenset()):
    # Uniform three on ten with five holes. Reserve two edges at x.
    for x in sorted(T):
        for u, w in combinations(sorted(V - T - unused), 2):
            new = {edge(x, u), edge(x, w)}
            if new & missing:
                continue
            k = form(frozenset(missing | new), x)
            if k in good:
                return good[k]


def identify(kind, red):
    m = holes(kind)
    if red in special:
        code = uniform(m)
        assert code
        return "link", code
    m = m | {red}
    outside = V - {u for e in m for u in e}
    assert len(outside) >= 3
    code = single_split(m)
    if code:
        return "split", code
    for x in sorted(T):
        for u in sorted(V - T):
            if edge(x, u) in m and sum(u in e for e in m) == 1:
                code = uniform(m - {edge(x, u)}, {u})
                if code:
                    return "leaf", code
    return "remaining", hard[form(frozenset(m))]


hard = {
    form(frozenset(holes(tag[0]) | {(0, int(tag[-1]))})): tag
    for tag in ("A04", "A05", "B06")
}
assert len(hard) == 3


def check_prefix(kind):
    pre = "0102131403231545461617571812" + ("89" if kind == "A" else "9A") + "2B"
    played = [edge(int(pre[i], 16), int(pre[i + 1], 16)) for i in range(0, len(pre), 2)]
    assert len(set(played)) == len(played) == 16
    assert (4, 7) not in played
    core = (
        [0, 1, 12, 3]
        + ([8, 9, 10] if kind == "A" else [9, 10, 8])
        + list(range(13, 18))
    )
    index = {v: i for i, v in enumerate(core)}
    index.update({2: 12, 11: 12, 4: 13, 6: 13, 5: 14, 7: 14})

    def image(e):
        return edge(*(index[v] for v in e))

    d = Counter()
    for i, e in enumerate(played + [(4, 7)]):
        for v in image(e):
            d[v] += (-1) ** i
    assert (d[12], d[13], d[14]) == (-5, 0, 0)
    assert all(d[i] == sum(i in e for e in holes(kind)) - (i in T) for i in V)
    free = set(combinations(range(18), 2)) - set(played) - {(4, 7)}
    remaining = Counter(map(image, free))
    assert {e for e in remaining if e[1] < 12} == F - holes(kind)
    assert {e for e in remaining if e[1] >= 12 and remaining[e] % 2} == special
    assert sum(c // 2 for c in remaining.values()) == 36


for kind in ("A", "B"):
    check_prefix(kind)
    red = sorted((F - holes(kind)) | special)
    assert len(red) == 64
    z = Counter(identify(kind, e) for e in red)
    print(kind, z)
    print([e for e in red if identify(kind, e)[0] == "remaining"])
