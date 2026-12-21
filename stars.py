"""Exact integer checks for the nested stars argument."""
from fractions import Fraction
from math import comb, factorial


def threshold(k):
    b = 12
    for _ in range(4, k):
        b = (3*b+5)//2
    return b


def risk(n, k):
    return comb(n, k) + 4*comb(n-1, k-1) + 22*comb(n-2, k-2)


def target(k):
    return 3**(comb(k, 2)-2*k+5)


def verify():
    print("b_4 through b_12:", [threshold(k) for k in range(4, 13)])
    for k in range(6, 12):
        start = threshold(k)//2+1
        stop = k
        while risk(stop+1, k) < target(k):
            stop += 1
        print(f"k = {k}, first attack order {start}, last defense order {stop}")
        if k in (9, 10, 11):
            a, b = {9: (60, 68), 10: (90, 122), 11: (136, 204)}[k]
            if not (start <= a <= b <= stop):
                raise ArithmeticError(k)

    k = 11
    n = (threshold(k+1)+5)//2
    if n != 207:
        raise ArithmeticError(n)
    bound = (1 + Fraction(4*k, n) + Fraction(22*k*(k-1), n**2))
    bound *= Fraction(n**k, factorial(k)*target(k))
    ratio = Fraction(3, 2)**(k+1) * Fraction(n, (k+1)*3**(k-2))
    print("Initial bound:", bound)
    print("Ratio for the second factor:", ratio)
    if bound >= Fraction(704, 1000) or ratio >= Fraction(114, 1000):
        raise ArithmeticError((bound, ratio))


if __name__ == "__main__":
    verify()
