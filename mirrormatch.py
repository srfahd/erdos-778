"""Small instances of the response at a matching and its timing obstruction."""

from collections import Counter
from itertools import combinations, product


def edge(x, y):
    return min(x, y), max(x, y)


def response(k, singleton, one=False):
    """Use one representative matching of each shape, with signed scores."""
    counts = Counter()
    parity = singleton or one
    z = 2*k
    centers = [2] if one else ([0, 2] if singleton else [1, 1])
    internal = [(2*i, 2*i+1) for i in range(k)]
    for single_h in range(singleton+1):
        h = (0, z if single_h else 2)
        first = 2-single_h
        for single_left in range(singleton-single_h+1):
            for pairs in range((k-first-single_left)//2+1):
                blocks = [(first+2*i, first+2*i+1) for i in range(pairs)]
                if single_left:
                    blocks.append((first+2*pairs, k))
                links = [(edge(2*i, 2*j), edge(2*i+1, min(2*j+1, z)))
                         for i,j in blocks]
                touched = {i for b in blocks for i in b}
                moves = {h} | set(internal) | {g for t in links for g in t}
                assert len(moves) == 1+k+2*len(links)
                choices = [range(-4+(parity ^ (i in touched)), 5, 2)
                           for i in range(k)]
                for u in product(*choices):
                    v = [abs(a)+(i in touched) for i,a in enumerate(u)]
                    w = max(v)
                    top = {i for i in range(k) if v[i] == w}
                    isolated = set(range(k))-touched
                    maxima = top & isolated
                    split, free, start = [], [], set()

                    def check():
                        reserved = [g for t in split for g in t]
                        assert not start & set(reserved)
                        assert len(set(reserved)) == len(reserved)
                        assert (start | set(reserved)) <= moves
                        for picks in product(*split):
                            blue = start | set(picks)
                            scores = [b for a in u for b in (a, -a)] + [0]*singleton + centers
                            for a,b in moves:
                                q = 1 + ((a,b) == h) - 2*((a,b) in blue)
                                scores[a] += q
                                scores[b] += q
                            assert min(scores)+max(scores) <= 0

                    if len(maxima) >= 2:
                        start.update({h, internal[min(maxima)]})
                        counts['two isolated'] += 1
                        check()
                        continue
                    if maxima:
                        a, = maxima
                        start.add(internal[a])
                        if a >= first:
                            counts['away'] += 1
                            check()
                            continue
                        if not single_h:
                            split.append((h, internal[1-a]))
                        counts['incident'] += 1
                    else:
                        start.add(h)
                    reliable = False
                    weak = []
                    for (i,j), (e,f) in zip(blocks, links):
                        if j in top and i not in top:
                            i,j = j,i
                        if i not in top:
                            continue
                        if u[i] < 0:
                            e,f = f,e
                        if j not in top:
                            split.append((internal[i], e))
                            free.append(f)
                            weak.append(i)
                        elif u[i]*u[j] >= 0:
                            split += [(internal[i], internal[j]), (e,f)]
                            reliable = True
                        else:
                            split += [(internal[i], e), (internal[j], f)]
                            reliable = True
                    if not maxima:
                        if reliable:
                            counts['equal block'] += 1
                        else:
                            free += [internal[i] for i in isolated if v[i]==w-2]
                            if len(free) >= 2:
                                split.append(tuple(free[:2]))
                                counts['two witnesses'] += 1
                            else:
                                i, = weak
                                start = {internal[i]}
                                split = []
                                counts['sole block'] += 1
                    check()
    return counts


def obstruction(k, singleton, one=False, end=False):
    """Construct real prefixes. Check all orientations of the reply pairs."""
    z = 2*k
    m = z+singleton
    x,y,t = m,m+1,m+2
    n = m+2+one
    s = edge(x,t if one else (z if end else 6))
    used = set()
    d = [0]*n

    def play(a,b,c):
        assert 0 <= a < n and 0 <= b < n and a != b and edge(a,b) not in used
        used.add(edge(a,b))
        d[a] += c
        d[b] += c

    play(x,y,1)
    if one:
        play(y,t,-1)
        for i in range(m):
            play(y,i,1 if i%2 else -1)
            play(t,i,-1 if i%2 else 1)
    else:
        if end:
            play(y,z,-1)
        else:
            play(x,7,-1)

    extra = {}
    for j in range(4,k):
        for i in range(j):
            extra[i,j] = 2*j+i%2
    for i in range(k):
        a,b = 2*i,2*i+1
        q = int(i >= 4 and i%2)
        if one:
            high = b if i in (1,2) or q else a
            play(x,high,1)
            play(x,high^1,-1)
        else:
            for c,high in ((x,b if i in (1,2) or q else a),
                           (y,b)):
                if edge(c,high) == s:
                    continue
                play(c,high,1)
                play(c,high^1,-1)
    if singleton and not end:
        play(x,z,1)
        play(y,z,-1)

    def partner(i):
        return i if i == z else i^1

    def ordinary(a,b):
        play(a,b,1)
        play(partner(a),partner(b),-1)

    for a,b in [(0,2),(0,4),(0,5),(1,6),(1,7),(2,6),(2,7),
                (4,6),(4,7),(2,4)]:
        ordinary(a,b)
    for (i,j),a in extra.items():
        ordinary(a,2*i)
        ordinary(a,2*i+1)
    if singleton:
        for i in range(k):
            ordinary(z,2*i)
    play(0,3,1)
    pairs = [((1,2),(0,1)), ((2,5),(4,5)), ((3,4),(2,3))]
    if not (one or end):
        pairs.append((s,(6,7)))
    remaining = set(combinations(range(n),2))-used
    assert remaining == {s,(1,2),(0,1),(2,5),(4,5),(3,4),(2,3)} | {
        (2*i,2*i+1) for i in range(3,k)}
    for red in product(*pairs):
        scores = d.copy()
        for a,b in remaining:
            q = 1 if (a,b) in red else -1
            scores[a] += q
            scores[b] += q
        assert min(scores)+max(scores) >= 2
    return 2**len(pairs)


if __name__ == '__main__':
    total, examples = Counter(), 0
    for singleton,one in [(0,False),(1,False),(0,True)]:
        for k in range(3+one,7):
            total.update(response(k,singleton,one))
        for k in range(4,13):
            for end in range(singleton+1):
                examples += obstruction(k,singleton,one,end)
    print(total, sum(total.values()))
    print('Obstruction',examples)
