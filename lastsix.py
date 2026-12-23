"""Light outcomes with a prescribed last three rounds."""
from functools import lru_cache
from collections import Counter

def expand(edges):
    """Vertex 0 finishes negative, the other names are in order of appearance."""
    fresh = max([0] + [v for e in edges for v in e]) + 1
    for i in range(fresh + 1):
        for j in range(i + 1, max(i + 1, fresh) + 1):
            if (i, j) not in edges:
                yield (i,j)

def check(edges):
    n = 1+max(v for e in edges for v in e)
    d = [-2]+[0]*(n-1)
    for i,e in enumerate(edges):
        for v in e:
            d[v] += -1 if i%2==0 else 1

    @lru_cache(None)
    def strict(red,blue):
        free = 63^red^blue
        if not free:
            final = d[:]
            for i,e in enumerate(edges):
                for v in e:
                    final[v] += 1 if red >> i & 1 else -1
            return max(final)+min(final)<=-2
        if bin(free).count("1")%2==0:
            return all(strict(red|(1<<i),blue) for i in range(6) if free>>i&1)
        return any(strict(red,blue|(1<<i)) for i in range(6) if free>>i&1)
    return strict(5,10) and strict(1,2) and strict(0,0)

def gen(e):
    if len(e)==6:
        yield e
    else:
        for x in expand(e):
            yield from gen(e+[x])

def summarize(e):
    return sum(0 in u for u in e[::2]),sum(0 in u for u in e[1::2])

def shape(e):
    def neighbors(x, edges):
        return {u+v-x for u,v in edges if x in (u,v)}
    n = neighbors(0,e)
    assert len(n) == 3
    if summarize(e)[0] == 0:
        assert len(set.intersection(*map(set,e[::2]))) == 1
        assert all(len(set(e[i]) & set(e[i+1])) == 1 for i in [0,2,4])
    for u in range(1,13):
        if len(n & neighbors(u,e)) == 3:
            return "complete"
    for u in n:
        if len(n & neighbors(u,e)) == 2:
            return "chord"
    assert False, e

if __name__=="__main__":
    allcases=Counter()
    valid=Counter()
    shapes=Counter()
    for e in gen([]):
        v=summarize(e)
        if v[0]>1:continue
        allcases[v]+=1
        if check(e):
            assert v in ((0,3),(1,2)), e
            valid[v]+=1
            shapes[(v,shape(e))]+=1
    print(allcases,valid,shapes)
