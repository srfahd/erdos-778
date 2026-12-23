"""Light outcomes after Alice starts with one extra move."""

from collections import Counter
from oppose6 import check, prevent, expand, gen, shape, summarize


def linked_red(e):
    _, b, s, c, t, d = e
    for p in [e[0], *expand(e)]:
        yield [b, s, c, t, d, p]
        yield [b, s, c, p, d, t]
        yield [b, p, c, s, d, t]
        yield [b, p, c, t, d, s]


if __name__ == "__main__":
    choices = tested = together = 0
    outcomes = Counter()
    for e in gen([]):
        red, blue = summarize(e)
        if blue <= 1 and red > 2:
            continue
        if not check(e):
            continue
        choices += 1
        passed = False
        for f in linked_red(e):
            if blue <= 1 and summarize(f)[1] > 1:
                continue
            tested += 1
            if prevent(f):
                passed = True
                assert (red, blue) in ((0, 3), (1, 2), (2, 1))
                outcomes[red, shape(e)] += 1
        together += passed
    print(choices, tested, together, sum(outcomes.values()))
    for red in range(3):
        print(red, outcomes[red, "complete"], outcomes[red, "chord"])
