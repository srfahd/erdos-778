"""Small exact checks for twoloops.md."""
from itertools import combinations

answers = {
    (-2, 0): ("CC", "AC"),
    (-2, 1): (None, "BB"),
    (-1, -1): ("CC", "AB"),
    (-1, 0): ("AC", "CC"),
    (-1, 1): ("BB", None),
    (0, 0): ("AA", None),
    (0, 1): ("BB", "BB"),
    (1, 1): ("AA", "AA"),
}


def update(w, e, sign):
    return tuple(x + sign * e.count(i) for i, x in zip("ABC", w))


def blue_wins(w, moves, blue):
    if not moves:
        return min(w) >= 0
    return (any if blue else all)(
        blue_wins(update(w, e, -1 if blue else 1), moves - {e}, not blue)
        for e in moves
    )


def cases():
    assert set(answers) == {
        (a, b) for a in range(-2, 2) for b in range(a, 2) if abs(a + b) <= 2
    }
    cells = passed = 0
    for (a, b), row in answers.items():
        w = (a, b, -a - b)
        for p, expected in enumerate(row):
            moves = {"AA", "BB"}
            for e in ("AB", "AC", "BC", "CC"):
                if {"AB": p, "AC": p+a, "BC": p+b, "CC": 1+p+a+b}[e] % 2:
                    moves.add(e)
            assert len(moves) in (3, 5)
            spoiling = {
                e for e in moves
                if not blue_wins(update(w, e, 1), moves - {e}, True)
            }
            if expected is None:
                assert not spoiling
                passed += 1
            else:
                assert expected in spoiling
            cells += 1
    print("cells", cells, "survivors", passed)


def sharpness():
    edges = {"".join(e) for e in combinations("012345", 2)}
    free = {"01", "23", "02"}
    red = {"04", "12", "15", "24", "34", "35"}
    assert red | free <= edges and not red & free
    assert len(edges - red - free) == len(red)
    for reply, vector in [
        ("02", (-1, 1, 1, 1, 1, -1)),
        ("23", (1, 1, 1, -1, 1, -1)),
    ]:
        final = (red | free) - {reply}
        assert vector == tuple(
            sum(1 if e in final else -1 for e in edges if v in e)
            for v in "012345"
        )
        assert min(vector) + max(vector) == 0
        assert all(vector[i] + vector[i+1] >= 0 for i in (0, 2, 4))
    print("verified two endings")


if __name__ == "__main__":
    cases()
    sharpness()
