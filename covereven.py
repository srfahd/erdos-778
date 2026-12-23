"""Checks of the auxiliary pair strategy at even order."""

from collections import Counter
from copy import deepcopy
from itertools import combinations
import random

from matching_star import edge
from one_repeat import Repeat


class CoverEven(Repeat):
    def __init__(self, n):
        assert n % 2 == 0 and n >= 10
        super().__init__(n)
        self.U = self.leaves - {0, 1}
        self.pool = set(self.U)
        self.spoke = {0: 1}
        self.blue = {(0, 1)}
        self.limit = (len(self.U) - 3) // 2
        self.start = None

    def image_of(self, e):
        return edge(*(self.mate[i] for i in e))

    def choices(self):
        opts = sorted(self.available())
        hubs = set.intersection(set(self.U), *(set(r) for r in self.red))
        for e in combinations(sorted(self.U), 2):
            if e in self.red or e in self.blue:
                continue
            if len(self.red) < self.limit and set(e) & hubs:
                opts.append(e)
            elif len(self.red) == 2 and not set(e) & hubs and all(set(e) & set(f) for f in self.red):
                opts.append(e)
        return opts

    def count(self):
        return len(self.red) + 2 - len(self.blue)

    def targets(self, p):
        assert not self.blocks and p == self.mate
        t = {(0, 1), self.special}
        for e in self.red:
            if self.exception and e == self.exception[0]:
                t.add(self.exception[1])
                assert self.image_of(e) == e
            else:
                t.add(self.image_of(e))
        assert not t & self.red and self.blue <= t and len(t) == 2 + len(self.red)
        if self.exception:
            assert self.image_of(self.exception[1]) not in self.red | t
        return t

    def activate(self, a):
        if isinstance(a, int):
            self.spoke[a] = 1
            self.start = "xt" if a == 1 else "last U"
            r = ()
        else:
            self.start = "inside"
            r = a
        if 1 not in self.spoke:
            self.promised.add(1)
        self.special = next((i, j) for i, j in combinations(sorted(self.U - set(r)), 2)
                            if self.sign(i) == -self.sign(j))
        v, w = self.special
        self.mate.update({v: v, w: w})
        self.pool -= {v, w}
        if not self.sign(v):
            self.splits.add(self.special)
        self.normalize()
        if r:
            self.assign(r)
            self.red.add(r)
            if self.blocks:
                self.forced = True
                return self.force(self.blocks[0])
        self.blue.add(self.special)

    def interruption(self, r):
        old = {i for f in self.red for i in f}
        self.assign(r)
        self.red.add(r)
        if self.blocks:
            assert len(self.red) == 1
            self.forced = True
            return self.force(self.blocks[0])
        b = self.image_of(r)
        if b == r:
            assert not self.exception and self.pool, (r, vars(self))
            q = min(self.fresh() or [i for i in self.pool if self.sign(i) == 1])
            self.commit(q, q)
            a = min(old & set(r))
            b = edge(a, q)
            self.exception = r, b
        assert b not in self.blue | self.red
        self.blue.add(b)

    def play(self, a):
        if not self.special:
            if isinstance(a, int) and a != 1 and len(self.available()) > 2:
                self.spoke[a] = 1
                self.spoke[min(self.available() - {1})] = -1
                return False
            self.activate(a)
        elif isinstance(a, int):
            self.spoke_turn(a)
        else:
            self.interruption(a)
        self.normalize()
        t = self.targets(self.mate)
        if self.available():
            assert sum(self.spoke.values()) == 2 - self.count()
            assert len(self.promised) + len(self.fresh()) % 2 == 1 + self.count()
            assert all(e not in t - self.blue for e in self.choices() if isinstance(e, tuple))
            return False
        assert self.count() == 0 and not self.splits
        assert sum(self.spoke.values()) == 3 and self.spoke[1] == 1
        while self.pool:
            a = min(self.pool)
            b = min((i for i in self.pool if self.sign(i) == -self.sign(a)), default=a)
            self.commit(a, b)
        p = self.mate
        assert self.targets(p) == self.blue
        assert len([i for i in self.U if p[i] == i]) == 3
        occ = self.red | (self.blue - {(0, 1)})
        diff = {self.image_of(e) for e in occ} ^ occ
        loose = {self.exception[1]} if self.exception else set()
        assert diff == loose | {self.image_of(g) for g in loose}
        d = Counter(self.spoke)
        for r in self.red:
            d.update(r)
        for b in self.blue:
            d.subtract(b)
        for z in (-1, 1):
            c = Counter({i: d[i] + d[p[i]] for i in self.U})
            for g in loose:
                for i in g:
                    c[i] += z
                    c[p[i]] -= z
            assert sorted(c.values()) == [-4] + [0] * (len(self.U) - 2) + [2]
        return True

    def report(self, counts):
        counts[self.start] += 1
        counts["terminal"] += 1
        if self.forced:
            counts["block"] += 1
        if self.exception:
            counts["fixed"] += 1
        if self.red and not set.intersection(*(set(r) for r in self.red)):
            counts["triangle"] += 1


def exhaust(q, counts, seen):
    key = (tuple(sorted(q.spoke.items())), frozenset(q.promised), frozenset(q.pool),
           tuple(sorted(q.mate.items())), frozenset(q.splits), q.special, q.exception,
           frozenset(q.red), frozenset(q.blue), q.start, q.forced)
    if key in seen:
        return
    seen.add(key)
    for a in q.choices():
        # Before activation all remaining undecided U labels are interchangeable.
        if (not q.special and isinstance(a, int) and a != 1
                and a != min(q.available() - {1})):
            continue
        u = deepcopy(q)
        complete = u.play(a)
        assert q.spoke.items() <= u.spoke.items() and q.red <= u.red and q.blue <= u.blue
        if complete:
            u.report(counts)
        else:
            exhaust(u, counts, seen)


if __name__ == "__main__":
    rng = random.Random(778)
    counts = Counter()
    for n in range(10, 30, 2):
        for k in range(100):
            q = CoverEven(n)
            while True:
                ops = q.choices()
                leaf = [a for a in ops if isinstance(a, tuple)]
                interest = [a for a in leaf if q.mate.get(a[0]) == a[1]]
                if len(q.red) == 2:
                    interest.extend(a for a in leaf if not set.intersection(
                        set(a), *(set(e) for e in q.red)))
                choice = rng.choice((interest or leaf or ops) if rng.randrange(3) else ops)
                if q.play(choice):
                    break
            q.report(counts)
    print("sampled", counts, flush=True)
    counts, seen = Counter(), set()
    exhaust(CoverEven(10), counts, seen)
    print("exhaustive", 10, len(seen), counts, flush=True)
