"""Checks for walkpeaks.md. The proof uses the limiting normal integral."""

from fractions import Fraction as F
from math import comb, erfc, exp, fsum, pi, sqrt


def check_degree(root):
    degree = root * root

    def terminal(s):
        x = F(s, root)
        if x < -1:
            return x * x
        if x > 3:
            return x * x - F(54, 5)
        return F(3, 10) - F(7, 10) * x

    # Expected terminal penalty after playing j signs of sum d.
    penalty = {}
    for j in range(degree, -1, -1):
        for d in range(-j, j + 1, 2):
            if j == degree:
                penalty[d, j] = terminal(d)
            else:
                penalty[d, j] = (penalty[d - 1, j + 1] + penalty[d + 1, j + 1]) / 2
    assert (
        penalty[0, 0]
        == sum(comb(degree, k) * terminal(2 * k - degree) for k in range(degree + 1))
        / 2**degree
    )

    def v(d, j):
        return d * d - degree * penalty[d, j]

    for j in range(degree):
        for d in range(-j, j + 1, 2):
            assert v(d + 1, j + 1) + v(d - 1, j + 1) - 2 * v(d, j) == 2
            if j + 2 <= degree:
                assert v(d, j + 2) >= v(d, j)
    print("degree", degree, "initial penalty", float(penalty[0, 0]))


def density(x):
    return exp(-x * x / 2) / sqrt(2 * pi)


def tail(x):
    return erfc(x / sqrt(2)) / 2


def normal_check():
    a, b = 0.0, 2.0
    for _ in range(60):
        q = (a + b) / 2
        t = density(q) / (1 - tail(q))
        if tail(q) + density(q) * (q + t) > 0.5:
            a = q
        else:
            b = q
    print("threshold q, t", q, t)
    assert 0.31590 < t < 0.31592

    def integrand(x):
        h = x * x if x < -1 else 0.3 - 0.7 * x if x <= 3 else x * x - 10.8
        return h * density(x)

    # Simpson integration on a grid containing both breakpoints.
    step = 1 / 1000
    integral = (
        step
        * fsum(
            integrand(i * step) * (1 if abs(i) == 12000 else 4 if i % 2 else 2)
            for i in range(-12000, 12001)
        )
        / 3
    )
    formula = (
        0.3
        + 0.7 * tail(1)
        + 0.3 * density(1)
        + tail(3)
        + 3.7 * (density(3) - 3 * tail(3))
    )
    assert abs(integral - formula) < 1e-10
    assert formula < 0.489
    print("integral", integral, "limiting fraction", (0.5 - integral) / 10.8)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    normal_check()
    for root in range(1, 11):
        check_degree(root)
