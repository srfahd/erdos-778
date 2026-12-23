"""Short reduction after the two exceptional contacts in mixedstart."""
from collections import Counter
from itertools import combinations, product

def edge(u, v):
    assert u != v
    return tuple(sorted((u, v)))

def check():
    count = Counter()
    leaves = set(range(12))
    edges = set(combinations(range(12), 2))
    for X, Y in product(range(3, 12), repeat=2):
        t = 3 if 3 not in (X, Y) else 4 if 4 not in (X, Y) else X
        switch = {3: t, t: 3}
        x, y = switch.get(X, X), switch.get(Y, Y)
        assert y != 3 and (x != 3 or y == 4)
        g, h = edge(1, x), edge(0, y)
        blue = {(0, 1), (0, 2), (0, 3)}
        red = {(5, 7), g, h}
        moves = (edges - red - blue) | {(6, 12)}
        assert len(moves) == 61
        for k in sorted(moves):
            # Charge a6 to red whether just played or still free.
            scores = [-1]*6 + [1]*6
            free = edges - red - blue - {k}
            for c, group in [(1, (red | {k}) & edges), (-1, blue)]:
                for i, j in group:
                    scores[i] += c
                    scores[j] += c
            if (x == 3 and 0 in k) or (x == y == 7 and 7 in k):
                count["open34" if x == 3 else "open77"] += 1
                continue
            if x != 3 and 2 not in k and 3 not in k:
                b = (2, 3)
                assert b in free and scores[2] + scores[3] == -4
                W = leaves - set(b)
                for u in W:
                    assert (edge(u, 2) in free) == (edge(u, 3) in free)
                holes = (edges - free) & set(combinations(sorted(W), 2))
                assert len(holes) in (4, 5)
                omit = (0, 5) if x == y == 5 and 5 in k else (0, 1)
                assert omit in holes
                holes.remove(omit)
                assert max(sum(i in e for e in holes) for i in W) <= 3
                for i in W:
                    twice = scores[i]+sum(i in e for e in free if set(e)<=W)-4
                    assert twice % 2 == 0 and twice//2 + (i in omit) <= 3
                count["ten"] += 1
                continue
            assert 0 not in k
            w = 3 if 3 in k else 2
            j = sum(k) - w
            if x == 3:
                pair = (1, 3)
                choice = sum(k) - (1 if 1 in k else 3) if 1 in k or 3 in k else 7
                count["double"] += 1
            elif k in ((1, 2), (1, 3), (2, 3)) or j != y:
                pair = (2, 3)
                choice = j
                count["ordinary"] += 1
            elif x == y:
                pair = edge(1, w)
                choice = 7
                count["same"] += 1
            else:
                pair = edge(1, 5-w)
                choice = x
                count["different"] += 1
            if choice == 0 or edge(0, choice) not in free:
                choice = min(i for i in range(1, 12) if (0, i) in free)
            assert choice not in (0, *pair)
            free.remove(edge(0, choice))
            scores[0] -= 1
            scores[choice] -= 1
            assert scores[0] == -4 and sum(0 in e for e in free) == 6
            W = leaves - {0, *pair}
            u, v = pair
            singles = {i for i in W if (edge(u, i) in free) != (edge(v, i) in free)}
            assert scores[u]+scores[v] + 2*(pair in free) + len(singles)%2 <= 0
            graph = set(combinations(sorted(W), 2))
            holes = graph - free
            assert {5, 7} <= W and (5, 7) in holes and len(holes) <= 2
            extra = []
            for i in W:
                cost = scores[i] + (i in singles) + ((0, i) in free)
                twice = sum(i in e for e in graph & free) + cost - 4
                assert twice % 2 == 0
                extra.extend([i] * max(0, twice//2 - (2 if i < 6 else 3)))
            assert len(extra) <= 1 and 7 not in extra
            assert not extra or len(holes) == 1
    assert sum(count.values()) == 81*61
    return count

if __name__ == "__main__":
    print(check())

