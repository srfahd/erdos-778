"""Two surplus positive triples. Run with the tripledeficit.cpp reader."""

from functools import lru_cache
from itertools import combinations_with_replacement, product
import subprocess
import sys
import matchedmix as mix
from matchedmix import A, B, C
from tripledeficit import excluded


def screen():
    tried = passed = banned = second = 0
    survivors = []
    for c in combinations_with_replacement(range(-4, 5), 4):
        if sum(c) != -2:
            continue
        for u in (0, 1):
            main = [(15, -2)] + [(15, 0)] * u
            tried += 1
            if excluded(c, main):
                continue
            for i, j in combinations_with_replacement(range(4), 2):
                counts = [(i, j).count(k) for k in range(4)]
                if any(
                    c[k] == c[k - 1] and counts[k] > counts[k - 1] for k in range(1, 4)
                ):
                    continue
                rows = main + [(15 ^ (1 << k), 1) for k in (i, j)]
                if excluded(c, rows):
                    continue
                passed += 1
                if c.count(2) == 2:
                    assert c in ((-4, -2, 2, 2), (-3, -3, 2, 2))
                    forbid = (0, 1)
                else:
                    assert c[0] == -4 and c[1:] in (A, B, C), (c, i, j)
                    forbid = (1, 2) if c[1:] != C else ()
                    survivors.append((c[1:], u, i, j))
                assert i not in forbid and j not in forbid
                for k in forbid:
                    banned += 1
                    assert excluded(c, rows + mix.opposite(k))
                if not excluded(c, rows + [(15, 2), (15, -2)]):
                    assert c == (-4,) + B and i == j == 0
                    second += 1
    print(tried, passed, banned, second, len(survivors), flush=True)
    return survivors


def start(c, s, i, j):
    a, r, f = mix.initial(c, s)
    extra = ((15, -2), (15 ^ (1 << i), 1), (15 ^ (1 << j), 1))
    return a, tuple(sorted(r + extra)), f ^ 15 ^ (1 << i) ^ (1 << j)


@lru_cache(None)
def immediate(c, rows, free):
    # Take the unique negative full row at column zero, then use the old reader.
    a = (-3,) + c[1:]
    r = list(rows)
    r.remove((15, -2))
    r.append((14, -1))
    return all(
        mix.safe(*child) if not x else mix.departure(*child)
        for x, child in mix.options(a, tuple(sorted(r)), free, False)
    )


def admissible(c, s, i, j):
    n, t = sum(s[:4]), s[4]
    positive = list(s[:4])
    positive[i] += 1
    positive[j] += 1
    h = sum(positive[1:])
    total = positive[0] + (h + t) // 2
    weight = total + h // 2
    if c == C:
        if not (weight >= 8 or total >= 7 or positive[1] >= 3):
            return False
    elif weight < 7:
        return False
    for k, score in enumerate((-4,) + c):
        raw = 2 * (n - s[k]) + t + 3 - (i == k) - (j == k)
        d = raw + (score - raw) % 2
        if not -d <= score <= d - 2:
            return False
    return True


def minimal(c, u, i, j):
    dim = range(9) if c == C else range(1)
    for s in sorted(product(range(9), dim, dim, range(9), range(u, 18, 2)), key=sum):
        if not admissible(c, s, i, j):
            continue
        for k, n in enumerate(s):
            step = 2 if k == 4 else 1
            if n >= step:
                prior = s[:k] + (n - step,) + s[k + 1 :]
                if admissible(c, prior, i, j):
                    break
        else:
            yield s


def choose(c, s, i, j):
    for t in range(s[4] % 2, s[4] + 1, 2):
        for x in product(*(range(v + 1) for v in s[:4])):
            small = x + (t,)
            if immediate(*start(c, small, i, j)):
                return small


def spare(c, s, i, j):
    if (c, i, j) == (A, 0, 0) and s[4] % 2 == 0:
        k, size = 3, 1
    else:
        assert c == C and j <= 1
        size = 3 - i - j
        k = next(x for x in range(1, 4) if s[x] >= size and (i == 0 or x == 1))
    result = tuple(size * int(x == k) for x in range(4)) + (s[4] % 2,)
    assert all(x <= y for x, y in zip(result, s))
    return result


