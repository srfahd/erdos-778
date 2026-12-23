"""Check the continuation after 46/12 67/24 on nineteen."""

from collections import Counter
from functools import lru_cache
from itertools import combinations
from three15 import fit

V = set(range(19))
A = V - {2, 4}
T = {0, 3, 5}
H = {(0, 1), (0, 3), (1, 3), (1, 5), (6, 7)}
L = {(0, 4), (3, 4), (2, 5), (2, 6)}


def e(i, j):
    return min(i, j), max(i, j)


def clique(v):
    return set(combinations(sorted(v), 2))


def deg(h):
    return Counter(i for a in h for i in a)


def prefix():
    scores = Counter()
    occupied = set()
    for i, edge in enumerate("01 02 13 14 03 23 15 45 46 12 67 24".split()):
        a = tuple(map(int, edge))
        assert a not in occupied
        occupied.add(a)
        for t in a:
            scores[t] += (-1) ** i
    assert [scores[t] for t in range(8)] == [1, 1, -4, 1, -2, 0, 2, 1]
    assert H == occupied & clique(A)
    assert (2, 4) in occupied
    odd = set()
    for t in A:
        links = {e(t, i) for i in [2, 4]} - occupied
        if len(links) == 1:
            odd.update(links)
    assert odd == L
    assert all(
        scores[t] + int(t in T) - int(t == 6) == deg(H)[t] - 2 * int(t == 1) for t in A
    )
    # After 26/25 remove 15, reserving 06,36,68 at 6.
    occupied |= {(2, 6), (2, 5)}
    scores[6] += 1
    scores[5] -= 1
    assert scores[1] + scores[5] == 0 and scores[6] == 3
    B = A - {1, 5}
    odd = set()
    for t in B:
        moves = {e(t, i) for i in [1, 5]} - occupied
        if len(moves) == 1:
            odd.update(moves)
    assert odd == {(0, 5), (3, 5)}
    assert occupied & clique(B) == {(0, 3), (6, 7)}
    assert len(B - {0, 3, 6, 7, 8}) == 10
    assert all(scores[t] == int(t in (0, 3, 7)) for t in B - {6})


@lru_cache(None)
def reply(edges, need):
    if not need:
        return True
    if not edges:
        return False
    return all(
        any(reply(edges - {a, b}, need - set(b)) for b in edges - {a}) for a in edges
    )


def small():
    # 4 and 5 record sums on the two pairs. 8 has no required incidence.
    E = frozenset({(0, 4), (3, 4), (0, 5), (3, 5), (0, 6), (3, 6), (6, 8)})
    need = frozenset({0, 3, 4, 5, 6})
    assert reply(E - {(0, 4)}, need - {0, 4})
    for a in E:
        i = 3 if 3 in a else 0
        b = e(3 - i, 5 if 5 in a else 4)
        assert b in E - {a}
        assert reply((E - {a, b}) | {(i, 8)}, need - set(b))
    print("Exterior tests", 1 + len(E), reply.cache_info().misses)


# Centers ordered as 1, i, fresh. Rows with an extra edge are separate.
tests = (
    ((1, 1, 0), (3, 5, 6), (5, 6, 6, 6) + (7,) * 8, ()),
    ((1, 2, 0), (3, 5, 6), (5, 6, 6) + (7,) * 7, (4, 7)),
    ((1, 2, 0), (3, 5, 6), (5, 5, 6, 6) + (7,) * 6, (6, 7)),
    ((1, 3, 0), (5, 6), (6, 7) + (7,) * 8, (4, 5)),
    ((1, 2, 0), (5, 6), (5, 6, 6) + (7,) * 9, ()),
)


def clean(h):
    return sorted(deg(h).values()) not in ([1, 2, 2, 3], [2, 2, 2, 2])


def classify(h):
    assert len(h) == 8 and H <= h
    d = deg(h)
    assert max(d.values()) <= 5
    if max(d.values()) >= 4:
        for i, k in sorted(d.items()):
            if k != max(d.values()):
                continue
            R = {a for a in h if i not in a}
            if k == 5:
                assert i in T | {1}
                if i == 1:
                    return "five at 1"
                assert max(deg(R).values()) <= 2 and len(deg(R)) >= 5
                return "five at link"
            if max(deg(R).values()) > 3:
                continue
            if clean(R):
                return "four"
            if any(e(i, j) not in h for j in deg(R)):
                return "four with links"
        raise AssertionError(h)
    assert d[1] == 3
    # Label the fifteen after the first withdrawal by omitting 17 and 18.
    S = A - {17, 18}
    assert set(d) <= S
    z = max(S - set(d))
    for i in sorted(set(d) - {1}):
        C = [1, i, z]
        W = S - set(C)
        I = tuple(
            (1 << x) + (1 << y)
            for x, y in combinations(range(3), 2)
            if e(C[x], C[y]) not in h
        )
        masks = {w: sum(1 << j for j in range(3) if e(w, C[j]) not in h) for w in W}
        R = h & clique(W)
        if len(R) not in (3, 4):
            continue
        for extra in [()] if len(R) == 4 else sorted(clique(W) - R):
            p = (
                (1, d[i], 0),
                I,
                tuple(sorted(masks[w] for w in W - set(extra))),
                tuple(sorted(masks[w] for w in extra)),
            )
            if p not in tests:
                continue
            holes = R | ({extra} if extra else set())
            assert len(holes) == 4 and max(deg(holes).values()) <= 3
            if clean(holes):
                return "test " + str(tests.index(p) + 1)
            if (
                T <= set(deg(holes))
                and i not in T
                and not extra
                and tests.index(p) == 0
            ):
                return "test 1 with links"
    raise AssertionError(h)


def next_edges(h):
    fresh = sorted(A - set(deg(h)))[:2]
    return sorted(clique(set(deg(h)) | set(fresh)) - h)


if __name__ == "__main__":
    prefix()
    small()
    print("Choices", len(clique(A) - H) + len(L))
    counts = Counter()
    for f in next_edges(H):
        if 1 in f:
            assert f[1] not in T
            continue
        for g in next_edges(H | {f}):
            for u in next_edges(H | {f, g}):
                counts[classify(H | {f, g, u})] += 1
    print(counts, sum(counts.values()), flush=True)
    for k, (c, inside, r, l) in enumerate(tests):
        assert fit(c, inside, r, 0, False, l)
        print(k + 1, fit.cache_info().misses, flush=True)
        fit.cache_clear()
