"""Small checks of the induced-tree obstruction and component inequality."""

from functools import lru_cache
from itertools import combinations as choose, product


def tree(n, es):
    if len(es) != n - 1:
        return False
    seen = {0}
    for _ in range(n):
        for i, j in es:
            if i in seen or j in seen:
                seen.update((i, j))
    return len(seen) == n


def game(n, es, loops):
    # A missing loop is replaced by one single incidence to an outside vertex.
    moves = list(es) + [(i, i) if q else (i,) for i, q in enumerate(loops)]
    cap = tuple(sum(i in e for e in es) - 1 + loops[i] for i in range(n))
    mask = (1 << len(moves)) - 1

    @lru_cache(None)
    def red_wins(free, remaining):
        if not free:
            return min(remaining) < 0
        red = (free.bit_count() & 1) == (len(moves) & 1)
        for i, e in enumerate(moves):
            if free >> i & 1:
                nxt = list(remaining)
                for v in e:
                    nxt[v] += -1 if red else 1
                if red_wins(free ^ (1 << i), tuple(nxt)) == red:
                    return red
        return not red

    ok = red_wins(mask, cap)
    red_wins.cache_clear()
    return ok


def direct(n):
    count = 0
    for es in choose(list(choose(range(n), 2)), n - 1):
        if tree(n, es):
            for loops in product((0, 1), repeat=n):
                assert game(n, es, loops)
                count += 1
    return count


@lru_cache(None)
def families(V):
    if not V:
        return [()]
    i, *xs = V
    ans = families(tuple(xs)).copy()
    for j in xs:
        ans.extend(((i, j),) + f for f in families(tuple(k for k in xs if k != j)))
    return ans


def charge(n):
    V = tuple(range(n))
    el = list(choose(V, 2))
    ans = [0, 0, 0]
    for nr in (1, 2):
        for red in choose(list(choose(range(3), 2)), nr):
            P = set().union(*red)
            for blue in choose(sorted(set(el) - set(red)), nr):
                taken = set(red + blue)
                rv = [sum(i in e for e in red) for i in V]
                d = [rv[i] - sum(i in e for e in blue) for i in V]
                s = {(i, j): -d[i] - d[j] - int((i, j) not in taken) for i, j in el}
                valid = [e for e in el if s[e] >= 0]
                odd = {
                    (e, f)
                    for e, f in choose(valid, 2)
                    if not set(e) & set(f)
                    and sum(tuple(sorted((i, j))) in taken for i in e for j in f) % 2
                }
                for family in families(V):
                    if any(s[e] < 0 for e in family):
                        continue
                    ans[0] += 1
                    out = sum(not P.intersection(e) for e in family)
                    left = sum(rv[i] for i in set(V) - set().union(*family))
                    if left >= 2 * out:
                        continue
                    ans[1] += 1
                    found = False
                    for k in range(2, len(family) + 1):
                        for subset in choose(family, k):
                            es = [
                                (i, j)
                                for i, j in choose(range(k), 2)
                                if (subset[i], subset[j]) in odd
                            ]
                            if tree(k, es) and all(
                                s[e] < sum(i in edge for edge in es)
                                for i, e in enumerate(subset)
                            ):
                                found = True
                                break
                        if found:
                            break
                    assert found
                    ans[2] += 1
    return ans


if __name__ == "__main__":
    for n in range(2, 6):
        print("trees", n, direct(n), flush=True)
    for n in range(5, 9):
        print("charge", n, *charge(n), flush=True)
