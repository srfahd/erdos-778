"""Possible internal light data on four centers."""
from itertools import combinations, permutations, product

V = range(4)
edges = tuple(combinations(V, 2))


def survivors(E, W, r):
    # The defect and the set of red internal edges.
    inc = [frozenset(e for e in E if v in e) for v in V]
    states = {(v, frozenset(R)) for v in V for R in combinations(E, r)
              if all(len(inc[u].intersection(R)) + (v == u) <= W[u] for u in V)}

    def allowed(v, R):
        for e in inc[v] - R:
            u = sum(e) - v
            if len(inc[u] & R) != W[u]:
                return False
            for f in inc[u] & R:
                if (sum(f) - u, (R - {f}) | {e}) not in states:
                    return False
        return True

    while True:
        smaller = {(v, R) for v, R in states if allowed(v, R)}
        if states == smaller:
            break
        states = smaller

    return (len({v for v, R in states}) == 4 and
            all(any(e in R for v, R in states) and
                any(v in e and e not in R for v, R in states) for e in E))


def main():
    answer = set()
    for count in range(1, 7):
        for E in combinations(edges, count):
            d = tuple(sum(v in e for e in E) for v in V)
            for W in product(*(range(1, x + 2) for x in d)):
                for r in range(1, count):
                    if sum(W) <= 1 + 2 * r:
                        continue
                    if not survivors(E, W, r):
                        continue
                    # Relabel to the least (edge list, capacities).
                    def relabel(p):
                        links = tuple(sorted(tuple(sorted((p[i], p[j]))) for i, j in E))
                        return links, tuple(W[p.index(i)] for i in V), r
                    answer.add(min(relabel(p) for p in permutations(V)))
    for E, W, r in sorted(answer):
        print(' '.join(str(i) + str(j) for i, j in E), W, r)


if __name__ == "__main__":
    main()
