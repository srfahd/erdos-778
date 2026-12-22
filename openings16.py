"""Enumerate the two handoffs separately, keeping all labels at Alice's moves."""

from collections import Counter
from itertools import combinations as pairs_of
from functools import lru_cache


def check(ok):
    if not ok:
        raise ValueError("invalid reduction")


def edge(i, j):
    check(i != j)
    return (min(i, j), max(i, j))


@lru_cache(None)
def clique(V):
    return frozenset(pairs_of(sorted(V), 2))


def scores(V, moves, bonus=None):
    D = {i: 2 * int(i == bonus) for i in V}
    check(len(moves) % 2 == 0 and len(set(moves)) == len(moves))
    for k, e in enumerate(moves):
        for i in e:
            D[i] += 1 - 2 * (k % 2)
    return D


def outer(n=16):
    # The first four vertices removed from the complete graph. Explicit reservations must
    # cover everything outside the fresh clique, independently of prior splits.
    V = frozenset(range(n))
    openings = Counter()
    for u, x in sorted(clique(V)):
        v = min(V - {u, x})
        init = [edge(u, x), edge(u, v)]
        left = V - {u, v}
        mates = [(edge(u, i), edge(v, i)) for i in left - {x}]
        available = clique(V) - set(init) - {e for P in mates for e in P}
        special = edge(v, x)
        check(available == clique(left) | {special})
        for r in sorted(available):
            split = mates.copy()
            if r == special:
                kind, t, a = "special", min(left - {x}), None
            elif x in r:
                kind, t = "incident", min(left - set(r))
                (a,) = set(r) - {x}
                split.append((special, edge(a, t)))
            else:
                kind = "disjoint"
                t, a = r
                split.append((special, edge(x, a)))
            colored = init + [r, edge(x, t)]
            D = scores(V, colored)
            core = left - {x, t}
            for i in core:
                p = (edge(x, i), edge(t, i))
                if r not in p:
                    split.append(p)
            free = set(clique(V)) - set(colored)
            for e, f in split:
                free.remove(e)
                free.remove(f)
            check(free == clique(core))
            # Each variable takes value +/-1. Its negation is assigned to
            # the mate. In a passing part the upper bound is constant or zero.
            for part in [(u, v), (x, t)] + [(i,) for i in core]:
                const = sum(D[i] for i in part)
                radius = sum(
                    abs(sum((i in e) - (i in f) for i in part)) for e, f in split
                )
                check(const + radius <= 2 * int(part == (a,)))
            openings[kind] += 1
    print(f"K{n} -> P{n - 4}", sum(openings.values()), dict(openings))


def inner(interruption=None, size=12, escape=False):
    V = frozenset(range(size))
    a = 0
    counts = Counter()

    def verify(moves, remove, expect):
        # At order 17 in C the last item is a reserved red singleton.
        # It occupies the internal edge but does not spend Bob's turn.
        if escape and expect == "C":
            check(moves[-1] == edge(*remove) and len(set(moves)) == len(moves))
            D = scores(V, moves[:-2], a)
            for pair in moves[-2:]:
                for v in pair:
                    D[v] += 1
        else:
            D = scores(V, moves, a)
        free = set(clique(V)) - set(moves)
        i, j = remove
        check(i != j and edge(i, j) not in free)
        W = V - {i, j}
        for z in W:
            # One split round has zero projection on both the deleted pair
            # sum and the survivor's score in either orientation.
            p, q = edge(i, z), edge(j, z)
            check((p in free) == (q in free))
            free.discard(p)
            free.discard(q)
        check(free <= clique(W) and len(free) % 2 == 0)
        played = clique(W) - free
        # Maximal degree sequences distinguish the four graphs with three
        # edges, two of which intersect. A star is told apart by its signs.
        d = Counter(v for pair in played for v in pair)
        profile = sorted((d[k], D[k]) for k in W if d[k] or D[k])
        rem = D[i] + D[j]
        if expect == "Q":
            check(rem == 0 and profile == [(1, 1)] * 2)
        elif expect == "S":
            check(rem == 0 and profile == [(1, -1), (1, 1), (1, 1), (3, 1)])
        elif expect == "T":
            check(rem == -2 and profile == [(2, 0), (2, 2), (2, 2)])
        else:
            check(
                expect == "C"
                and rem == (0 if escape else -4)
                and all(k == v for k, v in profile)
            )
            expect = (
                "C-"
                + {
                    (2, 2, 2): "triangle",
                    (1, 1, 2, 2): "path",
                    (1, 1, 1, 1, 2): "wedge",
                    (1, 1, 1, 3): "star",
                }[tuple(sorted(d.values()))]
            )
        counts[len(moves) // 2 - 1, expect] += 1

    def explore(prefix, A, B):
        n = len(A)
        check(n == len(B) <= 2)
        C = V - A - B - {a}
        for r in sorted(clique(V) - set(prefix)):
            X = set(r)
            new = C - X
            if a in X and n < 2:
                other = min(new)
                explore(prefix + [r, edge(a, other)], A | (X - {a}), B | {other})
                continue
            if escape and n == 2 and X <= C:
                # The two red leaves are joined in blue. Set aside the
                # blue leaves as well, conceding their internal edge.
                colored = prefix + [r, edge(*A)]
                D = scores(V, colored, a)
                free = clique(V) - set(colored)
                W = V - A - B
                check(size == 13 and len(W) == 9)
                for G in [A, B]:
                    i, j = sorted(G)
                    check(D[i] + D[j] + 2 * (edge(i, j) in free) == 0)
                    for w in W:
                        check((edge(i, w) in free) == (edge(j, w) in free))
                check(all(edge(i, j) in free for i in A for j in B))
                check(clique(W) - free == {r} and a not in r)
                check(all(D[i] == 2 * (i == a) + (i in r) for i in W))
                counts[n, "D"] += 1
                continue
            if X & A and X & B:
                if interruption is not None:
                    counts[n, "bc"] += 1
                    interruption(prefix + [r], a, A, B)
                    continue
                remove = sorted(new)[:2] if n == 1 else sorted((A | B) - X)
                answer = edge(*remove)
                kind = "T"
            elif n == 0:
                answer = remove = edge(a, min(new))
                kind = "Q"
            elif n == 1:
                kind = "Q"
                if X & B:
                    remove = r
                    answer = edge(a, min(X & C))
                else:
                    answer = edge(min(A), min(B))
                    remove = edge(a, min(B))
            elif X & B:
                kind = "S"
                remove = r
                answer = edge(a, min(X & C or new))
            else:
                kind = "C"
                answer = remove = edge(*B)
                if escape:
                    # At order 17, reserve the removed internal edge as
                    # red. Bob can open the residual game himself.
                    d = scores(V, prefix, a)
                    check(all(d[i] == -1 and i not in X for i in B))
                    check(answer not in prefix and a not in B)
            verify(prefix + [r, answer], remove, kind)

    explore([], set(), set())
    print(f"P{size} opening", sum(counts.values()), dict(sorted(counts.items())))
    check(
        sum(counts.values())
        == {12: 55 + 11 * 55 + 11 * 9 * 62, 13: 66 + 12 * 66 + 12 * 10 * 74}[size]
    )
    return counts


if __name__ == "__main__":
    outer()
    inner()
