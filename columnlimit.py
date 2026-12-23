"""Check the exterior constructions and both order parities in columnlimit.md."""

from itertools import combinations


def edge(x, y):
    assert x != y
    return tuple(sorted((x, y)))


def graph(m):
    def offset(j):
        return {edge(i, (i+j) % m) for i in range(m)}

    red = set()

    def add(es):
        assert red.isdisjoint(es)
        red.update(es)

    t = m // 4
    if m % 2 == 0:
        k = m//2 - 1
        for j in range(2, 2+k//2):
            add(offset(j))
        if k % 2:
            add(offset(m//2))
        red.remove((1, m-1))
        add({(0, 1), (0, m-1)})
        add({(1+2*i, 2+2*i) for i in range(t-1)})
    elif m % 4 == 1:
        for j in range(1, t+1):
            add(offset(j))
    else:
        for j in range(3, t+3):
            add(offset(j))
        add({(0, 1), (0, 2), (0, m-1)})
        add({(3+2*i, 4+2*i) for i in range(2*t-2)})
    return red


def check(m):
    edges = set(combinations(range(m), 2))
    M = len(edges)
    n_edges = M + 2*m + 1
    second = graph(m)
    first = edges - second
    if M % 2:
        first.remove(min(first))
    assert first.isdisjoint(second) and first | second <= edges
    assert len(edges - first - second) == M % 2

    def scores(red):
        assert len(red) + m + 1 == (n_edges+1)//2
        out = [1-m] * m
        for a, b in red:
            out[a] += 2
            out[b] += 2
        return out

    one = scores(first) + [1+m, 1-m]
    assert max(one) + min(one) == 2
    leaves = scores(second)
    for k in range(m+1):
        two = leaves + [1 + 2*k - m, 1 + m - 2*k]
        assert max(two) + min(two) == 2
        assert sum(one) == sum(two) == 2 * (n_edges % 2)
    return m + 1


if __name__ == '__main__':
    print(sum(check(m) for m in range(4, 101)))
