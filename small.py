"""Direct minimax check of the known orders 4 through 7."""
from functools import lru_cache
from itertools import combinations


def check(n):
    edges = {p: 1 << i for i, p in enumerate(combinations(range(n), 2))}
    triangles = tuple(sum(edges[e] for e in combinations(t, 2))
                      for t in combinations(range(n), 3))
    full = (1 << len(edges)) - 1

    @lru_cache(None)
    def after_red(red, blue):
        if any(red & t == t for t in triangles):
            return False
        free = full ^ (red | blue)
        if not free:
            return any(blue & t == t for t in triangles)
        threats = 0
        score = {e: 0 for e in edges.values() if free & e}
        for t in triangles:
            if blue & t:
                continue
            left = t & free
            if left.bit_count() == 1:
                threats |= left
            for e in score:
                if e & left:
                    score[e] += 4 - left.bit_count()
        if threats.bit_count() > 2:
            return False
        for move in combinations(sorted(score, key=score.get, reverse=True),
                                 min(len(score), 2)):
            pair = sum(move)
            if threats & ~pair:
                continue
            rest = free ^ pair
            if not rest:
                if any((blue | pair) & t == t for t in triangles):
                    return True
            elif all(after_red(red | a, blue | pair) for a in score if rest & a):
                return True
        return False

    # All choices of the first edge are equivalent.
    if not after_red(1, 0):
        raise ArithmeticError(n)
    print(f"n = {n}: blue triangle, no red triangle", after_red.cache_info())


if __name__ == "__main__":
    for n in range(4, 8):
        check(n)
