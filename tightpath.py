"""Small independent minimax check of the two alternatives in tightpath.md."""

from functools import lru_cache
from itertools import combinations, product


def check(n):
    # A bit in free means the move is still available. A move has one or
    # two endpoints, also encoded by bits. Up to two singles per vertex.
    moves = [(1 << i) | (1 << j) for i, j in combinations(range(n), 2)]
    edge_count = len(moves)
    moves += [1 << i for i in range(n)] * 2

    @lru_cache(150000)
    def win(b, free, remaining, alice):
        if not any(b):
            return True
        if not remaining or not free:
            return False
        for i, move in enumerate(moves):
            if free & (1 << i):
                rest = free ^ (1 << i)
                if alice:
                    new = tuple(max(0, v - ((move >> j) & 1)) for j, v in enumerate(b))
                    if win(new, rest, remaining - 1, False):
                        return True
                elif not win(b, rest, remaining, True):
                    return False
        return not alice

    total = [0, 0]
    for free in range(1 << len(moves)):
        # For a single of multiplicity one use just the first copy.
        if (free >> (edge_count + n)) & ~(free >> edge_count):
            continue
        incident = [
            sum(bool(x & move) for i, move in enumerate(moves) if free & (1 << i))
            for x in range(1 << n)
        ]
        degrees = [incident[1 << j] for j in range(n)]
        for b in product(*(range(1, l // 2 + 1) for l in degrees)):
            deficits = [
                2 * sum(v for j, v in enumerate(b) if x & (1 << j)) - incident[x]
                for x in range(1 << n)
            ]
            if max(deficits) != 1:
                continue
            core = (1 << n) - 1
            for x, d in enumerate(deficits):
                if d == 1:
                    core &= x
            edges = sum(
                1
                for i, m in enumerate(moves[:edge_count])
                if free & (1 << i) and not m & ~core
            )
            tree = edges == bin(core).count("1") - 1
            if tree:
                assert not win(b, free, len(moves), False)
            else:
                assert win(b, free, sum(b) - 1, False)
            total[int(tree)] += 1
    return total


if __name__ == "__main__":
    for n in range(1, 5):
        print(n, check(n), flush=True)
