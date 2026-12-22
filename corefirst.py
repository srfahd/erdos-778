"""Finite checks for corefirst.md. Run with assertions enabled."""

from functools import lru_cache
from itertools import combinations, combinations_with_replacement, groupby, product


def favorable(c):
    return any(c) and sorted(c, reverse=True) <= sorted((-x for x in c), reverse=True)


def core(m):
    # Solve the strengthened objective by direct minimax on small cliques.
    edges = list(combinations(range(m), 2))

    @lru_cache(None)
    def win(free, c):
        if not free:
            return favorable(c)
        blue = (len(edges) - len(free)) % 2 == 0
        for e in free:
            a = list(c)
            for i in edges[e]:
                a[i] += -1 if blue else 1
            if win(tuple(i for i in free if i != e), tuple(a)) == blue:
                return blue
        return not blue

    assert win(tuple(range(len(edges))), (0,) * m)
    core_count = win.cache_info().currsize
    win.cache_clear()
    return core_count


def plan(c, early, imbalance):
    # Number each spoke by the pair (leaf, center). Early rows are closed.
    m = len(c)
    t = -min(c)
    left = set(range(m)) - early
    high = sorted(i for i in left if c[i] == t)
    low = sorted(i for i in left if c[i] == -t)
    blue_first = m * (m - 1) // 2 % 2 == 0
    exposed = t > 1 and all(c[i] != -t for i in early)
    opening = (low[0], 0) if exposed and blue_first else None
    separate = []
    if exposed and not blue_first:
        separate.append(low.pop())
    pairs = []
    while high and low:
        i, j = high.pop(), low.pop()
        left.remove(i)
        left.remove(j)
        pairs.extend([((i, x), (j, x)) for x in (0, 1)])
    separate.extend(high)
    g = len(separate)
    if abs(imbalance) + g >= t:
        assert early and t < 1 + len(early) + max(2, len(early))
        return None
    ordinary = sorted(left - set(separate))
    if len(ordinary) % 2:
        separate.append(ordinary.pop())
    assert 1 + abs(imbalance) + len(separate) <= t
    while ordinary:
        i, j = ordinary.pop(), ordinary.pop()
        pairs.extend([((i, x), (j, x)) for x in (0, 1)])
    pairs.extend(((i, 0), (i, 1)) for i in separate)
    free = {(i, x) for i in range(m) if i not in early for x in (0, 1)}
    assert len(pairs) == m - len(early)
    assert {e for pair in pairs for e in pair} == free
    assert opening is None or opening in free
    return pairs, opening


def endings(m):
    # Every numerical score type, even if it is not graphical. Within an
    # equal-score class only the number of early rows matters.
    count = plans = orientations = 0
    size = m * (m - 1) // 2
    for c in combinations_with_replacement(range(1 - m, m, 2), m):
        if sum(c) != -2 * (size % 2) or not favorable(c):
            continue
        count += 1
        groups = [list(g) for _, g in groupby(range(m), key=c.__getitem__)]
        for numbers in product(*(range(len(g) + 1) for g in groups)):
            early = {i for g, j in zip(groups, numbers) for i in g[:j]}
            k = len(early)
            if k and size == 1:
                continue
            for imbalance in range(-k, k + 1, 2):
                result = plan(c, early, imbalance)
                if result is None:
                    continue
                plans += 1
                pairs, opening = result
                choices = [
                    (-1,) if opening == a else (1,) if opening == b else (-1, 1)
                    for a, b in pairs
                ]
                for signs in product(*choices):
                    d = list(c) + [1 + imbalance, 1 - imbalance]
                    for ((i, x), (j, y)), sign in zip(pairs, signs):
                        d[i] += sign
                        d[j] -= sign
                        d[m + x] += sign
                        d[m + y] -= sign
                    assert max(d) + min(d) <= 0
                    orientations += 1
    return count, plans, orientations


