"""Verify the 35 local two-board comparisons with no vertex withdrawals."""

from collections import Counter
from itertools import combinations, permutations, product
from pathlib import Path


V = tuple(range(6))
E = set(combinations(V, 2))
R = {(0, 1), (0, 2), (0, 3), (2, 3)}


def cases():
    for t in range(3):
        for a, b, d in product("012", repeat=3):
            if d == "0":
                continue
            if (t == 0 and a == "0") or (t == 1 and a == "2") or (t == 2 and b == "0"):
                continue
            yield t, a + b + d


def edge(text):
    e = tuple(map(int, text))
    assert e in E
    return e


def board(t, z, g):
    B = {(1, 2), (1, 3), (t, 4)}
    assert g in E - R - B
    B.add(g)
    d = [v for k in z for v in (2 * int(k) - 2, 2 - 2 * int(k))]
    for e in R | B:
        for i in e:
            d[i] += 1 if e in R else -1
    assert sum(d) == 0 and len(E - R - B) == 7
    return d, E - R - B


def check(t, z, g, h, p):
    assert sorted(p) == list(V)
    d, free = board(t, z, g)
    c, second = board(t, z, h)
    for i in V:
        c[p[i]] += d[i]
    first = {tuple(sorted((p[i], p[j]))) for i, j in free}
    src = sorted(first - second)
    assert len(src) == len(second - first)
    for dst in permutations(sorted(second - first)):
        links = {e: e for e in first & second}
        links.update(zip(src, dst))
        assert set(links) == first and set(links.values()) == second
        for prescribed in (range(len(src)) if src else [None]):
            for signs in product((-1, 1), repeat=len(src)):
                if prescribed is not None and signs[prescribed] < 0:
                    continue
                total = c.copy()
                for e, s in zip(src, signs):
                    for i in e:
                        total[i] += s
                    for i in links[e]:
                        total[i] -= s
                if sum(max(0, v) for v in total) > 2:
                    break
            else:
                return len(src)
    raise AssertionError((t, z, g, h, p))


if __name__ == "__main__":
    missing = set(cases())
    assert len(missing) == 36
    counts = Counter()
    distinct = 0
    for line in Path(__file__).with_name("fourduo.txt").read_text().splitlines():
        t, z, g, h, p = line.split()
        t = int(t)
        missing.remove((t, z))
        count = check(t, z, edge(g), edge(h), tuple(map(int, p)))
        counts[t, count] += 1
        distinct += int(g != h)
    assert missing == {(2, "221")}
    print(sum(counts.values()), "verified,", distinct, "with distinct payments")
    print("By type and number of redirections:", sorted(counts.items()))
    print("Separate case:", missing.pop())
