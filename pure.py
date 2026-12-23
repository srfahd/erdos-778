"""Simulate the pairwise-intersecting strategy until the terminal comparison."""

from collections import Counter
from copy import deepcopy
from itertools import combinations
import random

from even_free import Even, img
from matching_star import edge
from hub import Hub


class Pure(Even):
    def __init__(self, n):
        super().__init__(n)
        self.stop = False

    def choices(self):
        opts = sorted(self.available())
        for e in combinations(sorted(self.leaves), 2):
            if e not in self.blue | self.red and all(
                set(r).intersection(e) for r in self.red
            ):
                opts.append(e)
        return opts

    def interruption(self, r):
        if self.mate.get(r[0]) == r[1]:
            assert self.pool
            touched = {i for e in self.red for i in e}
            if set(r) <= touched:
                assert len(self.red) == 2 and not self.exception
                v = min(self.fresh() or [i for i in self.pool if self.sign(i) == 1])
                self.commit(v, v)
                g = edge(v, r[0])
                assert g not in self.blue | self.red
                self.red.add(r)
                self.blue.add(g)
                self.exception = r, g
                return
            return super().interruption(r)
        stop = len(self.pool) == 1 and self.pool.intersection(r)
        self.red.add(r)
        self.assign(r)
        self.normalize()
        goals = self.image(r)
        assert len(goals) == 1 and not goals & (self.red | self.blue)
        if stop:
            self.stop = True
            return
        if self.blocks:
            self.force(self.blocks[0])
        elif self.splits:
            self.split(*min(self.splits), True)
        elif self.fresh():
            u, v = self.fresh()[:2]
            self.spoke[u] = -1
            self.promised.add(v)
        else:
            self.pay()

    def play(self, a):
        if isinstance(a, int):
            self.spoke_turn(a)
        else:
            self.interruption(a)
        self.normalize()
        assert self.count() >= 0
        hubs = self.leaves.copy()
        for r in self.red:
            hubs.intersection_update(r)
        assert hubs or len(self.red) == len(set().union(*self.red)) == 3
        (p,) = self.possible()
        goals = self.targets(p)
        if self.red:
            assert all(
                not all(set(r) & set(e) for r in self.red) for e in goals - self.blue
            )
            if self.exception:
                g = img(self.exception[1], p)
                assert not all(set(r) & set(g) for r in self.red)
        if self.stop:
            assert not self.exception and not self.splits and not self.pool
            assert self.available() == self.promised
            assert len(self.promised) == self.count() >= 1
            c = Counter({i: self.sign(i) for i in self.leaves})
            assert sum(c.values()) == 1
            for r in self.red:
                c.update(r)
            for b in goals:
                c.subtract(b)
            (q,) = [v for v in p if p[v] == v]
            c[q] -= 1
            assert all(c[i] + c[p[i]] == 0 for i in self.leaves)
            assert {img(e, p) for e in self.red} == goals
            return True
        if self.available():
            assert sum(self.spoke.values()) == -self.count()
            return False
        return self.ordinary_end()


class OddPure(Hub):
    choices = Pure.choices

    def __init__(self, n):
        super().__init__(n)
        self.stop = False

    def interruption(self, r):
        T = set().union(*self.red, r)
        if len(self.red) != 2 or len(T) != 3:
            return super().interruption(r)
        assert not self.second and self.mode == "normal"
        # A previous fixed edge or a new one on the third move.
        fixed = (
            self.exception[0]
            if self.exception
            else (r if self.mate.get(r[0]) == r[1] else None)
        )
        if fixed is None or not T.intersection(self.special):
            if fixed == r:
                g = edge(r[0], self.special[0])
                self.direct(r, g)
                self.exception = r, g
                return
            return super().interruption(r)
        if self.exception:
            assert img(self.exception[1], self.mate) == r
        # The special pair is occupied by one of the triangle vertices.
        # Form a separate ordinary pair from two unused leaves.
        a = min(self.pool)
        b = next(j for j in self.pool if j != a and self.sign(j) == -self.sign(a))
        self.commit(a, b)
        g = edge(fixed[0], a)
        self.direct(r, g)
        self.exception = fixed, g


def dfs(q, counts, seen):
    key = (
        tuple(sorted(q.spoke.items())),
        frozenset(q.promised),
        frozenset(q.pool),
        tuple(sorted(q.mate.items())),
        tuple(q.blocks),
        frozenset(q.splits),
        frozenset(q.red),
        frozenset(q.blue),
        q.exception,
        q.special,
        q.mode if q.odd else None,
    )
    if key in seen:
        return
    seen.add(key)
    for a in q.choices():
        u = deepcopy(q)
        complete = u.play(a)
        assert (
            q.spoke.items() <= u.spoke.items() and q.red <= u.red and q.blue <= u.blue
        )
        assert len(u.red) + sum(v == 1 for v in u.spoke.values()) == (
            len(u.blue) + sum(v == -1 for v in u.spoke.values()) + int(complete)
        )
        if complete:
            triangle = len(u.red) == len(set().union(*u.red)) == 3
            counts[u.stop, bool(u.exception), triangle] += 1
        else:
            dfs(u, counts, seen)


if __name__ == "__main__":
    for n in (7, 8):
        counts, seen = Counter(), set()
        dfs(OddPure(n) if n % 2 else Pure(n), counts, seen)
        print("exhaustive", n, len(seen), sum(counts.values()), counts, flush=True)
    rng = random.Random(778)
    counts.clear()
    for n in range(9, 25):
        for k in range(150):
            q = OddPure(n) if n % 2 else Pure(n)
            while True:
                ops = q.choices()
                leaf = [e for e in ops if isinstance(e, tuple)]
                if q.play(rng.choice((leaf or ops) if rng.randrange(5) else ops)):
                    break
            counts[q.stop, bool(q.exception)] += 1
    print("sampled", sum(counts.values()), counts)
