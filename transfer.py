"""Verify the marked-core handoff for every labeled opening of the degree game.

Use python3 transfer.py 14 for the P10 certificate or python3 transfer.py all
for orders four through fourteen. The 'openings' mode also checks the
conditional handoff at fifteen without assuming that P11 is won.
"""
import itertools
from collections import Counter
from pathlib import Path
import subprocess
import sys


def require(ok, msg):
    if not ok:
        raise ValueError(msg)


def edge(i, j):
    require(i != j, "loop")
    return (min(i, j), max(i, j))


def clique(vertices):
    return set(itertools.combinations(sorted(vertices), 2))


def verify(n, m, colored, pairs, ignored, removed, mark):
    # Rebuild and consume the full edge set. All reservations, even those
    # already played in an interleaved prefix, are checked symbolically.
    free = clique(range(n))
    parts = [set(p) for p in removed]
    core = set(range(n))
    for part in parts:
        require(len(part) == 2 and part <= core, "bad removed pair")
        core -= part
    require(len(core) == m and (mark is None or mark in core), "bad core")
    label = min(core) if mark is None else mark
    labels = [label] + sorted(core - {label})
    for e, value in colored:
        require(value in (-1, 1), "bad color")
        free.remove(e)
    require([v for _, v in colored] == [1, -1] * (len(colored) // 2),
            "wrong turn")
    for e, f in pairs:
        free.remove(e)
        free.remove(f)
    for e in ignored:
        free.remove(e)
    require(free == clique(core), "remaining graph is not a fresh clique")

    # Exact maximum of each required linear form over all pair orientations.
    # An ignored move can be red. A split pair contributes either w(e)-w(f)
    # or its negative, independently of other pairs.
    def upper(part):
        def w(e):
            return int(e[0] in part) + int(e[1] in part)
        return (sum(v * w(e) for e, v in colored)
                + sum(w(e) for e in ignored)
                + sum(abs(w(e) - w(f)) for e, f in pairs))

    for part in parts:
        require(upper(part) <= 0, "positive exterior sum")
    for i, z in enumerate(labels):
        require(upper({z}) <= (2 if i == 0 else 0), "bonus exceeded")
    # Canonical certificate state: Alice to move, bonus at label zero.
    pos = {z: i for i, z in enumerate(labels)}
    graph = tuple(sorted(edge(pos[i], pos[j]) for i, j in free))
    return m, True, (2,) + (0,) * (m - 1), graph


def openings(n, m):
    vertices = set(range(n))
    require(n - m in (0, 2, 4), "unsupported transfer")
    if n == m:
        yield "direct", verify(n, m, [], [], [], [], None)
        return
    for u, x in sorted(clique(vertices)):
        v = min(vertices - {u, x})
        s = edge(v, x)
        left = vertices - {u, v}
        first = [(edge(u, x), 1), (edge(u, v), -1)]
        rows = [(edge(u, y), edge(v, y)) for y in left - {x}]
        if n == m + 2:
            yield "single", verify(n, m, first, rows, [s], [(u, v)], x)
            continue

        # No reserved edge can affect the next decision. Explicitly
        # partition all legal moves into forced replies and exceptions.
        choices = clique(vertices) - {e for e, _ in first}
        for e, f in rows:
            choices.remove(e)
            choices.remove(f)
        require(choices == clique(left) | {s}, "missed second move")
        for red in sorted(choices):
            pairs = rows.copy()
            if red == s:
                kind, t, mark = "special", min(left - {x}), None
            elif x in red:
                kind, t = "incident", min(left - set(red))
                mark, = set(red) - {x}
                pairs.append((s, edge(t, mark)))
            else:
                t, mark = red
                kind = "disjoint"
                pairs.append((s, edge(x, mark)))
            blue = edge(x, t)
            placed = first + [(red, 1), (blue, -1)]
            for y in left - {x, t}:
                a, b = edge(x, y), edge(t, y)
                if red not in (a, b):
                    pairs.append((a, b))
            yield kind, verify(n, m, placed, pairs, [], [(u, v), (x, t)], mark)


def handoff(n, m):
    counts, roots = Counter(), set()
    for tag, root in openings(n, m):
        counts[tag] += 1
        roots.add(root)
    require(len(roots) == 1, "inconsistent residuals")
    size, red, bonus, graph = roots.pop()
    require(size == m and red and bonus == (2,) + (0,) * (m - 1)
            and graph == tuple(sorted(clique(range(m)))), "wrong replay root")
    print(f"K{n} -> P{size}: {dict(counts)}, {sum(counts.values())} handoffs",
          flush=True)
    return f"P{size}"


def main(mode):
    if mode not in ("openings", "14", "15", "all"):
        raise SystemExit("use openings, 14, 15 or all")
    roots = set()
    for m in (5, 7, 8, 9, 10, 11):
        for extra in (0, 2, 4):
            n = m + extra
            if mode in ("14", "15") and n != int(mode):
                continue
            if m == 11 and mode not in ("openings", "15"):
                continue
            roots.add(handoff(n, m))
    if mode == "15":
        require(roots == {"P11"}, "missing P11 root")
    if mode in ("openings", "15"):
        print("Transfer only. No outcome assumed for any marked game.")
        return

    # Every opening hands off to exactly one of these replay roots.
    here = Path(__file__).resolve().parent
    if mode == "all":
        require(roots - {"P10"} == {"P5", "P7", "P8", "P9"}, "degree roots")
        subprocess.run(["sh", "check_degree.sh"], cwd=here, check=True)
    require("P10" in roots, "missing joint root")
    subprocess.run(["sh", "check_joint.sh"], cwd=here, check=True)
    print("All requested transfers and certificates passed.")


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) == 2 else "")
