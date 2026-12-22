"""Finite cross-checks for Sections 2 and 6 of adaptive.md. Run without -O."""

from collections import Counter
from functools import lru_cache
from itertools import combinations_with_replacement
from itertools import combinations as C

# Check the edge partition and the worst contribution to each score separately.
for m in range(2, 33):
    for add in (2, 4):
        n = m + add
        u, v, x, b = 0, 1, 2, 3
        s = (v, x)
        for a in (([None]) if add == 2 else [s, *C(range(2, n), 2)]):
            moves = {(u, x): 1, (u, v): -1}
            groups = [(u, v)]
            pairs = [((u, i), (v, i)) for i in range(3, n)]
            singled = [s] if add == 2 else []
            extra = x
            left = set(range(2, n))
            if a:
                moves[a] = 1
                if a == s:
                    extra = -1
                    y = b
                elif a[0] == x:
                    y = min(left - set(a))
                    extra = a[1]
                    pairs.append((s, tuple(sorted([y, extra]))))
                else:
                    y, extra = a
                    pairs.append((s, (x, extra)))
                moves[(x, y)] = -1
                groups.append((x, y))
                left -= set((x, y))
                for j in left:
                    if j != extra:
                        pairs.append(((x, j), tuple(sorted([y, j]))))
            edges = (
                list(moves)
                + singled
                + [e for p in pairs for e in p]
                + list(C(sorted(left), 2))
            )
            assert len(left) == m and sorted(edges) == list(C(range(n), 2))

            def maxsum(vertices):
                def w(e):
                    return len(vertices.intersection(e))

                return (
                    sum(c * w(e) for e, c in moves.items())
                    + sum(w(e) for e in singled)
                    + sum(abs(w(e) - w(d)) for e, d in pairs)
                )

            assert all(maxsum(set(g)) <= 0 for g in groups)
            assert all(maxsum({z}) <= 2 * (z == extra) for z in left)
print("Both transfers all residual first moves m=2..32 passed.")


# Exact-target game with integer vectors. The second player must be able to
# force a particular target for *each* first move, with a choice of replies.
@lru_cache(None)
def targets(moves):
    if len(moves) == 1:
        return set(moves)
    result = None
    for i, a in enumerate(moves):
        possible = set()
        rest = moves[:i] + moves[i + 1 :]
        for j, b in enumerate(rest):
            for x, y in targets(rest[:j] + rest[j + 1 :]):
                possible.add((x + a[0] - b[0], y + a[1] - b[1]))
        result = possible if result is None else result & possible
        if not result:
            break
    return result


types = ((0, 0), (1, 0), (0, 1), (2, 0), (1, 1), (0, 2))
total = 0
for length in range(1, 10, 2):
    for moves in combinations_with_replacement(types, length):
        odd = {a for a, count in Counter(moves).items() if count % 2}
        assert targets(moves) == (odd if len(odd) == 1 else set())
        total += 1
print("Exact-target game checked on", total, "multisets.")
