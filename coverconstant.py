"""Finite exact checks of interleaving and the row potential.

For small orders use any lower bound p on the number of eligible centres
and exp(lambda/p)=1+1/(5p), so all calculations are rational.
"""
from fractions import Fraction
from itertools import combinations
from math import isqrt
from random import Random


def trial(n, threshold, mode, seed):
    random = Random(seed)
    vertices = set(range(n))
    free = set(combinations(range(n), 2))
    adjacent = [vertices - {v} for v in range(n)]
    blue = [set() for _ in range(n)]
    s, d, uses = ([0]*n for _ in range(3))
    heavy, completed = set(), set()
    default = None
    forced = False
    p = max(n//3, 1)
    rho = Fraction(5*p + 1, 5*p)
    positive = rho**p
    ch = (positive + 1/positive)/2
    sh = (positive - 1/positive)/2
    W = [Fraction(1) for _ in range(n)]
    Q = isqrt(16*n - 1) + 1
    repairs = row_blues = overlaps = losses = 0

    def play(u, v, change, record):
        nonlocal default, overlaps
        free.remove((min(u, v), max(u, v)))
        adjacent[u].remove(v)
        adjacent[v].remove(u)
        if change == -1:
            blue[u].add(v)
            blue[v].add(u)
        for t in (u, v):
            d[t] += change
            if record:
                s[t] += change
                if s[t] <= -threshold:
                    heavy.add(t)
        if default is not None and not adjacent[default]:
            for t in outsiders - {default}:
                W[t] = w[t]*(positive if t in blue[default] else 1/positive)
            completed.add(default)
            default = None
            assert sum(W[t] for t in vertices-completed) <= predicted <= budget
        assert min(s) >= -threshold - len(heavy)
        assert min(d) >= -threshold - len(heavy) - len(completed) - (default is not None)

    while len(free) >= 2:
        live = [i for i in range(n) if adjacent[i]]
        u = min(live, key=lambda v: s[v])
        if not forced and s[u] < -threshold:
            repairs += 1
            near = [t for t in sorted(adjacent[u]) if uses[t] < Q]
            v = random.choice(near or sorted(adjacent[u]))
            uses[v] += 1
            overlaps += default in (u, v)
            play(u, v, 1, True)
        else:
            if default is None:
                candidates = [i for i in live if len(blue[i])**4 <= n**3]
                if len(candidates) < p:
                    break
                outsiders = vertices - completed
                w = {t: W[t]/rho**len(blue[t] & outsiders) for t in outsiders}
                budget = ch*sum(W[t] for t in outsiders)
                def value(i):
                    return sum(w[t]*(ch + sh*(i in blue[t])) for t in outsiders-{i})
                default = min(candidates, key=value)
                predicted = value(default)
                assert predicted <= budget
                losses += len(blue[default] & outsiders)
                pending = []
            u = default
            v = max(sorted(adjacent[u]), key=w.get)
            pending.append(w[v])
            play(u, v, 1, False)
        choices = sorted(free)
        if mode == 1 and default is not None:
            v = max(sorted(adjacent[default]), key=w.get)
            u = default
        elif mode == 2:
            u, v = min(choices, key=lambda e: s[e[0]] + s[e[1]])
        elif mode == 3 and default is not None:
            other = [(a,b) for a,b in choices if default not in (a,b)]
            u,v = random.choice(other or choices)
        else:
            u, v = random.choice(choices)
        forced = default in (u, v)
        if forced:
            row_blues += 1
            assert pending.pop() >= w[v if u == default else u]
        play(u, v, -1, not forced)
        forced = forced and default is not None
    return (len(completed), row_blues, repairs, overlaps, losses)


if __name__ == '__main__':
    runs = [trial(n, t, mode, 111+n+t+mode)
            for n in (11, 20, 32) for t in (1, 3) for mode in range(4)]
    print(len(runs), *map(sum, zip(*runs)))