def first(cases):
    totals = {c: [0] * 4 for c in (A, B, C)}
    extras = []
    for c, u, i, j in cases:
        totals[c][0] += 1
        covered = []
        for s in minimal(c, u, i, j):
            totals[c][1] += 1
            if any(all(x <= y for x, y in zip(v, s)) for v in covered):
                continue
            witness = choose(c, s, i, j)
            if witness is None:
                witness = spare(c, s, i, j)
                totals[c][3] += 1
                extras.append((c, witness, i, j))
            else:
                totals[c][2] += 1
            covered.append(witness)
    for c, count in totals.items():
        print(c, *count, flush=True)
    return extras


def probe(c, kept):
    # Drop every row with lower bound -2 or better, or remove one more pair.
    neg = [(m, v) for m, v in kept if v - m.bit_count() < -2]
    if len(neg) <= 6 and excluded(c, neg):
        return True
    for i, (m, v) in enumerate(kept):
        for j, (n, w) in enumerate(kept[:i]):
            if (m ^ n).bit_count() <= v + w:
                remaining = kept[:j] + kept[j + 1 : i] + kept[i + 1 :]
                if len(remaining) <= 8 and excluded(c, remaining):
                    return True
    # Failing this, try the old reductions directly, using the extended reader.
    assert len(kept) <= 10
    return excluded(c, kept)


def alternatives(c, rows, free):
    for mask, _ in rows:
        free ^= mask
    assert free == mix.stubs(c)
    # First omit bounded rows and opposite pairs, as in matchedmix.
    kept = []
    for m, v in rows:
        if abs(v) + m.bit_count() <= 2:
            continue
        elif (m, -v) in kept:
            kept.remove((m, -v))
        else:
            kept.append((m, v))
    if probe(c, kept):
        return True
    omitted = list(rows)
    for row in kept:
        omitted.remove(row)
    for m, v in sorted(set(omitted)):
        if v == 0 and m.bit_count() == 2:
            if probe(c, kept + [(m, v)]):
                return True
        if v > 0 or (v == 0 and omitted.count((m, v)) < 2):
            continue
        if (m, -v) in omitted:
            if probe(c, kept + [(m, v), (m, -v)]):
                return True
    return False


@lru_cache(None)
def delayed(c, rows, free):
    # Split the rest of column zero. Count the negative row at its worst.
    assert c[0] == -4
    marked = [(m, v) for m, v in rows if not m & 1 and v + m.bit_count() == 4]
    danger = [(m, v) for m, v in rows if v - m.bit_count() == -6]
    assert len(danger) <= 1
    if danger:
        assert danger[0] in ((15, -2), (14, -3))
        marked.append((14, -3))
    if excluded(c, marked):
        return True
    if (15, -2) in rows and immediate(c, rows, free):
        return True
    for _, after in mix.options(c, rows, free, True):
        if all(
            delayed(*child) if not x else alternatives(*child)
            for x, child in mix.options(*after, False)
        ):
            return True
    return False


def last():
    for t in (0, 1):
        # A finished row of score two forces a heavy win.
        rows = [(0, 2), (6, 2)] + [(14, 1)] * 3 + [(15, 0), (15, -2)] * t
        assert not excluded((-4, 0, 0, 1), rows)
        print("heavy", t, mix.calls, flush=True)
    for u in (0, 1):
        base = [(15, 2), (15, -2), (15, -2), (14, 1), (14, 1)] + [(15, 0)] * u
        for extra in (mix.opposite(0), mix.opposite(3), [(15, 0)] * 2):
            assert excluded((-4, 0, 0, 2), base + extra)
            print("strict", u, extra[0][0], mix.calls, flush=True)


def main():
    mix.calls = 0
    with subprocess.Popen(
        [sys.argv[1]], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True
    ) as reader:
        mix.reader = reader
        last()
        cases = screen()
        extras = first(cases)
        for case in extras:
            assert delayed(*start(*case)), case
        reader.stdin.close()
        assert reader.wait() == 0
    print(len(extras), mix.disproves.cache_info().misses, mix.calls)


if __name__ == "__main__":
    main()
