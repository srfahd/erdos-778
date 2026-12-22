"""Finite reductions after 15/45 in the order-seventeen line through 14."""

from collections import Counter
from itertools import permutations, combinations

from q13 import check, edge, edges, play
from close17 import e, reach


def reductions(state, pairs, pending=None, trail=()):
    d, used = state
    if not pairs:
        if pending:
            if (
                len(d) == 13
                and not used
                and sorted(d.values()) == [-1] + [0] * 11 + [1]
                and pending == {v for v in d if d[v]}
            ):
                yield "N13", trail
        elif len(d) == 9 and not used and sorted(d.values()) == [0] * 8 + [2]:
            yield "P9", trail
        elif len(d) == 9 and len(used) == 1:
            (z,) = used
            if all(d[i] == 1 for i in z) and sorted(d[i] for i in d if i not in z) == [
                0
            ] * 6 + [2]:
                yield "D9", trail
        elif len(d) == 13 and not used and not any(d.values()):
            yield "K13", trail
        elif len(d) == 11 and not used and sorted(d.values()) == [0] * 10 + [2]:
            yield "P11", trail
        elif len(d) in (11, 13) and len(used) == 1:
            (z,) = used
            if all(vv == (v in z) for v, vv in d.items()):
                yield "Q" + str(len(d)), trail
        return
    x, y = pairs[0]
    check(x in d and y in d and x != y)
    d = d.copy()
    if pending and pending & {x, y}:
        if len(pending & {x, y}) == 1:
            for v in pending:
                d[v] += 1
        pending = None
    keep = set(d) - {x, y}
    tail = []
    for v in sorted(keep):
        free = [edge(v, a) for a in (x, y) if edge(v, a) not in used]
        if len(free) == 1:
            tail += free
    internal = edge(x, y) not in used
    choices = [()]
    if not pending:
        choices += list(combinations(tail, 2))
    for hold in choices:
        single = [a for a in tail if a not in hold]
        nextpending = {i for a in hold for i in a if i in keep} if hold else pending
        pair_sum = d[x] + d[y] + len(single)
        if internal and not single:
            pair_sum += 2
        if pair_sum > 0:
            continue
        nd = {v: d[v] + sum(v in a for a in single) for v in keep}
        nu = {a for a in used if set(a) <= keep}
        added = (pairs[0], internal, tuple(single), hold)
        yield from reductions((nd, nu), pairs[1:], nextpending, trail + (added,))


def table(prefix, spec, trace=False):
    state = reach(prefix)
    d, used = state
    z = {v for p in used for v in p}
    fresh = d.keys() - z
    check(len(fresh) >= 2 and all(d[v] == 0 for v in fresh))
    swap = lambda i: 3 - i if i in (0, 3) else i
    check({edge(swap(x), swap(y)) for x, y in used} == used)
    check(all(d[swap(i)] == d[i] for i in d))
    cls = Counter()
    seen = set()
    for line in spec.strip().splitlines():
        red, blue, *pairs = line.split()
        slots = {i for t in (red, blue, *pairs) if t != "?" for i in e(t)}
        assigned = sorted(fresh & slots)
        for flip in (False, True):
            for vals in permutations(sorted(fresh), len(assigned)):
                f = {i: swap(i) if flip else i for i in slots}
                f.update(dict(zip(assigned, vals)))
                check(len(set(f.values())) == len(slots))
                named = lambda t: tuple(f[i] for i in e(t))
                r = edge(*named(red))
                check(r not in used)
                if r in seen:
                    continue
                seen.add(r)
                if blue == "?":
                    cls["?"] += 1
                else:
                    s = play(state, r, named(blue))
                    if pairs:
                        out = next(reductions(s, list(map(named, pairs))), None)
                        if not out:
                            raise ValueError((prefix, line, r))
                        goal, trail = out
                        if trace and not flip and vals == tuple(assigned):
                            print(line, goal, trail)
                        cls[goal] += 1
                    else:
                        cls[red + "/" + blue] += 1
    check(seen == edges(d) - used)
    print(prefix, cls, sum(cls.values()))
    return cls


root = "0102 1314 0323 1545"


def cases(trace=False, win=False):
    a = table(
        root,
        """
16 12
05 12 02 45
06 04 23 14
12 04 23 14
56 04 23 14
67 04 23 14
04 12 02 45
25 12 02 45
26 12
46 12
24 12 02 45""".replace("46 12\n", "46 16\n" if win else "46 12\n"),
        trace,
    )
    check(a["16/12"] == a["26/12"] == a["46/16" if win else "46/12"] == 11)
    b = table(
        root + " 2612",
        """
06 35 02 14 35
16 67 12 45 67
67 56 47 56 12
05 06 02 45
38 35 15 46 02
18 56 48 12 56
56 67 67 02 45
58 06 06 23 14
78 05 15 46 23
04 05 23 04 15
46 56 12 46
47 05 23 15 47
28 56 48 12 56
25 06 02 45
24 05 23 15""",
        trace,
    )
    check(b["?"] == 0)
    c = table(
        root + " 1612",
        """
06 ?
18 56 48 12 56
68 56 56 48 12
05 36 02 14 36
38 06 23 14 06
56 67 67 12 45
57 06 23 14 06
78 06 23 14 06
04 36 02 45 36
46 56 12 46
47 56 47 12 56
26 67 12 45 67
28 06 23 14 06
25 06 23 14 06
24 06 23 45 06""".replace("06 ?", "06 56" if win else "06 ?"),
        trace,
    )
    check(c["06/56" if win else "?"] == 2)
    if win:
        return
    d = table(
        root + " 4612",
        """
06 67 67 02 45
16 56 12 46
37 05 23 15 46
68 ?
05 36 02 14 36
18 58 46 12 58
56 67 02 45 67
78 05 23 15 46
57 06 23 14 06
04 35 02 15
47 67 02 45 67
26 56 12 46
25 06 23 14 06
28 05 23 15 46
24 05 23 15""",
        trace,
    )
    check(d["?"] == 10)


if __name__ == "__main__":
    cases()
