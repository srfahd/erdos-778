"""Optional second checker for the local certificates, written with Python sets."""
from itertools import combinations
from pathlib import Path
from string import digits, ascii_uppercase, ascii_lowercase

ALPHABET = digits + ascii_uppercase + ascii_lowercase


def require(condition):
    if not condition:
        raise ValueError("Invalid strategy certificate")


def order(rows):
    # Lexicographic counts packed in base 1024. There are at most C(11,5)
    # rows, even before removing duplicates, so no digit carries.
    freq = {}
    for row in rows:
        weight = 1024 ** (10-len(row))
        for x in row:
            freq[x] = freq.get(x, 0) + weight
    return sorted(freq, key=lambda x: (-freq[x], x))


def compact(rows):
    labels = order(rows)
    if len(set(rows)) < len(rows):
        # Dropping duplicate targets may change the second ordering.
        rank = {v: i for i, v in enumerate(labels)}
        distinct = {frozenset(rank[x] for x in row) for row in rows}
        labels = [labels[j] for j in order(distinct)]
    rank = {v: i for i, v in enumerate(labels)}
    return frozenset(frozenset(rank[x] for x in row) for row in rows)


def test(n, m, limit, gap):
    edges = {uv: i for i, uv in enumerate(combinations(range(n), 2))}
    missing = {edges[2*t, 2*t+1] for t in range(m)}
    allrows = [frozenset(edges[e] for e in combinations(q, 2))
               for q in combinations(range(n), 5)]
    initial = [row for row in allrows if row.isdisjoint(missing)]
    path = Path(__file__).parent / "certificates" / f"k{n}.txt"
    data = iter("".join(path.read_text().split()))
    memo = {}
    replies = 0

    def solve(rows, depth):
        nonlocal replies
        require(depth > 0 and rows)
        if min(map(len, rows)) <= 2:
            return 1, 1
        rows = compact(rows)
        # Store a compact, lossless key. Each label is at most 54.
        state = depth, tuple(sorted(bytes(sorted(r)) for r in rows))
        if state in memo:
            return memo[state]
        take = {ALPHABET.index(next(data)) for _ in range(2)}
        require(len(take) == 2 and take <= set().union(*rows))
        updated = [row-take for row in rows]
        updated = [r for r in updated if len(r) <= 2*(depth-1)]
        require(updated)
        children = []
        # Visit every edge, including replies leaving immediate wins.
        for red in sorted(set().union(*updated)):
            replies += 1
            keep = [r for r in updated if red not in r]
            children.append(solve(keep, depth-1))
        if min(map(len, updated)) <= 2:
            outside = solve(updated, depth-1)
        else:
            outside = min(children, key=lambda x: x[1])
        length = 1 + max(x[0] for x in children+[outside])
        cost = max([x[1] for x in children]+[outside[1]+1])
        require(cost <= length <= depth)
        memo[state] = length, cost
        return memo[state]

    length, cost = solve(initial, limit)
    require(cost <= gap and next(data, None) is None)
    print(f"Order {n}: L <= {length}, L-i <= {cost}, "
          f"{len(memo)} decisions, {replies} local replies", flush=True)


if __name__ == "__main__":
    test(9, 1, 9, 5)
    test(10, 3, 8, 5)
    test(11, 5, 8, 6)
