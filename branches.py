"""Independently replay the blue strategies and the two red continuations in five.txt."""

import os
import lzma
import tempfile
from itertools import permutations
from pathlib import Path
from subprocess import run as invoke
from triangle import board, group, relabel, sizes

X = tuple("34 56 05 06 67 68 69".split())
A = X + ("26", "16")
B = tuple("34 56 57 68 69 26 16".split())
reps = "07 08 25 27 28 36 79 89 03 35 38 23 37 57 58 13 17 15 18".split()

C = tuple("34 56 35 68 06 69 16".split())
D = C[:-1] + ("36",)
E = tuple("34 56 35 68 36 69 89 67 06".split())


def run(*cmd, **opts):
    return invoke(cmd, check=True, text=True, **opts)


def main(work):
    for name in ("replayT", "auditT", "capT", "auditRed", "offAB"):
        run(
            os.getenv("CXX", "c++"),
            "-std=c++17",
            "-O3",
            name + ".cpp",
            "-o",
            work / name,
        )
    run(work / "offAB")

    print("A blue orbits", sizes(A, ["34", "79"], reps))
    assert board(A)[1] == board(B)[1]

    def stream(name):
        p = work / name
        p.write_bytes(
            lzma.decompress(
                Path(
                    "certificates",
                    "triangle" if name == "d056769" else "five",
                    name + ".xz",
                ).read_bytes()
            )
        )
        return p

    gaps = {}
    rows = Path("five.txt").read_text().splitlines()
    rows += [
        r
        for r in Path("triangle.txt").read_text().splitlines()
        if r.startswith("d056769 ")
    ]
    for line in rows:
        name, depth, _, *args = line.split()
        moves = list(args)
        omit = set()
        if moves[-1].startswith("except="):
            s = moves.pop()[7:]
            assert len(s) % 2 == 0
            omit = {s[k : k + 2] for k in range(0, len(s), 2)}
        pos = tuple(moves)
        assert omit <= board(pos)[0] and pos not in gaps
        path = stream(name)
        for reader in ("replayT", "auditT"):
            run(work / reader, path, depth, *args)
        gaps[pos] = omit
    c = C + ("08",)
    assert gaps[c] == set("18 28 38 48 58 78 89 36".split())
    # check_responses.sh continuations verifies precisely the extra
    # subtrees in this file. Deduct them only from the stated root gaps.
    extra = {}
    for line in Path("continuations.txt").read_text().splitlines():
        left, right = line.split("|")
        kind, *prefix = left.split()
        assert kind in ("proof", "direct")
        prefix = tuple(prefix)
        moves = right.split()
        assert moves and set(moves) <= gaps[prefix]
        proved = extra.setdefault(prefix, set())
        assert not proved.intersection(moves)
        proved.update(moves)
    missing5 = 0
    missing = 0
    assert gaps[X + ("16",)] == {"26"} and gaps[X + ("26",)] == {"16"}
    assert gaps[X + ("28",)] == {"18"} and gaps[X + ("18",)] == {"28"}
    # If Bob enters both pairs at X and Alice takes the other edge of
    # each, the resulting position is one of two known red wins.
    targets = [board(A + ("18", "28")), board(A + ("28", "18"))]
    for v, w in ("68", "86"):
        for i, j in ("12", "21"):
            for k, l in ("12", "21"):
                free, score = board(X + (i + v, j + v, k + w, l + w))
                if score[1] < score[2]:
                    perm = dict(enumerate([0, 2, 1, 3, 4, 5, 6, 7, 8, 9]))
                    free = {relabel(edge, perm) for edge in free}
                    score[1], score[2] = score[2], score[1]
                assert (free, score) in targets
    cap = [c, A + ("18",), B + ("18",)]
    for move in sorted(gaps[c]):
        reply = {"18": "19", "38": "36", "48": "46", "89": "67"}.get(move, "18")
        pos = c + (move, reply)
        holes = gaps[pos] - extra.pop(pos, set())
        print("C", move, "remaining", *sorted(holes))
        missing += len(holes)
        missing5 += bool(holes)
        if gaps[pos]:
            cap.append(pos)
    assert (missing5, missing) == (2, 4)
    print("C guaranteed wins", 34 * 32 - missing, "of", 34 * 32)
    d = D + ("03",)
    assert gaps[d] == set("38 39 78 79 89".split())
    swaps = list(group(d, ["89"]))
    assert all(m[2] == 2 for m in swaps)
    assert set(relabel("38", m) for m in swaps) == {"38", "39"}
    assert set(relabel("78", m) for m in swaps) == {"78", "79"}
    assert not gaps[d + ("38", "67")]
    assert gaps[d + ("78", "16")] == {"26"}
    assert extra.pop(d + ("78", "16")) == {"26"}
    assert board(d + ("89", "67")) == board(E + ("03",))
    assert gaps[E + ("03",)] == {"16", "26", "46"}
    cap.extend([d, d + ("78", "16"), E + ("03",)])
    star = d + ("89",)
    spokes = {e for e in board(star)[0] if "6" in e}
    assert spokes == {"16", "26", "46", "67"}
    assert gaps[star + ("16",)] == spokes - {"16"}
    # Stream names encode the two blue spokes in increasing order.
    # Replay once per pair. Check the transposition for all four orders.
    unique = checked = 0
    for i, j, k, l in permutations(sorted(spokes)):
        if i >= k:
            continue
        p = star + (i, j, k)
        assert (p in gaps) == (j != "16")
        if p in gaps:
            assert gaps[p] == {l}
        if j < l:
            checked += 1
            run(work / "auditRed", stream("iso" + i + k), *p, l)
        assert board(p + (l,)) == board(star + (i, l, k, j))
        assert board(p) == board(star + (k, j, i))
        if p in gaps:
            unique += 2
            print("After", i, j, k, "or", k, j, i, "unique winning red", l)
    assert checked == 6 and unique == 18
    for i, k in (("26", "46"), ("46", "67")):
        p = star + (i, "16", k)
        assert board(p) == board(star + (k, "16", i))
        assert "13" not in spokes
        run(work / "auditRed", stream("alt" + i + k), *p, "13")
    both = star + ("26", "16", "67")
    assert board(both) == board(star + ("67", "16", "26"))
    run(work / "auditRed", stream("alt2667"), *both, "17")
    others = "04 05 07 08 13 14 15 18 23 24 25 27 28 37 38 45 47 48 57 58 78".split()
    weights_d = sizes(both, ["89"], others + ["17", "46"])
    assert weights_d["17"] == weights_d["46"] == 1
    assert sum(weights_d[t] for t in others) == 28
    for i in ("16", "46"):
        assert board(star + (i, "26", "67")) == board(E + ("03", "26", i))
    print("D guaranteed wins", 34 * 32 - 3, "of", 34 * 32)
    print("E 03 guaranteed wins", 32 - 3, "of", 32)
    e = E + ("37",)
    assert gaps[e] == {"07", "16"}
    run(work / "capT", input="".join(" ".join(p) + "\n" for p in cap + [e]))

    # Compute the multiplicities of ordered red histories. D comes from
    # two distinct move orders, both admitting the 0/1 exchange.
    def weight(seq, edge, blocks):
        return len({relabel(edge, m) for m in group(seq, blocks)})

    def second(edge):
        return weight(("34", "56"), edge, ["01", "34", "56", "789"])

    wa = second("05") * weight(A[:4], "67", ["789"])
    wb = second("57") * weight(B[:6], "16", ["01"])
    wc = second("35") * weight(C[:4], "06", ["01"])
    wd = wc + second("35") * weight(E[:6], "06", ["01"])
    we = second("35") * weight(E[:8], "06", ["01"])
    assert board(D) == board(E[:6] + ("06",))
    assert wa + wb + wc + wd + second("35") == 52
    assert (wa, wb, wc, wd, we) == (12, 12, 8, 16, 8)
    # The two exceptional moves at E37 are covered by groups blue and more.
    after07 = e + ("07", "05")
    reps07 = "03 14 04 08 13 15 17 18 23 24 25 26 27 28 38 45 46 47 48 57 58 78".split()
    weights07 = sizes(after07, ["89"], reps07 + ["16"])
    assert sum(weights07[r] for r in reps07) == 29 and weights07["16"] == 1
    assert board(after07 + ("16", "23")) == board(e + ("16", "23", "07", "05"))
    assert any(
        (relabel("17", m), relabel("15", m)) == ("07", "05")
        for m in group(e + ("16", "23"), ["01"])
    )
    print("After 07/05, orbit weights", weights07)
    assert not extra
    left5 = wa + wb + wc * missing5 + wd
    left6 = wa + wb * 32 + wc * missing + wd * 3
    assert (left5, left6) == (56, 476)
    print("Gaps per 34 at moves five and six", left5, left6)
    checked = "03 04 05 08 24 25 26 27 28 38 45 46 47 48 57 58 78".split()
    other = ["23"]
    pos = e + ("16",)
    sizes(pos, ["01", "89"], checked + ["07"] + other)
    remaining = {relabel(edge, m) for edge in other for m in group(pos, ["01", "89"])}
    assert remaining == {"23"}
    replies = "17 03 04 05 08 24 25 26 28 38 45 46 48 58".split()
    weights = sizes(pos + ("23",), ["01", "89"], replies + ["27", "47", "57", "78"])
    assert sum(weights[r] for r in replies) == 25
    assert sum(weights[r] for r in ("27", "47", "57", "78")) == 5
    print("After 23, orbit weights", weights)
    print("E 37 16 remaining blue candidates", *sorted(remaining))
    assert {relabel("17", m) for m in group(e + ("16",), ["01"])} == {"07", "17"}
    first = e + ("16", "17")
    second = e + ("07", "03", "16", "17")
    assert board(first + ("07", "03")) == board(second)
    for name, position, red in (("e17", first, "07"), ("e27", second, "27")):
        assert gaps[position] == {red}
        run(work / "auditRed", stream(name), *position, red)
        print(*position, "unique winning red move", red)


if __name__ == "__main__":
    os.chdir(Path(__file__).resolve().parent)
    with tempfile.TemporaryDirectory() as work:
        main(Path(work))
