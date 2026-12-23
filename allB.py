"""Verify the coverage and first replies in B. For deeper play use redT.cpp."""

from itertools import combinations
from pathlib import Path
import sys

edges = {"".join(e) for e in combinations("0123456789", 2)}
prefix = "34 56 57 68 69 26 16".split()
free = edges - {"01", "02", "12"}
scores = [2, 2] + [0] * 8
for i, e in enumerate(prefix):
    free.remove(e)
    for v in e:
        scores[int(v)] += (-1) ** i
assert scores == [2, 3, -1, 1, 1, 0, -1, 1, -1, 1]


def swap(e):
    return "".join(sorted(e.translate(str.maketrans("34", "43"))))


assert {swap(e) for e in free} == free and scores[3] == scores[4]
cases = "03 05 06 07 08 09 23 25 27 29 35 36 37 38 39 58 59 67 78 79 89 13 15 17 19 18 28".split()
assert set(cases) == {min(e, swap(e)) for e in free}
replies = dict(
    zip("13 14 17 15 18 23 24 25 27".split(), "06 06 06 58 28 13 14 15 17".split())
)
for e in free:
    r = replies.get(e, "18")
    assert r in free - {e}
    assert swap(r) == replies.get(swap(e), "18")
print(
    len(free),
    "choices",
    len(cases),
    "representatives",
    len(free) - len(replies),
    "answered by 18",
)

# Optionally compare actual verifier output. Each file must be a complete invocation.
if len(sys.argv) > 1:
    checked = set()
    count = 0
    for name in sys.argv[1:]:
        n = 0
        pending = None
        for line in Path(name).read_text().splitlines():
            fields = line.split()
            if line.startswith("stops "):
                continue
            e = fields[0][1:]
            assert fields[0][0] == "B" and e in cases
            if fields[1] == "red":
                assert pending is None and fields[2] == replies.get(e, "18")
                pending = e
            else:
                assert fields[1:4] == ["verified", "cumulative", "visits"]
                assert fields[5] == "blue" and pending == e and e not in checked
                checked.add(e)
                pending = None
                assert int(fields[6]) > n
                n = int(fields[6])
        assert pending is None
        count += n
    assert checked == set(cases)
    print(count, "verified blue choices, including repeat visits")
