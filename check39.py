"""Verify every red continuation claimed after V and 39 in the triangle game."""

from subprocess import check_output
from tempfile import TemporaryDirectory
from check79 import ROOT, available, compile_program

START = ROOT + " 39"
ROUTINE = "67 59 26 29 27 57 78 09 07 46 49 47 25 28 58 05 45 24 48 04".split()
GROUPS = [
    [(b, "13") for b in ROUTINE] + [("36", "67"), ("13", "67")],
    [("23", "27"), ("38", "67"), ("03", "17"), ("14", "67")],
    [("37", "17")],
]
PRESCRIBED = [("17", "67"), ("15", "59")]


def verify(work, choices, prescribe=False):
    flags = ["-DLOW_RED", "-DEQUAL_RED"]
    if prescribe:
        assert len(choices) == 1
        flags += ["-DOPEN_RED", "-DFIRST_RED=" + choices[0][1]]
    red = compile_program(work, "red", "redT.cpp", *flags)
    paths = ["C" + "".join(START.split()[7:]) + b for b, _ in choices]
    result = check_output([red, *paths], text=True)
    for path, (_, move) in zip(paths, choices):
        assert f"{path} red {move} " in result
        assert f"{path} verified " in result
    print(result.splitlines()[-1], flush=True)


def check():
    free = available(START)
    assert len(free) == 29
    for b, a in sum(GROUPS, []) + PRESCRIBED:
        assert a in available(START + " " + b)
        free.remove(b)
    assert not free
    with TemporaryDirectory() as work:
        for choices in GROUPS:
            verify(work, choices)
        for choice in PRESCRIBED:
            verify(work, [choice], True)


if __name__ == "__main__":
    check()
