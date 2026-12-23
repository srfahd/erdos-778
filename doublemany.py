"""Finite tests of the deferred internal payments and free-board comparisons."""

from collections import Counter
from itertools import combinations, product


def edge(x, y):
    return min(x, y), max(x, y)


def timing(m):
    # Number of unopened spoke pairs, red mates and unpaid internal moves.
    seen = set()

    def visit(a, b, d):
        assert b == d + 1 and a >= 0
        if (a, b, d) in seen:
            return
        seen.add((a, b, d))
        if a:
            visit(a - 1, b, d)       # An ordinary spoke or a red mate
            if d < m // 2:
                visit(a - 1, b + 1, d + 1)
        else:
            assert b - 1 == d       # A red mate
            assert b == d + 1       # A new internal move

    visit(m - 1, 1, 0)
    return len(seen)


def covering(marked, compatible):
    if not marked:
        return ()
    if len(marked) == 1:
        return None
    a = min(marked)
    for b in sorted(marked - {a}):
        if not compatible(a, b):
            continue
        rest = covering(marked - {a, b}, compatible)
        if rest is not None:
            return ((a, b),) + rest
    return None


def plan(marked, compatible):
    if len(marked) % 2 == 0:
        links = covering(marked, compatible)
        if links is not None:
            return links, None
    else:
        for a in sorted(marked):
            links = covering(marked - {a}, compatible)
            if links is not None:
                for b in sorted(marked - {a}):
                    if compatible(a, b):
                        return links, (a, b)


def test(m, broad):
    r = m // 2
    P = set(range(r))
    E = set(combinations(range(m), 2))
    counts = Counter()

    def p(i):
        return i if i == 2 * r else i ^ 1

    def img(f):
        return edge(*(p(i) for i in f))

    def fixed(i):
        return 2 * i, 2 * i + 1

    def check(red, blue, held, loose):
        assert not red & blue and len(red) == len(blue)
        assert not held - blue
        assert all(fixed(i // 2) in red for e in held for i in e)
        free = E - red - blue
        if m % 2 and not free:
            assert broad
            counts["short"] += 1
            return
        assert {img(e) for e in free} ^ free == set(loose) | {img(e) for e in loose}
        d = Counter()
        for e in red:
            d.update(e)
        for e in blue:
            d.subtract(e)
        for sign in (-1, 1):
            t = Counter({i: d[i] + d[p(i)] for i in range(m)})
            if len(loose) == 2:
                g, f = loose
                t.update(img(g))
                t.subtract(f)
                for i in img(f):
                    t[i] += sign
                for i in g:
                    t[i] -= sign
            elif loose:
                g, = loose
                for i in img(g):
                    t[i] += sign
                for i in g:
                    t[i] -= sign
            assert sum(sorted(t.values())[-2:]) <= 2
        counts["checked"] += 1

    blocks = sorted(combinations(P, 2))
    for statuses in product(range(4 if broad else 3), repeat=len(blocks)):
        # Swapping the two colors within an ordinary orbit affects neither
        # the free board nor the linked sum. Occupy all singleton orbits.
        ordinary = {edge(2 * i, 2 * j + b) for (i, j), s in zip(blocks, statuses)
                    for b in (0, 1) if s & (1 << b)}
        if m % 2:
            ordinary.update(edge(2 * i, 2 * r) for i in P)
        mirrors = {img(e) for e in ordinary}
        used = ordinary | mirrors

        def links(i, j):
            return [edge(2 * i, 2 * j + b) for b in (0, 1)
                    if edge(2 * i, 2 * j + b) not in used]

        for mask in range(1 << r):
            marked = {i for i in P if mask & (1 << i)}
            red = ordinary | {fixed(i) for i in marked}
            if len(marked) != 1:
                arrangement = plan(marked, links)
                if arrangement is None:
                    assert broad
                    continue
                groups, extra = arrangement
                pay = set()
                for i, j in groups:
                    g = links(i, j)[0]
                    pay.update((g, img(g)))
                loose = []
                if extra:
                    loose.append(links(*extra)[0])
                    pay.update(loose)
                assert len(pay) == len(marked)
                check(red, mirrors | pay, pay, loose)
                counts["group"] += 1
                continue

            a, = marked
            choices = [f for j in sorted(P - {a}) for f in links(a, j)]
            if not choices:
                assert broad
                continue
            g = choices[0]
            check(red, mirrors | {g}, set(), [g])
            for b in P - {a}:
                if not links(a, b):
                    assert broad
                    continue
                complete = 2 * b in g or 2 * b + 1 in g
                f = img(g) if complete else img(links(a, b)[0])
                check(red | {fixed(b)}, mirrors | {g, f}, {f}, [] if complete else [g, f])
                counts["complete" if complete else "second"] += 1

            # An ordinary red capture changes g into a paid ordinary image.
            z, = set(g) - {2 * a}
            if not broad and len(links(a, z // 2)) == 1:
                continue
            for f in choices[1:]:
                # Representative redirection to one new intact orbit.
                check(red | {img(g)}, mirrors | {g, f}, set(), [f])
                counts["capture"] += 1
                break
    print(m, "general" if broad else "one orbit", dict(counts), flush=True)


if __name__ == "__main__":
    print("spoke states", sum(timing(m) for m in range(6, 31)))
    for m in (6, 7, 8, 9):
        test(m, False)
    for m in (6, 7):
        test(m, True)
