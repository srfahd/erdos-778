"""One more exact reduction for Bob in the eleven-vertex game."""

from functools import lru_cache
from itertools import combinations

V = "0123456789A"
E = tuple("".join(f) for f in combinations(V, 2))


def start(history):
    edges = set(E)
    scores = dict.fromkeys(V, 0)

    def play(e, d):
        edges.remove(e)
        for v in e:
            scores[v] += d

    for v in V[1:7]:
        play("0" + v, 1 if v in "12" else -1)
    scores["0"] = 2
    play("12", 1)
    s = "9A56573646353849" + history
    assert len(s) % 4 == 0
    for i in range(0, len(s), 2):
        play(s[i : i + 2], 1 if i % 4 == 0 else -1)
    return edges, scores


def project(edges, scores, pair, expected):
    a, b = pair
    assert a in scores and b in scores and pair not in edges
    assert all(len(e) == 2 or e not in pair for e in edges)
    rest = {v: s for v, s in scores.items() if v not in pair}
    board = {f for f in edges if not set(f).intersection(pair)}
    links = set()
    for v in rest:
        n = sum("".join(sorted((u, v))) in edges for u in pair)
        if n == 1:
            assert v not in board
            board.add(v)
            links.add(v)
    assert links == set(expected)
    assert sum(scores[v] for v in pair) + len(links) <= 0
    return board, rest


def check(board, scores):
    v = list(scores)
    edges = [tuple(v.index(c) for c in e) for e in sorted(board)]
    assert len(v) == 7 and len(edges) % 2 == 0

    @lru_cache(None)
    def win(free, s):
        if not free:
            return max(s) + min(s) <= 0
        red = bin(free).count("1") % 2 == 0
        d = 1 if red else -1
        # The weights order the moves without excluding any.
        w = tuple(100 if h < -2 else 50 if h > 2 else abs(h) * 10 + d * h for h in s)
        val = sorted(
            [
                (w[e[0]] + (w[e[1]] if len(e) == 2 else 0), i)
                for i, e in enumerate(edges)
                if (free >> i) & 1
            ],
            reverse=True,
        )
        for _, i in val:
            z = list(s)
            for x in edges[i]:
                z[x] += d
            child = win(free ^ (1 << i), tuple(z))
            if red and not child:
                return False
            if not red and child:
                return True
        return red

    assert win((1 << len(edges)) - 1, tuple(scores.values()))
    print("".join(v), len(edges), win.cache_info().misses)
    win.cache_clear()


if __name__ == "__main__":
    check(*project(*project(*start("34594516"), "45", "7"), "9A", ""))
    check(*project(*project(*start("34595808"), "46", "59"), "38", ""))
