"""Small obstruction to using just a permutation after a third interruption."""

from collections import Counter
from itertools import combinations
from two_even import certificate

s = (1, -1, -1, 1, 1, 1, -1, 1, -1)
h = ((0, 1), (2, 3), (1, 3), (1, 4))
assert certificate(s, h)
history = h + ((3, 4),)
for b in combinations(range(9), 2):
    if b not in history:
        assert not certificate(s, history + (b,))
print("None of 31 legal blue replies has the direct certificate.")


excess = Counter()
for b in combinations(range(9), 2):
    if b in history:
        continue
    a = history + (b,)
    degree = [sum(i in e for e in a) for i in range(9)]
    c = [s[i] + sum((-1) ** j for j, e in enumerate(a) if i in e) for i in range(9)]
    p = Counter(zip(degree, c))
    q = Counter(zip(degree, (-x for x in c)))
    left = list((p - q).elements())
    if len(left) > 2:
        excess["large"] += 1
    else:
        assert sorted(d for d, _ in left) == [0, 3]
        excess["nonconsecutive"] += 1
assert excess == {"large": 29, "nonconsecutive": 2}
print(excess)
