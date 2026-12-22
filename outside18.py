"""Two simultaneous withdrawals for the two exceptional red moves."""

from collections import Counter
from itertools import product

from q13 import check, edges, play, start


def verify(last, cap):
    def e(s):
        return tuple(sorted(int(v, 16) for v in s))

    prefix = "0102131403231545461617571812" + last + ("2B" if cap else "28")
    state = start(18)
    for i in range(0, len(prefix), 4):
        state = play(state, e(prefix[i:i+2]), e(prefix[i+2:i+4]))
    d, used = state
    pairs = [e("2B" if cap else "12"), e("46"), e("57")]
    group = {v: -i for i, p in enumerate(pairs, 1) for v in p}
    core = d.keys() - group.keys()
    check(len(core) == 12)

    def coordinates(a):
        return tuple(sorted(group.get(v, v) for v in a))

    def delta(a):
        return Counter(coordinates(a))

    extra = "1A" if last == "89" else "19"
    mixed = [(e("0B"), e("3B")), (e("1B"), e(extra))] if cap else []
    paid = e("47")
    outside = edges(d) - used - edges(core)
    check(paid in outside)
    outside.remove(paid)
    for p, q in mixed:
        check(p in outside and q in (outside | (edges(core) - used)))
        outside.remove(p)
        if q in outside:
            outside.remove(q)
    check(all(n % 2 == 0 for n in Counter(map(coordinates, outside)).values()))

    missing = (used & edges(core)) | ({e(extra)} if cap else set())
    check(missing == set(map(e, ("01", "03", "13", "18", extra, last)
                                  if cap else ("03", last))))
    check(len(edges(core) - missing) == (60 if cap else 64))
    for signs in product((1, -1), repeat=len(mixed)):
        score = Counter()
        for v in d:
            score[group.get(v, v)] += d[v]
        score.update(delta(paid))
        for (f, g), sign in zip(mixed, signs):
            score.update(delta(f if sign > 0 else g))
            score.subtract(delta(g if sign > 0 else f))
        check(score[-1] <= (-4 if cap else -2))
        check(score[-2] == score[-3] == 0)
        p, q, t = (8, 9, 10) if last == "89" else (9, 10, 8)
        if cap:
            check(missing == set(map(e, ("01", "03", "13"))) |
                  {(1, p), (p, q), (1, t)})
        for i in core:
            upper = sum(i in e for e in missing) - 2 * (cap and i == 1)
            if cap:
                check(upper == 2*(i in (0, 1, 3, p)) + (i in (q, t)))
            check(score[i] <= upper)
    print(last, "CAP12" if cap else "M12", len(outside)//2, "equal splits")


if __name__ == "__main__":
    for last, cap in product(("89", "9A"), (False, True)):
        verify(last, cap)
