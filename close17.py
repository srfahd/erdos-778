"""Enumerate the two-round opening with 14 and all subsequent withdrawals."""

from collections import Counter
from itertools import permutations

from q13 import check, edge, edges, play, start


def e(name):
    return tuple(map(int, name))


def reach(pre):
    state = start(17)
    for row in pre.split():
        state = play(state, e(row[:2]), e(row[2:]))
    return state


def simplify(state, pairs, show=False):
    pending = set()
    for name in pairs:
        d, used = state
        x, y = name
        if pending & {x, y}:
            check(pending == {x, y})
            pending = set()
        check(x in d and y in d and x != y)
        if edge(x, y) not in used:
            if show:
                print("Concede", (x, y))
            d, used = play((d, used), (x, y))
        tail = []
        for v in set(d) - {x, y}:
            free = [edge(v, a) for a in (x, y) if edge(v, a) not in used]
            if len(free) == 1:
                tail.extend(free)
        if show and tail:
            print("Tail", tail)
        check(len(tail) <= 2)
        if len(tail) == 1:
            d, used = play((d, used), tail[0])
        elif tail:
            check(not pending)
            pending = {v for a in tail for v in a if v not in (x, y)}
        check(d[x] + d[y] <= 0)
        keep = {v: val for v, val in d.items() if v not in (x, y)}
        state = keep, {a for a in used if set(a) <= keep.keys()}
    if pending:
        check(sorted(keep.values()) == [-1] + [0] * 11 + [1])
        check(not state[1])
        check(pending == {v for v in keep if keep[v]})
        return "N13"
    if show:
        print("End", len(keep), {i: k for i, k in keep.items() if k}, state[1])
    if len(keep) == 13 and not state[1] and not any(keep.values()):
        return "K13"
    if len(keep) == 11 and not state[1] and sorted(keep.values()) == [0] * 10 + [2]:
        return "P11"
    check(len(state[1]) == 1)
    (missing,) = state[1]
    if len(keep) == 15:
        check(
            any(
                all(vv == 2 * (v == x) - (v in missing) for v, vv in keep.items())
                for x in keep
            )
        )
        return "M15"
    check(len(keep) in (11, 13) and all(vv == (v in missing) for v, vv in keep.items()))
    return "Q" + str(len(keep))


def outcomes(state, spec, generators=(), show=False):
    d, used = state
    all_slots = {i for p in used for i in p}
    fresh = d.keys() - all_slots
    check(len(fresh) >= 2 and all(d[v] == 0 for v in fresh))
    c = Counter()
    seen = set()
    for data in spec.strip().splitlines():
        red, blue, *pairs = data.split()
        if show:
            print(data)
        slots = {i for t in (red, blue, *pairs) if t != "?" for i in e(t)}
        assigned = sorted(fresh & slots)
        check(slots <= d.keys())
        for swap in ("", *generators):
            change = {} if not swap else dict(zip(e(swap), e(swap[::-1])))
            check({edge(*(change.get(i, i) for i in p)) for p in used} == used)
            check(all(d[change.get(i, i)] == d[i] for i in d))
            for vals in permutations(sorted(fresh), len(assigned)):
                f = {i: change.get(i, i) for i in d}
                f.update(dict(zip(assigned, vals)))
                check(set(f[i] for i in slots) <= d.keys())
                renamed = lambda t: tuple(f[i] for i in e(t))
                r = edge(*renamed(red))
                check(r not in used)
                if r in seen:
                    continue
                seen.add(r)
                if blue == "?":
                    c["?"] += 1
                else:
                    # Check the displayed labels. The correspondence extends
                    # to a permutation of all fresh places.
                    check(len({f[i] for i in slots}) == len(slots))
                    s = play(state, r, renamed(blue))
                    if pairs:
                        target = simplify(
                            s,
                            list(map(renamed, pairs)),
                            show and vals == tuple(assigned) and not swap,
                        )
                    else:
                        target = red + "/" + blue
                    c[target] += 1
    check(seen == edges(d) - used)
    print(c, sum(c.values()))
    return c


def cases(win=False):
    x = reach("0102 1314")
    r = outcomes(
        x,
        """
03 23
15 35
35 03 01 24
12 34 02 14
23 03 03
34 04 14
05 03 03 14
56 03 01 24
04 24 04 25
25 12 01 25
45 04 01 45
24 03 01 24
""",
    )
    check(r["03/23"] == 1 and r["15/35"] == 12)
    d, used = reach("0102 1314 1535")
    check(d[3] + d[5] == 0)
    check(
        all((edge(i, 3) in used) == (edge(i, 5) in used) for i in d if i not in (3, 5))
    )
    reduced = {v: val for v, val in d.items() if v not in (3, 5)}, {
        p for p in used if 3 not in p and 5 not in p
    }
    outcomes(
        reduced,
        """
16 12 12
12 16 02 46
06 12 02 14
67 12 02 14
04 12 02
26 12 02 14
46 12 12
24 12 02
""",
    )
    r = outcomes(
        reach("0102 1314 0323"),
        """
05 04 23 14
15 ?
04 34 02 14
56 04 23 14
12 04 23 14
45 24 12 45
25 15 02 15
24 04 23 14
""".replace("15 ?", "15 45" if win else "15 ?"),
        ("03",),
    )
    check(r["15/45" if win else "?"] == 12)


if __name__ == "__main__":
    cases()
