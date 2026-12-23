"""Orbit and prior-split check at the interface of the eleven-vertex policies."""

from itertools import product

from audit215 import board, perm, group, table

# Each group used here preserves the initial scores and occupied graph.
table("", "07 13 17 34 37 9A", "12 3456 789A")
table("139A", "07 09 14 17 19 23 24 27 29 34 37 39 45 47 49 78 79", "456 78 9A")
table(
    "139A7814",
    "07 09 15 17 19 23 24 25 27 29 34 35 37 39 45 47 49 56 57 59 79",
    "56 78 9A",
)


# When an ordinary withdrawal of 9 and A follows, earlier splits
# can be forgotten provided that no intervening move uses those rows.
# The same simplification is not assumed for strong withdrawals.
def reduced(h):
    x, free = board(h)
    singles = tuple(i for i in "012345678" if ((i + "9" in free) != (i + "A" in free)))
    edges = frozenset(e for e in free if e[1] < "9")
    return x[:9], edges, singles, x[9] + x[10] + len(singles) + 2 * ("9A" in free)


def splits():
    for a, b in product(["", "090A", "0A09"], ["", "191A", "1A19"]):
        yield a + b


def moves(h, reps, sym):
    want = set()
    for r in reps.split():
        for p in group(sym):
            want.add(perm(r, p))
    for t in splits():
        x, e = board(h + t)
        assert e - {"09", "0A", "19", "1A"} == want
        assert reduced(h + t) == reduced(h)
        for f in ("090A", "0A09", "191A", "1A19"):
            if f[:2] in e:
                assert reduced(h + t + f) == reduced(h)
    print(h, len(want), "non-split moves, nine split patterns verified")


moves("139A", "07 14 17 23 24 27 29 34 37 39 45 47 49 78 79", "456 78 9A")
moves(
    "139A7814", "07 15 17 23 24 25 27 29 34 35 37 39 45 47 49 56 57 59 79", "56 78 9A"
)

# The eleven transpositions in first78. The last red edge becomes 78.
transfers = {
    "15": ("546", "1415"),
    "17": ("456", "1714"),
    "23": ("456", "2314"),
    "25": ("546", "2415"),
    "27": ("456", "2714"),
    "34": ("456", "3414"),
    "39": ("456", "3914"),
    "56": ("645", "4516"),
    "57": ("546", "4715"),
    "59": ("546", "4915"),
    "79": ("456", "7914"),
}
initial = set("07 09 19 29 35 37 45 49 24 47".split())
assert not initial.intersection(transfers)
assert initial.union(transfers) == set(
    "07 09 15 17 19 23 24 25 27 29 34 35 37 39 45 47 49 56 57 59 79".split()
)
for r, (images, target) in transfers.items():
    for t in splits():
        h = "139A" + t + "7814" + r
        p = "0123" + images + "789A"
        assert board(perm(h, p)) == board("139A" + t + target + "78")
print("99 transfers with prior splits verified")

prefix = "139A7814"
n = 0
for s in splits():
    for p, last, tests in [
        (
            "470718151628",
            "17",
            ["1719", "0A091719", "191A175A", "090A191A172A", "090A1A191745"],
        ),
        (
            "4707181528582526",
            "68",
            ["685A", "090A685A", "191A685A", "090A191A682A", "090A1A196835"],
        ),
    ]:
        b = prefix + p + s + last
        assert any(
            board(perm(b, x)) == board(prefix + p + child[:-2])
            for x in group("9A")
            for child in tests
        )
        n += 1
print("78 links", 11 * 9, n)
for h, z, pm in [
    ("0708171827672623", "2623070817182737", "36"),
    ("070817186727", "672707081718", ""),
    ("672707081718475737", "672707081718374757", "45"),
    ("672708071817485828", "672708071817284858", "45"),
    ("672708071817485868", "672708071817684858", "45"),
]:
    for s in splits():
        t = prefix + "24251516" + s
        assert any(board(perm(t + h, p)) == board(t + z) for p in group(pm))
print("close to sym", 45)
