"""Test the first four opening rounds against the reduced matching patterns."""

from itertools import combinations, permutations


def patterns():
    for length in (4, 5):
        red = [(0, 1), (2, 3), (4, 5), (6, 7)]
        if length == 5:
            red.append((8, 9))
        # x=4, y=8, v=6. Include up to two unused core vertices.
        core = [5, 7, 9, 10] if length == 4 else [5, 7, 9, 10, 11]
        for block in ([(0, 2), (1, 3)], [(0, 2), (0, 3)]):
            for opening in combinations(core, 2):
                blue = block + [(4, 8), opening]
                if length == 5:
                    blue.append((4, 9))
                yield tuple(map(frozenset, red)), tuple(map(frozenset, blue))
                block_red = [(12, 13), (14, 15)]
                for extra in ([(12, 14), (13, 15)], [(12, 14), (12, 15)]):
                    yield (
                        tuple(map(frozenset, red + block_red)),
                        tuple(map(frozenset, blue + extra)),
                    )


def compatible(red, blue):
    # The first two red edges and first blue must span five vertices.
    used = red[0] | blue[0] | red[1]
    if len(used) != 5:
        return False
    A, D = red[:2]
    if not blue[0] & A:
        A, D = D, A
    (x,) = blue[0] & A
    (y,) = A - blue[0]
    (z,) = blue[0] - A

    # Third red, allowing either endpoint if the blue was disjoint.
    second = blue[1] & used
    if not second:
        if len(red[2] & blue[1]) != 1 or red[2] & used:
            return False
    elif second == {y}:
        if red[2] & (used | blue[1]) != {z}:
            return False
    elif red[2] & (used | blue[1]):
        return False

    # Fourth red.
    used |= blue[1] | red[2] | blue[2]
    if second == {y} and blue[2] in ({x, next(iter(red[2] - {z}))}, {y, z}):
        if red[3] & used != blue[1] - {y}:
            return False
    elif all(e & A and e & D for e in blue[1:3]) and blue[1] & blue[2]:
        if red[3] & used != {z}:
            return False
    elif red[3] & used:
        return False

    return True


def check():
    count = {i: 0 for i in range(4, 8)}
    for R, B in patterns():
        for red in permutations(R, 4):
            late = set().union(*(set(R) - set(red)))
            early_blue = [e for e in B if not (e & late)]
            if len(early_blue) < 4:
                continue
            for blue in permutations(early_blue, 3):
                if compatible(red, blue):
                    raise AssertionError((red, blue))
                count[len(R)] += 1
    print(count)


if __name__ == "__main__":
    check()
