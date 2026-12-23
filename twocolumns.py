"""Exercise the local strategy of twocolumns.md against every permitted Red choice."""

from collections import Counter

LINKS = set(range(8))
SPOKES = {8, 9}
ALL = LINKS | SPOKES
counts = Counter()


def legal(m, red, blue):
    # Square 0,1 / 2,3 in the first copy and 4,5 / 6,7 in the second.
    if m in SPOKES or 8 + m // 4 in red | blue:
        return True
    forbidden = {m ^ 1, m ^ 2} if m < 4 else {m ^ 2}
    return not (forbidden & red)


def visit(red, blue, mode):
    assert not red & blue
    free = ALL - red - blue
    if not free:
        assert SPOKES <= red
        assert len({i % 4 for i in red & LINKS}) == 3
        assert len(red) == len(blue) == 5
        counts["terminal histories"] += 1
        return
    if len(blue) > len(red):
        options = [x for x in free if legal(x, red, blue)]
        assert options
        for x in options:
            visit(red | {x}, blue, mode)
        return
    assert len(red) == len(blue)
    links = free & LINKS
    mates = {x for x in links if x ^ 4 in red}
    blanks = {x for x in links if x ^ 4 in links}
    spare = {x for x in links if x ^ 4 in blue}
    if mode == "before" and len(red & LINKS) == 3:
        # Even if the third Red took the outstanding mate, the last two
        # empty slots include a forbidden one.
        assert len(links) == 2 and not red & SPOKES
        choices = {x for x in links if not legal(next(iter(links - {x})), red, blue)}
        mode = "forced"
        counts["third link"] += 1
    elif mode == "forced":
        assert len(red & SPOKES) == 1 and len(links) == 1
        choices = links
    elif mode == "before" and red & SPOKES:
        assert len(spare) == 1
        choices = spare
        mode = "after"
        counts["early spoke"] += 1
    else:
        choices = mates or (
            {x for x in blanks if x >= 4} if mode == "before" else blanks
        )
    assert choices <= links and choices
    for x in choices:
        visit(red, blue | {x}, mode)


if __name__ == "__main__":
    visit(set(), set(), "before")
    print(counts)
