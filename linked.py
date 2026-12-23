"""Classify two boards differing by a single matching-color move."""
from collections import Counter
from functools import lru_cache
from itertools import combinations
from oppose6 import check, prevent, expand, gen, linked, summarize

N = 24
tested = Counter()


@lru_cache(None)
def solve(d, E, strict):
    """Bob second wants strict, Alice second wants to prevent heavy."""
    m = len(E)
    assert m % 2 == 0 and m <= 14
    assert len(set(E)) == m and sum(d) == -2
    tested[m] += 1
    full = (1 << m) - 1
    incident = [0] * N
    for i, (x, y) in enumerate(E):
        assert 0 <= x < y < N
        incident[x] |= 1 << i
        incident[y] |= 1 << i
    base = [(s - a.bit_count(), a) for s, a in zip(d, incident) if s or a]
    assert all(t % 2 == 0 for t, _ in base)

    @lru_cache(None)
    def visit(red, blue):
        free = full ^ red ^ blue
        if not free:
            v = [t + 2 * (red & a).bit_count() for t, a in base]
            lo, hi = min(v), max(v)
            return lo + hi <= -2 if strict else (lo + hi >= 0 or lo >= -2)
        second = free.bit_count() % 2 != 0
        while free:
            e = free & -free
            free ^= e
            if (visit(red, blue | e) if second == strict else visit(red | e, blue)) == second:
                return second
        return not second

    ans = visit(0, 0)
    visit.cache_clear()
    return ans


def touch(d, e, delta):
    return tuple(s + delta * (v in e) for v, s in enumerate(d))


def test(d, E, strict):
    # Split pairs of interchangeable columns, never going below ten moves.
    leaves = [v for a, v in E if a == 0 and v >= 2 and (1, v) in E
              and d[v] == 0 and sum(v in e for e in E) == 2]
    pairs = max(0, min(len(leaves) // 2, (len(E) - 10) // 4))
    omit = set(sorted(leaves)[:2 * pairs])
    return solve(d, tuple(sorted(e for e in E if e[1] not in omit)), strict)


def forms(k, special):
    if special:
        return [(-2, -2)] if k % 2 == 0 else [(-3, -1)]
    return [(-2, 0)] if k % 2 == 0 else [(-1, -1), (-3, 1)]


def accepts(k, d, E, centers):
    """0 for ordinary, 1 for the graph with the central edge. None on failure."""
    a, b = centers
    S = set(E)
    central = (a, b) in S
    if tuple(sorted((d[a], d[b]))) not in forms(k, central):
        return None
    cols = {v for v in range(N) if tuple(sorted((a, v))) in S}
    cols.discard(b)
    if len(cols) != k - central:
        return None
    spokes = {tuple(sorted((u, v))) for u in centers for v in cols}
    if not spokes <= S:
        return None
    rest = S - spokes - {(a, b)}
    if len(rest) != int(central):
        return None
    e = next(iter(rest), ())
    if a in e or b in e:
        return None
    if any(d[v] != int(v in e) for v in range(N) if v not in centers):
        return None
    return int(central)


def base_case():
    counts = Counter()
    seen = 0
    for e in gen([]):
        if not summarize(e)[1] or not check(e):
            continue
        d = (-2,) + (0,) * (N - 1)
        for i, edge in enumerate(e):
            d = touch(d, edge, 1 if i % 2 else -1)
        for f in linked(e):
            if not prevent(f):
                continue
            seen += 1
            q = set(e) - set(f)
            for b in ([f[0]] if q else expand(e)):
                p = next(iter(q), b)
                for r in expand(e + [b]):
                    G = e + [b, r]
                    s = touch(touch(d, b, 1), r, -1)
                    if not test(s, G, True):
                        continue
                    for x in [p, *expand(G)]:
                        H = [z for z in G if z != p] + [x]
                        if not test(touch(touch(s, p, -1), x, 1), H, False):
                            continue
                        centers = sorted(v for v in range(N) if sum(v in z for z in G) == 4)
                        assert len(centers) == 2
                        kind = accepts(4, s, G, centers)
                        assert kind is not None, (e, f, b, r, x)
                        if x == p:
                            assert kind == 0 and min(s) >= -2
                        counts[kind, x == p] += 1
    assert seen == 347
    return counts


def choices(used, end, forbidden):
    # [nextcol, end) and [fresh, N) are two orbits of unnamed vertices.
    nextcol, fresh = used
    labels = [*range(min(nextcol + 2, end)), *range(end, fresh + 2)]
    assert max(labels) < N
    for e in combinations(labels, 2):
        if e in forbidden:
            continue
        a = sum(nextcol <= v < end for v in e)
        b = sum(fresh <= v for v in e)
        if all(v in e for v in range(nextcol, nextcol + a)) and all(
                v in e for v in range(fresh, fresh + b)):
            yield e, (nextcol + a, fresh + b)


def kernels(m):
    # Number of columns meeting the exceptional edge, -1 if ordinary.
    for j in (-1, 0, 1, 2):
        special = j >= 0
        end = 2 + m - special
        E = [(a, v) for a in range(2) for v in range(2, end)]
        if special:
            e = [(end, end + 1), (2, end), (2, 3)][j]
            E += [(0, 1), e]
            used = (2 + j, end + 2 - j)
        else:
            e = ()
            used = (2, end)
        for scores in forms(m, special):
            d = scores + tuple(int(i in e) for i in range(2, N))
            assert accepts(m, d, E, (0, 1)) == int(special)
            yield end, used, E, d


def grow(k):
    counts = Counter()
    for end, used, E, d in kernels(k - 1):
        # p belongs to E except if the first simulated blue b requests it.
        old = [(p, u) for p, u in choices(used, end, []) if p in E]
        for q, u in [(None, used), *old]:
            for b, v in choices(u, end, E):
                p = b if q is None else q
                H0 = [e for e in E if e != p] + ([] if p == b else [b])
                if not test(touch(touch(d, p, -1), b, 1), H0, False):
                    continue
                for r, w in choices(v, end, E + [b]):
                    G = E + [b, r]
                    s = touch(touch(d, r, -1), b, 1)
                    if not test(s, G, True):
                        continue
                    for x, _ in [(p, w), *choices(w, end, G)]:
                        H = [e for e in G if e != p] + [x]
                        if not test(touch(touch(s, p, -1), x, 1), H, False):
                            continue
                        kind = accepts(k, s, G, (0, 1))
                        assert kind is not None, (E, d, p, b, r, x)
                        if x == p:
                            assert kind == 0 and min(s) >= -2
                        counts[kind, x == p] += 1
    return counts


if __name__ == "__main__":
    assert __debug__
    for k in range(4, 14):
        rows = base_case() if k == 4 else grow(k)
        print(k, *(rows[t, same] for t in (0, 1) for same in (False, True)), flush=True)
    print(sorted(tested.items()))
