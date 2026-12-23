"""Check the choice of subgames on nineteen. The three remaining lines are discharged in win19.md."""

from collections import Counter
from itertools import permutations
from q13 import start, edges, play, edge, withdraw
from close17 import simplify
from after15 import reductions
from after16 import FIRST, AFTER35, AFTER36, AFTER07
from lowstar import check as stages


def decode(t):
    return tuple(int(i, 16) for i in t)


def position(history):
    z = start(19)
    for t in history.split():
        z = play(z, decode(t[:2]), decode(t[2:]))
    return z


def table(history, spec, children, early=False, swap=False, cut=False):
    pos = position(history)
    if cut:
        pos = withdraw(pos, 3, 5)
    scores, used = pos
    plain = set(scores) - {t for a in used for t in a}
    assert all(scores[t] == 0 for t in plain)
    todo = edges(scores) - used
    final = Counter()
    for line in spec.strip().splitlines():
        red, blue, *pairs = line.split()
        slots = {i for t in line.split() for i in decode(t)}
        assert slots <= scores.keys()
        fresh = sorted(plain & slots)
        for flip in range(1 + int(swap)):
            p = {i: (3 - i if flip and i in (0, 3) else i) for i in scores}
            assert all(scores[i] == scores[p[i]] for i in scores)
            assert {edge(p[i], p[j]) for i, j in used} == used
            for values in permutations(sorted(plain), len(fresh)):
                lab = p | dict(zip(fresh, values))
                assert len(set(lab[t] for t in slots)) == len(slots)

                def name(t):
                    a, b = decode(t)
                    return edge(lab[a], lab[b])

                a = name(red)
                assert a not in used
                if a not in todo:
                    continue
                todo.remove(a)
                z = play(pos, a, name(blue))
                if not pairs:
                    final[red + "/" + blue] += 1
                    continue
                # These two vertices have no played edge. Keep them on
                # the board by splitting the two crossings at each cut.
                extra = sorted(plain - set(values))[:2]
                assert len(extra) == 2
                small = ({i: d for i, d in z[0].items() if i not in extra}, z[1])
                cuts = [name(t) for t in pairs]
                result = (
                    simplify(small, cuts) if early else next(reductions(small, cuts))[0]
                )
                assert result in ("N13", "K13", "P11", "Q11", "Q13", "M15", "P9")
                final[result[0] + str(int(result[1:]) + 2)] += 1
    assert not todo
    assert {k: n for k, n in final.items() if "/" in k} == children
    print(history, sum(final.values()), final)


T0 = """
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
"""

T1 = """
16 12 12
12 16 02 46
06 12 02 14
67 12 02 14
04 12 02
26 12 02 14
46 12 12
24 12 02
"""

T2 = """
05 04 23 14
15 45
04 34 02 14
56 04 23 14
12 04 23 14
45 24 12 45
25 15 02 15
24 04 23 14
"""

T3 = """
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
24 12 02 45
"""

T5 = """
06 56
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
24 06 23 45 06
"""

if __name__ == "__main__":
    table("0102 1314", T0, {"03/23": 1, "15/35": 14}, early=True)
    table("0102 1314 1535", T1, {}, early=True, cut=True)
    table("0102 1314 0323", T2, {"15/45": 14}, early=True, swap=True)
    base = "0102 1314 0323 1545"
    table(base, T3, {"16/12": 13, "26/12": 13, "46/12": 13}, swap=True)
    table(base + " 1612", T5, {"06/56": 2}, swap=True)
    root = base + " 1612 0656"
    table(root, FIRST, {"07/05": 12, "35/05": 1, "36/05": 1})
    table(root + " 3505", AFTER35, {})
    table(root + " 3605", AFTER36, {})
    last = AFTER07.replace("78 68", "78 24").replace("89 37 12 37 4a 56", "89 24")
    table(root + " 0705", last, {"78/24": 11, "89/24": 55})
    assert stages(2) == {"G": 22, "next": 4, "np": 8, "pt": 8, "tt": 6}
    print(stages(2), stages(3))
