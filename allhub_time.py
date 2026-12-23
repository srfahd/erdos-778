"""Finite schedule checks on paths that can still meet the flagged edge.

The game stops when a flag becomes impossible ("other") or at a virtual
comparison. Rows A to F are in allhub.md. The other comparison types are
ordinary completion, the negative endpoint and the two-contact pattern.
"""

from collections import Counter
from copy import deepcopy
from itertools import combinations
import random

from matching_star import Play, edge


class Schedule(Play):
    def __init__(self, n):
        super().__init__(n)
        self.flag = False
        self.kind = None
        self.roles = ()
        self.pending = []

    def hub(self):
        D = Counter((i for e in self.red for i in e))
        hubs = [i for i in D if D[i] > 1]
        assert len(hubs) <= 1
        return hubs[0] if hubs else None

    def touched(self):
        return {i for e in self.red for i in e}

    def choices(self):
        h = self.hub()
        good = set(self.leaves) - self.touched()
        for e in combinations(sorted(self.leaves), 2):
            if e in self.red | self.blue:
                continue
            if h is None and set(e) & good or (h is not None and set(e) <= good | {h}):
                yield e
        yield from sorted(self.available())

    def p(self):
        p = self.mate.copy()
        if self.kind == "t":
            h, a, b = self.roles
            j, k = (a, b) if self.sign(a) < 0 else (b, a)
            p.update({h: j, j: h, k: k})
        return p

    def diagram(self):
        """Return debts, potentially capturable debts and matching reserves."""
        p = self.p()

        def image(e):
            return edge(*[p[i] for i in e])

        ordinary = set(self.red)
        base = set()
        h = self.hub()
        if self.kind:
            a, b, c = self.roles
            ordinary -= {edge(a, b), edge(a, c)}
            base.add(edge(b, c))
        reserve = []
        fix = set()
        singles = set()
        for e in ordinary:
            f = image(e)
            if f in ordinary:
                if f < e:
                    continue
                assert len(set(e + f)) == 4
                i, j = e
                g = {edge(i, p[j]), edge(j, p[i])}
                if h not in e + f and (not g & self.blue):
                    reserve.append(("E", e, g))
                fix.update(g)
            else:
                singles.add(f)
                if h not in e and f not in self.blue:
                    reserve.append(("D", e, {f}))
        targets = base | fix | singles
        assert self.blue <= targets and (not targets & self.red)
        assert len(targets) + int(self.flag) == len(self.red)
        touched = self.touched()

        def safe(g):
            if h is None:
                return set(g) <= touched
            return bool(set(g) & touched - {h})

        risk = {e for e in targets - self.blue if not safe(e)}
        return (targets - self.blue, risk, reserve)

    def unresolved(self):
        return bool(self.splits or len(self.fresh()) >= 2)

    def dead(self):
        """No further move can be a flag in the current history."""
        h = self.hub()
        if self.kind:
            a, b, c = self.roles
            if h is not None and h != a:
                return True
            if not self.flag and (b if self.kind == "q" else c) in self.touched():
                return True
            return False
        return not self.pool or (h is not None and self.mate[h] in self.touched())

    def settle(self, pure):
        """Resolve the oldest pending assigned split after any special priority."""
        h = self.hub()
        C = self.touched()
        if self.blocks:
            self.force(self.blocks[0])
        elif self.kind == "t" and (not self.sign(self.roles[1])):
            _, a, b = self.roles
            self.split(b, a, True)
        elif self.splits:
            if pure and (not self.sign(h)):
                z = edge(h, self.mate[h])
            else:
                z = self.pending[0]
            a, b = z
            if b not in C:
                a, b = (b, a)
            self.split(a, b, True)
        else:
            a, b = self.fresh()[:2]
            self.spoke[a] = -1
            self.promised.add(b)

    def afterflag(self, reserve, risk):
        if reserve:
            return next((t for t, e, g in reserve if risk <= g))
        assert not risk
        h, a, b = self.roles
        p = self.p()
        if self.kind == "t":
            assert self.sign(a)
        W = self.leaves - {h, a, b}
        t = self.touched()
        marks = {u for u in W if edge(h, u) in self.red}
        for u in W:
            if u in t and p[u] not in t and (self.sign(u) == -1):
                return "negative"
            if u in marks and p[u] in t and (p[u] not in marks):
                return "mixed"
        if self.kind == "t" and (not marks):
            if any((u in t and p[u] not in t for u in W)):
                return "F"
        raise AssertionError(("unclosed", self.__dict__, risk))

    def normalize(self):
        if self.pool:
            super().normalize()

    def choose(self):
        """At each discretionary turn pay, determine two signs or stop."""
        if self.blocks:
            self.force(self.blocks[0])
            return
        due, risk, reserve = self.diagram()
        h = self.hub()
        pure = h is not None and self.kind is None and all((h in e for e in self.red))
        if self.unresolved():
            if not pure or self.splits or (not risk):
                self.settle(pure)
                return
        if not self.unresolved():
            assert len(self.promised) == len(due) + int(self.flag)
            if self.flag:
                if not reserve:
                    return self.afterflag(reserve, risk)
                if not risk or (
                    len(risk) == 1 and any((g == risk for _, e, g in reserve))
                ):
                    return self.afterflag(reserve, risk)
            elif not risk:
                return "standard"
            elif self.kind == "q" and len(risk) == 1:
                f = min(risk)
                e = edge(*(self.p()[u] for u in f))
                assert e in self.red
                if h not in e:
                    return "C"
                a = next((u for u in e if u != h))
                return "A" if self.sign(a) > 0 else "B"
        assert risk
        rank = []
        for g in risk:
            img = edge(*(self.p()[i] for i in g))
            hub = h in img
            pos = hub and self.sign(next((i for i in img if i != h))) == 1
            rank.append((not hub, not pos, g))
        self.blue.add(min(rank)[2])

    def step(self, move):
        """One red move, then its blue reply unless a stopping test succeeds."""
        if isinstance(move, int):
            if move in self.promised:
                self.promised.remove(move)
                self.spoke[move] = 1
            else:
                self.radial(move)
                self.normalize()
                return
        else:
            old = self.touched()
            a, b = move
            self.red.add(move)
            if self.kind:
                h, i, j = self.roles
                if move == edge(h, i if self.kind == "q" else j):
                    self.flag = True
            elif len(self.pool) == 3 and set(move) <= self.pool:
                if self.sign(a) == -1:
                    a, b = (b, a)
                (c,) = self.pool - set(move)
                self.pool.clear()
                self.kind = "t"
                self.roles = (a, b, c)
                self.blue.add(edge(b, c))
                if not self.sign(a):
                    self.promised.add(a)
                    self.splits.add(edge(b, c))
                if self.dead():
                    return "other"
                return
            elif len(self.pool) == 1 and set(move) & self.pool:
                if b not in self.pool:
                    a, b = (b, a)
                if a not in old:
                    return "other"
                self.commit(b, b)
                self.kind = "q"
                self.roles = (a, self.mate[a], b)
            else:
                self.assign(move)
                if self.mate.get(a) == b:
                    return "other"
            if self.dead():
                return "other"
        self.normalize()
        self.pending = [z for z in self.pending if z in self.splits]
        self.pending += sorted(self.splits - set(self.pending))
        terminal = self.choose()
        self.normalize()
        if not terminal:
            self.pending = [z for z in self.pending if z in self.splits]
            assert len(self.promised) == len(self.red) - len(self.blue) + 1 - int(
                bool(self.pool and self.fresh())
            )
            self.diagram()
        return terminal


