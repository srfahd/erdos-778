"""Reproduce the C 08 89 67 claims. Use --quick to skip the long red trees."""

import argparse
from itertools import combinations
from pathlib import Path
import os
import re
import subprocess
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parent
C = "34563568066916"
A = "08896718"
B = "08896726"
D = "08896736"


def check(test):
    if not test:
        raise ValueError("Invalid coverage or verification")


def chunks(prefix):
    check(len(prefix) % 2 == 0)
    return [prefix[i : i + 2] for i in range(0, len(prefix), 2)]


def free(suffix):
    available = {"".join(e) for e in combinations("0123456789", 2)} - {"01", "02", "12"}
    for e in chunks(C + suffix):
        available.remove(e)
    return available


def equal_positions(a, b):
    check(free(a) == free(b))
    for parity in (0, 1):
        check(sorted(chunks(a)[parity::2]) == sorted(chunks(b)[parity::2]))


def verify(work, quick):
    def build(binary, source, *defines):
        subprocess.run(
            [
                os.environ.get("CXX", "c++"),
                "-std=c++17",
                "-O3",
                *defines,
                ROOT / (source + ".cpp"),
                "-o",
                work / binary,
            ],
            check=True,
        )

    def run(binary, *args):
        result = subprocess.run(
            [work / binary, *args], stdout=subprocess.PIPE, text=True, check=True
        ).stdout
        print(result, end="", flush=True)
        return result

    # A red reply against each listed blue move is proved directly.
    for name in ("fixedC", "fixed26more"):
        build(name, name, "-DDIRECT15")
    direct = run("fixedC")
    covered = {}
    for prefix in (A, A + "1736", A + "1536", D):
        match = re.search(
            r"^C" + prefix + r"\n([0-9 ]+) red13 fixed count (\d+)", direct, re.M
        )
        check(match)
        proved = set(match[1].split())
        check(len(proved) == int(match[2]) and proved <= free(prefix))
        check(all("13" in free(prefix + b) for b in proved))
        covered[prefix] = proved
    extra = run("fixed26more")
    root26 = B + "1878"
    covered[root26] = set()
    for prefix, move in re.findall(r"^C(\d+) red (\d\d) pair3 ", extra, re.M):
        check(prefix[:-2] == root26 and move in free(prefix))
        covered[root26].add(prefix[-2:])
    check(len(covered[root26]) == 10)

    # Rebuild both streams, checking every move except the first-turn exclusions.
    for name in ("makeT", "replayT", "auditT"):
        build(name, name)
    for prefix, skip, budget in (
        (B + "18", "78", "30000"),
        (A + "17", "0713364647", "200000"),
    ):
        check(len(free(prefix)) == 30 and set(chunks(skip)) < free(prefix))
        opts = [*chunks(C + prefix), "except=" + skip]
        path = work / (prefix + ".bin")
        run("makeT", path, "2", budget, *opts)
        run("replayT", path, "2", *opts)
        run("auditT", path, "2", *opts)

    # The four outstanding blue defenses after C 08 89 67 18 17.
    build("flex", "switchT", "-DCHOOSE_REPLY", "-DFLEX_BLUE", "-DDIRECT15")
    build("dc", "switchT", "-DCHOOSE_REPLY", "-DDIRECT15")
    root17 = A + "17"
    checked_blue = set()
    for exe, seq in (("flex", ["0726"]), ("dc", ["1315", "4627", "4726"])):
        text = run(exe, "--after", " ".join(chunks(C + root17)), *seq)
        for rb in seq:
            check(rb[2:] in free(root17 + rb[:2]))
            check(rb + " blue " + rb[2:] + " verified," in text)
            checked_blue.add(rb[:2])
    check(
        checked_blue | {"36"} == set(chunks("0713364647")) and "36" not in checked_blue
    )
    if quick:
        print("Quick mode omits adaptive red proofs. No full coverage claim.")
        return

    # Each successful run includes a separate verification over all later blue moves.
    build("low", "redT", "-DLOW_RED")
    build("standard", "redT")
    build("equal", "redT", "-DEQUAL_RED", "-DLOW_RED")

    def red(exe, prefix, choices, expected=None):
        positions = ["C" + prefix + b for b in choices.split()]
        text = run(exe, *positions)
        for z in positions:
            proposal = re.search("^" + z + r" red (\d\d) calls", text, re.M)
            check(proposal and proposal[1] in free(z[1:]))
            if expected:
                check(proposal[1] == expected[z[-2:]])
            check(z + " verified cumulative visits " in text)
            covered[prefix].add(z[-2:])

    red("low", A, "13 14", {"13": "26", "14": "17"})
    red("standard", A, "19", {"19": "26"})
    red("equal", A + "1736", "37 13")
    red("equal", A + "1736", "07 27 47 57 78 79 15 14 19 23 38 39 03")
    red("equal", A + "1536", "13 03 14 19 23 37 38 39")
    red("equal", root26, "36 46 28 38 48 58")
    red("equal", root26, "04 07 09 14 17 19 24 25 27 29 47 49 57 59 79")

    equal_positions(A + "153617", A + "173615")
    check("15" in covered[A + "1736"])
    covered[A + "1536"].add("17")
    for blue in ("15", "17"):
        prefix = A + blue + "36"
        check(covered[prefix] == free(prefix))
        covered[A].add(blue)
        equal_positions(prefix, D + blue + "18")
        covered[D].add(blue)
    check(covered[A] == free(A) and covered[root26] == free(root26))
    missing = {"03", "13", "14", "18", "19", "23", "37", "38", "39"}
    check(covered[D] == free(D) - missing)
    print("C 08 89 67 18, all 31 blue moves checked")
    print("Unique red wins after C 08 89 67 18 17 and C 08 89 67 26 18")
    print("C 08 89 67 36, 22 blue moves ruled out. Remaining", sorted(missing))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--quick", action="store_true", help="skip the long red proofs")
    args = parser.parse_args()
    with TemporaryDirectory() as folder:
        verify(Path(folder), args.quick)
