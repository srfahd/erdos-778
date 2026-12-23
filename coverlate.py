"""Finite tests of the stopping time and the single late exception."""

from collections import Counter
from copy import deepcopy
from itertools import combinations
import random

from matching_star import edge
from one_repeat import Repeat


class Late(Repeat):
    def __init__(self, n):
        assert n % 2 == 0 and n >= 10
        super().__init__(n)
        self.U = self.leaves - {0, 1}
        self.pool = set(self.U)
        self.spoke = {0: 1}
        self.promised = {1}
        self.blue = {(0, 1)}
        self.triple = set()
        self.late = False

    def img(self, e):
        return edge(*(self.mate[i] for i in e))

    def choices(self):
        opts = sorted(self.available())
        for e in combinations(sorted(self.U), 2):
            if e not in self.red | self.blue and all(set(e) & set(r) for r in self.red):
                opts.append(e)
        return opts

    def settle_triple(self):
        assert not self.triple and len(self.pool) >= 3 and not self.late
        q = min(self.fresh() or [i for i in self.pool if self.sign(i) == 1])
        self.commit(q, q)
        v, w = next((i, j) for i, j in combinations(sorted(self.pool), 2)
                    if self.sign(i) == -self.sign(j))
        self.commit(v, w)
        self.mate.update({v: v, w: w})
        self.triple = {q, v, w}

    def open(self):
        if self.blocks:
            self.force(self.blocks[0])
            self.forced = True
        elif self.splits:
            self.split(*min(self.splits), True)
        else:
            u, v = self.fresh()[:2]
            self.spoke[u] = -1
            self.promised.add(v)
        self.normalize()

    def full(self):
        return self.available() <= self.promised

    def play(self, a):
        if not self.red and not self.late and isinstance(a, int):
            self.spoke[a] = 1
            premised = a in self.promised
            self.promised.discard(a)
            if len(self.available()) == 1:
                if self.available() != {1}:
                    assert self.spoke[1] == 1
                    assert sum(self.spoke.get(i, 0) for i in self.U) == 0
                    return "duality"
                self.late = True
                v, w = next((i, j) for i, j in combinations(sorted(self.U), 2)
                            if self.sign(i) == -self.sign(j))
                self.special = edge(v, w)
                self.blue.add(self.special)
                self.pool -= {v, w}
                self.mate.update({v: v, w: w})
                return
            if premised:
                self.open()
            else:
                self.spoke[min(self.fresh())] = -1
                self.normalize()
            return
        if isinstance(a, int):
            assert not self.late or a == 1
            if a in self.promised:
                self.promised.remove(a)
                self.spoke[a] = 1
            else:
                self.radial(a)
                self.normalize()
                return
        else:
            old = {i for f in self.red for i in f}
            h = set.intersection(set(a), *(set(f) for f in self.red))
            if self.late and not self.red and set(self.special) & set(a):
                w, = set(self.special) & set(a)
                u, = set(a) - {w}
                if self.sign(w) == -1 and self.sign(u) == 1:
                    return self.positive_hit(w, u)
            if not self.late and not self.triple and len(self.pool) == 3:
                self.settle_triple()
            self.assign(a)
            self.red.add(a)
            self.normalize()
            if self.blocks:
                assert not self.late and len(self.red) == 1
                self.open()
                return
            if self.img(a) == a:
                if self.late and all(self.mate[i] == i for i in a):
                    hub, = h
                    return self.saturated(hub)
                assert not self.exception
                if self.late:
                    q = min(i for i in self.pool if self.sign(i) == 1)
                    self.commit(q, q)
                else:
                    if not self.triple:
                        self.settle_triple()
                    q = min(self.triple - old)
                    self.special = tuple(sorted(self.triple - {q}))
                b = edge(min(h or set(a)), q)
                assert b not in self.red | self.blue
                self.exception = a, b
                self.blue.add(b)
                self.normalize()
                return
            if self.late and (h & set(self.special) or not h):
                b = self.img(a)
                assert b not in self.red | self.blue
                self.blue.add(b)
                return
        if self.full():
            return self.finish()
        self.open()

    def finish(self):
        if not self.late and not self.triple:
            self.settle_triple()
        if not self.special:
            self.special = next((i, j) for i, j in combinations(sorted(self.triple), 2)
                                if self.sign(i) == -self.sign(j))
        while self.pool:
            a = min(self.pool)
            b = min((i for i in self.pool if self.sign(i) == -self.sign(a)), default=a)
            self.commit(a, b)
        p = self.mate
        assert len([i for i in self.U if p[i] == i]) == 3
        t = {(0, 1), self.special}
        for e in self.red:
            t.add(self.exception[1] if self.exception and e == self.exception[0]
                  else self.img(e))
        assert not t & self.red and self.blue <= t and len(t) == 2 + len(self.red)
        assert len(self.promised) == len(t - self.blue)
        if self.promised:
            assert all(e not in t - self.blue for e in self.choices() if isinstance(e, tuple))
        occ = self.red | (t - {(0, 1)})
        diff = {self.img(e) for e in occ} ^ occ
        loose = {self.exception[1]} if self.exception else set()
        assert diff == loose | {self.img(g) for g in loose}
        d = Counter({i: self.sign(i) for i in self.U})
        assert sum(d.values()) == 1 and self.sign(1) == 1
        for r in self.red:
            d.update(r)
        for b in t:
            d.subtract(b)
        for z in (-1, 1):
            c = Counter({i: d[i] + d[p[i]] for i in self.U})
            for g in loose:
                for i in g:
                    c[i] += z
                    c[p[i]] -= z
            assert sorted(c.values()) == [-4] + [0] * (len(self.U) - 2) + [2]
        return "late" if self.late else "virtual"

    def positive_hit(self, w, u):
        assert self.available() == {1}
        v, = set(self.special) - {w}
        a = min(i for i in self.pool - {u} if self.sign(i) == 1)
        b = min(i for i in self.pool - {u} if self.sign(i) == -1)
        exterior = self.U - {v, w, u, a, b}
        assert sum(self.sign(i) for i in exterior) == 0
        p = {w: u, u: w, v: v, a: a, b: b}
        d = Counter({i: self.sign(i) for i in p})
        paid = {edge(v, w), edge(a, b)}
        d.update((w, u))
        for e in paid:
            d.subtract(e)
        occ = paid | {edge(w, u)}
        f, g = edge(v, w), edge(v, u)
        assert {edge(p[i], p[j]) for i, j in occ} ^ occ == {f, g}
        for z in (-1, 1):
            t = Counter({i: d[i] + d[p[i]] for i in p})
            for i in f:
                t[i] += z
            for i in g:
                t[i] -= z
            assert sorted(t.values()) == [-4, 0, 0, 0, 2]
        return "positive hit"

    def saturated(self, hub):
        assert self.available() == {1}
        assert len(self.red) == (len(self.U) - 1) // 2
        occ = self.red | (self.blue - {(0, 1)})
        assert occ == {edge(hub, i) for i in self.U if i != hub}
        c = Counter({i: self.sign(i) for i in self.U})
        for r in self.red:
            c.update(r)
        for b in self.blue:
            c.subtract(b)
        assert c[hub] == self.sign(hub)
        q, = [i for i in self.U - set(self.special) if self.mate[i] == i]
        assert c[q] == 2
        v, = set(self.special) - {hub}
        assert c[v] == -1 - c[hub]
        if c[hub] < 0:
            c.subtract((q, v))
            p = self.mate | {q: v, v: q}
            assert all(c[i] + c[p[i]] == 0 for i in self.U - {hub})
            return "exception"
        other = self.U - {q, v, hub}
        assert all(c[i] == -c[self.mate[i]] and c[i] in (-2, 0, 2) for i in other)
        if any(not c[i] for i in other):
            i = min(i for i in other if not c[i])
            p = self.mate | {q: i, i: q, self.mate[i]: self.mate[i]}
            mode = "zeros"
        else:
            i = min(i for i in other if c[i] == 2)
            j = self.mate[i]
            p = self.mate | {q: i, i: j, j: q}
            mode = "cycle"
        c.subtract((q, i))
        g = edge(q, i)
        f = edge(p[q], p[i])
        for sign in (-1, 1):
            d = Counter({p[k]: c[k] + c[p[k]] for k in self.U - {hub}})
            for k in g:
                d[k] += sign
            for k in f:
                d[k] -= sign
            assert min(d.values()) <= -4 and sum(sorted(d.values())[-2:]) <= 2
        return mode


