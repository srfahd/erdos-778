"""Test the one-repeat proof, including all possible unpaid blue targets."""

from collections import Counter
from copy import deepcopy
from itertools import combinations
import random

from matching_star import Play, edge


class Repeat(Play):
    def __init__(self, n):
        self.odd = n % 2 == 1
        self.limit = 1 + (n - 1 - (2 if self.odd else 1)) // 4
        self.special = None
        self.exception = None
        self.repaired = False
        self.forced = False
        super().__init__(n)

    def normalize(self):
        if len(self.pool) % 2:
            super().normalize()
        else:
            t = Counter(self.sign(i) for i in self.pool)
            assert t[1] == t[-1] and t[0] % 2 == 0

    def initialize(self, a):
        if isinstance(a, int):
            self.spoke[a] = 1
            s, t = a, min(set(self.fresh()) - {a})
        else:
            self.red.add(a)
            u, v = a
            f = sorted(set(self.fresh()) - set(a))
            if a == (0, 1):
                s, t = 0, f[0]
                self.promised.add(f[1])
                self.commit(1, f[1])
            elif u < 2:
                s, t = v, f[0]
                self.commit(0, 1)
            else:
                s, t = u, f[0]
                self.commit(v, f[1])
        for i in (s, t):
            if not self.sign(i):
                self.promised.add(i)
        self.pool -= {s, t}
        self.mate.update({s: t, t: s})
        self.special = edge(s, t)
        self.blue.add(self.special)

    def targets(self, p):
        img = lambda r: edge(*(p[i] for i in r))
        t = {self.special} if self.special else set()
        if self.exception:
            t.add(self.exception[1])
        for r in self.red:
            b = img(r)
            if r == b:
                assert self.exception and self.exception[0] == r
            elif b not in self.red:
                t.add(b)
            elif r < b:
                i, j = r
                assert len(set(r + b)) == 4
                t.update([edge(i, p[j]), edge(j, p[i])])
                self.repaired = True
        assert len(t) == len(self.red) + int(self.odd)
        assert not t & self.red and self.blue <= t
        return t

    def count(self):
        return len(self.red) + int(self.odd) - len(self.blue)

    def pay(self):
        opts = set.intersection(*(self.targets(p) for p in self.possible())) - self.blue
        if opts:
            self.blue.add(min(opts))
        else:
            assert self.blocks
            self.force(self.blocks[0])

    def interruption(self, r):
        old = {i for e in self.red for i in e}
        self.red.add(r)
        if len(self.pool) == 2 and set(r) == self.pool:
            assert self.odd and len(self.red) == self.limit
            self.commit(*r)
        else:
            self.assign(r)
        goals = self.image(r)
        if r not in goals:
            self.pay()
        elif len(goals) > 1:
            block = next(b for b in self.blocks if set(r) <= set(b))
            i, j = block[2:]
            p = deepcopy(self)
            p.split(i, j, True)
            if r in p.image(r):
                i, j = j, i
            self.split(i, j, True)
            assert r not in self.image(r)
            self.forced = True
        else:
            assert not self.exception
            a, b = sorted(r, key=lambda x: x not in old)
            if self.odd:
                s, t = self.special
                if edge(a, s) in self.red:
                    s, t = t, s
                g = edge(a, s)
            else:
                h = min(self.fresh() or [i for i in self.pool if self.sign(i) == 1])
                self.commit(h, h)
                g = edge(a, h)
            assert g not in self.red | self.blue
            self.exception = r, g
            self.blue.add(g)

    def spoke_turn(self, a):
        if a not in self.promised:
            return self.radial(a)
        self.promised.remove(a)
        self.spoke[a] = 1
        if self.count():
            self.pay()
        elif self.splits:
            self.split(*min(self.splits), True)
        elif self.fresh():
            u, v = self.fresh()[:2]
            self.spoke[u] = -1
            self.promised.add(v)

    def choices(self):
        opts = sorted(self.available())
        if len(self.red) == self.limit:
            return opts
        deg = Counter(i for r in self.red for i in r)
        for e in combinations(sorted(self.leaves), 2):
            if e in self.red | self.blue:
                continue
            if len(deg.keys() | set(e)) >= 2 * len(self.red) + 1:
                opts.append(e)
        return opts

    def play(self, a):
        if self.odd and not self.special:
            self.initialize(a)
        elif isinstance(a, int):
            self.spoke_turn(a)
        else:
            self.interruption(a)
        self.normalize()
        assert self.count() >= 0
        for p in self.possible():
            t = self.targets(p)
            if self.exception:
                g = self.exception[1]
                assert edge(*(p[i] for i in g)) not in t | self.red
        if self.available():
            assert sum(self.spoke.values()) == int(self.odd) - self.count()
            return False
        assert self.count() == 0 and not self.splits and not self.blocks
        assert sum(self.spoke.values()) == 1 + int(self.odd)
        while self.pool:
            u = min(self.pool)
            v = next((v for v in self.pool if self.sign(v) == -self.sign(u)), u)
            self.commit(u, v)
        p = self.mate
        assert self.targets(p) == self.blue
        occ = self.red | self.blue
        diff = {edge(p[i], p[j]) for i, j in occ} ^ occ
        d = Counter(self.spoke)
        for r in self.red:
            d.update(r)
        for b in self.blue:
            d.subtract(b)
        for sign in (-1, 1):
            c = Counter({i: d[i] + d[p[i]] for i in self.leaves})
            if self.exception:
                g = self.exception[1]
                gg = edge(*(p[i] for i in g))
                assert diff == {g, gg}
                for i in g:
                    c[i] += sign
                    c[p[i]] -= sign
            else:
                assert not diff
            assert sum(sorted(c.values())[-2:]) <= 2
        return True


def exhaust(p, c):
    for a in p.choices():
        q = deepcopy(p)
        if q.play(a):
            c[bool(q.exception), q.repaired, q.forced] += 1
        else:
            exhaust(q, c)


if __name__ == "__main__":
    for n in (7, 8):
        c = Counter()
        exhaust(Repeat(n), c)
        print("exhaustive", n, c, flush=True)
    rng = random.Random(778)
    for n in (9, 10, 11, 12, 16, 17, 22, 23, 30, 31):
        c = Counter()
        for _ in range(250):
            p = Repeat(n)
            while not p.play(rng.choice(p.choices())):
                pass
            c[bool(p.exception), p.repaired, p.forced] += 1
        print("sampled", n, c, flush=True)
