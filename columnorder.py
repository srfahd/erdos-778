"""Check the two copies with every first spare and number of transfers."""

from itertools import combinations


def lists(m):
    return (
        list(combinations(range(2, m), 2)),
        [(0, 1)] + [(i, j) for j in range(2, m) for i in range(2)],
    )


def play(m, transfers, first, spare):
    E = set(combinations(range(m), 2))
    M = len(E)
    t1, t2 = lists(m)
    z = spare if M % 2 else None
    # Spokes are edges (u,m) and (u,m+1) for u < m.
    red = [{(m, m + 1)}, {(m, m + 1)}]
    blue = [set(), set()]

    def move(board, sign, e):
        R, B = red[board], blue[board]
        assert len(R) - len(B) == (sign == -1)
        assert e not in R | B
        (R if sign == 1 else B).add(e)

    def transfer(j, e):
        assert e in E
        move(j, 1, e)
        move(1 - j, -1, e)

    move(0, -1, (0, m + 1))
    for i in range(1, m):
        move(0, 1, (i, m))
        if i <= transfers:
            move(0, -1, (i, m + 1))
            transfer(0, t1[i - 1])
            move(1, 1, (i, m))
            move(1, -1, (i, m + 1))
            transfer(1, t2[i - 1])
        else:
            move(1, -1, (i, m))
            move(1, 1, (i, m + 1))
            move(0, -1, (i, m + 1))
    move(0, 1, (0, m))
    move(1, -1, (0, m))
    move(1, 1, (0, m + 1))

    used = set(t1[:transfers] + t2[:transfers])
    assert (red[0] | blue[0]) & E == (red[1] | blue[1]) & E == used
    candidates = {0, 1} if transfers else set(range(m))
    w = min(candidates - set(spare))
    H = set(t2[:transfers]) | {uv for uv in E if w in uv}
    avoid = set(t1[:transfers])
    if first == 0 and not M % 2:
        H.add(spare)
    else:
        avoid.add(spare)
    assert not H & avoid and len(H) <= M // 2
    H.update(sorted(E - H - avoid)[: M // 2 - len(H)])
    assert len(H) == M // 2
    J, K = first, 1 - first
    move(J, -1, spare)
    plan = [E - H - {z} - used, H - used]
    assert len(plan[J]) == len(plan[K]) and spare not in plan[J]
    if spare != z:
        assert spare in plan[K]
    for x, y in zip(sorted(plan[J]), sorted(plan[K], key=lambda e: e == spare)):
        transfer(J, x)
        if y != spare:
            transfer(K, y)
        else:
            move(K, 1, y)
    if z is not None:
        if spare != z:
            move(J, -1, z)
        move(K, -1, z)
    for j in (0, 1):
        assert len(red[j] | blue[j]) == M + 2 * m + 1
        scores = [0] * (m + 2)
        for group, s in ((red[j], 1), (blue[j], -1)):
            for e in group:
                for v in e:
                    scores[v] += s
        assert min(scores) + max(scores) >= 2


if __name__ == "__main__":
    paths = 0
    for m in range(6, 15):
        t1, t2 = lists(m)
        for t in range(m):
            used = set(t1[:t] + t2[:t])
            for e in set(combinations(range(m), 2)) - used:
                for first in (0, 1):
                    play(m, t, first, e)
                    paths += 1
    print(paths)