def exhaust(q, counts, seen):
    key = (tuple(sorted(q.spoke.items())), frozenset(q.promised), frozenset(q.pool),
           tuple(sorted(q.mate.items())), frozenset(q.splits), q.special, q.exception,
           frozenset(q.red), frozenset(q.blue), frozenset(q.triple), q.late)
    if key in seen:
        return
    seen.add(key)
    for a in q.choices():
        if not q.red and not q.late and a in q.fresh() and a != min(q.fresh()):
            continue
        u = deepcopy(q)
        outcome = u.play(a)
        assert q.spoke.items() <= u.spoke.items() and q.red <= u.red and q.blue <= u.blue
        if outcome:
            counts[outcome] += 1
        else:
            assert u.available()
            exhaust(u, counts, seen)


if __name__ == "__main__":
    rng = random.Random(778)
    counts, seen = Counter(), set()
    for n in range(10, 30, 2):
        for k in range(200):
            q = Late(n)
            while True:
                ops = q.choices()
                leaf = [a for a in ops if isinstance(a, tuple)]
                interest = [a for a in leaf if q.mate.get(a[0]) == a[1]]
                if len(q.red) == 2:
                    interest.extend(a for a in leaf if not set.intersection(
                        set(a), *(set(e) for e in q.red)))
                if k < 60 and not q.red and not q.late:
                    pick = sorted(q.available() - {1})
                else:
                    pick = (interest or leaf or ops) if rng.randrange(3) else ops
                result = q.play(rng.choice(pick))
                if result:
                    counts[result] += 1
                    break
    print("sampled", counts, flush=True)
    counts.clear()
    exhaust(Late(10), counts, seen)
    print("exhaustive", 10, len(seen), counts, flush=True)
