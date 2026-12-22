"""Classify every ordering of the eight free edges at 6 after 34/56 05."""

import lzma
import os
import subprocess
import tempfile
from itertools import permutations
from math import factorial
from pathlib import Path

from triangle import board, group, relabel

if not __debug__:
    raise RuntimeError("Enable assertions")

root = ("34", "56", "05")
spokes = frozenset("06 16 26 36 46 67 68 69".split())
leaves = frozenset("67 68 69".split())


def criterion(blue):
    if "06" not in blue:
        return blue == leaves | {"16"}
    count = len(leaves & blue)
    return count >= 2 or (count == 1 and {"16", "26"} <= blue)


def verify(work):
    def run(*cmd):
        return subprocess.run(cmd, check=True, text=True, stdout=subprocess.PIPE).stdout

    for source in ("redT", "switchT", "auditRed", "replayT", "auditT"):
        flags = ["-DBLUE_ADVICE"] if source == "switchT" else []
        run(
            os.getenv("CXX", "c++"),
            "-std=c++17",
            "-O3",
            *flags,
            source + ".cpp",
            "-o",
            work / source
        )

    assert {e for e in board(root)[0] if "6" in e} == spokes
    maps = list(group(root, ["34", "789"]))
    outcomes = {}

    def add(seq, win, reply="-"):
        assert seq[:3] == root and len(seq) == 11 and set(seq[3:]) == spokes
        if win:
            assert reply in board(seq)[0]
        blue = frozenset(seq[3::2])
        orbit = {frozenset(relabel(e, mp) for e in blue) for mp in maps}
        assert outcomes.keys().isdisjoint(orbit)
        for b in orbit:
            assert criterion(b) == win
            outcomes[b] = win
        print(
            "Blue set",
            *sorted(blue),
            "size",
            len(orbit),
            "winner",
            "Bob" if win else "Alice",
            "blue move",
            reply,
            flush=True
        )

    for line in Path("spokes8.txt").read_text().splitlines():
        color, name, *moves = line.split()
        raw = work / name
        raw.write_bytes(
            lzma.decompress(Path("certificates/spokes8", name + ".xz").read_bytes())
        )
        if color == "red":
            print(run(work / "auditRed", raw, *moves).strip())
            add(tuple(moves), False)
        else:
            assert color == "blue"
            depth, _, *seq, reply = moves
            for reader in ("replayT", "auditT"):
                print(run(work / reader, raw, depth, *seq, reply).strip())
            add(tuple(seq), True, reply)
        raw.unlink()

    # A36 is the Alice-to-move state just before red 46 on this path.
    a = root + tuple("06 67 68 69 26 16 36 46".split())
    red = run(work / "redT", "A36")
    assert red.startswith("A36 red 46 ") and "A36 verified cumulative" in red
    print(red.strip())
    add(a, False)

    s = root + tuple("16 06 67 26 68 36 69 46".split())
    blue = run(work / "switchT", "--after", " ".join(s[:-1]), s[-1])
    assert blue.startswith("46 blue ") and "verified," in blue
    move = blue.split()[2]
    print(blue.strip())
    add(s, True, move)

    assert len(outcomes) == 70 and sum(outcomes.values()) == 17
    with06 = [v for k, v in outcomes.items() if "06" in k]
    assert len(with06) == 35 and sum(with06) == 16
    print(
        "Winning orders for Bob",
        sum(outcomes.values()) * factorial(4) ** 2,
        "of",
        factorial(8),
    )

    # If Bob never leaves the star, Alice can win by this priority rule.
    def force(remaining, taken):
        if not remaining:
            assert not outcomes[taken]
            return 1
        total = 0
        for b in remaining:
            after = remaining - {b}
            a = next(e for e in "06 67 68 69 16 26 36 46".split() if e in after)
            total += force(after - {a}, taken | {b})
        return total

    assert force(spokes, frozenset()) == 8 * 6 * 4 * 2
    print("All 384 choices against Alice's priority rule lose for Bob.")


if __name__ == "__main__":
    os.chdir(Path(__file__).resolve().parent)
    with tempfile.TemporaryDirectory() as directory:
        verify(Path(directory))
