"""Verify every red choice after 01/02 13/12. See single17.md."""

from collections import Counter

from q13 import check, edges, expect, play, q, start, withdraw


def position():
    s = play(start(17), (0, 1), (0, 2))
    return play(s, (1, 3), (1, 2))


def third():
    s = position()
    count = Counter()
    for r in sorted(edges(s[0]) - s[1]):
        i, j = r
        a = min(set(range(4, 17)) - set(r))
        if r == (0, 3):
            count["triangle"] += 1
            continue
        if i == 1:
            h = withdraw(play(s, r, (3, j)), 3, j)
            expect(withdraw(h, 1, 2), 13, {})
            count["14"] += 1
        elif i == 0:
            h = play(play(s, r, (3, a)), (2, 3))
            q(withdraw(withdraw(h, 1, 2), 3, a), 13, r)
            count["04"] += 1
        else:
            h = withdraw(play(s, r, (0, 3)), 0, 1)
            if i == 2:
                expect(h, 15, {2: -1, j: 1}, [r])
                count["23" if j == 3 else "24"] += 1
            else:
                y = a if i == 3 else 3
                q(withdraw(play(h, (2, y)), 2, y), 13, r)
                count["34" if i == 3 else "45"] += 1
    check(
        count
        == {"triangle": 1, "14": 13, "04": 13, "23": 1, "24": 13, "34": 13, "45": 78}
    )
    print("Third red edge", sum(count.values()), dict(count))


def fourth():
    s = play(position(), (0, 3), (2, 3))
    scores = {0: 1, 1: 1, 2: -3, 3: 1}
    expect(s, 17, scores, edges(range(4)))
    count = Counter()
    for r in sorted(edges(s[0]) - s[1]):
        i, j = r
        if i >= 4:
            expect(play(s, r), 17, {**scores, i: 1, j: 1}, edges(range(4)) | {r})
            count["unresolved"] += 1
            continue
        a = min(set(range(4, 17)) - {j})
        p = 0 if i == 2 else i
        h = play(play(s, r, (j, a)), (2 if i != 2 else p, j))
        pair = tuple(sorted({0, 1, 3} - {p}))
        q(withdraw(withdraw(h, p, 2), j, a), 13, pair)
        count["24" if i == 2 else "04"] += 1
    check(count == {"04": 39, "24": 13, "unresolved": 78})
    print("Fourth red edge", sum(count.values()), dict(count))


if __name__ == "__main__":
    third()
    fourth()
