"""Numerical counterexample to extrapolating the fresh-pair equality to 08.
This checks a possible coloring, not its reachability against a fixed policy.
"""

from collections import Counter
from itertools import combinations


def edges(words):
    return {tuple(int(c, 18) for c in e) for e in words.split()}


whole = set(combinations(range(18), 2))
P = "01 02 13 14 03 23 15 45 46 16 17 57 18 12 89 2B"
prefix = [tuple(int(c, 18) for c in e) for e in P.split()]
red = set(prefix[::2]) | edges("""
06 07 08 09 0A 0B 0C 0D 0E 0F 1B 1C 1E
24 27 2A 2D 2E 2F 2G 2H 36 37 38 39 3F 47 48 4B 4D 4E 4F 4H 56
5B 5C 5D 5F 5G 5H 69 6A 6C 6G 78 79 7A 7E 8B 8G 8H 9B 9D 9E 9G
AC AF AG AH BC CE CF CG CH DE DG EF EG GH""")
blue = whole - red
assert red <= whole and len(red) == 77 and set(prefix[1::2]) <= blue
assert edges("47 0B 1B 08 09 38") <= red and edges("3B 1A 1D") <= blue
group = {2: -1, 11: -1, 4: -2, 6: -2, 5: -3, 7: -3}
core = set(range(18)) - group.keys()
protected = core - {0, 8}
free = whole - set(prefix) - edges("47 0B 3B 1B 1A")
outside = {e for e in free if not set(e) <= core}


def types(rows):
    return Counter(tuple(sorted(group.get(x, x) for x in e)) for e in rows)


assert len(outside) == 72 and types(red & outside) == types(blue & outside)
free -= outside
assert len(free) == 60
count = 0
for v in protected:
    a, b = tuple(sorted((0, v))), tuple(sorted((8, v)))
    if a in free and b in free:
        assert (a in red) != (b in red)
        count += 1
assert count == 7
for v in protected:
    assert sum(v in e for e in (free & blue) - edges("1D")) >= 4 - (v == 1)
D = [2 * sum(v in e for e in red) - 17 for v in range(18)]
assert D[0] == 7 and D[8] == 1 and min(D) == -3
assert (max(D) + min(D)) // 2 == 2
print(D)
