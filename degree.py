"""Finite cross-checks for the three-extra-vertex construction in degree.md."""
from itertools import combinations, product


def edge(x, y):
    return min(x, y), max(x, y)


def opening(m):
    # Relabel to p,q,v,x,y. The strategy is unchanged by relabeling the core.
    board = set(combinations(range(m+3), 2))
    hits = [0, 0, 0]
    for e in sorted(board - {(0, 1), (2, 3)}):
        reds = {(0, 1), e}
        i, j = e
        if i >= 4:
            p, q, v, x, y = 0, next(z for z in range(4, m+3) if z not in e), i, j, 1
            blue = {(2, 3), edge(p, q)}
            case = 3
        else:
            p, q = (3, 2) if 3 in e else (2, 3)
            v, x = (1, 0) if 1 in e else (0, 1)
            y = j
            case = 1 if j < 4 else 2 if i < 2 else 3
            core = set(range(m+3)) - {p, q, v}
            blue = {(2, 3), edge(*sorted(core)[:2])}
        core = set(range(m+3)) - {p, q, v}
        other = [edge(v, p), edge(v, y), edge(p, y)][case-1]
        if (reds != {edge(v, x), other} or not reds.isdisjoint(blue)
                or edge(p, q) not in blue or len(blue) != 2 or x not in core
                or not any(set(b) <= core for b in blue)
                or (case != 1 and (y not in core or x == y))):
            raise ArithmeticError((m, e, reds, blue))
        hits[case-1] += 1
    return hits


def verify(m, case):
    # All assignments of opposite colors within pairs. The singleton is red.
    p, q, v, x, y = m, m+1, m+2, 0, 1
    external = {e for e in combinations(range(m+3), 2) if e[1] >= m}
    red = {edge(v, x), [edge(v, p), edge(v, y), edge(p, y)][case-1]}
    blue = {edge(p, q)}
    pairs = [(edge(p, z), edge(q, z)) for z in range(m) if case != 3 or z != y]
    if case != 1:
        pairs.append((edge(p, v), edge(q, v)))
    if case == 3:
        pairs.append((edge(q, y), edge(v, y)))
    unused = sorted(external - red - blue - {e for pair in pairs for e in pair})
    if any(v not in e for e in unused):
        raise ArithmeticError("Unaccounted edge")
    pairs.extend(zip(unused[::2], unused[1::2]))
    if len(unused) % 2:
        red.add(unused[-1])
    if len(red) + len(blue) + 2*len(pairs) != len(external):
        raise ArithmeticError("Overlap")
    for orientation in product(*pairs):
        degree = [0]*(m+3)
        for a, b in (*red, *orientation):
            degree[a] += 1
            degree[b] += 1
        if (max(degree[:m]) > 2 or degree[p]+degree[q] > m+2
                or degree[v] > 2+(m+1)//2):
            raise ArithmeticError((m, case, degree))
    return 2**len(pairs)


if __name__ == "__main__":
    for m in range(4, 13):
        total = sum(verify(m, case) for case in range(1, 4))
        print(f"m={m}, opening counts {opening(m)}, orientations {total}")
