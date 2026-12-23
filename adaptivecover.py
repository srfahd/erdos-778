"""Finite tests of the score and cut estimates in adaptivecover.md."""
from functools import lru_cache
from itertools import combinations


def check(n, threshold):
    pairs = tuple(combinations(range(n), 2))
    universe = (1 << len(pairs)) - 1
    incidence = [sum(1 << i for i, e in enumerate(pairs) if u in e)
                 for u in range(n)]
    edge = {e: 1 << i for i, e in enumerate(pairs)}
    counts = [0, 0, 0]

    def verify_cut(d, free, blue, cover, rest, parts):
        if rest:
            v, *xs = rest
            # Single uncovered vertex, or pair satisfying both necessary tests.
            verify_cut(d, free, blue, cover, xs, parts + [(v,)])
            for u in xs:
                if d[v] + d[u] <= -bool(free & edge[v, u]):
                    verify_cut(d, free, blue, cover,
                               [x for x in xs if x != u], parts + [(v, u)])
            return
        counts[1] += 1
        J = {v for p in parts if len(p) == 1 or cover.intersection(p) for v in p}
        K = set(range(n)) - J
        dj = sum(d[v] for v in J)
        assert dj >= 0
        assert dj <= sum(d[p[0]] for p in parts if len(p) == 1)
        holes = sum(bool(free & edge[p]) for p in parts
                    if p[0] in K)
        assert holes <= dj

        def internal(S):
            return sum(1 if blue & edge[e] else -1
                       for e in combinations(sorted(S), 2) if not free & edge[e])
        bk = internal(K)
        assert bk == internal(J) + dj
        assert bk >= len(K) // 2 - holes
        assert len(J)**2 + 4*dj >= n

    @lru_cache(None)
    def visit(red, blue, default, heavy, centres):
        counts[0] += 1
        r = blue.bit_count()
        free = universe ^ (red | blue)
        d = [(red & mask).bit_count() - (blue & mask).bit_count()
             for mask in incidence]
        heavy |= frozenset(i for i in range(n) if d[i] <= -threshold)
        cover = heavy | centres
        assert len(heavy) <= 2*r // threshold
        assert len(centres) <= 1 + 4*r // (n - 1)
        assert min(d) >= -threshold - len(heavy)
        assert all(cover.intersection(e) for e in pairs if red & edge[e])
        verify_cut(d, free, blue, cover, list(range(n)), [])
        if free.bit_count() < 2:
            return

        live = [i for i in range(n) if free & incidence[i]]
        low = min(d[i] for i in live)
        repair = low < -threshold
        if repair:
            counts[2] += 1
            targets = [i for i in live if d[i] == low]
        else:
            targets = [default] if default in live else live
        for u in targets:
            for e in pairs:
                if u not in e or not free & edge[e]:
                    continue
                for f in pairs:
                    if f != e and free & edge[f]:
                        visit(red | edge[e], blue | edge[f],
                              default if repair else u, heavy,
                              centres if repair else centres | {u})

    visit(0, 0, None, frozenset(), frozenset())
    visit.cache_clear()
    return tuple(counts)


if __name__ == '__main__':
    for n in (4, 5):
        for threshold in (1, 2):
            print(n, threshold, *check(n, threshold), flush=True)
