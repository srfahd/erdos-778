"""An extra blue turn for the exceptional components at order 41."""
from itertools import combinations
from math import comb
from six import graphs, link


def exceptional():
    largest_link = cases = 0
    excluded = comb(39, 6) - comb(35, 6) - 4*comb(35, 5)
    for t, s in enumerate((0, 3, 4, 6, 8), 6):
        best = 0
        least = 2*t-12
        for d in range(1, t+7-least):
            q = t+6-d
            for h, z, components in graphs(q, q):
                if h < s + (2 if d == 1 else 0):
                    continue
                e = min(q-least, comb(h-s, 2))
                main = sum(comb(39-h, 6-j)*z[j] for j in range(7))
                for y in range(1, d+1):
                    links = link(39-t, e, y) + link(38-t, e, d-y)
                    total = main-excluded+links
                    if total < 3**15:
                        best = max(best, total)
                        continue
                    signature = [(m, shape[0]+1) for m, shape in components]
                    if signature != [(13, 6)] + [(1, 2)]*(q-13) or q < 13:
                        raise ArithmeticError(signature)
                    largest_link = max(largest_link, links)
                    cases += 1
        print(f"t = {t}, ordinary bound {best}")
    print(f"Exceptional rows {cases}, maximum link sum {largest_link}")
    return largest_link


def contribution(touching, mark):
    # First six vertices span 13 red edges. The other five carry
    # a two-edge matching and the outside endpoint of Alice's next edge.
    blue = {(0, 1), (0, 2) if touching else (2, 3)}
    red = (set(combinations(range(6), 2)) - blue) | {(6, 7), (8, 9)}
    weight = 0
    for j in range(7):
        for block in combinations(range(11), j):
            edges = set(combinations(block, 2))
            if edges.isdisjoint(blue):
                weight += comb(28, 6-j)*3**(len(edges & red) + (mark in block))
    return weight


if __name__ == "__main__":
    links = exceptional()
    after = max(contribution(t, m) for t in (True, False) for m in (6, 10))
    print("Nonanchors after Alice:", after)
    print("Final exceptional bound:", after + 3*links)
    if after + 3*links >= 3**15:
        raise ArithmeticError(after)

