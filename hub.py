"""One leaf may repeat arbitrarily. No bound on interruptions at odd order."""

from collections import Counter
from copy import deepcopy
from itertools import combinations
import random

from matching_star import edge
from one_repeat import Repeat


def img(r, p):
    return edge(*(p[i] for i in r))


class Hub(Repeat):
    def __init__(self, n):
        super().__init__(n)
        if self.odd:
            self.limit = n - 2
        self.second = None
        self.mode = "normal"

    def choices(self):
        opts = sorted(self.available())
        if len(self.red) == self.limit:
            return opts
        deg = Counter(i for r in self.red for i in r)
        for e in combinations(sorted(self.leaves), 2):
            if e in self.red or e in self.blue:
                continue
            if sum(d + (i in e) >= 2 for i, d in deg.items()) <= 1:
                opts.append(e)
        return opts

    def targets(self, p):
        if not self.odd:
            return super().targets(p)
        virtual = self.blue | self.red
        pieces = [x for x in (self.exception, self.second) if x]
        fixed = {e for e, g in pieces}
        loose = {g for e, g in pieces}
        assert fixed <= virtual and loose <= virtual
        assert all(img(e, p) == e for e in fixed)
        t = {self.special} | (self.blue & (fixed | loose))
        if self.mode == "reverse":
            g = self.exception[1]
            a, s = sorted(g, key=lambda x: x in self.special)
            t |= {edge(self.mate[a], s), edge(a, self.mate[s])}
        for r in self.red - fixed - loose:
            b = img(r, p)
            assert b != r
            if b not in self.red:
                t.add(b)
            elif r < b:
                i, j = r
                assert len(set(r + b)) == 4
                self.repaired = True
                t.update([edge(i, p[j]), edge(j, p[i])])
        assert len(t) == 1 + len(self.red) and t >= self.blue and not t & self.red
        assert all(img(g, p) not in self.red | t for g in loose)
        return t

    def direct(self, r, b):
        assert b not in self.red | self.blue and b != r
        self.red.add(r)
        self.blue.add(b)

    def interruption(self, r):
        if not self.odd:
            return super().interruption(r)
        deg = Counter(i for e in self.red for i in e)
        if set(r) == self.pool:
            self.commit(*r)
        if self.exception:
            fixed, g = self.exception
            a, s = sorted(g, key=lambda x: x in self.special)
            ap, t = self.mate[a], self.mate[s]
            if self.mode == "normal" and r in (edge(ap, t), edge(ap, s)):
                assert not self.second
                self.direct(r, edge(ap, s if s not in r else t))
                self.exception = fixed, edge(ap, s)
                self.mode = "reverse" if s in r else "capture"
                return
            if self.mate.get(r[0]) == r[1]:
                assert not self.second and self.mode in ("normal", "prevent")
                b = edge(r[0], t if self.mode == "prevent" else ap)
                self.direct(r, b)
                self.second = r, b
                return
        if not self.exception and set(r) & set(self.special):
            v, z = sorted(r, key=lambda x: x in self.special)
            zp = self.mate[z]
            if edge(v, zp) in self.red:
                assert v in self.mate
                vp = self.mate[v]
                if not deg[vp]:
                    b = edge(v, vp)
                    self.direct(r, b)
                    self.exception = b, r
                    self.mode = "prevent"
                    return
        for v in r:
            special_contact = v not in self.pool and bool(set(r) & set(self.special))
            if ((deg[v] or special_contact) and v not in self.mate
                    and r not in self.image_after_assignment(r)):
                # If r can be fixed the inherited method resolves it instead.
                self.assign(r)
                self.red.add(r)
                self.force(next(b for b in self.blocks if v in b))
                return
        return super().interruption(r)

    def image_after_assignment(self, r):
        if any(i in self.pool for i in r):
            return set()
        return self.image(r)

    def play(self, a):
        if not self.odd:
            return super().play(a)
        if not self.special:
            self.initialize(a)
        elif isinstance(a, int):
            self.spoke_turn(a)
        else:
            self.interruption(a)
        self.normalize()
        assert self.count() >= 0
        for p in self.possible():
            self.targets(p)
        if self.available():
            assert sum(self.spoke.values()) == 1 - self.count()
            return False
        assert self.count() == 0 and sum(self.spoke.values()) == 2
        while self.pool:
            a = min(self.pool)
            b = next(i for i in self.pool if self.sign(i) == -self.sign(a))
            self.commit(a, b)
        p = self.mate
        assert self.targets(p) == self.blue
        d = Counter(self.spoke)
        for r in self.red:
            d.update(r)
        for b in self.blue:
            d.subtract(b)
        occ = self.red | self.blue
        diff = {img(e, p) for e in occ} ^ occ
        loose = {x[1] for x in (self.exception, self.second) if x}
        assert diff == loose | {img(e, p) for e in loose}
        for sign in (-1, 1):
            c = Counter({i: d[i] + d[p[i]] for i in self.leaves})
            if self.second:
                g, f = self.exception[1], self.second[1]
                for i in img(g, p):
                    c[i] += 1
                for i in f:
                    c[i] -= 1
                for i in img(f, p):
                    c[i] += sign
                for i in g:
                    c[i] -= sign
            elif self.exception:
                g = self.exception[1]
                for i in g:
                    c[i] += sign
                for i in img(g, p):
                    c[i] -= sign
            assert sum(sorted(c.values())[-2:]) <= 2
        return True


def exhaust(q, counts, seen):
    key = (tuple(sorted(q.spoke.items())), frozenset(q.promised), frozenset(q.pool),
           tuple(sorted(q.mate.items())), tuple(q.blocks), frozenset(q.splits),
           frozenset(q.red), frozenset(q.blue), q.exception, q.second, q.special, q.mode)
    if key in seen:
        return
    seen.add(key)
    for a in q.choices():
        u = deepcopy(q)
        complete = u.play(a)
        assert q.spoke.items() <= u.spoke.items() and q.red <= u.red and q.blue <= u.blue
        assert len(u.red) + sum(v == 1 for v in u.spoke.values()) == (
            len(u.blue) + sum(v == -1 for v in u.spoke.values()) + int(complete))
        if complete:
            counts[u.mode, bool(u.second)] += 1
        else:
            exhaust(u, counts, seen)


if __name__ == "__main__":
    q = Hub(11)
    for move in [2, (0, 1), 6, (6, 7), (2, 8), (3, 8)]:
        assert move in q.choices()
        q.play(move)
    assert 8 in q.mate

    for n in (7, 8):
        counts, seen = Counter(), set()
        exhaust(Hub(n), counts, seen)
        print("exhaustive", n, len(seen), sum(counts.values()), counts, flush=True)
    rng = random.Random(778)
    counts.clear()
    for n in (9, 10, 11, 12, 13, 14, 17, 18, 19, 20, 25, 26):
        for k in range(150):
            q = Hub(n)
            while True:
                ops = q.choices()
                leaf = [x for x in ops if isinstance(x, tuple)]
                interest = [x for x in leaf if q.mate.get(x[0]) == x[1]]
                if q.pool and len(q.pool) == 2 and tuple(sorted(q.pool)) in leaf:
                    interest.append(tuple(sorted(q.pool)))
                if q.special:
                    interest.extend(x for x in leaf if set(x) & set(q.special))
                if q.exception:
                    y = img(q.exception[1], q.mate)
                    if y in leaf:
                        interest.append(y)
                if q.play(rng.choice((interest or leaf or ops) if rng.randrange(5) else ops)):
                    break
            counts[q.mode, bool(q.second)] += 1
    print("sampled", sum(counts.values()), counts)
