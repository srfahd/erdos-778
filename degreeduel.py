"""Small graph checks for the degree and dominating-edge criteria."""

from collections import Counter
from itertools import combinations


def check(n):
    edges = list(combinations(range(n), 2))
    ans = Counter()
    for bits in range(1 << len(edges)):
        red = [e for i, e in enumerate(edges) if bits >> i & 1]
        adj = [set() for _ in range(n)]
        for a, b in red:
            adj[a].add(b)
            adj[b].add(a)
        deg = list(map(len, adj))
        small = max(deg) <= 2
        no_paw = all(
            not adj[a] & adj[b] or max(deg[a], deg[b]) <= 2
            for a, b in red
        )
        no_dominating = all(len(adj[a] | adj[b]) < n for a, b in red)
        if small:
            assert no_paw and no_dominating
            ans["degree two"] += 1
        if not (no_paw and no_dominating):
            continue
        ans["criterion"] += 1
        assert 2 * len(red) < len(edges)
        for a, b in red:
            assert deg[a] + deg[b] < n
            assert 2 + 2 * (deg[a] + deg[b] - 2) - 2 * (n - 2) < 2
            for c, d in red:
                if {a, b} & {c, d}:
                    continue
                diag = c in adj[a] or d in adj[b]
                anti = d in adj[a] or c in adj[b]
                assert not (diag and anti)
                ans["ordered edge pairs"] += 1
    return ans


if __name__ == "__main__":
    print(check(6))
