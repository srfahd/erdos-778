"""Construct legal mirror counterplays and test worst remaining signs."""

from itertools import combinations


def edge(x, y):
    assert x != y
    return min(x, y), max(x, y)


def play(n, opening=None):
    single_center = opening is None
    x, y, t = n-1, n-2, n-3
    m = n - (3 if single_center else 2)
    r = m//2
    assert r >= 3 and (not single_center or n % 2)
    leaves = set(range(m))
    nonsingle = set(range(2*r))
    pairs = list(combinations(range(r), 2))
    E = set(combinations(range(n), 2))
    scores = [0]*n
    sign = 1

    def take(e):
        nonlocal sign
        E.remove(e)
        for i in e:
            scores[i] += sign
        sign = -sign

    def p(i):
        return i ^ 1 if i < 2*r else i

    def mirrored(i, j):
        assert sign == 1 and i != p(j)
        assert i in leaves and j in leaves
        take(edge(i,j))
        take(edge(p(i), p(j)))

    take(edge(x,y))
    if single_center:
        take(edge(y,t))
        for i in leaves:
            take(edge(y if i % 2 else t,i))
            take(edge(t if i % 2 else y,i))
        S = edge(x,t)
        marker = -1
    else:
        z, center = opening
        take(edge(z,center))
        S = edge(p(z),center) if z < 2*r else edge(z, x+y-center)
        marker = z // 2

    A = int(marker == 0)
    aux = next(i for i in range(r) if i not in (marker, A))
    counts = [0]*r
    assigned = []
    for i, j in pairs:
        if A in (i, j):
            hit = A if single_center and aux in (i,j) else i+j-A
        elif marker in (i,j):
            hit = marker if aux in (i,j) else i+j-marker
        else:
            hit = i
        assigned.append((2*hit + counts[hit]%2, 2*(i+j-hit)))
        counts[hit] += 1
    assert counts[A] == int(single_center)
    if 0 <= marker < r:
        assert counts[marker] == 2

    for j in range(r):
        first = 2*j
        if single_center:
            if j != A and counts[j]%2:
                first += 1
            take(edge(first,x))
            take(edge(p(first),x))
        elif j == marker:
            take(edge(z,x+y-center))
            take(edge(p(z),x+y-center))
        else:
            u = first if j == A else first+1
            v = u if j == A or counts[j]%2 else p(u)
            for i, c in ((u,x),(v,y)):
                take(edge(i,c))
                take(edge(p(i),c))
    if m%2 and marker != r:
        take(edge(m-1,x))
        take(edge(m-1,y))
    assert S in E and sign == 1
    assert all(f == S or set(f) <= leaves for f in E)
    for i, j in assigned:
        mirrored(i,j)
        mirrored(i,j+1)
    if m%2:
        for i in range(r):
            mirrored(2*i,m-1)
    take(edge(2*A, 2*A+1))
    assert E == {S} | {(2*i, 2*i+1) for i in range(r) if i != A}
    assert sign == -1
    delta = n % 2
    a = 2*A
    assert scores[a:a+2] == [3+delta, -1-delta]

    for b in sorted(E):
        if b != S:
            red = S
        elif 0 <= marker < r:
            red = (2*marker,2*marker+1)
        else:
            red = min(E - {S})
        assert red in E and red != b
        low = scores.copy()
        for f in E:
            for i in f:
                low[i] += 1 if f == red else -1
        assert min(low) == -1-delta and low[a] == 3+delta
    return len(E)


if __name__ == '__main__':
    count = sum(play(n, (z,c)) for n in range(8,49)
                for z in range(n-2) for c in (n-1,n-2))
    odd = sum(play(n) for n in range(11,50,2))
    print("Two centers", count, "one center", odd)
