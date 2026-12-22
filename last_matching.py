"""Check the modified odd-order construction up to the residual comparison."""

from collections import Counter
from copy import deepcopy
from itertools import combinations
import random

from matching_star import Play, edge


class FullOdd(Play):
    def __init__(self, n):
        self.ending = ""
        self.extra_red = set()
        self.extra_blue = set()
        self.special = None
        self.special_due = set()
        self.preempted = False
        super().__init__(n)

    def normalize(self):
        t = Counter(self.sign(v) for v in self.pool)
        assert not t[0] % 2 and t[1] == t[-1]

    def count_due(self):
        return len(self.due) + len(self.special_due)

    def possible(self):
        for p in super().possible():
            if self.special is None:
                yield p
            else:
                a, b, i, j = self.special
                for c, d in ((i, j), (j, i)):
                    yield p | {a: a, d: d, b: c, c: b}

    def split(self, i, j, open_blue):
        super().split(i, j, open_blue)
        if self.special is not None and edge(i, j) == self.special[2:]:
            a, b, *_ = self.special
            c, d = (i, j) if self.sign(a) == 1 else (j, i)
            self.mate.update({a: a, d: d, b: c, c: b})
            self.special = None

    def resolve(self, r):
        for block in self.blocks:
            if set(block) & set(r):
                self.force(block)
                return
        assert self.special and set(r) & set(self.special)
        self.split(*self.special[2:], True)

    def six(self, r):
        a, b = r
        u, v = sorted(self.pool)
        self.pool.clear()
        self.mate.update({u: v, v: u})
        self.promised.update([u, v])
        self.extra_blue.add(edge(u, v))
        self.blue.add(edge(u, v))
        self.due.add(r)
        if a in self.mate:
            self.ending = "six"
            d = self.mate[a]
            self.mate.update({a: a, d: d})
        else:
            self.ending = "shortage"
            h = next(block for block in self.blocks if a in block)
            assert set(h[:2]) == set(r)
            self.blocks.remove(h)
            self.special = (a, b, *h[2:])

    def two(self, r):
        u, v = r
        self.commit(u, v)
        i, j = min(self.splits)
        self.split(i, j, True)
        s, t = j, self.mate[j]
        self.ending = "two" if t == i else "block"
        assert self.sign(t) == 1 and self.sign(s) == -1
        del self.spoke[s]
        self.promised.add(s)
        self.extra_red.add(r)
        self.extra_blue.update([edge(u, s), edge(v, t)])
        self.blue.add(edge(u, s))
        self.special_due.add(edge(v, t))

    def interruption(self, r):
        self.red.add(r)
        before = len(self.pool)
        if before == 2 and set(r) == self.pool:
            return self.two(r)
        self.assign(r)
        if len(self.pool) == 2 and len(self.fresh()) == 2:
            if before == 6:
                return self.six(r)
            assert before == 4
            self.preempted = True
            i, j = self.fresh()
            self.spoke[i] = -1
            self.promised.add(j)
            self.due.add(r)
            return
        targets = self.image(r)
        assert not targets & (self.red | self.blue)
        if len(targets) == 1:
            self.blue.update(targets)
        else:
            self.due.add(r)
            self.resolve(r)

    def radial(self, i):
        if i not in self.promised:
            return super().radial(i)
        self.promised.remove(i)
        self.spoke[i] = 1
        if self.special_due:
            self.blue.add(self.special_due.pop())
            return
        for r in sorted(self.due):
            targets = self.image(r)
            if len(targets) == 1:
                self.blue.update(targets)
                self.due.remove(r)
                return
        if self.due:
            self.resolve(min(self.due))
        elif self.splits:
            self.split(*min(self.splits), True)
        else:
            assert self.ending and not self.available()

    def play(self, a):
        if isinstance(a, int):
            self.radial(a)
        else:
            self.interruption(a)
        self.normalize()
        assert len(self.pool) != 2 or not self.fresh()
        rv = {v for r in self.red for v in r}
        assert len(rv) == 2 * len(self.red)
        assert not self.red & self.blue
        assert len(self.promised) == self.count_due() + int(
            bool(self.ending and self.available())
        )
        for p in self.possible():
            img = lambda r: edge(*(p[v] for v in r))
            assert all(p[p[i]] == i for i in p)
            assert self.leaves - p.keys() == self.pool
            payments = {img(r) for r in self.due} | self.special_due
            assert len(payments) == self.count_due()
            assert not payments & (self.red | self.blue)
            assert all(rv.intersection(e) for e in payments)
            assert {img(r) for r in self.red - self.extra_red} | self.extra_blue == (
                self.blue | payments
            )
            occ = self.red | self.blue | payments
            assert {img(e) for e in occ} == occ
            if self.ending:
                for e in combinations(sorted(self.leaves - rv), 2):
                    if e in self.blue:
                        continue
                    assert img(e) != e and img(e) not in occ
                    assert (rv | set(e)).intersection(img(e))
        if self.ending:
            if self.available():
                return False
            assert sum(self.spoke.values()) == 2
            assert not self.count_due() and not self.splits
        else:
            if self.fresh() or self.splits:
                return False
            assert sum(self.sign(i) for i in self.leaves) == 0
            while self.pool:
                x = min(self.pool)
                y = min(v for v in self.pool if self.sign(v) == -self.sign(x))
                self.commit(x, y)
        assert not self.blocks and not self.special
        p = self.mate
        d = Counter({i: self.sign(i) for i in self.leaves})
        for e in self.red:
            d.update(e)
        for e in self.blue | payments:
            d.subtract(e)
        defects = sorted(d[i] + d[p[i]] for i in self.leaves)
        if self.ending:
            assert sum(defects[-2:]) <= 2
        else:
            assert not any(defects)
        return True


def exhaust(p, c):
    for a in p.choices():
        q = deepcopy(p)
        if q.play(a):
            c[q.ending or ("preemption" if q.preempted else "ordinary")] += 1
        else:
            exhaust(q, c)


if __name__ == "__main__":
    for n in (5, 7):
        c = Counter()
        exhaust(FullOdd(n), c)
        print("exhaustive", n, c, flush=True)
    rng = random.Random(778)
    for n in (9, 11, 13, 17, 21, 27):
        c = Counter()
        for _ in range(400):
            q = FullOdd(n)
            while not q.play(rng.choice(q.choices())):
                pass
            c[q.ending or ("preemption" if q.preempted else "ordinary")] += 1
        print("sampled", n, c, flush=True)
