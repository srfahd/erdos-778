"""Finite tests for the one-repeat rule at even order, including the last triple."""

from collections import Counter
from copy import deepcopy
from itertools import combinations
import random

from one_repeat import Repeat
from matching_star import edge


def img(r, p):
    return edge(*(p[i] for i in r))


class Even(Repeat):
    def __init__(self, n):
        assert n % 2 == 0
        super().__init__(n)
        self.limit = n // 2
        self.second = self.triple = None
        self.danger = False

    def possible(self):
        for p in super().possible():
            if self.triple is None:
                yield p
                continue
            h, a, b = self.triple
            if self.sign(a) >= 0:
                yield p | {a: a, h: b, b: h}
            if self.sign(a) <= 0:
                yield p | {b: b, h: a, a: h}

    def fixed(self, p):
        f = dict(x for x in (self.exception, self.second) if x)
        if self.triple:
            h, a, b = self.triple
            if p[b] == b:
                f[edge(h, a)] = edge(a, b)
        return f

    def targets(self, p):
        assert not self.danger
        f = self.fixed(p)
        t = set(f.values())
        for r in self.red:
            i, j = r
            b = img(r, p)
            if r == b:
                assert r in f
            elif b not in self.red:
                t.add(b)
            elif r < b:
                assert len(set(r + b)) == 4
                self.repaired = True
                t.update([edge(i, p[j]), edge(j, p[i])])
        assert len(t) == len(self.red) and t >= self.blue and not t & self.red
        for g in f.values():
            assert img(g, p) not in self.red | t
        return t

    def interruption(self, r):
        old = {i for e in self.red for i in e}
        self.red.add(r)
        if set(r) == self.pool:
            assert self.exception and not self.second
            self.commit(*r)
            a = next(x for x in self.exception[1] if x in self.exception[0])
            self.second = r, edge(a, r[0])
            self.blue.add(self.second[1])
            return
        if len(self.pool) == 3 and set(r) <= self.pool:
            h, a = sorted(r, key=lambda x: -self.sign(x))
            (b,) = self.pool - set(r)
            self.pool.clear()
            self.triple = h, a, b
            if not self.sign(h):
                self.promised.add(h)
                self.splits.add(edge(a, b))
            assert self.sign(h) == 1 and self.sign(a) == -self.sign(b)
            self.blue.add(edge(a, b))
            return
        if self.triple and set(r) & set(self.triple):
            h, a, b = self.triple
            if not self.sign(a):
                assert len(set(r) & set(self.triple)) == 1
                self.split(b, a, True)
                return
        new = set(r) <= self.pool
        self.assign(r)
        goals = self.image(r)
        if new:
            assert len(goals) == 1 and not goals & (self.red | self.blue)
            self.blue.update(goals)
        elif r not in goals:
            self.pay()
        elif len(goals) > 1:
            block = next(b for b in self.blocks if set(r) <= set(b))
            a, b, i, j = block
            if set(r) in [{a, j}, {b, i}]:
                i, j = j, i
            self.split(i, j, True)
            assert r not in self.image(r)
            self.forced = True
        else:
            assert not self.exception and len(set(r) & old) == 1
            u, up = sorted(r, key=lambda x: x not in old)
            if self.pool:
                q = min(self.fresh() or [i for i in self.pool if self.sign(i) == 1])
                self.commit(q, q)
            elif self.triple:
                q = self.triple[1]
            else:
                q = next(i for i in self.mate if self.mate[i] == i)
            g = edge(u, q)
            assert g not in self.blue | self.red
            self.blue.add(g)
            self.exception = r, g

    def ordinary_end(self):
        assert self.count() == 0 and sum(self.spoke.values()) == 1
        assert not self.splits and not self.blocks
        while self.pool:
            a = min(self.pool)
            b = next((i for i in self.pool if self.sign(i) == -self.sign(a)), a)
            self.commit(a, b)
        (p,) = self.possible()
        assert self.targets(p) == self.blue
        (h,) = [v for v in p if p[v] == v]
        fixed = self.fixed(p)
        d = Counter(self.spoke)
        for r in self.red:
            d.update(r)
        for b in self.blue:
            d.subtract(b)
        occ = self.red | self.blue
        if len(fixed) == 2:
            e, f = sorted((img(g, p) for g in fixed.values()), key=lambda x: h not in x)
            assert h in e and h not in f and len(set(e) & set(f)) == 1
            d.update(e)
            d.subtract(f)
            occ |= {e, f}
        if len(fixed) != 1:
            assert {img(e, p) for e in occ} == occ
            d[h] -= 1
            assert not any(d[i] + d[p[i]] for i in p)
        else:
            (g,) = fixed.values()
            assert {img(e, p) for e in occ} ^ occ == {g, img(g, p)}
            for sign in (-1, 1):
                c = Counter({i: d[i] + d[p[i]] for i in p})
                for i in g:
                    c[i] += sign
                    c[p[i]] -= sign
                assert sum(sorted(c.values())[-2:]) <= 2
        return True

    def danger_turn(self, move):
        self.danger = True
        if isinstance(move, tuple):
            self.red.add(move)
        elif move in self.promised:
            self.promised.remove(move)
            self.spoke[move] = 1
        else:
            self.radial(move)
            return False
        if self.splits:
            self.split(*min(self.splits), True)
            return False
        return self.danger_end()

    def danger_end(self):
        h, a, b = self.triple
        assert self.available() == self.promised
        assert len(self.promised) == self.count() >= 1
        assert not self.splits and not self.blocks
        (p,) = self.possible()
        w = self.leaves - set(self.triple)
        r = {e for e in self.red if set(e) <= w}
        assert self.red - r == {edge(h, a), edge(h, b)}
        t = {img(e, p) for e in r}
        assert edge(a, b) in self.blue and self.blue - {edge(a, b)} <= t
        touched = {i for e in r for i in e}
        assert len(touched) == 2 * len(r) and not r & t
        assert all(set(e) & touched for e in t - self.blue)
        occ = r | t
        c = Counter({i: self.sign(i) for i in self.leaves})
        for e in self.red:
            c.update(e)
        for e in t | {edge(a, b)}:
            c.subtract(e)
        assert c[h] == 3 and c[a] + c[b] == 0
        assert all(c[i] + c[p[i]] == 0 for i in w)
        v = w | {h}
        allmoves = set(combinations(sorted(v), 2))
        for z in w:
            swap = {z: h, h: z}
            q = {i: swap.get(j, j) for i in v for j in [p[i] if i != h else h]}
            f1, f2 = edge(h, p[z]), edge(h, z)
            assert f1 != f2 and {f1, f2} <= allmoves - occ
            A = {img(e, q) for e in allmoves - occ - {f1}}
            B = allmoves - occ - {f2}
            nbr = sorted(k for k in w - {z} if edge(z, k) in occ)
            assert len(nbr) <= 2
            assert A - B == {edge(z, k) for k in nbr}
            assert B - A == {edge(h, k) for k in nbr}
            d = Counter()
            for i in v:
                d[q[i]] += c[i] - int(i in f1)
                d[i] += c[i] - int(i in f2)
            assert d[h] == 1 - c[z] and d[z] == 1 + c[z]
            assert not any(d[i] for i in v - {z, h})
            first = 1 if c[z] <= 0 else -1
            for second in (-1, 1):
                delta = sum((first, second)[: len(nbr)])
                x = d.copy()
                x[z] += delta
                x[h] -= delta
                assert sorted(x.values())[-2:] == [0, 2]
        return True

    def play(self, a):
        if self.danger or (self.triple and a == edge(self.triple[0], self.triple[2])):
            result = self.danger_turn(a)
        else:
            if isinstance(a, int):
                self.spoke_turn(a)
            else:
                self.interruption(a)
            self.normalize()
            assert self.count() >= 0
            touched = {i for e in self.red for i in e}
            for p in self.possible():
                t = self.targets(p)
                if len(touched) == 2 * len(self.red):
                    assert all(set(e) & touched for e in t - self.blue)
            result = False if self.available() else self.ordinary_end()
        if not result:
            assert self.available() and sum(self.spoke.values()) == -self.count()
        return result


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
        q.second,
        q.triple,
        q.danger,
    )
    if key in seen:
        return
    seen.add(key)
    deg = Counter(v for e in q.red for v in e)
    choices = q.available() | {
        (u, v)
        for u, v in combinations(sorted(q.leaves), 2)
        if (u, v) not in q.red | q.blue
        and (deg[u] + deg[v] == 0 or (deg[u] + deg[v] == 1 and 2 not in deg.values()))
    }
    assert set(q.choices()) == choices
    for a in choices:
        u = deepcopy(q)
        complete = u.play(a)
        assert (
            q.spoke.items() <= u.spoke.items() and q.red <= u.red and q.blue <= u.blue
        )
        assert len(u.red) + sum(v == 1 for v in u.spoke.values()) == (
            len(u.blue) + sum(v == -1 for v in u.spoke.values()) + int(complete)
        )
        if complete:
            counts[bool(u.triple), u.danger] += 1
        else:
            dfs(u, counts, seen)


if __name__ == "__main__":
    counts, seen = Counter(), set()
    dfs(Even(8), counts, seen)
    print("exhaustive 8", len(seen), sum(counts.values()), counts, flush=True)
    rng = random.Random(778)
    counts.clear()
    for n in range(8, 27, 2):
        for k in range(150):
            q = Even(n)
            while True:
                ops = q.choices()
                leaf = [x for x in ops if isinstance(x, tuple)]
                interest = [x for x in leaf if x[0] in q.mate and q.mate[x[0]] == x[1]]
                if q.pool and len(q.pool) == 2 and tuple(sorted(q.pool)) in leaf:
                    interest.append(tuple(sorted(q.pool)))
                if q.triple and edge(q.triple[0], q.triple[2]) in leaf:
                    interest.append(edge(q.triple[0], q.triple[2]))
                if q.play(
                    rng.choice((interest or leaf or ops) if rng.randrange(5) else ops)
                ):
                    break
            counts[bool(q.triple), q.danger] += 1
    print("sampled", sum(counts.values()), counts)
