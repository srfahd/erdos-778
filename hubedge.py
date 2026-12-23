"""One online exclusion and two ways of removing it at even order."""

from collections import Counter
from copy import deepcopy
from itertools import combinations
import random

from even_free import Even, img
from matching_star import edge
from hub import Hub


class Online(Even):
    def __init__(self, n):
        super().__init__(n)
        self.limit = n - 2
        self.local = None
        self.warned = None

    def warning(self):
        if self.local is not None or self.exception or self.pool:
            return None
        if self.triple:
            h, a, b = self.triple
            return edge(h, b)
        (q,) = [v for v in self.mate if self.mate[v] == v]
        deg = Counter(i for e in self.red for i in e)
        for i in self.mate:
            if i != q and deg[i] >= 2 and edge(i, q) in self.red:
                return edge(i, self.mate[i])
        return None

    def repair(self, move):
        if self.triple:
            v, a, b = self.triple
            if not self.sign(a):
                return None
            w, q = (b, a) if self.sign(a) > 0 else (a, b)
        else:
            (q,) = [i for i in self.mate if self.mate[i] == i]
            v, w = sorted(move, key=lambda x: edge(x, q) not in self.red)
        deg = Counter(i for e in self.red for i in e)
        for u in sorted(self.leaves - {v, w, q}):
            if u not in self.mate or edge(v, u) not in self.red:
                continue
            t = self.mate[u]
            if not deg[t] and self.sign(u) == -1:
                return v, w, u, t, q
            if not self.sign(u):
                continue
            for z in sorted(self.leaves - {v, w, u, t, q}):
                if z not in self.mate or edge(t, z) not in self.red:
                    continue
                zp = self.mate[z]
                if not deg[zp] and self.sign(z) == -1:
                    return v, w, u, t, q, z, zp
        return None

    def choices(self):
        choices = Hub.choices(self)
        w = self.warning()
        if w in choices:
            if self.warned is not None:
                assert self.warned == w
            self.warned = w
            if self.repair(w) is None:
                choices.remove(w)
        return choices

    def replace(self, move):
        U = self.repair(move)
        assert U is not None
        self.local = U
        e = lambda i, j: edge(U[i], U[j])
        self.red.add(move)
        self.local_red = {e(0, 1), e(0, 2), e(0, 4)}
        self.local_blue = {e(1, 3), e(1, 4)}
        if len(U) == 5:
            perm = (1, 0, 2, 4, 3)
            g = e(0, 3)
        else:
            self.local_red.add(e(3, 5))
            self.local_blue.add(e(2, 6))
            if self.sign(U[2]) < 0:
                perm, g = (1, 0, 4, 3, 2, 5, 6), e(0, 3)
            else:
                perm, g = (1, 0, 2, 4, 3, 5, 6), e(1, 2)
        assert g not in self.blue | self.red and self.local_red <= self.red
        self.blue.add(g)
        self.local_blue.add(g)
        self.triple = None
        self.mate.update({i: U[j] for i, j in zip(U, perm)})
        assert not self.pool and not self.exception and not self.second

    def targets(self, p):
        if self.local is None:
            return super().targets(p)
        t = self.local_blue | {img(e, p) for e in self.red - self.local_red}
        assert len(t) == len(self.red) and not t & self.red and t >= self.blue
        assert all(img(img(e, p), p) == e for e in self.red)
        return t

    def play(self, a):
        if self.warning() == a:
            self.replace(a)
        elif self.local is None:
            return super().play(a)
        elif isinstance(a, int):
            self.spoke_turn(a)
        else:
            self.red.add(a)
            self.pay()
        self.normalize()
        for p in self.possible():
            self.targets(p)
        if self.available():
            assert sum(self.spoke.values()) == -self.count()
            return False
        assert not self.blocks and not self.splits and not self.count()
        assert sum(self.spoke.values()) == 1
        self.compare()
        return True

    def compare(self):
        p = self.mate
        assert self.targets(p) == self.blue
        U = self.local
        e = lambda i, j: edge(U[i], U[j])
        if len(U) == 5:
            forced = (e(0, 2), e(1, 2), 1)
            extra = None
        elif self.sign(U[2]) < 0:
            forced = (e(0, 4), e(4, 6), -1)
            extra = (e(2, 6), e(1, 2))
        else:
            forced = (e(1, 4), e(4, 5), -1)
            extra = (e(3, 5), e(0, 3))
        A, B, sign = forced
        free = set(combinations(sorted(self.leaves), 2)) - self.red - self.blue
        transformed = {img(f, p) for f in free}
        assert transformed - free == {A} | ({extra[0]} if extra else set())
        assert free - transformed == {B} | ({extra[1]} if extra else set())
        d = Counter(self.spoke)
        for r in self.red:
            d.update(r)
        for b in self.blue:
            d.subtract(b)
        for other in (-1, 1):
            c = Counter({i: d[i] + d[p[i]] for i in self.leaves})
            for i in A:
                c[i] += sign
            for i in B:
                c[i] -= sign
            if extra:
                for i in extra[0]:
                    c[i] += other
                for i in extra[1]:
                    c[i] -= other
            assert sorted(c.values())[-2:] == [0, 2]


def tail(q, counts, seen):
    key = (
        tuple(sorted(q.spoke.items())),
        frozenset(q.promised),
        frozenset(q.red),
        frozenset(q.blue),
        frozenset(q.splits),
        tuple(q.blocks),
    )
    if key in seen:
        return
    seen.add(key)
    for a in q.choices():
        v = deepcopy(q)
        if v.play(a):
            counts[len(v.local)] += 1
        else:
            tail(v, counts, seen)


if __name__ == "__main__":
    for n, prefix in [
        (10, [2, (1, 2), (4, 5), (2, 8), (2, 3)]),
        (8, [2, (1, 2), (4, 5), (3, 4), (4, 6)]),
        (8, [2, (1, 3), (4, 5), (0, 4), (4, 6)]),
    ]:
        q = Online(n)
        for a in prefix:
            assert a in q.choices()
            assert not q.play(a)
        assert q.local
        counts, seen = Counter(), set()
        tail(q, counts, seen)
        print(n, q.local, len(seen), counts)

    rng = random.Random(778)
    count = Counter()

    def trial(n, prefix):
        q = Online(n)
        while prefix:
            a = prefix.pop(0)
            assert a in q.choices()
            if q.play(a):
                break
        else:
            while True:
                ops = q.choices()
                leaf = [a for a in ops if isinstance(a, tuple)]
                interest = [a for a in leaf if set(a) <= q.pool]
                if q.warning() in ops:
                    interest = [q.warning()]
                if q.play(
                    rng.choice((interest or leaf or ops) if rng.randrange(4) else ops)
                ):
                    break
        count[len(q.local) if q.local else 0] += 1

    for k in range(50):
        trial(10, [2, (1, 2), (4, 5), (2, 8), (2, 3)])
        trial(8, [2, (1, 2), (4, 5), (3, 4), (4, 6)])
        trial(8, [2, (1, 3), (4, 5), (0, 4), (4, 6)])
    for n in range(8, 25, 2):
        for k in range(150):
            trial(n, [])
    print(count)
