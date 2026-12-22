"""Verify every labeled path of the new P12 strategy up to the solved roots."""

from collections import Counter

from openings16 import check, clique, edge, inner, outer, scores


def withdraw(W, free, D, i, j):
    check({i, j} <= W and edge(i, j) not in free and D[i] + D[j] == 0)
    rest = W - {i, j}
    for v in rest:
        check((edge(i, v) in free) == (edge(j, v) in free))
    return rest


def interruption(prefix, a, A, B, *, V, paths):
    k = len(A)
    before = sum(paths.values())
    (b,) = set(prefix[-1]) & A
    (c,) = set(prefix[-1]) & B
    untouched = V - A - B - {a}
    d = min(untouched) if k == 1 else next(iter(A - {b}))
    prefix = prefix + [edge(c, d)]

    def finish(history, answer, removed, name, *labels):
        full = history + [answer]
        D = scores(V, full, a)
        free = clique(V) - set(full)
        check(set(full) <= clique(V))
        W = withdraw(V, free, D, *removed)
        check(set(labels) <= W and len(set(labels)) == len(labels))
        order = list(labels) + sorted(W - set(labels))
        if name.startswith("H"):
            # First two labels are the +2 and -2 vertices, in that order.
            pairs = name[1:]
            values = [2, -2] + [0] * (len(W) - 2)
            for i in pairs:
                values[int(i)] += 1
        else:
            pairs, values = {
                "F": ("01 02 03", [3, -1, -1, 1]),
                "S": ("01 02 03", [1, 1, -1, 1]),
                "P": ("01 02 13", [2, 0, 1, -1]),
                "R": ("01 02 13", [2, 0, -1, 1]),
                "Z": ("01 02 12", [2, 0, 0]),
            }[name]
        check(
            clique(W) - free
            == {edge(order[int(i)], order[int(j)]) for i, j in pairs.split()}
        )
        check([D[v] for v in order] == values + [0] * (len(W) - len(values)))
        check(len(free & clique(W)) % 2 == 0)
        if name == "Z":
            mark, x, y = labels
            rest = withdraw(W, free, D, x, y)
            check(len(rest) == len(V) - 4 and clique(rest) <= free)
            check(all(D[i] == 2 * int(i == mark) for i in rest))
            name = f"P{len(rest)}"
        paths[name] += 1

    def offset(history, answer, removed, u, v):
        z = history[-1]
        name = "H" + (
            "01" if z == edge(u, v) else "02" if u in z else "12" if v in z else "23"
        )
        finish(history, answer, removed, name, u, v, *sorted(set(z) - {u, v}))

    for z in sorted(clique(V) - set(prefix)):
        history = prefix + [z]
        if k == 1:
            if c not in z:
                x, u = (a, b) if a not in z else (b, a)
                offset(history, edge(x, d), (x, c), u, d)
                continue
            (e,) = set(z) - {c}
            history += [edge(a, e)]
            for r in sorted(clique(V) - set(history)):
                moves = history + [r]
                if r == edge(a, d):
                    finish(moves, edge(b, d), (b, d), "Z", a, c, e)
                elif a in r:
                    (f,) = set(r) - {a}
                    finish(moves, edge(b, e), (b, e), "P", a, c, f, d)
                elif c in r:
                    (f,) = set(r) - {c}
                    finish(moves, edge(b, e), (a, e), "S", c, b, d, f)
                else:
                    offset(moves, edge(a, d), (a, c), b, d)
        else:
            check(k == 2)
            (e,) = B - {c}
            if a in z:
                (f,) = set(z) - {a}
                finish(history, edge(b, d), (b, c), "F", a, d, e, f)
            elif z == edge(c, e):
                finish(history, edge(b, d), (b, d), "Z", a, c, e)
            elif c in z:
                (f,) = set(z) - {c}
                finish(history, edge(b, d), (b, d), "R", a, c, e, f)
            else:
                offset(history, edge(c, e), (a, c), b, e)
    expected = {12: (534, 60), 13: (65 + 9 * 72, 72)}
    check(sum(paths.values()) - before == expected[len(V)][k - 1])


def reductions(size):
    from functools import partial

    paths = Counter()
    outer(size + 4)
    step = partial(interruption, V=frozenset(range(size)), paths=paths)
    initial = inner(step, size, size == 13)
    check(
        initial[1, "bc"] == size - 1 and initial[2, "bc"] == 4 * (size - 1) * (size - 3)
    )
    for (_, task), n in initial.items():
        if task != "bc":
            paths[task.split("-")[0]] += n
    return paths


if __name__ == "__main__":
    paths = reductions(12)
    check(
        paths
        == Counter(
            Q=649,
            S=2101,
            C=4257,
            P8=484,
            H01=506,
            H02=4048,
            H12=3960,
            H23=13860,
            F=2772,
            P=616,
            R=2772,
        )
    )
    print("P12 complete", sum(paths.values()), dict(sorted(paths.items())))
