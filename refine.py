"""Integer certificates for the finite refinements of the star strategy."""
from functools import lru_cache
from math import comb
from stars import threshold, target


@lru_cache(None)
def attack(k, s, m, e):
    """Sufficient condition for a blue k-clique, with e blue choices left."""
    if 2*s-m+e > threshold(k):
        return True
    if k == 4:
        return s >= 8 or (s == 7 and (m <= 2 or e == 2)) or (
            s == 6 and (m == 0 or (m == 1 and e == 2)))
    if s < k:
        return False
    if e:
        if e == 1 and attack(k, s, m, 0):
            return True
        paired = int(2*m == s)
        return select(k, 0, s-2*m-1+paired, 0, 0, m-paired, e)
    # Alice plays before we choose the center.
    if s-2*m >= 2 and not attack(k, s, m+1, 2):
        return False
    if m and not attack(k, s-1, m-1, 2):
        return False
    return True


def select(k, x, y, a, b, c, e):
    """Select unmatched first, then complete a split pair, then start a pair."""
    while e:
        if y:
            x, y = x+1, y-1
        elif b:
            a, b = a+1, b-1
        elif c:
            b, c = b+1, c-1
        else:
            return attack(k-1, x+2*a, a, e)
        e -= 1
    return next_red(k, x, y, a, b, c)


@lru_cache(None)
def next_red(k, x, y, a, b, c):
    """Check all red move types. The center is outside these counts."""
    if not (y or b or c):
        return attack(k-1, x+2*a, a, 0)
    # One unselected endpoint retires.
    if y and not select(k, x, y-1, a, b, c, 2):
        return False
    if b and not select(k, x+1, y, a, b-1, c, 2):
        return False
    if c and not select(k, x, y+1, a, b, c-1, 2):
        return False
    # Both endpoints were selected.
    if x >= 2 and not select(k, x-2, y, a+1, b, c, 2):
        return False
    if a and not select(k, x+1, y, a-1, b, c, 2):
        return False
    if b and not select(k, x, y+1, a, b-1, c, 2):
        return False
    return True


def reserve(n, k, num, den):
    """Bound (P+2M)*den when the reserve is num/den."""
    total = (den+num)*comb(n, k) + 2*den*comb(n-2, k-2)
    for u in range(k-1, n):
        a, b, c = (comb(u-i, k-1-i) for i in range(1, 4))
        total += (den+num)*(4*a+4*b)
        total += 2*max(8*den*b, num*a + (den+num)*(4*b+4*c))
    largest = 0
    for v in range(k-1, n):
        b = v-1
        largest = max(largest, 6*den*comb(b-2, k-4)-num*comb(b, k-2))
        total += (n-v)*3**(k-1)*largest
    return total, 3*target(k)*den


def verify():
    for k, s in [(9, 57), (10, 87), (11, 131)]:
        if not attack(k, s, 0, 0):
            raise ArithmeticError((k, s))
        print(f"Blue K{k} from n = {s}")
    for k, n, num, den in [(9, 71, 3, 4), (10, 131, 1, 3)]:
        lhs, rhs = reserve(n, k, num, den)
        print(f"n = {n}, k = {k}, reserve {num}/{den}: {lhs} < {rhs}")
        if lhs >= rhs:
            raise ArithmeticError((n, k))


if __name__ == "__main__":
    verify()
