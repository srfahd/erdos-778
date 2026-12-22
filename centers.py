"""Attack recursion with either one or two centers. See centers.md."""
from functools import lru_cache
from stars import risk, target


def strategy(limit):
    @lru_cache(None)
    def attack(k, s, m, e):
        if k == 4:
            return s >= 8 or (s == 7 and (m <= 2 or e == 2)) or (
                s == 6 and (m == 0 or (m == 1 and e == 2)))
        if s < k:
            return False
        if limit == 5 and k == 5 and e == 2:
            if s >= 11 or (s == 10 and m <= 3) or (s == 9 and m <= 1):
                return True
        if e == 0:
            # First let Alice play, as in refine.py.
            if s-2*m >= 2 and not attack(k, s, m+1, 2):
                return False
            if m and not attack(k, s-1, m-1, 2):
                return False
            return True
        for d in (2, 1):
            if k-d < 4:
                continue
            h = max(0, d-(s-2*m))
            if h <= m and select(k, d, 0, s-2*m-d+h, 0, 0, m-h, e-d+1):
                return True
        return e == 1 and attack(k, s, m, 0)

    def select(k, d, x, y, a, b, c, e):
        while e >= d:
            if y:
                x, y = x+1, y-1
            elif b:
                a, b = a+1, b-1
            elif c:
                b, c = b+1, c-1
            else:
                return attack(k-d, x+2*a, a, e)
            e -= d
        return red(k, d, x, y, a, b, c)

    @lru_cache(None)
    def red(k, d, x, y, a, b, c):
        if not (y or b or c):
            return attack(k-d, x+2*a, a, 0)
        if y and not select(k, d, x, y-1, a, b, c, 2):
            return False
        if b and not select(k, d, x+1, y, a, b-1, c, 2):
            return False
        if c and not select(k, d, x, y+1, a, b, c-1, 2):
            return False
        if x >= 2 and not select(k, d, x-2, y, a+1, b, c, 2):
            return False
        if a and x+a+b >= 2 and not select(k, d, x+1, y, a-1, b, c, 2):
            return False
        if b and not select(k, d, x, y+1, a, b-1, c, 2):
            return False
        return True

    return attack


def check(limit, k, start, end):
    if not strategy(limit)(k, start, 0, 0):
        raise ArithmeticError((limit, k, start))
    loss = 2 if limit == 5 else 0
    lhs = risk(end, k) * 3**loss
    rhs = target(k)
    if lhs >= rhs:
        raise ArithmeticError((lhs, rhs))
    print(f"n = {start}..{end}, K{k}, terminal K{limit}: {lhs} < {rhs}")


if __name__ == "__main__":
    check(5, 9, 47, 50)
    check(4, 9, 51, 56)
    check(5, 10, 72, 86)
