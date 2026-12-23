"""Small exact checks for movingpeaks.md. The proof is analytic.

Use integer thresholds R >= L >= 1 and factors 1 +/- 1/(L+1)
in B. This rational choice is for testing the weight invariant.
"""

from collections import Counter
from fractions import Fraction
from itertools import combinations
from random import Random

checks = Counter()


class Position:
    def __init__(self, n, R, L, edges):
        self.n, self.R, self.L = n, R, L
        self.left = set(edges)
        self.high = set()
        self.x, self.y, self.z, self.b = [[0] * n for _ in range(4)]
        self.w = [Fraction()] * n
        self.mode = "A"
        self.t = 0

    def copy(self):
        other = Position(self.n, self.R, self.L, self.left)
        for key in ("high", "x", "y", "z", "b", "w"):
            setattr(other, key, getattr(self, key).copy())
        other.mode, other.t = self.mode, self.t
        return other

    def price(self, i):
        if i in self.high:
            return self.R * self.x[i]
        return self.L * max(0, min(self.R, self.y[i]))

    def play(self, edge, sign):
        self.left.remove(edge)
        for i in edge:
            self.b[i] += sign
            if self.mode == "B":
                if i in self.high:
                    self.z[i] += sign
                    self.w[i] *= 1 + Fraction(sign, self.L + 1)
            elif i in self.high:
                self.x[i] += sign
            else:
                self.y[i] += sign

    def red(self):
        if self.mode == "A":
            choices = [e for e in self.left if not self.high.issuperset(e)]
            if choices:
                self.play(max(choices, key=lambda e: (sum(map(self.price, e)), e)), -1)
            else:
                edge = min(self.left)
                self.left.remove(edge)
                checks["fallback"] += 1
                for i in edge:
                    self.b[i] -= 1
        else:
            edge = max(self.left, key=lambda e: (sum(self.w[i] for i in e), e))
            checks[
                "B red with " + str(len(self.high.intersection(edge))) + " high"
            ] += 1
            self.play(edge, -1)

    def blue(self, edge):
        self.t += 1
        self.mode = "B" if self.high.issuperset(edge) else "A"
        checks["blue " + self.mode] += 1
        self.play(edge, 1)
        for i in edge:
            if i not in self.high and self.y[i] >= self.R:
                self.high.add(i)
                self.w[i] = Fraction(1)
        r, l, h = self.R, self.L, len(self.high)
        assert h * l * r <= 4 * self.t
        assert sum(self.w) <= h**2
        assert max(self.y) <= r + 1
        assert all(b <= x + y + z for b, x, y, z in zip(self.b, self.x, self.y, self.z))
        if self.mode == "A":
            cost = r * sum(v * v for v in self.x)
            for y in self.y:
                cost += l * (max(y, 0) ** 2 - max(y - r, 0) ** 2)
            assert cost <= 4 * r * self.t
        live = {i for e in self.left if not self.high.issuperset(e) for i in e}
        values = sorted((max(0, self.x[i]) for i in live), reverse=True)
        for j in range(1, len(values) + 1):
            bound = 1 + sum(Fraction(1, i) for i in range(j, self.n))
            assert sum(values[:j]) <= j * (1 + 2 * l) * bound


def exhaust(p):
    if len(p.left) < 2:
        checks["exhaustive leaves"] += 1
        return
    p.red()
    for edge in sorted(p.left):
        child = p.copy()
        child.blue(edge)
        exhaust(child)


def samples():
    rand = Random(778)
    for n in (10, 16, 24):
        for r, l in ((1, 1), (2, 1), (3, 2)):
            for mode in range(4):
                p = Position(n, r, l, combinations(range(n), 2))
                while len(p.left) >= 2:
                    p.red()

                    def score(e):
                        if mode == 0:
                            return 0
                        if mode == 1:
                            return sum(p.b[i] for i in e)
                        if mode == 2:
                            return len(p.high.intersection(e))
                        return sum(i not in p.high and p.y[i] >= 0 for i in e)

                    p.blue(max(sorted(p.left), key=lambda e: (score(e), rand.random())))
                checks["sample games"] += 1


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions.")
    for r, l in ((1, 1), (2, 1)):
        exhaust(Position(5, r, l, combinations(range(5), 2)))
    samples()
    for name in sorted(checks):
        print(name, checks[name])
