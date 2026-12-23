"""Up to six unmatched triples in the case of at least as many positive full rows."""

from itertools import combinations_with_replacement
import subprocess
import sys
import matchedmix as mix

CENTERS = [
    (-4, -1, 1, 2),
    (-4, 0, 0, 2),
    (-4, 0, 1, 1),
    (-3, -1, 1, 1),
    (-3, 0, 0, 1),
    (-2, -2, 1, 1),
    (-2, -1, 0, 1),
    (-2, 0, 0, 0),
    (-1, -1, -1, 1),
    (-1, -1, 0, 0),
]


def excluded(c, rows):
    free = mix.stubs(c)
    for m, score in rows:
        free ^= m
    return mix.disproves(c, tuple(sorted(rows)), free)


def screen():
    for equal in (True, False):
        for m in (1, 2, 3):
            k = m if equal else m + 1
            checked = extra = 0
            for c in CENTERS:
                for missed in combinations_with_replacement(range(4), k):
                    if any(
                        c[i] == c[i - 1] and missed.count(i) > missed.count(i - 1)
                        for i in range(1, 4)
                    ):
                        continue
                    for u in (0, 1):
                        checked += 1
                        rows = [(15 ^ (1 << i), -1) for i in missed] + [(15, 0)] * u
                        if equal:
                            if excluded(c, rows):
                                continue
                            extra += 1
                            rows.append((15, -2))
                        assert excluded(c, rows + [(15, 2)]), (c, missed, u)
            print(equal, m, checked, extra, flush=True)


if __name__ == "__main__":
    mix.calls = 0
    with subprocess.Popen(
        [sys.argv[1]], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True
    ) as reader:
        mix.reader = reader
        screen()
        reader.stdin.close()
        assert reader.wait() == 0
    print(mix.disproves.cache_info().misses, mix.calls)
