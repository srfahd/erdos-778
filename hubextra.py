"""One more allowed interruption at even order."""

from collections import Counter
from itertools import combinations
import random

from even_free import Even, img
from matching_star import edge
from hub import Hub


class Extra(Even):
    def __init__(self, n):
        super().__init__(n)
        self.limit = 2 + (n - 2) // 4
        self.five = None

    choices = Hub.choices

    def play(self, a):
        if (
            self.five is None
            and isinstance(a, tuple)
            and (
                self.triple is None
                and self.exception is None
                and not self.pool
                and self.mate.get(a[0]) == a[1]
            )
        ):
            (q,) = [v for v in self.mate if self.mate[v] == v]
            if any(edge(i, q) in self.red for i in a):
                assert len(self.red) + 1 == self.limit
                v, w = sorted(a, key=lambda x: edge(x, q) not in self.red)
                (u,) = [j for j in self.leaves - {v, q} if edge(j, v) in self.red]
                self.five = v, w, u, q
        if self.five is not None:
            return self.danger_turn(a)
        return super().play(a)

    def danger_end(self):
        if self.five is None:
            return super().danger_end()
        v, w, u, q = self.five
        assert self.available() == self.promised
        assert len(self.promised) == self.count() >= 1
        assert not self.splits and not self.blocks
        (p,) = self.possible()
        U = v, w, u, p[u], q
        assert len(set(U)) == 5
        R = {edge(v, u), edge(v, q), edge(v, w)}
        B = {edge(w, p[u]), edge(w, q)}
        assert R <= self.red
        ext = self.leaves - set(U)
        r = self.red - R
        assert all(set(e) <= ext for e in r)
        goals = {img(e, p) for e in r} | B
        assert self.blue <= goals and not self.red & goals
        x, y = self.sign(v), self.sign(u)
        assert tuple(map(self.sign, U)) == (x, -x, y, -y, 1)
        if y < 0:
            f1 = f2 = edge(v, p[u])
            perm = (1, 0, 2, 4, 3)
            source, dest, sig = (0, 2), (1, 2), 1
        else:
            f1, f2 = edge(v, p[u]), edge(w, u)
            perm = (1, 2, 3, 0, 4)
            source, dest, sig = (0, 4), (2, 4), -x
        relabel = p | {U[i]: U[j] for i, j in enumerate(perm)}
        conv = lambda e: edge(*(U[i] for i in e))
        free = set(combinations(sorted(self.leaves), 2)) - self.red - goals
        assert {f1, f2} <= free
        first = {img(e, relabel) for e in free - {f1}}
        second = free - {f2}
        assert first - second == {conv(source)}
        assert second - first == {conv(dest)}
        c = Counter({i: self.sign(i) for i in self.leaves})
        for e in self.red:
            c.update(e)
        for e in goals:
            c.subtract(e)
        d = Counter()
        for i in self.leaves:
            d[relabel[i]] += c[i] - int(i in f1)
            d[i] += c[i] - int(i in f2)
        for i in conv(source):
            d[i] += sig
        for i in conv(dest):
            d[i] -= sig
        assert sorted(d.values())[-2:] == [0, 2]
        return True


if __name__ == "__main__":
    rng = random.Random(778)
    counts = Counter()
    for n in range(8, 29, 2):
        for k in range(200):
            q = Extra(n)
            moves = []
            while True:
                ops = q.choices()
                leaf = [x for x in ops if isinstance(x, tuple)]
                focus = [x for x in leaf if set(x) <= q.pool]
                if not q.pool or len(q.pool) == 1:
                    focus = [x for x in leaf if q.mate.get(x[0]) == x[1]]
                    if q.pool:
                        touched = {i for r in q.red for i in r}
                        focus = [
                            x for x in leaf if set(x) & q.pool and set(x) & touched
                        ]
                if q.triple and edge(q.triple[0], q.triple[2]) in leaf:
                    focus.append(edge(q.triple[0], q.triple[2]))
                move = rng.choice((focus or leaf or ops) if rng.randrange(5) else ops)
                moves.append(move)
                try:
                    if q.play(move):
                        break
                except Exception:
                    print(n, moves)
                    raise
            counts["five" if q.five else "triangle" if q.danger else "ordinary"] += 1
    print(counts)
