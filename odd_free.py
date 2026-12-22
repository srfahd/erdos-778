from one_repeat import Repeat
from matching_star import edge
from collections import Counter
import random


class OddFree(Repeat):
    def __init__(self, n):
        assert n % 2 == 1
        super().__init__(n)
        self.limit = (n - 1) // 2
        self.second = None
        self.captured = False

    def targets(self, p):
        img = lambda e: edge(*(p[i] for i in e))
        t = {self.special}
        if self.exception:
            t.add(self.exception[1])
        if self.second:
            t.add(self.second[1])
        for r in self.red:
            b = img(r)
            if r == b:
                assert r in {x[0] for x in (self.exception, self.second) if x}
            elif b not in self.red:
                t.add(b)
            elif r < b:
                i, j = r
                assert len(set(r + b)) == 4
                self.repaired = True
                t.update([edge(i, p[j]), edge(j, p[i])])
        assert len(t) == 1 + len(self.red) and t >= self.blue and not t & self.red
        for x in (self.exception, self.second):
            if x:
                assert img(x[1]) not in self.red | t
        return t

    def interruption(self, r):
        if len(self.pool) == 2 and set(r) == self.pool:
            self.commit(*r)
        if self.exception:
            fixed, g = self.exception
            a, s = sorted(g, key=lambda x: x not in fixed)
            b, t = self.mate[a], self.mate[s]
            if r == edge(b, t):
                assert not self.second and not self.captured
                self.red.add(r)
                self.exception = fixed, edge(b, s)
                self.blue.add(edge(b, s))
                self.captured = True
                return
            if r[0] in self.mate and self.mate[r[0]] == r[1]:
                assert not self.second and not self.captured
                self.red.add(r)
                self.second = r, edge(b, r[0])
                self.blue.add(edge(b, r[0]))
                return
        return super().interruption(r)

    def play(self, a):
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
        img = lambda r: edge(*(p[i] for i in r))
        d = Counter(self.spoke)
        for r in self.red:
            d.update(r)
        for b in self.blue:
            d.subtract(b)
        for sign in (-1, 1):
            c = Counter({i: d[i] + d[p[i]] for i in self.leaves})
            if self.second:
                g, f = self.exception[1], self.second[1]
                for i in img(g):
                    c[i] += 1
                for i in f:
                    c[i] -= 1
                for i in img(f):
                    c[i] += sign
                for i in g:
                    c[i] -= sign
            elif self.exception:
                g = self.exception[1]
                for i in g:
                    c[i] += sign
                for i in img(g):
                    c[i] -= sign
            assert sum(sorted(c.values())[-2:]) <= 2
        return True


if __name__ == "__main__":
    from copy import deepcopy
    from collections import Counter

    def exhaust(q):
        for a in q.choices():
            v = deepcopy(q)
            if v.play(a):
                count[(v.captured, bool(v.second), v.repaired)] += 1
            else:
                exhaust(v)

    count = Counter()
    exhaust(OddFree(7))
    print(sum(count.values()), count, flush=True)
    rng = random.Random(778)
    count = Counter()
    for n in range(9, 31, 2):
        for k in range(300):
            q = OddFree(n)
            while True:
                ops = q.choices()
                leaf = [x for x in ops if isinstance(x, tuple)]
                interest = [x for x in leaf if x[0] in q.mate and q.mate[x[0]] == x[1]]
                if q.pool and len(q.pool) == 2 and tuple(sorted(q.pool)) in leaf:
                    interest.append(tuple(sorted(q.pool)))
                if q.exception:
                    y = edge(*(q.mate[i] for i in q.exception[1]))
                    if y in leaf:
                        interest.append(y)
                if q.play(
                    rng.choice((interest or leaf or ops) if rng.randrange(5) else ops)
                ):
                    break
            count[(q.captured, bool(q.second), q.repaired)] += 1
    print(sum(count.values()), count, flush=True)
