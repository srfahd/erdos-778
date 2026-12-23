"""Finite check of the endings after the b-1 captured negative rows."""

# Encode the first column by bits 0..4 and the other column by bits 5..9.
FIVE = (1 << 5) - 1
ROWS = (1 << 10) - 1
EXTRAS = (1 << 10) | (1 << 11)


def one(mask):
    assert mask
    return mask & -mask


def choices(mask):
    while mask:
        move = one(mask)
        yield move
        mask ^= move


def pending(red, blue, bob_next):
    # All-red rows, and rows with exactly one red and no blue.
    r, s = red & FIVE, red >> 5 & FIVE
    b = (blue | blue >> 5) & FIVE
    x = (r & s).bit_count()
    y = ((r ^ s) & ~b).bit_count()
    if bob_next and 2 * x + y == 3:
        assert y > 0
        y -= 1
    assert x + (y + 1) // 2 <= 1


def attack_q(first):
    # Row zero was opened in the other column when first is true.
    red = (1 << 5) if first else 0
    blue = 1
    board = ROWS | (EXTRAS if first else 1 << 10)
    total = 0
    for a in choices(board ^ red ^ blue):
        step = one(FIVE & ~(blue | red | a))
        for b in choices(board ^ red ^ blue ^ a ^ step):
            last = one(FIVE & ~(blue | red | a | step | b))
            final = blue | step | last
            pending(red | a | b, final, False)
            assert -2 + 5 - 2 * (final & FIVE).bit_count() <= -3
            total += 1
    return total


def attack_p():
    # Row zero has just split. The first column is p.
    free = ((ROWS | EXTRAS) ^ 1) ^ (1 << 5)
    totals = [0, 0]
    for a in choices(free):
        one_blue = one((free ^ a) & FIVE)
        for b in choices(free ^ a ^ one_blue):
            two = one_blue | one((free ^ a ^ b ^ one_blue) & FIVE)
            for c in choices(free ^ a ^ b ^ two):
                red = a | b | c
                left = free ^ red ^ two
                if red & EXTRAS:
                    assert (left & (FIVE | EXTRAS)).bit_count() >= 1
                    third = one(left & (FIVE | EXTRAS))
                    pending(red, two | third, False)
                    totals[0] += 1
                else:
                    assert left & EXTRAS == EXTRAS
                    pending(red, two, True)
                    totals[1] += 1
    assert -3 + 6 - 2 * 3 <= -3
    return totals


if __name__ == "__main__":
    print(attack_q(False), attack_q(True), *attack_p())
