"""Finite checks for the adaptive matching construction."""

from copy import deepcopy
from itertools import combinations
from collections import Counter
import random


def edge(x, y):
    return min(x, y), max(x, y)


class Play:
    def __init__(self, n):
        self.leaves = set(range(n - 1))
        self.spoke = {0: 1, 1: -1}
        self.promised = set()
        self.pool = set(self.leaves)
        self.mate = {}
        self.blocks = []
        self.splits = set()
        self.red = set()
        self.blue = set()
        self.due = set()
        self.normalize()

    def available(self):
        return self.leaves - self.spoke.keys()

    def sign(self, i):
        return 1 if i in self.promised else self.spoke.get(i, 0)

    def fresh(self):
        return sorted(i for i in self.pool if self.sign(i) == 0)

    def normalize(self):
        f = self.fresh()
        if len(f) == 1:
            self.promised.add(f[0])
        t = Counter(self.sign(v) for v in self.pool)
        if self.pool:
            assert (t[0] % 2 and t[1] == t[-1]) or (not t[0] and t[1] == t[-1] + 1)

    def commit(self, i, j):
        if i == j:
            if not self.sign(i):
                self.promised.add(i)
            assert self.sign(i) == 1
        elif not self.sign(i):
            assert not self.sign(j)
            self.splits.add(edge(i, j))
        else:
            assert self.sign(i) == -self.sign(j)
        self.pool -= {i, j}
        self.mate[i] = j
        self.mate[j] = i

    def assign(self, r):
        new = sorted(self.pool.intersection(r))
        if not new:
            return
        if len(self.pool) == 1:
            (x,) = new
            return self.commit(x, x)
        if len(self.pool) == 3 and len(new) == 2:
            x, y = new
            if self.sign(x) == -1:
                x, y = y, x
            self.commit(x, x)
            return self.commit(y, min(self.pool - {y}))
        spare = self.pool - set(new)
        for i in new:
            if sum(self.sign(j) == -self.sign(i) for j in spare) < sum(
                self.sign(j) == self.sign(i) for j in new
            ):
                assert len(new) == 2
                t = sorted(j for j in spare if bool(self.sign(j)) != bool(self.sign(i)))
                if not self.sign(i):
                    a = min(j for j in t if self.sign(j) == 1)
                    b = min(j for j in t if self.sign(j) == -1)
                    c, d = new
                else:
                    a, b = sorted(new, key=lambda j: -self.sign(j))
                    c, d = t[:2]
                self.blocks.append((a, b, c, d))
                self.pool -= {a, b, c, d}
                self.splits.add(edge(c, d))
                return
        for i in new:
            j = min(k for k in spare if self.sign(k) == -self.sign(i))
            self.commit(i, j)
            spare.remove(j)

    def possible(self):
        def rec(t, p):
            if t == len(self.blocks):
                yield p
                return
            a, b, c, d = self.blocks[t]
            for i, j in [(c, d), (d, c)]:
                yield from rec(t + 1, p | {a: i, b: j, i: a, j: b})

        yield from rec(0, self.mate)

    def image(self, r):
        return {edge(p[r[0]], p[r[1]]) for p in self.possible()}

    def split(self, i, j, open_blue):
        self.splits.remove(edge(i, j))
        assert not self.sign(i) and not self.sign(j)
        if open_blue:
            self.promised.add(i)
        else:
            self.spoke[i] = 1
        self.spoke[j] = -1
        for a, b, c, d in self.blocks:
            if edge(i, j) == edge(c, d):
                self.blocks.remove((a, b, c, d))
                self.commit(a, j)
                self.commit(b, i)
                break

    def force(self, block):
        a, b, c, d = block
        self.split(c, d, True)

    def interruption(self, r):
        self.assign(r)
        self.red.add(r)
        goal = self.image(r)
        assert not goal & (self.red | self.blue)
        if len(goal) == 1:
            self.blue.update(goal)
        else:
            self.due.add(r)
            block = next(b for b in self.blocks if set(b) & set(r))
            self.force(block)

    def radial(self, i):
        if i in self.promised:
            self.promised.remove(i)
            self.spoke[i] = 1
            for r in sorted(self.due):
                options = self.image(r)
                if len(options) == 1:
                    self.blue.update(options)
                    self.due.remove(r)
                    return
            if self.due:
                self.force(
                    next(
                        b for b in self.blocks if any(set(b) & set(r) for r in self.due)
                    )
                )
            elif self.splits:
                self.split(*min(self.splits), True)
            elif self.fresh():
                y, z = self.fresh()[:2]
                self.spoke[y] = -1
                self.promised.add(z)
        elif i in self.pool:
            j = min(set(self.fresh()) - {i})
            self.spoke[i] = 1
            self.spoke[j] = -1
        else:
            p = next(x for x in self.splits if i in x)
            self.split(i, min(set(p) - {i}), False)

    def choices(self):
        u = {v for a in self.red for v in a}
        return sorted(self.available()) + sorted(
            set(combinations(sorted(self.leaves - u), 2)) - self.blue
        )

    def play(self, a):
        if isinstance(a, int):
            self.radial(a)
        else:
            self.interruption(a)
        self.normalize()
        redvertices = {v for r in self.red for v in r}
        for p in self.possible():
            img = lambda r: edge(*(p[v] for v in r))
            assert {img(r) for r in self.red - self.due} == self.blue
            assert not self.blue & self.red
            for r in self.due:
                assert img(r) not in self.red | self.blue
                assert redvertices.intersection(img(r))
        if self.available():
            assert sum(self.spoke.values()) == -len(self.due)
            return False
        assert sum(self.spoke.values()) == 1 and not self.due and not self.splits
        assert not self.blocks and not self.promised
        while self.pool:
            x = min(self.pool)
            y = next((v for v in self.pool if self.sign(v) == -self.sign(x)), x)
            self.commit(x, y)
        d = Counter(self.spoke)
        for p in self.red:
            d.update(p)
        for p in self.blue:
            d.subtract(p)
        (h,) = [v for v in self.leaves if self.mate[v] == v]
        d[h] -= 1
        assert all(d[i] + d[self.mate[i]] == 0 for i in self.leaves)
        return True


def exhaust(p, c):
    for a in p.choices():
        q = deepcopy(p)
        if q.play(a):
            c[len(q.red)] += 1
        else:
            exhaust(q, c)


if __name__ == "__main__":
    for n in (4, 6, 8):
        c = Counter()
        exhaust(Play(n), c)
        print(n, c, flush=True)
    rng = random.Random(778)
    for n in (10, 12, 16, 20, 26):
        c = Counter()
        for _ in range(100):
            p = Play(n)
            while not p.play(rng.choice(p.choices())):
                pass
            c[len(p.red)] += 1
        print(n, c, flush=True)
