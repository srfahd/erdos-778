"""Check the alternative response to the last ordinary orbit."""

from collections import Counter
from itertools import combinations, product


def edge(x, y):
    return min(x,y), max(x,y)


def test(k, singleton, one=False):
    m = 2*k + singleton
    assert not (one and singleton)
    off = singleton or one
    E = set(combinations(range(m), 2))
    internal = [(2*i, 2*i+1) for i in range(k)]
    ordinary = E-set(internal)
    counts = Counter()

    def check(v):
        assert min(v) + max(v) <= 0

    # Signed magnitudes have the common parity. Charge the promised spoke
    # to red throughout, and every unreserved internal edge to red.
    for values in product(range(-4+off,5,2), repeat=k):
        d = [z for s in values for z in (s,-s)] + [0]*singleton
        centers = [2] if one else ([0,2] if singleton else [1,1])
        top = max(map(abs, values))
        active = {i for i,q in enumerate(values) if abs(q)==top}
        for h in ordinary:
            def outcome(blues):
                v = d+centers
                if h not in blues:
                    for j in h:
                        v[j] += 2
                for f in internal:
                    for j in f:
                        v[j] += -1 if f in blues else 1
                check(v)
            if len(active)>1:
                for a in active:
                    outcome({h,internal[a]})
                counts["tie"]+=1
                continue
            a, = active
            if not set(h)&set(internal[a]):
                outcome({internal[a]})
                counts["away"]+=1
            elif 2*k in h:
                outcome({internal[a]})
                counts["singleton"]+=1
            else:
                b, = {v//2 for v in h}-{a}
                outcome({internal[a],h})
                outcome({internal[a],internal[b]})
                counts["split"]+=1
    print(m, "one" if one else "two", dict(counts), sum(counts.values()))
    return sum(counts.values())


if __name__=="__main__":
    print("Total", test(3,0)+test(3,1)+test(4,0,True))