def schedules(m):
    # In the obstruction Alice moves first on spokes. Bit 2*i is xi,
    # bit 2*i+1 is yi. Bob has a free choice at each recursive call.
    full = (1 << (2 * m)) - 1
    rows = [3 << (2 * i) for i in range(m)]
    xs = sum(1 << (2 * i) for i in range(m))

    @lru_cache(None)
    def bob(red, blue, mode, pending):
        assert not red & blue
        assert bin(red).count("1") == bin(blue).count("1") + 1
        free = full ^ (red | blue)
        assert free & rows[pending] in (1 << (2 * pending), 2 << (2 * pending))
        assert bool(blue & rows[pending]) == (mode == "double")
        total = 0
        for j in range(2 * m):
            if not (free >> j & 1):
                continue
            b = blue | (1 << j)
            if (red | b) == full:
                if mode == "attack":
                    assert red == xs
                else:
                    assert sum(red & r == r for r in rows) == 1
                    assert sum(b & r == r for r in rows) == 1
                total += 1
                continue
            phase, row = mode, pending
            if j // 2 == pending:
                # The pending row has closed. Start a new red row.
                phase = "attack" if mode == "attack" else "split"
                row = next(i for i, r in enumerate(rows) if not (red | b) & r)
                a = 2 * row
            elif mode == "attack":
                # Complete the red row. Bob now has one half-blue row.
                a = 2 * pending + 1
                phase, row = "double", j // 2
            else:
                # Answer a fresh blue spoke on the very same leaf.
                a = j ^ 1
            assert not ((red | b) >> a & 1)
            total += bob(red | (1 << a), b, phase, row)
        return total

    result = bob(1, 0, "attack", 0)
    bob.cache_clear()
    expected = 1
    for j in range(1, 2 * m, 2):
        expected *= j
    assert result == expected
    return result


def red_edges(m, b):
    # The doubled red row is 0 and the doubled blue row is 1.
    vertices = set(range(m))
    if m == 6:
        for p, q in product(range(2, 6), repeat=2):
            if p == q:
                continue
            red = {(0, i) for i in range(2, 6) if i != p}
            red.update((1, i) for i in range(2, 6) if i != q)
            red.add(tuple(sorted((p, q))))
            if b not in red:
                return red
        raise AssertionError(b)
    k = m // 2
    if m % 2:
        a = {0, *b} if 0 in b else {0}
        a.update(sorted(vertices - a - set(b))[: k - len(a)])
    else:
        a = {0, 1, *b}
        a.update(sorted(vertices - a)[: k - len(a)])
    other = vertices - a
    assert len(a) == k and (set(b) <= a or set(b) <= other)
    r = (k + 1) // 2
    p = sorted(a - ({0} if m % 2 else {0, 1}))[:r]
    q = sorted(other - {1})[:r]
    assert len(p) == len(q) == r
    red = {tuple(sorted((i, j))) for i in a for j in other}
    return red - {tuple(sorted(e)) for e in zip(p, q)}


def obstruction(m):
    edges = set(combinations(range(m), 2))
    for b in edges:
        red = red_edges(m, b)
        assert red <= edges and b not in red and len(red) == len(edges) // 2
        # The first blue b precedes the 2m spokes. The clique resumes in red.
        order = [iter(edges - red - {b}), iter(red)]
        unused = set(edges)
        c = [0] * m
        for j in range(len(edges)):
            e = b if j == 0 else next(order[j % 2])
            unused.remove(e)
            for i in e:
                c[i] += 1 if j % 2 else -1
        assert not unused and favorable(c)
        c[0] += 2
        c[1] -= 2
        assert max(c) + min(c) > 0
        for shift in range(-m, m + 1, 2):
            d = c + [1 + shift, 1 - shift]
            assert max(d) + min(d) > 0
    return len(edges)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Run with assertions enabled.")
    print("Core minimax states, 2 to 5 leaves", sum(core(m) for m in range(2, 6)))
    totals = [endings(m) for m in range(2, 9)]
    print("Score types, plans and orientations, 2 to 8 leaves", *map(sum, zip(*totals)))
    print("Spoke schedules, 5 to 8 leaves", sum(schedules(m) for m in range(5, 9)))
    print("Blue openings, 5 to 32 leaves", sum(obstruction(m) for m in range(5, 33)))
