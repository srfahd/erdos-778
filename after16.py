"""The branch ending at a missing four-cycle after the choice 16/12."""

from collections import Counter
from itertools import permutations

from q13 import check, edge, edges, play, withdraw, expect
from close17 import reach
from after15 import reductions, root

OPENING = root + " 1612 0656"


def e(name):
    return tuple(int(i, 16) for i in name)


def table(prefix, spec, trace=False):
    state = reach(prefix)
    d, used = state
    active = {v for t in used for v in t}
    fresh = d.keys() - active
    check(len(fresh) >= 2 and not any(d[i] for i in fresh))
    counts = Counter()
    seen = set()
    for line in spec.strip().splitlines():
        red, blue, *pairs = line.split()
        slots = {i for t in (red, blue, *pairs) for i in e(t)}
        assigned = sorted(fresh & slots)
        check(slots <= d.keys())
        for vals in permutations(sorted(fresh), len(assigned)):
            f = {i: i for i in slots}
            f.update(dict(zip(assigned, vals)))
            check(len(set(f.values())) == len(slots))
            named = lambda t: tuple(f[i] for i in e(t))
            r = edge(*named(red))
            check(r not in used)
            if r in seen:
                continue
            seen.add(r)
            s = play(state, r, named(blue))
            if pairs:
                result = next(reductions(s, list(map(named, pairs))), None)
                if not result:
                    raise ValueError((prefix, line, r))
                goal, trail = result
                if trace and vals == tuple(assigned):
                    print(line, goal, trail)
            else:
                goal = red + "/" + blue
            counts[goal] += 1
    check(seen == edges(d) - used)
    print(prefix, counts, sum(counts.values()))
    return counts


FIRST = """
17 05 47 12 56
07 05
36 05
68 05 56 48 12
38 34 04 56 12
05 35 02 34 56
04 35 02 15
35 05
78 34 04 56 12
46 04 12 46
57 05 56 47 12
34 04 12 56 04
47 05 23 15 47
26 35 02 34 15
27 05 15 47 23
25 04 12 46
24 04 12 56 04
"""

AFTER35 = """
36 46 23 04 56
17 36 47 12 56
37 25 15 47 23
07 04 34 12 56
67 36 56 47 12
34 25 23 15
78 04 34 12 56
04 34 02 34 56
46 04 12 05 46
57 36 56 47 12
26 34 04 26 35
47 25 23 15 47
27 25 15 47 23
25 04 12 05 46
24 34 02 34 56
"""

AFTER36 = """
17 35 47 12 56
37 26 15 47 23
67 35 56 47 12
07 04 34 56 12
34 26 23 15
35 46 23 04 56
46 35 12 56
78 04 34 56 12
04 34 02 56 34
26 46 23 04 15
47 35 26 15 47
57 35 56 47 12
27 35 47 12 56
24 34 02 56 34
25 46 23 04 56
"""

AFTER07 = """
17 04 47 12 56
08 78 34 56 02 78
19 37 37 49 12 56
36 04 34 56 12
37 04 15 47 23
67 04 56 47 12
78 68
69 37 56 49 12 37
39 67 15 67 49 23
04 17 47 02 56
89 37 12 37 4a 56
57 04 56 47 12
47 04 23 15 47
46 04 23 14 56
35 04 34 12 56
34 04 14 23 56
48 37 48 12 56 37
58 37 56 48 12 37
27 04 15 47 23
26 04 15 46 23
28 37 48 12 56 37
25 04 56 23 14
24 04 12 34 56
"""


def cycle():
    s = reach(OPENING + " 0705 7868")
    s = withdraw(withdraw(s, 2, 3), 1, 5)
    expect(s, 13, {0: 2, 7: 2, 4: -2}, [(0, 7), (0, 6), (6, 8), (7, 8)])
    count = Counter()
    for red in sorted(edges(s[0]) - s[1]):
        action = (0, 8) if 6 in red or 7 in red else (6, 7)
        h = withdraw(play(s, red, action), *action)
        d, used = h
        check(len(d) == 11 and len(used) == 1)
        (z,) = used
        pos = 7 if 0 in action else 0
        check(
            all(val == 2 * (i == pos) - 2 * (i == 4) + (i in z) for i, val in d.items())
        )
        name = (
            ("H01" if 4 in z else "H02") if pos in z else ("H12" if 4 in z else "H23")
        )
        count[name] += 1
    print("Cycle", count, sum(count.values()))


def cases(trace=False, win=False):
    c = table(OPENING, FIRST, trace)
    check(c["07/05"] == 10 and c["35/05"] == c["36/05"] == 1)
    table(OPENING + " 3505", AFTER35, trace)
    table(OPENING + " 3605", AFTER36, trace)
    rows = AFTER07.replace("78 68", "78 19") if win else AFTER07
    c = table(OPENING + " 0705", rows, trace)
    check(c["78/19" if win else "78/68"] == 9)
    if not win:
        cycle()


if __name__ == "__main__":
    cases()
