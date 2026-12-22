from functools import lru_cache
from itertools import combinations


def minimal(S):
    r = set()
    for x in sorted(S, key=int.bit_count):
        if not any((y & x) == y for y in r):
            r.add(x)
    return r


def game(n):
    k = (n - 1) // 2
    delta = n * (n - 1) // 2 % 2
    t = k - delta
    path = [v for i in range(k - 1) for v in [i, i + k]] + [k - 1]
    P, Q, R = 2 * k - 1, 2 * k, 2 * k + 1
    edges = list(zip(path, path[1:])) + ([(P, Q)] if delta else [])
    D = (
        [1 - t]
        + [2 - t] * (k - 2)
        + [1 - t]
        + [t] * (k - 1)
        + [[-1, 4 - t, -1], [0, 2 - t], [-1, 2 - t, 1], [0, 2 - t]][n % 4]
    )
    D[P] -= delta
    D[Q] -= delta
    assert len(D) == n and sum(D) == 0

    @lru_cache(None)
    def play(free, s):
        if not free:
            m = max(s)
            return {1 << i for i, a in enumerate(s) if a + m <= 0}, ()
        red = (len(edges) - len(free)) % 2 == 0
        K = {0} if red else set()
        later = []
        for u, v in free:
            d = list(s)
            d[u] += 1 if red else -1
            d[v] += 1 if red else -1
            x, qs = play(free - {(u, v)}, tuple(d))
            if red:
                K = minimal({i | j for i in K for j in x})
            else:
                K = minimal(x | K)
            later.append(qs)
        horizon = tuple(map(max if red else min, zip(*later)))
        if red:
            horizon = (min(map(int.bit_count, K), default=n + 1),) + horizon
        return K, horizon

    out, q = play(frozenset(edges), tuple(D))
    assert q == tuple(range(k, 1 - delta, -1)), (q, k, t)
    print(n, k, t, q, play.cache_info().currsize, flush=True)


for n in range(9, 17):
    game(n)
