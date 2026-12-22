"""Verify the transitions from the two stars left by preload.py."""

from collections import Counter

from openings16 import check, clique, edge


def high(k):
    V = frozenset(range(11))
    A, B = set(range(1, k + 1)), set(range(k + 1, 2 * k + 1))
    first = min(V - {0} - A - B)
    B.add(first)
    prefix = {edge(0, i) for i in A | B}
    tasks = Counter()
    for z in sorted(clique(V) - prefix):
        # The center starts at four and Bob takes a fresh spoke.
        d = {i: int(i in A) - int(i in B) for i in V}
        d[0] = 3
        for i in z:
            d[i] += 1
        if 0 in z:
            leaves = set(z) - {0}
            check(d[0] == 4 and len(leaves) == 1)
            check(prefix | {z} == {edge(0, i) for i in A | B | leaves})
            for i in V - {0}:
                check(d[i] == int(i in A | leaves) - int(i in B))
            tasks["next"] += 1
            continue
        if set(z) <= A and k < 4:
            tasks["AA"] += 1
            continue
        fresh = V - {0} - A - B
        last = min(fresh & set(z) or fresh)
        negatives = B | {last}
        d[0] -= 1
        d[last] -= 1
        played = prefix | {z, edge(0, last)}
        check(len(played) == len(prefix) + 2)
        free = clique(V) - played
        if set(z) <= A:
            check(k == 4 and len(negatives) == 6 and d[0] == 2)
            check(clique(V - {0}) - free == {z})
            check(all(d[i] == 1 + (i in z) for i in A))
            check(all(d[i] == -1 for i in negatives))
            tasks["K401"] += 1
            continue
        check(negatives & set(z))
        if k == 1 and set(z) <= negatives:
            x, y = z
            keep = False
        else:
            x, y = sorted(negatives - set(z))[:2]
            keep = True
        W = V - {x, y}
        check(d[x] + d[y] + 2 * (edge(x, y) in free) == 0)
        check(all((edge(x, i) in free) == (edge(y, i) in free) for i in W))
        L = negatives & W
        check(len(A) == len(L) == k and d[0] == 2)
        check(
            clique(W) - free == {edge(0, i) for i in A | L} | ({z} if keep else set())
        )
        for i in W - {0}:
            check(d[i] == int(i in A) - int(i in L) + int(i in z))
        if not keep:
            tasks["W"] += 1
        else:
            labels = [0]
            for group in [A, L, W - {0} - A - L]:
                labels += sorted(group, key=lambda i: (i not in z, i))
            i, j = sorted(labels.index(v) for v in z)
            tasks[f"{k}{i}{j}"] += 1
    check(tasks["next"] == 9 - 2 * k)
    check(tasks["AA"] + tasks["K401"] == k * (k - 1) // 2)
    check(sum(tasks.values()) == 54 - 2 * k)
    print("Center four", k, dict(sorted(tasks.items())))
    return set(tasks)


if __name__ == "__main__":
    names = set().union(*(high(k) for k in range(1, 5)))
    check(
        names == set("next AA W K401 112 123 213 234 235 314 345 347 415 456".split())
    )
