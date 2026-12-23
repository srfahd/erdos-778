"""A single link in the one-edge game."""

from collections import Counter
from itertools import combinations


def check(m):
    vertices = set(range(m + 2))
    E = set(combinations(sorted(vertices), 2))
    X = m + 2
    count = 0
    for b in sorted(vertices):
        link = b, X
        free = (E - {(0, 1)}) | {link}
        for f in sorted(free):
            a, c = 0, 1
            r = sorted(vertices - {a, c, b} - set(f))
            if f == link:
                u, v = sorted(vertices - {a, c})[:2]
                blue, pair = (a, u), (u, v)
            elif b == a or b == c:
                if b == c:
                    a, c = c, a
                if b in f:
                    u = r[0]
                    blue, pair = (c, u), (c, u)
                elif c in f:
                    u = r[0]
                    blue, pair = (c, u), (b, u)
                else:
                    blue, pair = (b, f[0]), (a, c)
            elif b not in f:
                if c in f:
                    a, c = c, a
                blue, pair = (a, b), (b, c)
            else:
                (t,) = set(f) - {b}
                if t in (a, c):
                    u = r[0]
                    blue, pair = (t, u), (b, u)
                else:
                    blue, pair = (a, b), (b, t)
            blue = tuple(sorted(blue))
            assert blue in free - {f}
            rest = free - {f, blue}
            core = vertices - set(pair)
            inside = set(combinations(sorted(core), 2))
            (red,) = inside - rest
            rep = {i: (X + 1 if i in pair else i) for i in vertices | {X}}
            d = Counter({X: -1})
            d.update(rep[i] for i in (0, 1, *f))
            d.subtract(rep[i] for i in (b, *blue))
            types = Counter(tuple(sorted(rep[i] for i in g)) for g in rest - inside)
            assert all(max(g) >= X for g in types)
            g, h = [g for g in types if types[g] % 2]
            for i in core | {X, X + 1}:
                assert d[i] + abs(g.count(i) - h.count(i)) <= int(i in red)
            count += 1
    assert count == len(vertices) * len(E)
    return count


if __name__ == "__main__":
    print(sum(check(m) for m in range(2, 17)), "verified")
