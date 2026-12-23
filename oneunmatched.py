"""One unmatched positive and one unmatched negative triple.
Pass the compiled matchedmix.cpp reader as argv[1]. Run with assertions enabled.
"""
from functools import lru_cache
from itertools import combinations_with_replacement, permutations, product
import subprocess
import sys
import matchedmix as mix
from matchedmix import A, B, C
from neutralfour import test


def start(c, s, i, j):
    centers, rows, free = mix.initial(c, s)
    extras = ((15 ^ (1 << i), 1), (15 ^ (1 << j), -1))
    return centers, tuple(sorted(rows + extras)), free ^ (1 << i) ^ (1 << j)


def screen():
    tried = passed = banned = 0
    survivors = []
    for c in combinations_with_replacement(range(-4, 3), 4):
        if sum(c) != -2:
            continue
        for i, j in permutations(range(4), 2):
            # First representatives for i then j within equal-score blocks.
            if i != c.index(c[i]):
                continue
            if j != next(k for k in range(4) if k != i and c[k] == c[j]):
                continue
            for u in (0, 1):
                tried += 1
                rows = [(15, 0)] * u + [(15 ^ (1 << i), 1), (15 ^ (1 << j), -1)]
                free = mix.stubs(c) ^ (15 * u) ^ (1 << i) ^ (1 << j)
                if not test(c, free, rows, True, 2) or test(c, free, rows, False, 6):
                    continue
                passed += 1
                high = c.count(2) == 2
                if high:
                    assert c in ((-4, -2, 2, 2), (-3, -3, 2, 2))
                    excluded = (0, 1)
                else:
                    assert c[0] == -4 and c[1:] in (A, B, C)
                    excluded = (1, 2) if c[1:] != C else ()
                    survivors.append((c[1:], u, i, j))
                assert i not in excluded
                for k in excluded:
                    banned += 1
                    extra = tuple(sorted(rows + mix.opposite(k)))
                    assert mix.disproves(c, extra, free)
    print(tried, passed, banned, len(survivors), flush=True)
    return survivors


def necessary(c, s, i, j):
    t = s[4]
    positive = list(s[:4])
    positive[i] += 1
    p = sum(positive[1:])
    total = positive[0] + (p+t)//2
    weight = total + p//2
    if c == C:
        if not (weight >= 8 or total >= 7 or positive[1] >= 3):
            return False
    elif weight < 7:
        return False
    n = sum(s[:4])
    for k, score in enumerate((-4,) + c):
        raw = 2*(n-s[k]) + t + 2 - (i == k) - (j == k)
        d = raw + (score-raw) % 2
        if d == 0:
            if score not in (-2, 0):
                return False
        elif not -d <= score <= d-2:
            return False
    return True


def minimal(c, u, i, j):
    dim = range(9) if c == C else range(1)
    for s in sorted(product(range(9), dim, dim, range(9), range(u, 18, 2)), key=sum):
        if not necessary(c, s, i, j):
            continue
        for k, n in enumerate(s):
            step = 2 if k == 4 else 1
            if n >= step:
                prior = s[:k] + (n-step,) + s[k+1:]
                if necessary(c, prior, i, j):
                    break
        else:
            yield s


@lru_cache(None)
def alice(c, rows, free):
    if mix.safe(c, rows, free):
        return True
    # In the first round only, allow Alice to take a negative row in column 0.
    for r, (m, v) in enumerate(rows):
        if v >= 0 or not m & 1 or (r and rows[r] == rows[r-1]):
            continue
        a, b = list(c), list(rows)
        a[0] += 1
        b[r] = m ^ 1, v + 1
        replies = mix.options(tuple(a), tuple(sorted(b)), free, False)
        if all(mix.safe(*child) if not x else mix.departure(*child) for x, child in replies):
            return True
    return False


def choose(c, s, i, j):
    for t in range(s[4] % 2, s[4]+1, 2):
        for x in product(*(range(v+1) for v in s[:4])):
            small = x + (t,)
            if alice(*start(c, small, i, j)):
                return small
    raise AssertionError((c, s, i, j))


def main():
    mix.calls = 0
    with subprocess.Popen([sys.argv[1]], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                          text=True) as reader:
        mix.reader = reader
        totals = {c: [0, 0, 0] for c in (A, B, C)}
        for c, u, i, j in screen():
            totals[c][0] += 1
            proved = []
            for s in minimal(c, u, i, j):
                totals[c][1] += 1
                if not any(all(x <= y for x, y in zip(v, s)) for v in proved):
                    proved.append(choose(c, s, i, j))
            totals[c][2] += len(proved)
        reader.stdin.close()
        assert reader.wait() == 0
    for c, counts in totals.items():
        print(c, *counts)
    print(mix.disproves.cache_info().misses, mix.calls)


if __name__ == '__main__':
    main()
