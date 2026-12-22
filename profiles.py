"""Recover the cap prefix, check both Alice strategies and print replay roots."""

from itertools import combinations, permutations, product
from pathlib import Path
import gzip

if not __debug__:
    raise RuntimeError("Run without -O so the checks are enabled")

cap = Path(__file__).parent / "certificates/degree/P10.cap.gz"
with gzip.open(cap, "rb") as f:
    data = f.read(11)
assert list(data) == [105, 100, 100, 100, 101, 100, 100, 104, 100, 100, 100]

history = []
V = range(10)
free = {10 * i + j for i in V for j in range(i)}
active = set(V)
need = [4] + [3] * 9
single = [[] for i in V]
D = [2] + [0] * 9
pairs = []
batches = []


def endpoints(e):
    return set(divmod(e, 10))


def ordered():
    return sorted(free | {11 * i for i in active if single[i]})


def claim(code, blue):
    i, j = divmod(code, 10)
    if i == j:
        assert len(single[i]) == 1
        e = single[i].pop()
    else:
        e = code
        free.remove(e)
    for v in endpoints(code):
        need[v] -= int(blue)
    for v in endpoints(e):
        D[v] += 1 - 2 * int(blue)
    return e


def reduce():
    while True:
        prev = active.copy()
        for i in sorted(prev):
            if len(single[i]) >= 2:
                batches.append(tuple(sorted(single[i])))
            while len(single[i]) >= 2:
                pairs.append(tuple(single[i][:2]))
                del single[i][:2]
                need[i] -= 1
            if need[i] <= 0:
                active.remove(i)
                for e in sorted(free):
                    if i in endpoints(e):
                        free.remove(e)
                        (j,) = endpoints(e) - {i}
                        single[j].append(e)
        if active == prev:
            return


for c in data:
    red = claim(ordered()[0], False)
    w = {}
    for i in active:
        d = sum(i in endpoints(e) for e in free)
        w[i] = 10000 // (2 + d + len(single[i]) - 2 * need[i]) - 150 * need[i] + d
    weight = {e: sum(w[v] for v in endpoints(e)) for e in ordered()}
    best = max(weight.values())
    blue = claim([e for e in ordered() if weight[e] == best][c - 100], True)
    reduce()
    history.extend([red, blue])
assert not active
assert [e for L in single for e in L] == [75]
assert D == [2, 1, 1, 2, 2, -1, -1, -1, -2, -1]
assert history == [
    10,
    70,
    20,
    30,
    21,
    40,
    31,
    51,
    32,
    82,
    41,
    61,
    42,
    92,
    43,
    81,
    50,
    52,
    53,
    73,
    74,
    54,
]
fixed = [(71, 72), (91, 97), (62, 76), (85, 87), (95, 98), (80, 90), (83, 93), (84, 94)]
pool = (60, 63, 64, 65, 86, 96)
assert batches == fixed + [pool]
left = {10 * i + j for i in V for j in range(i)} - set(history)
assert set(sum(fixed, ()) + pool + (75,)) == left

# Alice wins after four specific paired rounds even if Bob stops pairing.
first = [(76, 62), (97, 91), (85, 87), (98, 95)]


def color(pairs, red):
    d = D.copy()
    for e in red:
        for i in endpoints(e):
            d[i] += 1
    for r, b in pairs:
        for i in endpoints(r):
            d[i] += 1
        for i in endpoints(b):
            d[i] -= 1
    return d


remaining = [(63, 64), (83, 84), (93, 94), (80, 86), (90, 96), (65, 75), (71, 72)]
assert set(sum(first + remaining, ()) + (60,)) == set(sum(pairs, ()) + (75,))
assert set(map(frozenset, first)) <= set(map(frozenset, pairs))
assert color(first, [60]) == [3, 0, 0, 2, 2, -1, 0, 0, -1, -1]
for signs in product([1, -1], repeat=7):
    d = color(first + [pair[::s] for s, pair in zip(signs, remaining)], [60])
    assert max(d) > -min(d)
# Branch over every permitted tie-breaking choice by either player.
branches = 0
A = {60, 63, 64}
T = {86, 96}
U = A | T | {65}
for k in (1, 2, 3):
    r = 65 if k == 1 else 60
    for b in sorted(U - {r}):
        rest = U - {r, b}
        options = rest & (T if b in T else A)
        assert options
        for r2 in sorted(options):
            for b2 in sorted(rest - {r2}):
                rest2 = rest - {r2, b2}
                final = rest2 & (A if b in T else T)
                assert final
                for r3 in sorted(final):
                    branches += 1
                    (b3,) = rest2 - {r3}
                    reds = {r, r2, r3}
                    assert len(reds & A) == min(k, 2) and len(reds & T) == 1
                    p = [
                        (r, b),
                        (r2, b2),
                        (r3, b3),
                        (72, 71),
                        (97, 91),
                        (85, 87),
                        (98, 95),
                        (93, 83),
                        (84, 94),
                        (62, 76) if k == 3 else (76, 62),
                        (80, 90) if 96 in reds else (90, 80),
                    ]
                    assert set(sum(p, ())) == set(sum(pairs, ()))
                    d = color(p, [75])
                    assert min(d) == -1 and max(d) == 3 and d.count(3) == k
                    assert d[-2:] == [-1, -1]
assert branches == 84


# Emit full alternating histories in the original labels. The verifier
# reconstructs a fresh signed board for each line.
def root(side, moves):
    assert set(moves) <= left and len(moves) == len(set(moves))
    print(side, "".join(map(str, history + list(moves))))


root("B", ())
for r, b in permutations(sorted(left), 2):
    root("B", (r, b))
root("R", (60, 62, 80, 63))


def partitions(edges):
    if not edges:
        yield []
    else:
        for i in range(1, len(edges)):
            for rest in partitions(edges[1:i] + edges[i + 1 :]):
                yield [(edges[0], edges[i])] + rest


cross_count = other_count = 0
for match in partitions(pool):
    choices = fixed + match
    cross = all((x in A) != (y in A) for x, y in match)
    # Any orientation of any subset. Size 1 was covered more generally above.
    for t in range(2, 4 if cross else 3):
        for selected in combinations(choices, t):
            for signs in product([1, -1], repeat=t):
                root("B", sum((p[::s] for p, s in zip(selected, signs)), ()))
    if cross:
        cross_count += 1
        # The same four-pair trap works in all cases. Checked above.
    else:
        other_count += 1
        # Direct the unique mixed pair from the complement of A to A.
        x, y = next(p for p in match if p[0] in A and p[1] not in A)
        b, c = next(p for p in match if not set(p) & A)
        if c == 86:  # Red takes 86 in preference to 65, then 65 over 96.
            b, c = c, b
        root("R", (76, 62, y, x, b, c))
assert (cross_count, other_count) == (6, 9)
