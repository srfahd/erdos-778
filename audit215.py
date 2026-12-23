import itertools
from functools import lru_cache

V = "0123456789A"
idx = V.index
E = {a + b for a, b in itertools.combinations(V, 2)}
s = (2, 2, 2, -1, -1, -1, -1, 0, 0, 0, 0)


@lru_cache(None)
def board(h):
    x = list(s)
    F = E - set("01 02 03 04 05 06 12".split())
    for i in range(0, len(h), 2):
        a, b = h[i : i + 2]
        F.remove(a + b)
        for u in (a, b):
            x[idx(u)] += 1 - (i % 4)
    return tuple(x), frozenset(F)


def perm(h, P):
    sub = dict(zip(V, P))
    return "".join("".join(sorted((sub[a], sub[b]))) for a, b in zip(h[::2], h[1::2]))


def group(tokens):
    maps = [V]
    for token in tokens.split():
        maps = [
            p.translate(str.maketrans(token, "".join(t)))
            for p in maps
            for t in itertools.permutations(token)
        ]
    return maps


def table(h, tab, gr):
    choices = board(h)[1]
    maps = group(gr)
    seen = set()
    for a in tab.split():
        x = {perm(a, p) for p in maps}
        assert not seen & x
        seen |= x
    assert choices == seen, choices ^ seen
    print(h, len(tab.split()), len(choices))


def close(h, targets, gr=""):
    wanted = {board(t) for t in targets.split()}
    for p in group(gr):
        if board(perm(h, p)) in wanted:
            return
    assert False, h


base = "1756"
table(base, "07 08 23 27 28 37 38 13 15 18 25 57 58 34 35 78 89", "34 56 89A")
for h, goal, gr in [
    ("3445", "17563546", "456"),
    ("7835", "9A561935", "789A"),
    ("8935", "9A561735", "789A"),
]:
    close(base + h, goal, gr)


def at(h, v):
    return {f for f in board(base + h)[1] if v in f}


assert at("3546", "6") == {"16", "26", "36", "67", "68", "69", "6A"}
for line in ["2536", "5736", "5836"]:
    assert len(at(line, "6")) == 7
    for move in at(line, "6"):
        if move != "46":
            board(base + line + move + "46")
        else:
            board(base + line + "46" + {"2536": "23", "5736": "13", "5836": "16"}[line])
G = at("1516", "6")
assert G == {"26", "36", "46", "67", "68", "69", "6A"}
assert G == at("1316", "6")
P = ["15162636", "15166736", "15166836", "15163646"]
for g in G:
    if g != "36":
        close(base + "1316" + g + "36", " ".join(base + p for p in P), "345 89A")
    close(
        base + "1516" + g + ("46" if g == "36" else "36"),
        " ".join(base + p for p in P),
        "34 89A",
    )
for p in P[:3]:
    for g in at(p, "6"):
        board(base + p + g + ("13" if g == "46" else "46"))
for g in at(P[3], "6"):
    close(base + P[3] + g + "14", " ".join(base + p + "4613" for p in P[:3]), "34 89A")
assert (
    at(P[1] + "4613", "3")
    == at(P[2] + "4613", "3")
    == {"23", "34", "35", "37", "38", "39", "3A"}
)
assert at(P[2] + "46133967", "6") == {"26", "69", "6A"}
h = base + "18451513"
exceptions = {
    "": "1416 1614 191A 1A19 3436 3634",
    "191A": "1416 1614 3436 3634",
    "1416": "191A 1A19 3634",
    "1416191A": "3634",
    "3436": "1614",
    "191A3436": "1614",
    "34361614": "191A 1A19",
    "34361614191A": "",
}
for hist, ch in exceptions.items():
    for g in ch.split():
        close(
            h + hist + g,
            " ".join(h + t for t in exceptions if len(t) == len(hist) + 4),
            "46 9A",
        )
print("all link checks pass")
