"""Small independent minimax check of the lemma in almosthall.md."""

from functools import lru_cache
from itertools import combinations, product


def check(n):
    # A bit in free means the move is still available. A move has one or
    # two endpoints, also encoded by bits. At most one single per vertex.
    moves = [(1 << i) | (1 << j) for i, j in combinations(range(n), 2)]
    moves += [1 << i for i in range(n)]

    @lru_cache(None)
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

    total = 0
    for free in range(1 << len(moves)):
        incident = [
            sum(bool(x & move) for i, move in enumerate(moves) if free & (1 << i))
            for x in range(1 << n)
        ]
        degrees = [incident[1 << j] for j in range(n)]
        for b in product(*(range(1, l // 2 + 1) for l in degrees)):
            if sum(l == 2 * v for l, v in zip(degrees, b)) > 1:
                continue
            deficit = max(
                2 * sum(v for j, v in enumerate(b) if x & (1 << j)) - incident[x]
                for x in range(1 << n)
            )
            if deficit != 1:
                continue
            assert win(b, free, sum(b) - 1, False)
            assert win(b, free, sum(b) - 1, True)
            total += 1
    return total


if __name__ == "__main__":
    for n, expected in enumerate((0, 0, 3, 82), 1):
        total = check(n)
        assert total == expected
        print(n, total)
