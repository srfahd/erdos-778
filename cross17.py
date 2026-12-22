"""Finite row attacks in cross17.md and nine17.md."""

from functools import lru_cache
from itertools import permutations

ORDER = (2, 1, 3, 0)
START = (1, 1, -3, 1)
# Options for a split row, given one red and one blue incidence.
OPTIONS = {
    (i, j): [
        tuple(1 if v in (i, other) else -1 for v in range(4))
        for other in range(4)
        if other not in (i, j)
    ]
    for i, j in permutations(range(4), 2)
}


def add(a, b):
    return tuple(i + j for i, j in zip(a, b))


def wins(d):
    return max(d) >= TARGET and max(d) + min(d) > 0


@lru_cache(None)
def finish(d, special):
    if special is None:
        return wins(d)
    # Alice chooses her first incidence in the special row. Bob can decide
    # which of the remaining two becomes red. Passing gives Alice the choice.
    return any(
        all(wins(add(d, step)) for step in OPTIONS[i, special])
        for i in ORDER if i != special
    )


@lru_cache(None)
def attack(rows, scores, special):
    if rows == 0:
        return any(finish(d, special) for d in scores)
    # Alice opens one more ordinary row. Bob must follow there.
    # The set stores all scores Alice could realize with second red choices.
    for i in ORDER:
        for j in ORDER:
            if i == j:
                continue
            next_scores = frozenset(add(d, step) for d in scores for step in OPTIONS[i, j])
            if not attack(rows - 1, next_scores, special):
                break
        else:
            return True
    return False


if __name__ == "__main__":
    for n, TARGET in [(13, 10), (9, 8)]:
        for special in (None, 0, 1, 2, 3):
            attack.cache_clear()
            finish.cache_clear()
            rows = n if special is None else n - 1
            if not attack(rows, frozenset([START]), special):
                raise ValueError(f"Attack failed with special column {special}")
            print(n, "rows, strict win, maximum at least", TARGET, "special column", special)
