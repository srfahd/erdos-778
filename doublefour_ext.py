"""Direct checks of four interruptions. All proofs use actual edge sets."""

from itertools import combinations, permutations, product
from functools import lru_cache
from collections import Counter
from pathlib import Path
from saturate import check_saturated, check_221, check_signs


def edge(i, j):
    return min(i, j), max(i, j)


def parse(z):
    return frozenset((int(i), int(j)) for i, j in zip(z[::2], z[1::2]))


def code(E):
    return "".join(f"{i}{j}" for i, j in sorted(E))


def compare(c, red, blue, perm):
    """The second board is relabeled, so on it free edges have labels perm(e)."""
    assert not red & blue
    n = len(c)
    assert sorted(perm) == list(range(n))
    d = c.copy()
    for a, b in red:
        d[a] += 1
        d[b] += 1
    for a, b in blue:
        d[a] -= 1
        d[b] -= 1
    D = d.copy()
    for i, j in enumerate(perm):
        D[j] += d[i]
    T = red | blue
    S = {edge(perm[i], perm[j]) for i, j in T}
    sources = sorted(S - T)
    if not sources:
        return sum(max(0, v) for v in D) <= 2
    for dest in permutations(T - S):
        diff = [
            [int(i in e) - int(i in g) for i in range(n)] for e, g in zip(sources, dest)
        ]
        for k in range(len(diff)):
            # We can prescribe one red opening on the first board.
            if all(
                sum(
                    max(0, v + sum(s * t[i] for s, t in zip(signs, diff)))
                    for i, v in enumerate(D)
                )
                <= 2
                for signs in product((1, -1), repeat=len(diff))
                if signs[k] == 1
            ):
                return True
    return False


# The three blue entries are written in increasing order of labels.
templates = {0: "021435", 2: "021438"}


def tables():
    for k, s in templates.items():
        n = 8 if k < 2 else 10
        R = parse("01234567")
        B = parse(s)
        missing = set(product((-2, 0, 2), repeat=n // 2))
        path = Path(__file__).with_name(f"links{k+3}.txt")
        for line in path.read_text().splitlines():
            z, e, p = line.split()
            val = tuple(2 * (int(i) - 1) for i in z)
            missing.remove(val)
            c = [t for x in val for t in (x, -x)]
            (b,) = parse(e)
            assert 0 <= b[0] < b[1] < n and b not in R | B
            assert compare(c, R, B | {b}, list(map(int, p)))
        assert missing == (set() if k < 2 else {(2, 0, -2, 0, -2)})
        print(s, 3 ** (n // 2) - len(missing), "sign rows")


def check(m):
    def p(i):
        return i if i == 16 else i ^ 1

    def img(f):
        return edge(*(p(i) for i in f))

    E = set(combinations(range(m), 2))
    fixed = {e for e in E if img(e) == e}
    counts = Counter()

    def reps(used):
        # Keep the previously touched pairs. Try just two fresh pairs.
        old = {i // 2 for e in used for i in e if i != 16}
        fresh = sorted(set(range(8)) - old)
        assert len(fresh) >= 2
        a, b = 2 * fresh[0], 2 * fresh[1]
        V = {i for i in range(m) if i == 16 or i // 2 in old} | {a, a + 1, b}
        for e in combinations(sorted(V), 2):
            if e in used:
                continue
            if (a + 1 in e or b in e) and a not in e:
                continue
            yield e

    @lru_cache(None)
    def linked(R, B):
        return compare([0] * m, R, B, list(map(p, range(m))))

    def exceptional(R, B, T, H):
        assert R <= fixed and len(H) == 3
        # The path template labels the first, second, third, fourth fixed
        # pairs by 23,01,45,67. Check the last correction touches leaf 4.
        for k, s in templates.items():
            n = 8 if k < 2 else 10
            old = sorted({i // 2 for e in R | B for i in e})
            if len(old) * 2 != n:
                continue
            for z in product((0, 1), repeat=len(old)):
                for t in permutations(range(len(old))):
                    a = {
                        2 * i + x: 2 * j + (x ^ w)
                        for i, j, w in zip(old, t, z)
                        for x in range(2)
                    }

                    def relabel(e):
                        return edge(*(a[i] for i in e))

                    if {relabel(e) for e in R} != parse("01234567"):
                        continue
                    if {relabel(e) for e in B} != parse(s):
                        continue
                    if k == 2 and (relabel(T[2]) != (4, 5) or relabel(H[2]) != (1, 4)):
                        continue
                    counts["table " + str(k + 3)] += 1
                    return
        raise AssertionError((R, B, T, H))

    def play(R, B, T, H, singles):
        free = E - R - B
        assert not R & B and len(R) == len(B)
        assert linked(R, B)
        assert {e for e in free if img(e) not in free} == {img(g) for g in H}
        counts[len(R)] += 1
        for f in reps(R | B):
            L, G = T, H
            red = R | {f}
            if f in fixed:
                L += (f,)
            elif img(f) in H:
                G = tuple(h for h in H if h != img(f))
            else:
                assert img(f) in free
                if len(R) < 3:
                    play(red, B | {img(f)}, L, G, singles)
                else:
                    counts["ordinary"] += 1
                continue
            if len(R) == 3:
                degrees = sorted(Counter(i for e in red for i in e).values())
                # Try a reply among pairs with a fixed edge. Also allow an
                # image completing an orbit, or a link to a fresh pair.
                V = set().union(*L)
                aux = sorted(
                    set(range(16))
                    - set().union(*red, *B)
                    - {p(i) for e in red | B for i in e}
                )
                if aux:
                    V.add(aux[0])
                for b in sorted({img(h) for h in G} | set(combinations(sorted(V), 2))):
                    if b in free - {f} and linked(red, B | {b}):
                        counts["same involution"] += 1
                        break
                else:
                    if degrees == [1, 2, 2, 3]:
                        assert len(red & fixed) == 2
                        kind = check_saturated(red, B, singles, p)
                        counts["saturated " + str(kind)] += 1
                    else:
                        exceptional(red, B, L, G)
                continue
            if len(L) == 2 and any(set(g) <= set(L[0] + L[1]) for g in G):
                b = img(G[0])
                L = G = ()
            else:
                if len(L) == 1:
                    old = set().union(*red, *B)
                    for a in L[0]:
                        b = edge(a, min(set(range(16)) - old - {p(i) for i in old}))
                        assert b in free - {f}
                        play(red, B | {b}, L, G + (b,), singles | {b})
                    continue
                elif len(L) == 2:
                    (a,) = set(L[0]) - set(G[0])
                    options = {
                        edge(a, i) for i in L[1]
                        if edge(a, i) in free and img(edge(a, i)) in free
                    }
                    assert options
                    for b in sorted(options):
                        assert b in free - {f}
                        play(red, B | {b}, L, G + (b,), singles)
                    continue
                else:
                    (a,) = set(L[1]) - set(G[1])
                    for u in sorted(set(L[2]) - set(G[0])):
                        b = edge(a, u)
                        assert b in free - {f}
                        play(red, B | {b}, L, G + (b,), singles)
                    continue
            assert b in free - {f}
            play(red, B | {b}, L, G, singles)

    play(frozenset(), frozenset(), (), (), frozenset())
    print(m, dict(counts))


if __name__ == "__main__":
    tables()
    check_signs()
    check_221(16)
    check_221(17)
    check(16)
    check(17)

