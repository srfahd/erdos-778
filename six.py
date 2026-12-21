"""Finite checks for the six-clique opening."""
from functools import lru_cache
from itertools import combinations
from math import comb


def four_turns(n, missing, first):
    # A target is the mask of the unclaimed edges in a surviving K4.
    bit = {e: 1 << i for i, e in enumerate(combinations(range(n), 2))}

    def mask(edges):
        return sum(bit[e] for e in edges)

    targets = [mask(combinations(q, 2)) for q in combinations(range(n), 4)]
    targets = tuple(w for w in targets if not w & mask(missing))

    def reply(state, p, k):
        next_state = tuple(w & ~p for w in state if (w & ~p).bit_count() <= 2*(k-1))
        if not next_state:
            return False
        relevant = 0
        for w in next_state:
            relevant |= w
        # Alice must destroy every target with one or two edges remaining.
        # Passing or playing elsewhere cannot help her.
        for w in next_state:
            if w.bit_count() <= 2:
                relevant &= w
        if not relevant:
            return True
        if k == 2:
            return False
        while relevant:
            a = relevant & -relevant
            if not win(tuple(w for w in next_state if not w & a), k-1):
                return False
            relevant -= a
        return True

    @lru_cache(None)
    def win(state, k):
        if any(w.bit_count() <= 2 for w in state):
            return True
        if len(state) < 2:
            return False
        relevant = 0
        for w in state:
            relevant |= w
        choices = [e for e in bit.values() if relevant & e]
        return any(reply(state, e | f, k) for e, f in combinations(choices, 2))

    if mask(first) & mask(missing) or not reply(targets, mask(first), 4):
        raise ArithmeticError(n)
    print("Force in four turns on", n, "vertices:", win.cache_info())


@lru_cache(None)
def parts(e, cap):
    if e == 0:
        return [()]
    return [(x,) + tail for x in range(1, min(e, cap)+1)
            for tail in parts(e-x, x-1)]


@lru_cache(None)
def value(v, k, shape, marks):
    # Sum on k-sets of a shifted graph. Marks are red neighbor counts
    # from already included vertices, dropping trailing zeroes.
    if v < k or k < 0:
        return 0
    if not shape and not marks:
        return comb(v, k)
    if k == 0:
        return 1
    a = shape[0] if shape else 0
    h = marks[0] if marks else 0
    new = tuple((marks[j+1] if j+1 < len(marks) else 0) + (j < a)
                for j in range(max(a, len(marks)-1)))
    return (value(v-1, k, shape[1:], marks[1:]) +
            3**h * value(v-1, k-1, shape[1:], new))


@lru_cache(None)
def link(vertices, edges, marks):
    return max(value(vertices, 5, p, (1,)*marks)
               for p in parts(edges, vertices-1))


@lru_cache(None)
def graphs(edges, cap):
    """Enumerate lists of shifted connected components, in decreasing order."""
    if edges == 0:
        return [(0, (1, 0, 0, 0, 0, 0, 0), ())]
    options = []
    for e in range(1, min(edges, cap)+1):
        for p in parts(e, e):
            h = p[0]+1
            cur = tuple(value(h, i, p, ()) for i in range(7))
            for cnt, z, tail in graphs(edges-e, e):
                if tail and (e, p) < tail[0]:
                    continue
                product = tuple(sum(z[j]*cur[i-j] for j in range(i+1))
                                for i in range(7))
                options.append((cnt+h, product, ((e, p),)+tail))
    return options


@lru_cache(None)
def support_maxima(v, edges):
    result = {}
    for h, z, _ in graphs(edges, edges):
        if h <= v:
            weight = sum(comb(v-h, 6-j)*z[j] for j in range(7))
            result[h] = max(result.get(h, 0), weight)
    return result


def bound(n, t):
    least = 2*t-12
    s = {6: 0, 7: 3, 8: 4, 9: 6, 10: 8}[t]
    excluded = comb(n-2, 6) - comb(n-6, 6) - 4*comb(n-6, 5)
    best = 0
    for d in range(1, t+7-least):
        q = t+6-d
        for h, main in support_maxima(n-2, q).items():
            if h < s + (2 if d == 1 else 0):
                continue
            e = min(q-least, comb(h-s, 2))
            for y in range(1, d+1):
                links = link(n-t-2, e, y) + link(n-t-3, e, d-y)
                best = max(best, main-excluded+links)
    return best


if __name__ == '__main__':
    four_turns(6, [(0, 1)], [(0, 2), (3, 4)])
    four_turns(7, [(0, 1), (2, 3), (4, 5)], [(0, 6), (1, 6)])
    for t in range(6, 11):
        best = bound(40, t)
        print(f"t = {t}: potential at most {best}")
        if best >= 3**15:
            raise ArithmeticError((t, best))
