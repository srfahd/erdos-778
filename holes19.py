from itertools import combinations as co, product

V = set(range(19))
E = {tuple(a) for a in co(range(19), 2)}


def pv(k):
    return tuple(sorted(map(int, k)))


for last in ["78", "89"]:
    red = {pv(k) for k in ("01 13 03 15 16 06 07 " + last).split()}
    blue = {pv(k) for k in "02 14 23 45 12 56 05 24".split()}
    a, b, c = {1, 5}, {2, 4}, {3}
    board = V - a - b - c

    def score(i):
        return sum(i in e for e in red) - sum(i in e for e in blue)

    print(last, [score(i) for i in range(10)])
    H = E - red - blue
    S1 = [{pv("25"), pv("35")}, {pv("04"), pv("34")}]
    split = set.union(*S1)
    assert len(split) == 4 and split <= H
    H -= split
    for D in (a, b):
        for u in board:
            t = {tuple(sorted([v, u])) for v in D} & H
            assert len(t) in (0, 2), (D, u, t)
            H -= t
    assert all(not set(e) & (a | b) for e in H)
    assert len([e for e in H if 3 in e]) == 13
    for ps in product(range(2), repeat=2):
        add = {v: 0 for v in V}
        for pair, choice in zip(S1, ps):
            for j, e in enumerate(pair):
                for v in e:
                    add[v] += 1 if j == choice else -1
        assert sum(score(i) + add[i] for i in a) == 0
        assert sum(score(i) + add[i] for i in b) <= -6
        assert score(3) + add[3] <= 3
        for i in board:
            holes = {e for e in red if set(e) <= board and i in e}
            assert score(i) + add[i] + (tuple(sorted([3, i])) in H) <= len(holes) + 1
    holes = {e for e in red if set(e) <= board}
    assert holes == {pv("06"), pv("07"), pv(last)}
    bad = []
    for e in H:
        if 3 in e:
            continue
        deg = sorted([sum(v in t for t in (holes | {e})) for v in board], reverse=True)
        assert deg[0] <= 3
        if deg[:4] in ([3, 2, 2, 1], [2, 2, 2, 2]):
            bad.append(e)
    assert set(bad) == ({pv("08"), pv("67"), pv("68")} if last == "78" else set())
    print("Exceptions", sorted(bad))
from collections import Counter
import itertools as it

P = list(zip(range(4, 12, 2), range(5, 12, 2)))
for e in [(1, 4), (4, 5), (1, 2)]:
    counts = Counter()
    for k in range(5):
        for played in co(P, k):
            for orient in product(*played):
                B = set(orient)
                U = set(range(4, 12)) - set(it.chain(*played))
                R = set(range(1, 12)) - B - U
                for f in co(range(1, 12), 2):
                    if f == e:
                        continue
                    D = set(e) | set(f)
                    if not k:
                        assert (
                            max(
                                sum(i in a for a in {(0, 1), (0, 2), (0, 3), e, f})
                                for i in range(12)
                            )
                            <= 3
                        )
                        D5 = {(0, 1), (0, 2), (0, 3), e, f}
                        if len(set(it.chain(*D5))) == 4:
                            assert e == (1, 2)
                            counts[k, "diamond"] += 1
                        else:
                            counts[k, "fresh"] += 1
                        continue
                    clean = [pair for pair in P if set(pair).isdisjoint(D)]
                    assert clean
                    pairs = []
                    if k >= 3 or (k == 2 and (len(D) == 4 or B & D)):
                        pairs = clean
                    elif k == 1 and len(D) == 3 and not B & D:
                        if D & U:
                            assert R - D
                            for r in R - D:
                                H = {(0, p) for p in R - {r}} | {e, f}
                                assert (
                                    len(H) == 5
                                    and max(sum(i in a for a in H) for i in range(12))
                                    <= 3
                                    and len(set(it.chain(*H))) > 4
                                )
                            counts[k, "five"] += 1
                        else:
                            assert (
                                len(R) == 4 and len(B) == 1 and D <= R and len(U) >= 2
                            )
                            counts[k, "path in R"] += 1
                        continue
                    elif len(U - D) >= 2:
                        pairs = list(co(U - D, 2))
                    else:
                        assert k == 2 and D <= U and len(D) == 3
                        for p in played:
                            assert len(R - set(p)) == 4 and len(B - set(p)) == 1
                        counts[k, "path in U"] += 1
                        continue
                    for pair in pairs:
                        C = B - set(pair)
                        assert (len(D) == 4 and C) or (
                            len(D) == 3 and ((C & D) or len(C) >= 2)
                        )
                    counts[k, "nine"] += 1
    print(e, sorted(counts.items()))
