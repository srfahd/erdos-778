"""Audit the reusable tables and count the moves for each n >= 17."""

from collections import Counter, defaultdict
from pathlib import Path
import sys

import after15
import after16
import close17
from q13 import check, edges, play, start
import reply46


def split12(state):
    """Withdraw 02 with the last exceptional edge paired with 1A."""
    d, used = state
    left = d.keys() - {0, 2}
    check((0, 2) in used and 10 in left and (1, 10) in edges(left) - used)
    for v in left:
        free = {(0, v), tuple(sorted((2, v)))} - used
        check(free == {(1, 2)} if v == 1 else len(free) % 2 == 0)
    check(d[0] + d[2] + 1 <= 0)
    return {v: d[v] + int(v == 10) for v in left}, (used & edges(left)) | {(1, 10)}


def extend46(n, shorter=False):
    opening = "0102 1314 0323 1545 4616"
    path = Path(__file__).with_name("reply46.txt")
    reply46.verify(path, opening.split())
    state = start(n)
    for row in opening.split():
        state = play(state, reply46.decode(row[:2]), reply46.decode(row[2:]))
    table = defaultdict(list)
    for row in path.read_text().splitlines():
        p, *cuts, name = row.split()
        if shorter:
            stops = ("17574889", "17575889")
            if p in stops:
                name = "=9W"
            elif p.startswith(stops):
                continue
            elif p == "1757181278589A06":
                p, cuts, name = "1757181278589A07", ["46", "58", "0723", "12"], "=9D"
        table[p[:-4]].append((p[-4:], cuts, name))
    count = Counter()

    def audit(p, state):
        d, used = state
        free = edges(d) - used
        fresh = {v for v in d if d[v] == 0 and not any(v in a for a in used)}
        check(len(fresh) >= n - 17 + 2)
        count["nodes"] += 1
        left = free.copy()
        for row, cuts, name in table.pop(p):
            red, blue = reply46.decode(row[:2]), reply46.decode(row[2:])
            choices = {e for e in free if set(e) - fresh == set(red) - fresh}
            check(red in choices <= left)
            left -= choices
            result = reply46.remove(play(state, red, blue), cuts)
            if shorter and p + row in ("17574889", "17575889"):
                result = split12(result)
            if name == ">":
                audit(p + row, result)
            else:
                # The last n-17 vertices must be untouched with score zero.
                values, taken = result
                check(all(values[i] == 0 for i in range(17, n)))
                check(all(max(e) < 17 for e in taken))
                small = {k: v for k, v in values.items() if k < 17}
                reply46.terminal((small, taken), name)
                count[name] += 1
            count["moves"] += len(choices)
        check(not left)

    audit("", state)
    check(not table and count["nodes"] == (13 if shorter else 15))
    if shorter:
        check(count["=9M"] == 0 and count["=9W"] == 18 and count["=9D"] == 25)
    print("46/16, terminal names at order 17 before extension", count)


def wedge(n, joined):
    state = start(n)
    for row in (after16.OPENING + " 0705").split():
        state = play(state, reply46.decode(row[:2]), reply46.decode(row[2:]))
    # After 89 use label 10 for the fresh endpoint of Bob's reply.
    red = (7, 8) if joined else (8, 9)
    x = 9 if joined else 10
    extra = (7, 10) if joined else (7, 8)
    d, used = play(state, red, (1, x))
    pairs = [(0, 2), (1, x), (3, 4), (5, 6)]
    core = d.keys() - {v for a in pairs for v in a}
    mixed = [((2, 7), extra), ((3, 4), (3, 5))]
    moves = [a for p in mixed for a in p]
    free = edges(d) - used
    check(len(set(moves)) == 4 and set(moves) <= free)
    check(edges(core) & used == {red} and extra in edges(core))
    twin = {b: a for a, b in pairs}
    crossing = free - set(moves) - edges(core)
    kinds = Counter(tuple(sorted(twin.get(v, v) for v in a)) for a in crossing)
    check(all(k % 2 == 0 for k in kinds.values()))
    for group in pairs + [(v,) for v in core]:

        def weight(a):
            return sum(v in group for v in a)

        upper = sum(d[v] for v in group) + sum(
            abs(weight(a) - weight(b)) for a, b in mixed
        )
        check(upper <= (0 if len(group) == 2 else weight(red) + weight(extra)))
    check(len(set(red) & set(extra)) == 1 and len(core) == n - 8)
    print("78" if joined else "89", "splits", len(crossing) // 2 + 2, "W", len(core))


def inspect(n):
    check(n >= 17)
    # These readers check the number of isolated zero-score vertices before
    # every choice by Alice. No step removes any of the added labels.
    close17.cases(win=True)
    after15.cases(win=True)
    after16.cases(win=True)
    extend46(n)
    extend46(n, shorter=True)
    wedge(n, True)
    wedge(n, False)

    board = n * (n - 1) // 2
    print("Order", n)
    for r, continuing in [
        (2, n - 3),
        (3, 1),
        (4, n - 5),
        (5, 3 * (n - 6)),
        (6, 2),  # in 16/12 only
        (7, n - 7 + 2),
        (8, n - 8 + (n - 8) * (n - 9) // 2),  # 78 and 89 following 07/05
    ]:
        size = board - 2 * r + 2
        print(
            "Red move",
            r,
            "of",
            size,
            "continuing",
            continuing,
            "other",
            size - continuing,
        )


if __name__ == "__main__":
    inspect(int(sys.argv[1]) if len(sys.argv) > 1 else 18)
