"""Independently replay the C, D and E strategies in five.txt."""

import os
import lzma
import tempfile
from pathlib import Path
from subprocess import run as invoke
from triangle import board, group, relabel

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

    def stream(name):
        p = work / name
        p.write_bytes(
            lzma.decompress(Path("certificates/five", name + ".xz").read_bytes())
        )
        return p

    gaps = {}
    for line in Path("five.txt").read_text().splitlines():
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
    missing = 0
    cap = [c]
    for move in sorted(gaps[c]):
        reply = {"18": "19", "38": "36", "48": "46", "89": "67"}.get(move, "18")
        pos = c + (move, reply)
        missing += len(gaps[pos])
        if gaps[pos]:
            cap.append(pos)
    assert missing == 20
    print("C guaranteed wins", 34 * 32 - missing, "of", 34 * 32)
    d = D + ("03",)
    assert gaps[d] == set("38 39 78 79 89".split())
    swaps = list(group(d, ["89"]))
    assert all(m[2] == 2 for m in swaps)
    assert set(relabel("38", m) for m in swaps) == {"38", "39"}
    assert set(relabel("78", m) for m in swaps) == {"78", "79"}
    assert not gaps[d + ("38", "67")]
    assert gaps[d + ("78", "16")] == {"26"}
    assert board(d + ("89", "67")) == board(E + ("03",))
    assert gaps[E + ("03",)] == {"16", "26", "46"}
    cap.extend([d, d + ("78", "16"), E + ("03",)])
    print("D guaranteed wins", 34 * 32 - 2 - 3, "of", 34 * 32)
    print("E 03 guaranteed wins", 32 - 3, "of", 32)
    e = E + ("37",)
    assert gaps[e] == {"07", "16"}
    run(work / "capT", input="".join(" ".join(p) + "\n" for p in cap + [e]))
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
