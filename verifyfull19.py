"""Recompute the nine tables directly on all 19 vertices.

Use no withdrawal, splitting or score routines from reduce19.
"""

from itertools import combinations as choose, permutations
from collections import Counter
import reduce19 as t

V = set(range(19))


def e(x):
    return tuple(sorted(int(v, 16) for v in x))


def play(p):
    score = Counter()
    free = set(choose(range(19), 2))
    for j in range(0, len(p), 2):
        a, b = e(p[j : j + 2])
        free.remove((a, b))
        score[a] += 1 - (j % 4)
        score[b] += 1 - (j % 4)
    return score, free


def payment(odd):
    if not odd:
        yield Counter()
    else:
        f = odd[0]
        if len(odd) % 2:
            for c in payment(odd[1:]):
                yield c + Counter(f)
        for i in range(1, len(odd)):
            g = odd[i]
            extra = Counter({v: abs(f.count(v) - g.count(v)) for v in f + g})
            for c in payment(odd[1:i] + odd[i + 1 :]):
                yield c + extra


def apply(d, F, W, target):
    # W is the list of simultaneous withdrawals
    col = {i: i for i in V}
    for j, u in enumerate(W, 19):
        for v in u:
            assert col[v] == v
            col[v] = j
    survivors = {v for v in V if col[v] == v}
    m = len(survivors)
    R = set(choose(sorted(survivors), 2))
    inter = R - F
    s = Counter()
    for v in V:
        s[col[v]] += d[v]
    M = Counter(tuple(sorted((col[u], col[v]))) for u, v in F - R)
    odd = [x for x, v in M.items() if v % 2]
    arms = [None]
    if target == "N15":
        arms = [
            (u, v)
            for u, v in choose(odd, 2)
            if u[0] in survivors and v[0] in survivors and u[1] == v[1]
        ]
    for keep in arms:
        moves = [x for x in odd if not keep or x not in keep]
        for c in payment(moves):
            z = {v: s[v] + c[v] for v in set(col.values())}
            if any(z[v] > 0 for v in set(z) - survivors):
                continue

            def ok(T):
                return all(z[i] <= T.get(i, 0) for i in survivors)

            if target == "N15":
                if inter or m != 15:
                    continue
                a, b = (x[0] for x in keep)
                if ok({a: 1, b: -1}) or ok({a: -1, b: 1}):
                    return True
            if target == "M17":
                if len(inter) != 1 or m != 17:
                    continue
                g = next(iter(inter))
                if any(
                    ok({i: 2 * (i == a) - (i in g) for i in survivors})
                    for a in survivors
                ):
                    return True
            if target == "K15" and not inter and m == 15 and ok({}):
                return True
            if (
                target == "P" + str(m)
                and not inter
                and any(ok({a: 2}) for a in survivors)
            ):
                return True
            if (
                target == "Q" + str(m)
                and len(inter) == 1
                and ok({a: 1 for a in next(iter(inter))})
            ):
                return True
    return False


def verify(h, tab, prev=()):
    d, F = play(h)
    used = set(choose(range(19), 2)) - F
    fresh = V - set().union(*used)
    todo = {e for e in F if not set(e) & set(sum(prev, ()))}
    totals = Counter()
    for line in tab.strip().splitlines():
        red, blue, *pairs = line.split()
        ex = e(red)
        fs = sorted(fresh & set(ex))
        orbit = set()
        for r in permutations(sorted(fresh), len(fs)):
            for flip in (0, 1):
                trans = {i: i for i in V}
                if flip:
                    trans[0], trans[3] = 3, 0
                if (
                    any(d[t] != d[trans[t]] for t in V)
                    or {tuple(sorted(trans[i] for i in f)) for f in used} != used
                ):
                    continue
                trans.update(dict(zip(fs, r)))
                orbit.add(tuple(sorted(trans[i] for i in ex)))
        n = len(todo & orbit)
        todo -= orbit
        assert n
        if not pairs:
            totals[red + "/" + blue] += n
            continue
        x, g = play(h + red + blue)
        for test in ("N15", "M17", "K15", "P11", "P13", "Q13", "Q15"):
            if apply(x, g, tuple(prev) + tuple(e(p) for p in pairs), test):
                totals[test] += n
                break
        else:
            raise RuntimeError([h, line])
    assert not todo
    print(h, totals)


verify("01021314", t.T0)
verify("010213141535", t.T1, ((3, 5),))
verify("010213140323", t.T2)
h = "0102131403231545"
verify(h, t.T3)
verify(h + "1612", t.T5)
h += "16120656"
verify(h, t.FIRST)
verify(h + "3505", t.AFTER35)
verify(h + "3605", t.AFTER36)
verify(
    h + "0705",
    t.AFTER07.replace("78 68", "78 24").replace("89 37 12 37 4a 56", "89 24"),
)
