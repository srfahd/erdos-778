"""Independent check of the two corrections. Check all invariant graphs on 4 or 6 labels."""

from collections import Counter
from itertools import combinations, product


def edge(i, j):
    return min(i, j), max(i, j)


def image(f, p):
    return edge(*(p[v] for v in f))


def check(k):
    leaves = set(range(k))
    h = k
    full = set(combinations(range(k + 1), 2))
    p = {i: i ^ 1 for i in leaves}
    p[h] = h
    orbits = [f for f in combinations(range(k), 2) if f <= image(f, p)]
    counts = Counter()
    z = 0
    q = p.copy()
    q[h], q[p[z]] = z, h
    for bits in product(range(2), repeat=len(orbits)):
        used = {f for f, b in zip(orbits, bits) if b}
        used |= {image(f, p) for f in used}
        neighbors = sorted(j for j in leaves if edge(z, j) in used)
        d = len(neighbors)
        if d > 2:
            continue
        first = edge(h, p[z])
        second = edge(h, z)
        domain = {image(f, q) for f in full - used - {first}}
        target = full - used - {second}
        redirect = {edge(z, j): edge(h, j) for j in neighbors}
        assert domain - target == redirect.keys()
        assert target - domain == set(redirect.values())
        assert len(domain) == len(target)
        for t in ((-2, 0, 2) if d == 1 else (-1, 1)):
            # Every pair outside z,p(z) cancels independently.
            c = Counter({z: t, p[z]: -t, h: 3})
            before = c.copy()
            before.subtract(first)
            s = c.copy()
            s.subtract(second)
            for i, value in before.items():
                s[q[i]] += value
            assert all(s[i] == (1 + t) * (i == z) + (1 - t) * (i == h) for i in p)
            for signs in product((-1, 1), repeat=d):
                if signs and signs[0] * t > 0:
                    continue
                total = s.copy()
                for sign, (a, b) in zip(signs, redirect.items()):
                    if sign < 0:
                        a, b = b, a
                    total.update(a)
                    total.subtract(b)
                assert sorted(total[i] for i in p) == [0] * k + [2]
                counts[d] += 1
    print(k, sum(counts.values()), counts)


check(4)
check(6)
