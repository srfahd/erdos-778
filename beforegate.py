"""Last fresh row with x closed, t=1 and both triangle links available."""
from functools import lru_cache
from itertools import combinations
from lightcore import bob_wins

# Exterior v,p,q. Rows x,y,z followed by four ordinary split rows.
d = (1, 1, -2, 1, 1, 0)
E = ((0, 1), (0, 2), (0, 4), (2, 4), (0, 5), (1, 5), (2, 5))


def move(s, e, delta):
    return tuple(value + delta * (v in e) for v, value in enumerate(s))


@lru_cache(None)
def outside(s, free, red):
    if not free:
        hi, lo = max(s[:3]), min(s[:3])
        return max(s[3:]) <= 1 and (hi <= 1 or hi + lo <= 0)
    for i, e in enumerate(free):
        nxt = outside(move(s, e, 1 if red else -1), free[:i] + free[i+1:], not red)
        if nxt != red:
            return nxt
    return red


def first_moves():
    count = 0
    for i, e in enumerate(E):
        if e == (2, 5):
            continue
        assert outside(move(d, e, 1), E[:i] + E[i+1:], False)
        count += 1
    print(count, outside.cache_info().currsize)


def last_round():
    count = visited = 0
    base = d + (0,) * 4
    links = E + tuple((0, i) for i in range(6, 10))
    deficit = tuple(-2 * (v == 3) for v in range(10))
    for red in combinations(range(3, 10), 2):
        for blue in combinations(range(3, 10), 2):
            if red == blue:
                continue
            alt = move(move(deficit, red, -2), blue, 2)[3:]
            if min(alt) + max(alt) > -2:
                continue
            s = tuple(a + b for a, b in zip(base, deficit))
            s = move(move(s, red, -1), blue, 1)
            assert bob_wins(s, links + (red, blue), True), (red, blue)
            visited += bob_wins.cache_info().currsize
            bob_wins.cache_clear()
            count += 1
    print(count, visited)


if __name__ == "__main__":
    assert __debug__
    first_moves()
    last_round()
