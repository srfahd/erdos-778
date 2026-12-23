"""Check the sparse mirror obstruction up to the last internal move."""

from math import floor, log, sqrt


def check(n, opening=None):
    b = int(opening is None)
    x, y, t = n-1, n-2, n-3
    m = n-2-b
    M = m-2
    r = m//2
    L = sqrt(2*M*log(M+6))
    k = next((i for i in range(1, r) if i > L + b + (M-i)%2), None)
    if M >= 48:
        assert k and k <= floor(L)+3 < M/2
    if k is None:
        return 0
    d = [0]*n
    played = set()
    sign = 1

    def e(i, j):
        assert i != j
        return min(i,j), max(i,j)

    def play(i, j):
        nonlocal sign
        assert e(i,j) not in played
        played.add(e(i,j))
        d[i] += sign
        d[j] += sign
        sign *= -1

    play(x,y)
    if b:
        assert n%2 and not m%2
        play(y,t)
        for i in range(m):
            play(y if i%2 else t,i)
            play(t if i%2 else y,i)
        S = e(x,t)
        marker = -1
    else:
        z,c = opening
        play(z,c)
        marker = z//2
        S = e(z^1,c) if marker<r else e(z,x+y-c)

    a = 2 if not marker else 0
    for j in range(r):
        i = 2*j
        if b:
            play(i,x)
            play(i+1,x)
        elif j == marker:
            play(z,x+y-c)
            play(z^1,x+y-c)
        else:
            play(i,x)
            play(i+1,x)
            play(i if i == a else i+1,y)
            play(i+1 if i == a else i,y)
    if m%2 and marker!=r:
        play(m-1,x)
        play(m-1,y)
    assert sign == 1 and S not in played
    assert a not in S and a+1 not in S
    assert d[a:a+2] == [2-b,b-2]
    selected = [2*j for j in range(r) if 2*j!=a][:k]
    for w in selected:
        play(a,w)
        play(a+1,w+1)
    play(a,a+1)
    assert sign == -1 and d[a:a+2] == [k+3-b, -k-1+b]
    outside = [i for i in range(m) if i not in (a,a+1)]
    for i in (a,a+1):
        assert sum(e(i,w) not in played for w in outside) == M-k
    assert len(played) == n*(n-1)//2 - M*(M-1)//2 - 2*(M-k) - 1
    for w in outside:
        used = sum(e(i,w) in played for i in (a,a+1))
        assert d[w] - (2-used) >= -3
    assert min(d[i]-(i in S) for i in range(m,n)) >= -2
    assert k + 3 - b - (M-k)%2 > 3 + L
    return 1


if __name__ == "__main__":
    print("Two centers", sum(check(n,(i,c)) for n in range(8,101)
                             for i in range(n-2) for c in (n-1,n-2)))
    print("Single center", sum(check(n) for n in range(11,101,2)))
