"""Arithmetic checks for pairing.md and the four-vertex opening experiment."""
from fractions import Fraction as Q
from functools import lru_cache
from itertools import combinations
from math import comb


def check_bounds():
    # Crude rational bounds at the smallest t. Larger t is easier since
    # t^a * 2^(-t/b) decreases once t > 2ab (log 2 > 1/2).
    t = 2**16
    n = t*t
    if not (60*16386 < 2**20 and 5*3 < 16):
        raise ArithmeticError("Exceptional set or binomial tail")
    if n - Q(n, 60) - 9 - t//2 - Q(3*n, 32) < Q(7*n, 8):
        raise ArithmeticError("Eligibility")
    if Q(5*t, 8) - 3 < Q(t, 2) + Q(t, 9):
        raise ArithmeticError("Expected size")
    if Q(n, 60) + 66 >= Q(n, 32):
        raise ArithmeticError("Bad neighbors")
    failure = Q(t**4, 2**(t//640)) + Q(80**5, t**3)
    if t <= 2*4*640 or failure >= Q(1, 162):
        raise ArithmeticError("Exceptional probability")
    if t <= 2*3*20 or t**3 * 4 >= 2**(t//20 - 1):
        raise ArithmeticError("Completion bound")
    print("Exceptional probability at most", failure, "< 1/162")

    # Pairing from the beginning with a possible final red singleton.
    t = 256
    n = t*t
    if n - 2 - 9 - t//2 - Q(3*n, 32) < Q(7*n, 8):
        raise ArithmeticError("Eligibility in the unmodified game")
    if t <= 2*3*8 or t**3 * 4 >= 2**(t//8 - 1):
        raise ArithmeticError("Completion in the unmodified game")
    print("Both geometric ratios are below 1/4 at the stated thresholds")


def four_vertices():
    """Can Bob keep the red degree at most one on four omitted vertices?"""
    edges = list(combinations(range(4), 2))

    @lru_cache(None)
    def works(red, blue, bob):
        left = [1 << i for i in range(6) if not ((red | blue) >> i & 1)]
        if not left:
            return all(sum((red >> i) & 1 for i, e in enumerate(edges)
                           if x in e) <= 1 for x in range(4))
        if bob:
            return any(works(red, blue | e, False) for e in left)
        return all(works(red | e, blue, True) for e in left)

    for k in range(7):
        good = sum(works(0, b, False) for b in range(64) if b.bit_count() == k)
        if good != (comb(6, k) if k >= 4 else 0):
            raise ArithmeticError((k, good))
        print(f"Four omitted vertices with {k} blue edges: {good} of {comb(6, k)}")


if __name__ == "__main__":
    check_bounds()
    four_vertices()
