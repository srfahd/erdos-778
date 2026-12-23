"""Center screening and the remaining triples for four centers and even rows."""
from functools import lru_cache
from itertools import product
from neutralfour import test


def screen():
    # Keep one positive and one negative row. Keep a neutral row iff needed.
    out = set()
    for u in (0, 1):
        for q in (0, 2, 4):
            free = (1 << q) - 1
            cases = kept = 0
            for c in product(range(-6, 5), repeat=4):
                if sum(c) != -2 or any((c[j]-u) % 2 != int(j < q) for j in range(4)):
                    continue
                if c[:q] != tuple(sorted(c[:q])) or c[q:] != tuple(sorted(c[q:])):
                    continue
                cases += 1
                rows = [(15, 0)] * u
                if not test(c, free, rows, True, 2):
                    continue
                rows.extend([(15, 2), (15, -2)])
                if not test(c, free, rows, True, 2):
                    continue
                kept += 1
                out.add(tuple(sorted(c)))
            print(u, q, cases, kept, flush=True)
    return sorted(out)


def triples(c, r):
    # Rows still needing a blue are masks on the three other centers.
    @lru_cache(None)
    def win(a, rows, free, red):
        if not rows and not free:
            return max(a) <= 4
        if rows and rows[0] == 0:
            return False
        if sum(mask in (1, 2, 4) for mask in rows) > int(not red):
            return False
        if max(a) > 4 + int(not red):
            return False
        step = 1 if red else -1
        for i, mask in enumerate(rows):
            if i and rows[i-1] == mask:
                continue
            for x in (2, 0, 1):
                if mask >> x & 1:
                    b = list(a)
                    b[x] += step
                    rest = mask ^ (1 << x)
                    new = list(rows)
                    f = free
                    if red:
                        new[i] = rest
                        new.sort()
                    else:
                        new.pop(i)
                        f ^= rest
                    if win(tuple(b), tuple(new), f, not red) != red:
                        return not red
        for x in range(3):
            if free >> x & 1:
                b = list(a)
                b[x] += step
                if win(tuple(b), rows, free ^ (1 << x), not red) != red:
                    return not red
        return red

    free = sum(1 << x for x in range(3) if (r+c[x]) % 2)
    result = win(c, (7,) * r, free, sum(c) == 3)
    win.cache_clear()
    return result


def main():
    for z, x, y, w in screen():
        c = z, x, y, w
        if z+x <= -9:
            print(c, 'pair')
            continue
        assert z in (-6, -5)
        for r in range(13):
            if not triples(c[1:], r):
                break
        else:
            r = 13
        print(c, r, flush=True)
        assert r >= 9


if __name__ == "__main__":
    main()