def run(n, seed, trials):
    rng = random.Random(seed)
    answer = Counter()
    for _ in range(trials):
        obj = Schedule(n)
        history = []
        while True:
            moves = list(obj.choices())
            if obj.kind and (not obj.flag) and (rng.random() < 0.65):
                a, b, c = obj.roles
                flag = edge(a, b if obj.kind == "q" else c)
                move = flag if flag in moves else rng.choice(moves)
            elif any((isinstance(i, tuple) for i in moves)) and rng.random() < 0.82:
                move = rng.choice([i for i in moves if isinstance(i, tuple)])
            else:
                move = rng.choice(moves)
            history.append(move)
            try:
                result = obj.step(move)
            except Exception:
                print(n, history, obj.__dict__)
                raise
            if result:
                answer[result] += 1
                break
    print(n, answer, flush=True)


def exhaustive(n):
    count = Counter()
    seen = set()
    examples = {}

    def dfs(obj, hist):
        key = (
            tuple(sorted(obj.spoke.items())),
            tuple(sorted(obj.promised)),
            tuple(sorted(obj.pool)),
            tuple(sorted(obj.mate.items())),
            tuple(sorted(obj.splits)),
            tuple(obj.pending),
            tuple(sorted(obj.red)),
            tuple(sorted(obj.blue)),
            obj.kind,
            obj.roles,
            obj.flag,
        )
        if key in seen:
            return
        seen.add(key)
        for move in obj.choices():
            new = deepcopy(obj)
            try:
                result = new.step(move)
            except Exception:
                print(n, hist + [move], new.__dict__)
                raise
            if result:
                count[result] += 1
                examples.setdefault(result, hist + [move])
            else:
                dfs(new, hist + [move])

    dfs(Schedule(n), [])
    print(n, len(seen), count, examples, flush=True)


if __name__ == "__main__":
    exhaustive(8)
    for n in range(8, 24, 2):
        run(n, 1234 + n, 1000)
