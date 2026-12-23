"""Check the nine-vertex margins with one complete blue row."""
from itertools import combinations, permutations
from collections import Counter


def check(k):
    V = range(9)
    start = [2,2,2] + [1]*(k-2) + [-1]*k + [0]*(8-2*k)
    used = {(0,i) for i in range(1,2*k+1)} | {(1,2)}
    E = set(combinations(V,2)) - used
    margins = {}
    close = []
    for mask in range(1,512):
        S = {v for v in V if mask >> v & 1}
        m = sum(4-start[v] for v in S) - sum(u in S and v in S for u,v in E)
        margins[mask] = m
        if m < 3:
            close.append(mask)
    assert margins[511]==2*k-3
    assert set(close)=={1,2,4} | ({511} if k==2 else set())
    assert len(E)-2==33-2*k
    edges = [sum(1<<i for i in e) for e in E]
    for a in (1,2):
        without = [e for e in edges if not e & (1<<a)]
        assert len(without) >= 23
        charge = [int((min(a,i),max(a,i)) in E) for i in V]
        for mask in range(1,512):
            if mask & (1<<a):
                continue
            d = sum(4-start[v]-charge[v] for v in V if mask>>v&1)
            d -= sum((e&mask)==e for e in without)
            assert d == margins[mask|(1<<a)]-2
            if mask == 511^(1<<a):
                assert d-1+2>=0 and d+3>=0
            else:
                assert d>=1
    counts = Counter()
    for f,g,h in permutations(edges,3):
        if f&1:
            continue
        for row in range(1,9):
            chosen = 1<<row
            for m in close:
                d=margins[m]-bool(m&f)
                assert d>=0
                d-=bool(m&g)
                assert d>=0 or (m==511 and d+3>=0)
                d+=2*bool(m&chosen)-bool(m&h)
                hit = bool(m&f&g&h&6) and m!=511 and m!=chosen
                assert (d<0)==hit
            counts[bool((f&g&h&6)&~chosen)]+=1
    print(k,dict(counts))


if __name__=="__main__":
    check(2)
    check(3)
