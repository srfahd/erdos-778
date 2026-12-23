"""Check the first move 07 in Y3, including the waiting option."""
from collections import Counter
from upto21 import check, edge, free, game, play, withdraw


def finish(t, cnt):
    q = play(withdraw(t, 6, 7), (0, 1), -1)
    check(q, 10, range(6), [1, -2, 0, 1, 1, 1], '01 02 03 04 05 12')
    cnt['ten'] += 1


def cap(s, cnt):
    d, used = s
    assert len(d) == 10 and 0 in d
    assert d[0] + sum(0 in e for e in free(s)) % 2 <= 3
    holes = [e for e in used if 0 not in e]
    if len(holes) == 1:
        low = set()
        cnt['one'] += 1
    else:
        assert len(holes) == 2 and (1, 2) in holes
        low = {1, 2}
        f, = set(holes) - {(1, 2)}
        cnt['disjoint' if low.isdisjoint(f) else 'adjacent'] += 1
    for i, v in d.items():
        if i:
            need = 3 - int(i in low)
            assert v + sum(i in e for e in free(s)) - 2*need <= 3


def mixed(t, q, cnt):
    w, = {6, 7} - {q}
    u = play(t, edge(1, w), -1)
    d, used = u
    assert d[1] + d[w] == -4
    left = {i: v for i, v in d.items() if i not in (1, w)}
    singles = set()
    for i in left:
        row = {edge(i, 1), edge(i, w)} - used
        if len(row) == 1:
            singles.update(row)
            left[i] += 1
    assert singles == {(0, 1), edge(2, w)}
    cap((left, {e for e in used if 1 not in e and w not in e}), cnt)


def main():
    s = (game(12, 3, -1, 0, 1, 1, 1, -1)[0],
         {(0, i) for i in range(2, 7)} | {(1, 2)})
    t = play(s, (0, 7), -1)
    assert len(free(t)) == 59
    cnt = Counter()
    for f in free(t):
        u = play(t, f, 1)
        if f == (6, 7):
            finish(u, cnt)
        elif f in ((1, 6), (1, 7)):
            w, = {6, 7} - set(f)
            v = play(u, edge(1, w), -1)
            finish(play(v, (6, 7), 1), cnt)
            outside = [g for g in free(v) if set(g).isdisjoint((6, 7))]
            assert len(outside) == 40
            for g in outside:
                a = play(play(v, g, 1), (6, 7), -1)
                cap(withdraw(a, 6, 7, -4), cnt)
        elif set(f).isdisjoint((6, 7)):
            cap(withdraw(play(u, (6, 7), -1), 6, 7, -4), cnt)
        else:
            q, = {6, 7} & set(f)
            mixed(u, q, cnt)
    print(sorted(cnt.items()))


if __name__ == '__main__':
    main()
