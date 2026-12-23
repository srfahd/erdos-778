"""Enumerate the two paths and the one exceptional pair in threelines.md."""

from collections import Counter

links = set(range(8))
spokes = {8, 9}
moves = links | spokes
special = {1, 7}  # I1 and II3
count = Counter()


def legal(x, red):
    if x in spokes or 8 + x // 4 in red:
        return True
    copy = x // 4
    for y in red & links:
        if y // 4 != copy:
            continue
        if x ^ y != 3 and {x, y} != ({0, 1} if copy == 0 else {6, 7}):
            return False
    return True


def walk(red, blue, mode):
    assert not red & blue and blue <= links
    free = moves - red - blue
    if not free:
        assert len(red) == len(blue) == 5 and spokes <= red
        assert len({x % 4 for x in red & links}) == 3
        count["histories"] += 1
        return
    if len(blue) > len(red):
        assert len(blue) == len(red) + 1
        choices = {x for x in free if legal(x, red)}
        assert choices
        for x in choices:
            walk(red | {x}, blue, mode)
        return
    assert len(blue) == len(red)
    available = free & links
    untouched = {x for x in available if x ^ 4 in available}
    single = available - untouched
    if mode == "force":
        assert len(spokes & red) == 1 and len(available) == 1
        choices = available
    elif mode == "before" and len(red & links) == 3:
        assert not red & spokes and len(available) == 2
        assert len({x % 4 for x in red}) == 3
        bad = {x for x in available if not legal(x, red)}
        choices = {x for x in available if available - {x} <= bad}
        mode = "force"
        count["third link"] += 1
    elif mode == "before" and red & spokes:
        assert len(single) == 1
        choices = single
        mode = "after"
        count["early spoke"] += 1
    elif mode == "before" and red == special:
        assert blue in ({0, 5}, {0, 3})
        assert untouched == {2, 6}
        assert not legal(next(iter(single - {4})), red)
        choices = {4}
        count["exception"] += 1
    elif not red:
        choices = {0}
    else:
        mates = {x for x in available if x ^ 4 in red}
        choices = mates or (untouched & set(range(4)) if mode == "before" else untouched)
    assert choices and choices <= available
    for x in choices:
        walk(red, blue | {x}, mode)


if __name__ == "__main__":
    walk(set(), set(), "before")
    print(count)
