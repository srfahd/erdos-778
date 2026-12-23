"""Check the local simulations in onesingle.md."""

from itertools import combinations, product

x, a, b = 0, 1, 2
xa, xb, ab, single = (x, a), (x, b), (a, b), (x,)


def final(start, labels, signs):
    return tuple(
        d + sum(k for e, k in zip(labels, signs) if i in e) for i, d in enumerate(start)
    )


def le(u, v):
    return all(i <= j for i, j in zip(u, v))


for n in (12, 13):
    all_edges = set(combinations(range(n), 2))
    w = all_edges - {xa, xb}
    board = w | {single}
    assert len(board) == {12: 65, 13: 77}[n]
    assert board - {single} == w == (all_edges - {xa}) - {xb}
    assert board - {single, ab} == (all_edges - {ab}) - {xa, xb}

    start = (3, 1, 1)
    for sign in (-1, 1):
        virtual = final(start, [single], [sign])
        assert le((2, 1, 1), virtual)
        assert le(final((3, 1, 0), [xb], [sign]), virtual)

    valid = invalid = 0
    for spoke, other in ((xa, xb), (xb, xa)):
        for first, last in product((1, -1), repeat=2):
            signs = [first, last]
            real = final((2, 1, 1), [spoke, other], signs)
            slots = [ab, single] if first == 1 else [single, ab]
            assert le(real, final(start, slots, signs))
            valid += 1
            if first == -1:
                assert le(real, final(start, [ab, single], signs)) == (last == -1)
                invalid += last == 1
    print(n, len(board), valid, invalid)
