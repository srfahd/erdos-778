from functools import lru_cache as cache
from itertools import combinations as choose


def canonical(a, b):
    return tuple(sorted([tuple(sorted(a)), tuple(sorted(b))]))


def safe(a, b):
    if a[-1] + a[0] >= 2 and a[-1] + b[0] >= 4:
        return False
    if b[-1] + b[0] >= 2 and b[-1] + a[0] >= 4:
        return False
    return a[-1] + a[0] < 2 or b[-1] + b[0] < 2


@cache(None)
def good(k, state):
    a, b = state
    if k == 0:
        return safe(a, b)
    n = len(a)
    v = a + b

    @cache(None)
    def w(r, u):
        if not u:
            z = [x + (-1 if not r >> i & 1 else 1) for i, x in enumerate(v)]
            return good(k - 1, canonical(z[:n], z[n:]))
        for i in range(2 * n):
            if u >> i & 1 and not (i % n and v[i] == v[i - 1] and u >> (i - 1) & 1):
                y = u ^ (1 << i)
                if not any(
                    w(r | (1 << i), y ^ (1 << j))
                    for j in range(2 * n)
                    if y >> j & 1
                    and not (j % n and v[j] == v[j - 1] and y >> (j - 1) & 1)
                ):
                    return False
        return True

    return w(0, (1 << (2 * n)) - 1)


@cache(None)
def opening(k, n, state, E):
    if not E:
        return good(k, canonical(state[:n], state[n:]))
    t = 1 if len(E) % 2 else -1
    return (any if t == -1 else all)(
        opening(k, n, tuple(x + t * (i in e) for i, x in enumerate(state)), E - {e})
        for e in E
    )


def start(k, n):
    return opening(
        k,
        n,
        tuple([1, 1] + [0] * (n - 2)) * 2,
        frozenset(
            e for i in (0, n) for e in choose(range(i, i + n), 2) if e != (i, i + 1)
        ),
    )


if __name__ == "__main__":
    for n in range(2, 5):
        for k in range(0, 7):
            s = start(k, n)
            print(n, k, s, good.cache_info(), flush=True)
            if not s and k >= 3:
                break
