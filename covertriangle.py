"""Verify the comparison upon closure of a triangle inside U."""

from itertools import combinations, product

rows = {
    (1, 1): ("021354", [("05", "04", 0)], (2, 0, 0, 0, -1, -1)),
    (1, -1): ("034152", [("05", "14", 0), ("23", "04", 1)], (2, -1, -1, -1, 2, -1)),
    (-1, 1): ("120354", [("02", "14", -1), ("05", "12", 0)], (2, -2, 2, 0, -1, -1)),
    (-1, -1): ("321054", [("05", "34", 0)], (1, 0, 0, 1, -1, -1)),
}

for signs in product((-1, 1), repeat=4):
    v = [1 + z for z in signs[:3]] + [signs[3] - 3]
    assert max(v) <= 2 and min(v) <= -2

red = {"02", "03", "23"}
blue = {"13", "01", "05"}
free = {"".join(e) for e in combinations("012345", 2)} - red - blue
for (a, b), (p, links, expected) in rows.items():
    first = {"".join(sorted(p[int(i)] for i in e)) for e in free}
    assert sorted(p) == list("012345")
    assert first - free == {e for e, f, d in links}
    assert free - first == {f for e, f, d in links}
    assert sum(bool(d) for e, f, d in links) <= 1
    c = [a, -a, b, -b, 1, -1]
    for e in red | blue:
        for i in e:
            c[int(i)] += 1 if e in red else -1
    assert tuple(c[i] + c[p.index(str(i))] for i in range(6)) == expected
    for sign in (-1, 1):
        v = list(expected)
        for e, f, d in links:
            for i in e:
                v[int(i)] += d or sign
            for i in f:
                v[int(i)] -= d or sign
        assert sorted(v) == [-2, 0, 0, 0, 0, 2]
print("Verified 16 four-vertex endings and 8 linked sums.")
