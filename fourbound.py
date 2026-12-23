"""At most two positive full rows when the negative excess is at most two."""

from itertools import combinations_with_replacement
import subprocess
import sys
from matched3 import stubs
from evendone import CASES, off_column, group_works, update


def bob(c, rows):
    rows = rows + [(15, -2)] * 2
    global queries, calls
    free = stubs(c)
    for m, v in rows:
        free ^= m
    print(
        len(rows),
        free,
        *c,
        *(x for r in rows for x in r),
        file=reader.stdin,
        flush=True
    )
    result, count = map(int, reader.stdout.readline().split())
    queries += 1
    calls += count
    return result == 1


def screen():
    pair = [(15, 2), (15, -2)]
    cases = [c for c in combinations_with_replacement(range(-6, 5), 4) if sum(c) == -2]
    print("start", len(cases))
    for k in range(4):
        cases = [c for c in cases if (k >= 2 and c[0] < -4) or bob(c, k * pair)]
        print(k, len(cases))
        if k in (1, 2):
            print([c for c in cases if c[0] >= -4])
    assert set(cases) == set(CASES) | {(-6, -4, 4, 4), (-6, -3, 3, 4), (-5, -5, 4, 4)}


def blocks(c, history):
    a, rows = update(c, history)
    return bob(a, rows + [(15, -2)] * len(history))


def repeated():
    survivors = []
    for c in CASES:
        if c[0] == -6 and c[1] < 0:
            continue
        for pair in combinations_with_replacement((1, 2, 3), 2):
            if blocks(c, pair):
                survivors.append((c, pair))
                for x in (1, 2, 3):
                    assert not blocks(c, pair + (x,))
    print(survivors)
    assert set(survivors) == {
        ((-6, 0, 0, 4), (3, 3)),
        ((-6, 0, 2, 2), (2, 3)),
        ((-5, 0, 0, 3), (3, 3)),
        ((-5, 0, 1, 2), (2, 3)),
    }
    extra = 0
    for c, previous in survivors:
        if c[0] != -5:
            continue
        for scores, rows in off_column(c, previous):
            extra += 1
            assert group_works(scores, rows)
        scores, rows = update(c, previous)
        extra += 1
        assert group_works(scores, rows + [(14, 3)] * 2)
    print(extra)


if __name__ == "__main__":
    queries = calls = 0
    with subprocess.Popen(
        [sys.argv[1]], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True
    ) as reader:
        screen()
        repeated()
        reader.stdin.close()
        assert reader.wait() == 0
    print(queries, calls)
