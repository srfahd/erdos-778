"""Finite tests of the link comparison in linkorders.md."""

from collections import Counter
from itertools import combinations, permutations, product

def graphs(k, symmetric):
    pairs = list((combinations if symmetric else permutations)(range(k), 2))
    for mask in range(1 << len(pairs)):
        g = [0] * k
        for bit, (i, j) in enumerate(pairs):
            if mask >> bit & 1:
                g[j] |= 1 << i
                if symmetric:
                    g[i] |= 1 << j
        yield g


def independent_orders(g):
    # Directly try adding a last move. Vertex j cannot follow any
    # already played i with i -> j.
    possible = {0}
    for mask in range(1, 1 << len(g)):
        if any(mask >> j & 1 and not g[j] & mask and mask ^ (1 << j) in possible
               for j in range(len(g))):
            possible.add(mask)
    return possible


def criterion(k, first, second):
    all_types = (1 << k) - 1
    splits = {a for a in first if (all_types ^ a) in second}
    if not splits:
        return "impossible", 0
    for i in range(k):
        if all(a >> i & 1 for a in splits):
            return "forced", i
        if not any(a >> i & 1 for a in splits):
            return "forced", i + k
    return None


def verify(g, h, start, three=False):
    k = len(g)
    links = set(range(2 * k))
    spokes = {2 * k, 2 * k + 1}
    full = links | spokes
    limits = list(g) + [x << k for x in h]
    visits = Counter()

    def twin(i):
        return (i + k) % (2 * k)

    def visit(red, blue, mode):
        free = full - red - blue
        assert not red & blue and blue <= links
        if not free:
            assert spokes <= red
            assert len({x % k for x in red & links}) == k - 1
            assert len(red) == len(blue) == k + 1
            visits["ends"] += 1
            return
        masks = sum(1 << x for x in red)
        allowed = {x for x in free if x in spokes or 2 * k + x // k in red
                   or not (limits[x] & masks)}
        if len(blue) > len(red):
            assert allowed and len(blue) == len(red) + 1
            for x in allowed:
                visit(red | {x}, blue, mode)
            return
        assert len(blue) == len(red)
        available = free & links
        untouched = {x for x in available if twin(x) in available}
        if mode == "last":
            assert len(available) == len(spokes & red) == 1
            choice = available
        elif mode == "before" and len(red & links) == k - 1:
            assert len(available) == 2 and not red & spokes
            absent = {x for x in available if twin(x) not in red}
            assert absent and (three or not absent & allowed)
            if len(absent) == 1:
                visits["duplicate blocked"] += 1
            else:
                visits["untouched"] += 1
            if three:
                choice = {x for x in available if not ((available - {x}) & allowed)}
            else:
                choice = {x for x in available if available - {x} <= absent}
            mode = "last"
        elif mode == "before" and red & spokes:
            choice = available - untouched
            assert len(choice) == 1
            mode = "after"
        else:
            choice = {x for x in available if twin(x) in red} or untouched
        assert choice and choice <= available
        # A fixed renewal choice suffices for this test.
        visit(red, blue | {min(choice)}, mode)

    visit(set(), {start}, "before")
    return visits


def tests(k, symmetric):
    counts = Counter()
    cases = [(g, independent_orders(g)) for g in graphs(k, symmetric)]
    for (g, a), (h, b) in product(cases, repeat=2):
        result = criterion(k, a, b)
        if result:
            label, start = result
            counts[label] += 1
            counts.update(verify(g, h, start))
    print(k, "symmetric" if symmetric else "directed", counts)
    if k == 3:
        triples = Counter()
        for (g, _), (h, _) in product(cases, repeat=2):
            if g[1] & 4 and g[2] & 2 and (h[0] | h[1] | h[2]) == 7:
                triples["pairs"] += 1
                triples.update(verify(g, h, 0, three=True))
        print("three-type rule", triples)


if __name__ == "__main__":
    tests(3, False)
    tests(4, True)
    cycle = [(1 << ((i - 1) % 5)) | (1 << ((i + 1) % 5)) for i in range(5)]
    assert criterion(5, independent_orders(cycle), independent_orders(cycle)) == ("impossible", 0)
    print("pentagon", verify(cycle, cycle, 0))
    tournament = [sum(1 << ((i - j) % 7) for j in (1, 2, 4)) for i in range(7)]
    parts = independent_orders(tournament)
    assert max(bin(mask).count("1") for mask in parts) == 3
    assert criterion(7, parts, parts) == ("impossible", 0)
