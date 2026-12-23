"""Finite checks for the two separated leaves and one unrestricted hub."""

from collections import Counter
from copy import deepcopy
from itertools import combinations
import random

from matching_star import edge
from one_repeat import Repeat


class CoverHub(Repeat):
    def __init__(self, n):
        assert n % 2 == 1 and n >= 7
        super().__init__(n)
        self.U = self.leaves - {0, 1}
        self.pool = set(self.U)
        self.spoke = {0: 1}
        self.promised = {1}
        self.blue = {(0, 1)}
        self.mate = {0: 1, 1: 0}
        self.fixed = set()
        self.corrections = []
        self.mode = "ordinary"
        self.first = {}

    def image_of(self, e):
        return edge(*(self.mate[i] for i in e))

    def choices(self):
        opts = sorted(self.available())
        c = Counter(i for r in self.red for i in r)
        for e in combinations(sorted(self.U), 2):
            if e in self.red or e in self.blue:
                continue
            if sum(d + (v in e) >= 2 for v, d in c.items()) <= 1:
                opts.append(e)
        return opts

    def targets(self, p):
        assert not self.blocks and p == self.mate
        loose = set(self.corrections)
        t = {(0, 1)} | (self.blue & (self.fixed | loose))
        for r in self.red - self.fixed - loose:
            b = self.image_of(r)
            assert b != r
            if b not in self.red:
                t.add(b)
            elif r < b:
                i, j = r
                assert len(set(r + b)) == 4
                self.repaired = True
                t.update([edge(i, p[j]), edge(j, p[i])])
        assert len(t) == 1 + len(self.red) and t >= self.blue and not t & self.red
        if self.mode != "complete":
            assert all(self.image_of(g) not in self.red | t for g in loose)
        return t

    def interruption(self, r):
        old = set(self.first)
        pool_edge = set(r) == self.pool
        if pool_edge:
            self.commit(*r)
        else:
            self.assign(r)
        self.red.add(r)
        for i in r:
            self.first.setdefault(i, min(set(r) - {i}))
        if self.blocks:
            self.forced = True
            return self.force(self.blocks[0])
        if self.mode == "pool" and r == self.image_of(self.corrections[0]):
            a, z = self.corrections.pop()
            # Pool vertices need not have the smaller labels.
            if not any(a in f for f in self.fixed):
                a, z = z, a
            b = edge(self.mate[a], z)
            self.mode = "capture"
        elif self.image_of(r) == r:
            self.fixed.add(r)
            if self.corrections:
                assert len(self.corrections) == 1 and self.mode != "capture"
                g = self.corrections[0]
                a, s = sorted(g, key=lambda x: not any(
                    x in f for f in self.fixed - {r}))
                if self.mode == "prevent":
                    b = edge(min(r), self.mate[s])
                    self.mode = "prevent twice"
                elif s in r:
                    b = self.image_of(g)
                    self.mode = "complete"
                else:
                    b = edge(self.mate[a], min(r))
                    self.mode = "twice"
            elif pool_edge:
                b = edge(min(r), min(old))
                self.mode = "pool"
            else:
                a, = old & set(r)
                b = edge(a, self.mate[self.first[a]])
                self.mode = "assigned"
        else:
            if not self.corrections and set(r) & old:
                v, = set(r) & old
                z, = set(r) - old
                if edge(v, self.mate[z]) in self.red and self.mate[v] not in old:
                    b = edge(v, self.mate[v])
                    self.fixed.add(b)
                    self.mode = "prevent"
                    self.corrections.append(r)
                    assert b not in self.red | self.blue
                    self.blue.add(b)
                    return
            return self.pay()
        assert b not in self.red | self.blue
        self.blue.add(b)
        self.corrections.append(b)

    def play(self, a):
        if isinstance(a, int):
            self.spoke_turn(a)
        else:
            self.interruption(a)
        self.normalize()
        self.targets(self.mate)
        assert not self.blocks
        assert len(self.promised) == 1 + self.count() - int(not self.available())
        if self.available():
            assert sum(self.spoke.values()) == 1 - self.count()
            return False
        assert self.count() == 0 and not self.splits
        assert sum(self.spoke.values()) == 2 and self.spoke[1] == 1
        while self.pool:
            a = min(self.pool)
            b = min(i for i in self.pool if self.sign(i) == -self.sign(a))
            self.commit(a, b)
        p = self.mate
        assert self.targets(p) == self.blue
        occ = self.red | self.blue
        assert len(self.U) * (len(self.U) - 1) // 2 - len(occ) + 1 >= 2
        diff = {self.image_of(e) for e in occ} ^ occ
        loose = set(self.corrections) if self.mode != "complete" else set()
        assert diff == loose | {self.image_of(e) for e in loose}
        d = Counter(self.spoke)
        for r in self.red:
            d.update(r)
        for b in self.blue:
            d.subtract(b)
        for sign in (-1, 1):
            c = Counter({i: d[i] + d[p[i]] for i in self.U})
            if len(loose) == 2:
                g, f = self.corrections
                c.update(self.image_of(g))
                c.subtract(f)
                for i in self.image_of(f):
                    c[i] += sign
                for i in g:
                    c[i] -= sign
            elif loose:
                g, = loose
                for i in g:
                    c[i] += sign
                    c[p[i]] -= sign
            assert sum(sorted(c.values())[-2:]) <= 2
        return True


def exhaust(q, counts, seen):
    key = (tuple(sorted(q.spoke.items())), frozenset(q.promised), frozenset(q.pool),
           tuple(sorted(q.mate.items())), frozenset(q.splits), frozenset(q.fixed),
           frozenset(q.red), frozenset(q.blue), tuple(q.corrections), q.mode,
           tuple(sorted(q.first.items())))
    if key in seen:
        return
    seen.add(key)
    for a in q.choices():
        u = deepcopy(q)
        complete = u.play(a)
        assert q.spoke.items() <= u.spoke.items() and q.red <= u.red and q.blue <= u.blue
        if complete:
            counts[u.mode] += 1
        else:
            exhaust(u, counts, seen)


if __name__ == "__main__":
    counts, seen = Counter(), set()
    exhaust(CoverHub(7), counts, seen)
    print("exhaustive", 7, len(seen), sum(counts.values()), counts, flush=True)
    rng = random.Random(778)
    counts.clear()
    events = Counter()
    for n in (9, 11, 13, 15, 17, 19, 21, 23, 25, 27):
        for k in range(150):
            q = CoverHub(n)
            while True:
                ops = q.choices()
                leaf = [x for x in ops if isinstance(x, tuple)]
                interest = [x for x in leaf if q.mate.get(x[0]) == x[1]]
                if q.pool and len(q.pool) == 2 and tuple(sorted(q.pool)) in leaf:
                    interest.append(tuple(sorted(q.pool)))
                if q.mode == "pool":
                    interest.extend(x for x in leaf if x == q.image_of(q.corrections[0]))
                pick = (interest or leaf or ops) if rng.randrange(5) else ops
                if q.play(rng.choice(pick)):
                    break
            counts[q.mode] += 1
            if q.forced:
                events["forced"] += 1
            if q.repaired:
                events["repaired"] += 1
    print("sampled", sum(counts.values()), counts, events)
