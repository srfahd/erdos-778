"""Verify the continuation after 01/02 13/14 03/23 15/45 46/16."""

from collections import Counter, defaultdict
from pathlib import Path

from q13 import start, edges, play, edge, check


def decode(token):
    return tuple(int(v, 17) for v in token)


def remove(state, moves):
    d, used = state
    pending = set()
    for token in moves:
        x, y, *after = decode(token)
        check(x in d and y in d and x != y)
        left = d.keys() - {x, y}
        new = {v: d[v] for v in left}
        total = d[x] + d[y]
        # Settle the split reserved at an earlier withdrawal. Its two
        # new endpoints need not be withdrawn in this step.
        hit = pending & {x, y}
        if hit:
            if len(hit) == 1:
                total += 1
                new[next(iter(pending - hit))] += 1
            pending.clear()
        # Split all common rows. Each endpoint with just one free edge
        # contributes at most one unless paired with another such edge.
        tail = {v for v in left if (edge(x, v) in used) != (edge(y, v) in used)}
        if not pending and after:
            check(len(after) == len(set(after)) == 2 and set(after) <= tail)
            pending = set(after)
            tail -= pending
        else:
            check(pending == set(after) and len(after) == len(pending))
        if edge(x, y) not in used and not tail:
            total += 2
        # With at least one unmatched crossing, split the free internal
        # edge, if present, with one of these crossings. Their combined
        # contribution to the removed sum is at most one.
        total += len(tail)
        for v in tail:
            new[v] += 1
        check(total <= 0)
        d = new
        used = {e for e in used if set(e) <= left}
    check(not pending)
    return d, used


def terminal(state, name):
    d, used = state
    n = len(d)
    check(name.startswith("=" + str(n)))
    kind = name[1 + len(str(n)) :]
    profile = sorted(d.values())
    if kind == "ordinary":
        check(n == 13 and not used and not any(d.values()))
    elif kind == "P":
        check(n in (9, 11) and not used and profile == [0] * (n - 1) + [2])
    elif kind in ("Q", "D"):
        check(n in (9, 11, 13) and len(used) == 1)
        only = next(iter(used))
        check(all(d[v] == 1 for v in only))
        rest = sorted(d[v] for v in d.keys() - set(only))
        if kind == "D":
            check(n == 9 and rest == [0] * 6 + [2])
        else:
            check(not any(rest))
    else:
        check(len(used) == 2)
        a, b = map(set, used)
        check(all(d[v] == 0 for v in d.keys() - a - b))
        if kind == "M":
            check(n == 9 and not a & b and all(d[v] == 1 for v in a | b))
            return
        check(len(a & b) == 1)
        x = next(iter(a & b))
        patterns = {
            (11, "QX"): (2, [-1, 1]),
            (11, "Z"): (0, [1, 1]),
            (9, "P1"): (2, [-1, 1]),
            (9, "W"): (2, [1, 1]),
        }
        check(patterns[n, kind] == (d[x], sorted(d[v] for v in a ^ b)))


def verify(path, opening):
    table = defaultdict(list)
    for line in Path(path).read_text().splitlines():
        prefix, *cuts, name = line.split()
        check(len(prefix) >= 4 and len(prefix) % 4 == 0)
        table[prefix[:-4]].append((prefix[-4:], cuts, name))
    state = start(17)
    for row in opening:
        r, b = row[:2], row[2:]
        state = play(state, decode(r), decode(b))
    counts = Counter()

    def node(prefix, state):
        d, used = state
        free = edges(d) - used
        fresh = d.keys() - {v for p in used for v in p} - {v for v in d if d[v]}
        check(len(fresh) >= 2)  # Every red move type survives padding the board.
        seen = set()
        for moves, cuts, name in table.pop(prefix):
            r, b = decode(moves[:2]), decode(moves[2:])
            check(r in free and b in free - {r})
            result = remove(play(state, r, b), cuts)
            if name == ">":
                node(prefix + moves, result)
            else:
                terminal(result, name)
            # Every permutation of the free zero-score vertices is an
            # automorphism. It transports the entire continuation.
            orbit = {p for p in free if set(p) - fresh == set(r) - fresh}
            check(not seen & orbit)
            seen.update(orbit)
            counts[name] += 1
            counts["edges"] += len(orbit)
        check(seen == free)

    node("", state)
    check(not table)
    return counts


if __name__ == "__main__":
    print(
        verify(
            Path(__file__).with_suffix(".txt"), ["0102", "1314", "0323", "1545", "4616"]
        )
    )
