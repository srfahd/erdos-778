"""Check all splits of the new pairing at rounds 10 and 11."""

from itertools import product
from pathlib import Path
import subprocess
import sys

if not __debug__:
    raise RuntimeError("Run without -O so the checks are enabled")

# Reconstruct the round-eleven board directly from the cap replay.
script = Path(__file__).with_name("profiles.py")
line = subprocess.check_output([sys.executable, "-B", str(script)]).splitlines()[0]
side, encoded = line.split()
assert side == b"B" and len(encoded) == 44
moves = [int(encoded[i : i + 2]) for i in range(0, 44, 2)]
assert moves[-2:] == [74, 54]

pairs = [
    (60, 80),
    (63, 83),
    (54, 74),
    (64, 84),
    (75, 95),
    (62, 65),
    (76, 96),
    (71, 72),
    (87, 98),
    (90, 91),
    (93, 94),
    (86, 97),
]
edges = {10 * i + j for i in range(10) for j in range(i)}
assert set(moves[:20]) | set(sum(pairs, ())) | {85} == edges


def score(sequence):
    d = [2] + [0] * 9
    for t, e in enumerate(sequence):
        for v in divmod(e, 10):
            d[v] += 1 if t % 2 == 0 else -1
    return d


assert score(moves[:18]) == [2, 1, 1, 2, 2, -1, -1, -1, -2, -1]
d = score(moves[:20])
assert d == [2, 1, 1, 2, 2, 0, -1, -2, -2, -1]
f = [sum(i in divmod(e, 10) for e in edges - set(moves[:20])) for i in range(10)]
assert f == [3, 2, 2, 3, 5, 5, 8, 7, 7, 8]
for i in range(10):
    c = sum(i in divmod(x, 10) and i in divmod(y, 10) for x, y in pairs)
    assert 2 * c == d[i] + f[i] - 3
before = after = 0
for signs in product([1, -1], repeat=12):
    split = [p[::s] for p, s in zip(pairs, signs)]
    d = score(moves[:20] + list(sum(split, ())) + [85])
    assert max(d) <= 3 and min(d) <= -3
    assert (d[6] + d[8] if split[-1][1] == 86 else d[7] + d[9]) <= -4
    before += 1
    after += split[2] == (74, 54)
assert (before, after) == (4096, 2048)
print("Round 10 splits", before, "including round 11 continuation", after)
