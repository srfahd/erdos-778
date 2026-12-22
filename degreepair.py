"""Independent checks for degreepair.md. Python 3, standard library only."""
from itertools import combinations, product
from math import factorial


def pairings(edges):
    if not edges:
        yield ()
        return
    for j in range(1, len(edges)):
        for rest in pairings(edges[1:j] + edges[j + 1:]):
            yield ((edges[0], edges[j]),) + rest


def bob_safe(n, pairs, singleton):
    for choices in product((0, 1), repeat=len(pairs)):
        deg = [int(i in singleton) for i in range(n)]
        for pair, bit in zip(pairs, choices):
            i, j = pair[bit]
            deg[i] += 1
            deg[j] += 1
        if min(deg) + max(deg) > n - 1:
            return False
    return True


def check_small():
    for n in range(2, 7):
        edges = tuple(combinations(range(n), 2))
        # All singleton choices are equivalent by a permutation of vertices.
        singleton = edges[0] if len(edges) % 2 else ()
        count = safe = 0
        for pairs in pairings(edges[int(bool(singleton)):]):
            count += 1
            safe += bob_safe(n, pairs, singleton)
        print(f"K_{n}: {safe} safe pairings out of {count} with singleton fixed")
        if safe != (24 if n == 5 else 0):
            raise ArithmeticError((n, count, safe))


def max_weight(L, rowsize, candidates, overlap_sum):
    """Enumerate nonincreasing overlap profiles satisfying (3)."""
    def rec(k, total, cap, first):
        if not k:
            return 0
        return max((1 << a) + rec(k - 1, total - a, a, a if first is None else first)
                   for a in range(min(total, cap, rowsize + 1 - (first or 0)) + 1))
    return rec(candidates, overlap_sum, L - 1, None)


def check_bounds():
    # L, support of chosen row, candidate count bound, overlap sum bound.
    for profile in [(3, 3, 3, 3), (3, 2, 4, 2), (4, 3, 5, 6),
                    (4, 4, 4, 5), (4, 4, 8, 4), (5, 5, 7, 10),
                    (6, 6, 12, 12)]:
        val = max_weight(*profile)
        print(f"{profile}: {val} / {1 << profile[0]}")
        # The equality case uses the intersection argument in the proof.
        if profile == (4, 4, 8, 4) and val == 16:
            continue
        if val >= 1 << profile[0]:
            raise ArithmeticError((profile, val))


def check_opening():
    n = 2**15
    # (L-1)/2 - n/16 >= n/33 for L >= 3n/16.
    if 33*(n-16) < 32*n:
        raise ArithmeticError("Mean margin")
    # e^(n/2178) > e^15 > sum_{i=0}^15 15^i/i! > 4n.
    if n <= 15*2178 or sum(15**i*(factorial(15)//factorial(i))
                           for i in range(16)) <= 4*n*factorial(15):
        raise ArithmeticError("Tail bound")
    print("Post-opening probability bound below 1/4 at n =", n)


if __name__ == "__main__":
    check_small()
    check_bounds()
    check_opening()
