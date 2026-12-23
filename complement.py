"""Branch over all first-player choices in the odd-class construction."""

from functools import lru_cache


def check(m):
    # Bits 2i and 2i+1 are the x and y entries of column i.
    e, f = 2 * m, 2 * m + 1
    full = (1 << (f + 1)) - 1
    xs = sum(1 << (2 * i) for i in range(m))
    ys = 2 * xs
    results = set()

    def choices(available):
        while available:
            j = available & -available
            yield j.bit_length() - 1
            available -= j

    @lru_cache(None)
    def play(free, red, pairs):
        if not free:
            x, y = (red & xs).bit_count(), (red & ys).bit_count()
            a, b = bool(red >> e & 1), bool(red >> f & 1)
            double = bool(red & (red >> 1) & xs)
            assert red.bit_count() == m + 1
            assert (a and b) or (a and not double) or (b and (double or max(x, y) == m))
            results.add(red)
            return 1
        paths = 0
        for i in choices(free):
            new = pairs
            if pairs:
                j = pairs[i]
            else:
                untouched = [r for r in range(m) if free >> (2 * r) & 1]
                assert free == sum(3 << (2 * r) for r in untouched) + (3 << e)
                mate = [r ^ 1 for r in range(f + 1)]
                if i >= e:
                    j = i ^ 1
                    if j == f:
                        for u, v in zip(untouched, untouched[1:] + untouched[:1]):
                            mate[2 * u] = 2 * v + 1
                            mate[2 * v + 1] = 2 * u
                    new = tuple(mate)
                else:
                    j = i ^ 1
                    mate[j], mate[f] = f, j
                    j = e
                    new = tuple(mate)
            assert j != i and free >> j & 1
            paths += play(free ^ (1 << i) ^ (1 << j), red | (1 << j), new)
        return paths

    paths = play(full, 0, ())
    complementary = [r for r in results if full ^ r in results]
    assert complementary
    for r in complementary:
        x, y = (r & xs).bit_count(), (r & ys).bit_count()
        assert {x, y} == {0, m}
    print(m, paths, len(results), len(complementary), play.cache_info().currsize)


if __name__ == "__main__":
    for m in (2, 4, 6, 8):
        check(m)
