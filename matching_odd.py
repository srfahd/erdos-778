"""Check the signed symmetry and unpaid-image protection at the stopping time."""

from matching_star import Play, Counter, deepcopy, random, edge


class Odd(Play):
    def __init__(self, n, cap=True):
        self.cap = cap
        super().__init__(n)

    def normalize(self):
        f = self.fresh()
        t = Counter(self.sign(v) for v in self.pool)
        assert not len(f) % 2 and t[1] == t[-1]

    def choices(self):
        choices = super().choices()
        if self.cap and len(self.red) * 4 + 4 > len(self.leaves):
            return [x for x in choices if isinstance(x, int)]
        if len(self.pool) == 2:
            if self.cap:
                assert False
            return [x for x in choices if isinstance(x, int) or set(x) != self.pool]
        return choices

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
        assert sum(self.spoke.values()) == -len(self.due)
        assert len(self.promised) == len(self.due)
        if self.fresh() or self.splits:
            return False
        assert not self.blocks
        while self.pool:
            x = min(self.pool)
            y = next(v for v in self.pool if self.sign(v) == -self.sign(x))
            self.commit(x, y)
        d = Counter({v: self.sign(v) for v in self.leaves})
        for r in self.red:
            d.update(r)
            d.subtract(edge(*(self.mate[v] for v in r)))
        assert all(d[i] + d[self.mate[i]] == 0 for i in self.leaves)
        assert all(
            edge(i, self.mate[i]) not in self.blue | self.red for i in self.leaves
        )
        return True


def exhaust(p, c):
    for a in p.choices():
        q = deepcopy(p)
        if q.play(a):
            c[len(q.red), len(q.due)] += 1
        else:
            exhaust(q, c)


if __name__ == "__main__":
    for n, cap in [(7, True), (7, False), (9, True)]:
        c = Counter()
        exhaust(Odd(n, cap), c)
        print(n, cap, c, flush=True)
    rng = random.Random(778)
    for n in (11, 13, 17, 21, 27):
        c = Counter()
        for _ in range(250):
            p = Odd(n, False)
            while not p.play(rng.choice(p.choices())):
                pass
            c[len(p.red), len(p.due)] += 1
        print(n, c, flush=True)


# Force a prescribed number of unpaid replies at the comparison.
def debts(k):
    q = Odd(4 * k + 3, False)
    for i in range(k):
        if i:
            assert not q.play(4 * i)
        assert not q.play(edge(4 * i, 4 * i + 1))
    for i in range(k):
        assert not q.play(edge(4 * i + 2, 4 * (i - 1) + 3 if i else 4 * k))
    assert q.play(4 * k)
    assert len(q.due) == k


if __name__ == "__main__":
    for k in range(1, 8):
        debts(k)
    print("Constructed terminal debt counts 1 through 7.")


def capped_debts(k):
    q = Odd(8 * k + 1)
    for i in range(k):
        if i:
            assert not q.play(4 * i)
        assert not q.play(edge(4 * i, 4 * i + 1))
    for j in range(4 * k, 8 * k, 2):
        assert not q.play(j)
    for i in range(k):
        assert q.play(edge(4 * i + 2, 4 * (i - 1) + 3 if i else 4 * k)) == (i == k - 1)
    assert len(q.due) == k and len(q.red) == 2 * k


if __name__ == "__main__":
    for k in range(1, 8):
        capped_debts(k)
    print(
        "Constructed terminal debt counts 1 through 7 under the numerical hypothesis."
    )
