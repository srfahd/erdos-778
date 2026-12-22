"""Reproduce the finite proof checks without running the heuristic search."""
from pathlib import Path
from subprocess import run
from sys import executable
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parent


def check(*args):
    print("+", *args, flush=True)
    run(args, cwd=ROOT, check=True)


if __name__ == "__main__":
    with TemporaryDirectory() as work:
        binary = Path(work) / "verify"
        check("c++", "-std=c++17", "-O3", "-Wall", "-Wextra", "-pedantic",
              "verify.cpp", "-o", binary)
        check(binary)
    for name in ("small", "check", "six", "extra", "seven", "stars",
                 "refine", "centers"):
        check(executable, "-B", name + ".py")
    print("All finite checks passed. See the proofs for the reductions and infinite range.")
