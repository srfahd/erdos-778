"""Finite cross-check for the two-round classification and short endings."""

from collections import Counter
from itertools import combinations


def check(ok):
    if not ok:
        raise ValueError("unexpected configuration")


def classify():
    # There are at most six touched vertices and at most five further
    # distinguished vertices (the exterior and the mark). All other vertices
    # can be suppressed. Unplayed rows have even multiplicities.
    vertices = "uxavwzijklt"
    for first in ("uv", "vw"):
        prefix = ["ux", first, "xa"]
        used = "".join(sorted(set("".join(prefix))))
        names = used + ("wz" if first == "uv" else "zi")
        total = 0
        observed = set()
        for i, j in combinations(names, 2):
            if any(set(e) == {i, j} for e in prefix):
                continue
            if j == names[-1] and i != names[-2]:
                continue
            moves = prefix + [i + j]
            for out in combinations(vertices, 4):
                if not all(set(e) & set(out) for e in moves):
                    continue
                for other in out[1:]:
                    p = {out[0], other}
                    q = set(out) - p
                    tag = {i: "P" if i in p else "Q" if i in q else i for i in vertices}
                    odd = {("P", "P"), ("Q", "Q")}
                    score = Counter()
                    for k, e in enumerate(moves):
                        typ = tuple(sorted(tag[t] for t in e))
                        odd.symmetric_difference_update([typ])
                        for t in typ:
                            score[t] += 1 - 2 * (k % 2)
                    if len(odd) > 2:
                        continue
                    for a in set(vertices) - set(out):
                        h = Counter({a: 2})
                        h.subtract(score)
                        if min(h.values()) < 0:
                            continue
                        if odd:
                            l, r = map(Counter, odd)
                            if +h != (l - r) + (r - l):
                                continue
                        # Standardize fresh labels and optionally exchange
                        # the disjoint blue endpoints.
                        if first == "uv":
                            if (
                                {i, j} == set("xw")
                                and p == set("uv")
                                and q == set("xw")
                                and a == "a"
                            ):
                                case = 1
                            elif (
                                {i, j} == set("aw")
                                and p == set("uv")
                                and q == set("aw")
                                and a == "x"
                            ):
                                case = 2
                            else:
                                check(
                                    {i, j} == set("ua")
                                    and p == set("ua")
                                    and "v" in q
                                    and a == "x"
                                )
                                case = 3
                        else:
                            check(
                                {i, j} == set("ua")
                                and p == set("ua")
                                and q & set("vw")
                                and a == "x"
                            )
                            case = 4 if q == set("vw") else 5
                        observed.add(case)
                        total += 1
        check(observed == ({1, 2, 3} if first == "uv" else {4, 5}))
        print(first, "classes", sorted(observed), "labeled choices", total)


def endings():
    def signed(s, e, sign):
        result = s.copy()
        for k in e:
            result[k] += sign
        return result

    def outcome(s, free, red):
        check(red in free and len(free) == 2)
        (blue,) = free - {red}
        final = signed(signed(s, red, 1), blue, -1)
        check(sorted(final.values()) == [-1, -1, -1, 1])
        return next(v for v in final if final[v] > 0)

    free = {"vz", "uv", "uz", "av", "az"}
    start = dict(u=-1, a=1, v=0, z=0)
    for blue, red, middles in [
        ("vz", "uz", {"uv": "a", "av": "u", "az": "u"}),
        ("uz", "uv", {"vz": "a", "av": "v", "az": "v"}),
        ("az", "vz", {"uv": "z", "uz": "v", "av": None}),
    ]:
        check(set(middles) == free - {blue, red})
        for mid, expected in middles.items():
            left = free - {blue, red, mid}
            s = signed(signed(signed(start, blue, -1), red, 1), mid, -1)
            if blue == "vz":
                choices = ["uv" if "uv" in left else "av"]
            elif blue == "uz":
                choices = ["vz" if "vz" in left else "az"]
            else:
                choices = sorted(e for e in left if "u" in e)
            check(bool(choices))
            for move in choices:
                check(outcome(s, left, move) == (expected or move[1]))
    start = dict(u=-2, a=1, v=-1, w=0)
    for mid, expected in {"av": "w", "aw": "a", "vw": "a"}.items():
        s = signed(signed(start, "uw", 1), mid, -1)
        free = {"av", "aw", "vw"} - {mid}
        check(outcome(s, free, "av" if "av" in free else "vw") == expected)
    print("short endings verified")


if __name__ == "__main__":
    classify()
    endings()
