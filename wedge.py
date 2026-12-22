"""One extra edge inside a clique converts two pending moves to a wedge."""

from q13 import check, edges, play, start, withdraw


def test(m):
    # One edge with a red mark at 0. Check Bob's two prescribed replies.
    for red in edges(range(m)):
        u = next(i for i in red if i != 0)
        blue = (0, next(i for i in range(1, m) if i not in red)) if 0 in red else (0, u)
        d, used = play(start(m, 0), red, blue)
        check(len(used) == 2 and len(set(red) & set(blue)) == 1)
        check(all(d[v] <= sum(v in e for e in used) for v in d))

    # Q on m+2 with two adjacent initial red edges.
    base = play(start(m + 2), (0, 1))
    d, used = withdraw(play(base, (0, 2), (1, 2)), 1, 2)
    check(not used and len(d) == m and all(d[v] == 2 * (v == 0) for v in d))

    # For disjoint edges join 0,2. Check the physical edge partition.
    state = play(base, (2, 3), (0, 2))
    d, used = state
    left = d.keys() - {0, 2}
    pending = {1: (1, 2), 3: (0, 3)}
    splits = [(i, v) for i in (0, 2) for v in left - {1, 3}]
    check(set(splits) | set(pending.values()) == edges(d) - used - edges(left))
    for k in pending:
        t, _ = play(state, pending[k], pending[4 - k])
        check(t[0] + t[2] == 0 and all(t[v] == 2 * (v == k) for v in left))

    # If Alice enters the clique, leave one pending move at z. Split it
    # with a core edge f so the two unavailable core edges form a wedge.
    for e in edges(left):
        z = next(iter({1, 3} - set(e)), 3)
        w = e[0] if z not in e else next(iter(left - set(e)))
        f = tuple(sorted((z, w)))
        check(f in edges(left) - {e} and len(set(e) & set(f)) == 1)
        t = play(state, e, pending[4 - z])
        for a, b in ((pending[z], f), (f, pending[z])):
            scores, taken = play(t, a, b)
            check(scores[0] + scores[2] <= 0 and taken & edges(left) == {e, f})
            check(all(scores[v] <= int(v in e) + int(v in f) for v in left))
    print("W", m, "to P and Q, then Q", m + 2, "with", len(edges(left)), "core choices")


if __name__ == "__main__":
    for m in range(3, 26):
        test(m)
