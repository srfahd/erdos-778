"""Verify the responses after C 08 18 19 89 79, including the two lower levels."""

from itertools import combinations
from pathlib import Path
from subprocess import check_output, run
from tempfile import TemporaryDirectory

ROOT = "34 56 35 68 06 69 16 08 18 19 89 79"
THIRD = ROOT + " 39 17"
FOURTH = THIRD + " 67 27"
PAIRS = [
    (
        ROOT,
        "39",
        """2957 1713 0905 5917 1317 1517 1417 4967 3617 0709 0317
    3739 2617 0409 0509 2317 2417 2517 2709 2817 3817 4517 4617 4709 4817
    5709 5817 6739 7809""",
    ),
    (
        THIRD,
        "67",
        """3738 0337 1337 3637 2337 3837 0709 0437 0537 0937 1437
    1537 2467 2567 2637 2767 2867 2967 4567 4637 4767 4867 4967 5767 5867
    5967 7867""",
    ),
    (
        FOURTH,
        "37",
        """0337 0407 0507 0737 0907 1337 1437 1537 2337 2437 2537
    2637 2837 2937 3637 3837 4537 4637 4729 4837 4937 5729 5837 5937 7829""",
    ),
]


def available(prefix):
    free = {a + b for a, b in combinations("0123456789", 2)} - {"01", "02", "12"}
    for e in prefix.split():
        free.remove(e)
    return free


def compile_program(work, name, source, *flags):
    out = Path(work) / name
    run(["c++", "-O3", "-std=c++17", *flags, source, "-o", out], check=True)
    return out


def check():
    with TemporaryDirectory() as work:
        for i, (prefix, exception, codes) in enumerate(PAIRS):
            free = available(prefix)
            assert len(free) == 30 - 2 * i
            for code in codes.split():
                assert len(code) == 4 and code[2:] in free - {code[:2]}
            choices = [c[:2] for c in codes.split()] + [exception]
            assert len(set(choices)) == len(choices) and set(choices) == free
        for i, (prefix, reply) in enumerate([(ROOT + " 39 37", "17"), (FOURTH, "37")]):
            path = "C" + "".join(prefix.split()[7:])
            flags = ["-DLOW_RED", "-DEQUAL_RED"]
            if i:
                flags.append("-DOPEN_RED")
            red = compile_program(work, "red", "redT.cpp", *flags)
            out = check_output([red, path], text=True)
            assert f"{path} red {reply} " in out and f"{path} verified " in out
            print(out, end="", flush=True)
        blue = compile_program(
            work, "blue", "switchT.cpp", "-DCHOOSE_REPLY", "-DFLEX_BLUE"
        )
        for prefix, _, codes in reversed(PAIRS):
            out = check_output([blue, "--after", prefix, *codes.split()], text=True)
            for code in codes.split():
                assert f"{code} blue {code[2:]} verified," in out
            print(prefix, len(codes.split()), out.splitlines()[-2], flush=True)


if __name__ == "__main__":
    check()
