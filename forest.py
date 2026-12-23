"""Enumerate the interruption and payment configurations in forest.md."""

from collections import Counter
from itertools import combinations


def edge(x, y):
    assert x != y
    return tuple(sorted((x, y)))


def forest(red):
    degree = Counter(v for e in red for v in e)
    return all(min(degree[x], degree[y]) == 1 for x, y in red)


def check(m):
    vertices = set(range(m))
    edges = set(combinations(range(m), 2))
    ans = Counter()

    def mate(x):
        return x ^ 1 if x ^ 1 < m else x

    def image(e):
        return edge(*map(mate, e))

    def compare(red, blue, owed, exchange=None):
        assert red.isdisjoint(blue) and owed.isdisjoint(red | blue)
        assert red | blue | owed <= edges and forest(red)
        assert all(not forest(red | {e}) for e in owed)
        blue = blue | owed
        assert len(red) == len(blue) <= m - 1
        free = edges - red - blue
        assert len(free) >= 5
        linked = [0] * m
        for sign, marked in [(1, red), (-1, blue)]:
            for e in marked:
                for v in e:
                    linked[v] += sign
                    linked[mate(v)] += sign
        exceptional = {e for e in free if image(e) not in free}
        redirect = {e: image(e) for e in free}
        if exchange:
            u, v = exchange
            assert exceptional == {u, v}
            redirect[u], redirect[v] = v, u
            orders = [(u, 1)]
        else:
            assert len(exceptional) <= 1
            for u in exceptional:
                redirect[u] = u
            orders = []
        assert set(redirect.values()) == free
        for last in (-1, 1):
            total = linked.copy()
            for u in exceptional:
                sign = dict(orders).get(u, last)
                for x in u:
                    total[x] += sign
                for x in image(redirect[u]):
                    total[x] -= sign
            assert sorted(total) in ([0] * m, [-2] + [0] * (m-2) + [2])
        ans["comparisons"] += 1

    def early(red, v, w):
        # Any of the red edges can be the last interruption.
        for new in red:
            blue = {image(e) for e in red - {new} if image(e) != e}
            blue.add(edge(v, w))
            if w != mate(v) and image(new) != new:
                blue.add(image(new))
            assert all(not forest(red | {e}) for e in edges - red - blue)
            compare(red, blue, set())
            ans["early"] += 1

    def group(red, blue, marks):
        debts = set()
        for (a, aa), (b, bb) in zip(marks[::2], marks[1::2]):
            debts.update({edge(a, b), edge(aa, bb)})
        if len(marks) % 2:
            debts.add(edge(marks[-1][0], marks[0][0]))
        compare(red, blue, debts)
        ans["group or no mark"] += 1

    def protected(red, blue, A):
        touched = {i for e in red for i in e}
        links = [e for e in red - {A} if set(e) & set(A)]
        if links:
            v = next(i for i in A if i in links[0])
            z = min(z for z in vertices - set(A) if edge(v, z) not in red)
            g = edge(mate(v), mate(z))
        else:
            g = edge(A[0], min(touched - set(A)))
        compare(red, blue, {g})
        ans["protected"] += 1

    solitary_seen = set()

    def solitary(red, blue, a, contact):
        key = (frozenset(red), frozenset(blue), a, contact)
        if key in solitary_seen:
            return
        solitary_seen.add(key)
        ans["solitary"] += 1
        compare(red, blue, set())
        for new in edges - red - blue:
            nxt = red | {new}
            if not forest(nxt):
                continue
            if image(new) == new:
                if new == (2, 3):
                    assert not contact
                    compare(nxt, blue, {(1, 3)})
                else:
                    b = new[0]
                    debt = edge(mate(a), b)
                    swap = (edge(mate(a), 3), image(debt))
                    compare(nxt, blue, {debt}, swap)
                ans["second mark"] += 1
            elif new in ((0, 3), (1, 3), (1, 2)):
                assert not contact
                reply = (1, 3) if new == (1, 2) else (1, 2)
                assert reply not in nxt | blue
                solitary(nxt, blue | {reply}, new[0], True)
                ans["contact"] += 1
            else:
                assert image(new) not in nxt | blue
                solitary(nxt, blue | {image(new)}, a, contact)

    # Try every red set compatible with immediate mirroring. Each prefix
    # qualifies, so we can branch by increasing red edges.
    def generate(red, blue, candidates):
        if len(red) == m - 2:
            degree = Counter(v for e in red for v in e)
            for v in vertices:
                if v != mate(v) and degree[v] == m - 2:
                    early(red, v, next(iter(vertices - set(degree))))
                    return
        marks = sorted(e for e in red if image(e) == e)
        if len(marks) != 1:
            group(red, blue, marks)
        elif len(red) > 1:
            protected(red, blue, marks[0])
        else:
            # One representative by permutations of the pairs.
            if marks == [(0, 1)]:
                solitary(red, {(0, 2)}, 0, False)
        for k, e in enumerate(candidates):
            if e not in blue and forest(red | {e}):
                added = set() if image(e) == e else {image(e)}
                generate(red | {e}, blue | added, candidates[k+1:])

    generate(set(), set(), sorted(edges))
    return ans


if __name__ == "__main__":
    for m in (6, 7, 8):
        print(m, check(m))
