"""One alternative to the shorter 46/16 table, retaining just two D leaves."""

from collections import Counter, defaultdict
from pathlib import Path
from q13 import check, edges, play, start
from reply46 import decode, remove, terminal
from pad18 import split12


def plans(es):
    if not es:
        yield []
        return
    a = es[0]
    if len(es) % 2:
        for rest in plans(es[1:]):
            yield [(a, ())] + rest
    for i, b in enumerate(es[1:], 1):
        for rest in plans(es[1:i] + es[i + 1 :]):
            yield [(a, b)] + rest


def simultaneous(s, cuts, name, verbose=False):
    d, used = s
    pairs = list(map(decode, cuts))
    outside = {v for p in pairs for v in p}
    core = d.keys() - outside
    check(len(outside) == 2 * len(pairs) and outside <= d.keys())
    groups = pairs + [(i,) for i in sorted(core)]
    lab = {v: i for i, g in enumerate(groups) for v in g}
    odd = {}
    for e in sorted(edges(d) - used - edges(core)):
        key = tuple(sorted(map(lab.get, e)))
        if key in odd:
            odd.pop(key)
        else:
            odd[key] = e
    missing = used & edges(core)
    extras = [None]
    if name == "=9W" and len(missing) == 1:
        e = next(iter(missing))
        extras = sorted(
            f for f in edges(core) - missing if max(f) < 17 and set(f) & set(e)
        )
    for extra in extras:
        deleted = missing | ({extra} if extra else set())
        for moves in plans(list(odd.values()) + ([extra] if extra else [])):
            upper = {}
            for g in groups:

                def incidence(e):
                    return sum(i in e for i in g)

                upper[g] = sum(d[i] for i in g) + sum(
                    abs(incidence(a) - incidence(b)) for a, b in moves
                )
            if any(upper[g] > 0 for g in pairs):
                continue
            u = {v: upper[v,] for v in core}
            try:
                terminal(({v: w for v, w in u.items() if v < 17}, deleted), name)
            except ValueError:
                continue
            check(all(v < 17 or w == 0 for v, w in u.items()))
            if verbose:
                print(name, pairs, "mixed", moves)
            return u, deleted
    raise ValueError((s, cuts, name))


def audit(n=18, verbose=False):
    tab = defaultdict(list)
    for row in Path(__file__).with_suffix(".txt").read_text().splitlines():
        p, *cuts, name = row.split()
        tab[p[:-4]].append((p[-4:], cuts, name))
    s = start(n)
    for t in "0102 1314 0323 1545 4616".split():
        s = play(s, decode(t[:2]), decode(t[2:]))
    count = Counter()

    def node(prefix, s):
        d, used = s
        free = edges(d) - used
        fresh = {i for i in d if d[i] == 0 and all(i not in e for e in used)}
        check(len(fresh) >= n - 17 + 2)
        count["nodes"] += 1
        left = free.copy()
        for row, cuts, k in tab.pop(prefix):
            r, b = decode(row[:2]), decode(row[2:])
            choices = {e for e in free if set(e) - fresh == set(r) - fresh}
            check(r in choices <= left)
            left -= choices
            x = play(s, r, b)
            if cuts and cuts[0] == "@":
                y = simultaneous(x, cuts[1:], k, verbose)
            else:
                y = remove(x, cuts)
                if prefix + row in ("17574889", "17575889"):
                    y = split12(y)
            if k == ">":
                node(prefix + row, y)
            else:
                v, u = y
                check(
                    all(v[i] == 0 for i in range(17, n)) and all(max(e) < 17 for e in u)
                )
                terminal(({i: v[i] for i in v if i < 17}, u), k)
                if k == "=9D":
                    print("D", prefix + row, len(choices))
            count[k] += 1
            count["moves"] += len(choices)
        check(not left)

    node("", s)
    check(not tab and count["=9M"] == 0 and count["=9D"] == 2)
    print(n, count)


if __name__ == "__main__":
    audit(17)
    audit(18)
