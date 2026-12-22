"""Verify the twelve legal paths to a five-candidate position inside D."""

from itertools import permutations
from pathlib import Path
from triangle import board

if not __debug__:
    raise RuntimeError("Enable assertions")
expected = set(permutations(("16", "26", "46", "67"), 2))
for line in Path(__file__).with_suffix(".txt").read_text().splitlines():
    labels, *moves = line.split()
    assert sorted(labels) == list("0123456789")
    assert moves[:9] == "34 56 35 68 06 69 36 03 89".split()
    expected.remove(tuple(moves[9:11]))
    free, d = board(moves)
    assert free == {"".join(sorted(labels[i : i + 2])) for i in range(8)}
    assert [d[int(v)] for v in labels] == [-2, 3, -1, 3, -1, 3, -1, 3, -2, -1]
assert not expected
print("All 12 pairs of spokes admit a legal path to a five-candidate example.")
