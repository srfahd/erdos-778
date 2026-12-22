"""Finite check of the permutation choices, independent of any search."""

from itertools import combinations as choose
from collections import Counter


def check(ok):
    if not ok:
        raise ValueError("bad prefix or permutation")


def audit(n):
    v = set(range(n))
    all_edges = {frozenset(e) for e in choose(v, 2)}
    a = frozenset((0, 1))
    count = Counter()
    for b in (frozenset((0, 2)), frozenset((2, 3))):
        for r in all_edges - {a, b}:
            new = r - (a | b)
            p = {i: i for i in v}
            if a & b:
                x, y = sorted(a ^ b)
                p[x], p[y] = y, x
            else:
                x, y = sorted(a, key=lambda i: (i in r, i))
                u, w = sorted(b, key=lambda i: (i not in r, i))
                p[x], p[y], p[u], p[w] = u, w, x, y
            image = lambda e: frozenset(map(p.get, e))
            check(image(a) == b and image(b) == a)
            check(set(p.values()) == v and all(p[p[i]] == i for i in v))
            if a & b and not new:
                check(r == a ^ b and image(r) == r)
                count["triangle"] += 1
                continue
            for i, k in (tuple(r), tuple(reversed(tuple(r)))):
                j = p[k]
                check(i != j and new <= {i, j} and {i, p[j]} == r)
                if not new:
                    check({i, j} in (a, b) and image(r) == (a | b) - r)
                if image(r) == r:
                    check({i, j} == r)
            count["nontriangle"] += 1
    check(count["triangle"] == 1 and sum(count.values()) == 2 * (len(all_edges) - 2))
    return count


if __name__ == "__main__":
    total = Counter()
    for n in range(4, 51):
        total.update(audit(n))
    print(total)
