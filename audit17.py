"""Independent table audit for the K17 proof. No repository imports or execution."""

import re
from collections import Counter, defaultdict
from itertools import combinations, permutations
from pathlib import Path
import sys

ROOT = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).parent
LABELS = "0123456789ABCDEFG"
if not __debug__:
    raise SystemExit("Run with assertions enabled")


def edge(e):
    assert len(e) == len(set(e)) == 2, e
    return "".join(sorted(e))


def clique(vertices):
    return frozenset(map("".join, combinations(sorted(vertices), 2)))


class Board:
    """Scores are upper bounds. The state stores the available moves."""

    def __init__(self, scores, free=None):
        self.d = scores
        self.free = clique(scores) if free is None else frozenset(free)
        self.missing = clique(scores) - self.free
        assert self.missing | self.free == clique(scores)

    def moved(self, *moves):
        scores, free = self.d.copy(), set(self.free)
        for i, x in enumerate(moves):
            e = edge(x)
            free.remove(e)
            for v in e:
                scores[v] += (-1) ** i
        return Board(scores, free)

    def coordinates(self):
        return {v for v in self.d if self.d[v]} | set("".join(self.missing))

    def signature(self):
        # Only used for small terminal profiles up to four active labels.
        active = self.coordinates()
        if len(active) > 4:
            return None

        def rep(order):
            return (
                tuple(self.d[x] for x in order),
                tuple(edge(e) in self.free for e in combinations(order, 2)),
            )

        return len(self.d), min(map(rep, permutations(active)))

    def back(self, p):
        inv = {b: a for a, b in p.items()}
        return Board(
            {inv[x]: d for x, d in self.d.items()},
            [edge(inv[a] + inv[b]) for a, b in self.free],
        )


def start(n, d=(), missing=""):
    scores = dict.fromkeys(LABELS[:n], 0)
    scores.update(zip(LABELS, d))
    return Board(scores, clique(scores) - {edge(x) for x in missing.split()})


GOALS = {
    "9W": start(9, [2, 1, 1], "01 02"),
    "9M": start(9, [1, 1, 1, 1], "01 23"),
    "9D": start(9, [1, 1, 2], "01"),
    "9J": start(9, [1, 0, 2, 1], "01 12 23"),
    "9T": start(9, [2, 2, 0], "01 02 12"),
    "9P1": start(9, [2, 1, -1], "01 02"),
    "11QX": start(11, [2, 1, -1], "01 02"),
    "11Z": start(11, [0, 1, 1], "01 02"),
    "13ordinary": start(13),
    "15I": start(15, [1, -1], "01"),
    "15D": start(15, [2, -1, -1], "12"),
}
for n in (9, 11, 13):
    GOALS[f"{n}Q"] = start(n, [1, 1], "01")
for n in (9, 11):
    GOALS[f"{n}P"] = start(n, [2])
names = {s.signature(): key for key, s in GOALS.items()}
assert None not in names and len(names) == len(GOALS)


def bound(s, groups, lists, pending=(), reserved=()):
    """One exact partition of the remaining moves into lists and survivors."""
    retired = "".join(groups)
    assert len(retired) == len(set(retired)) and set(retired) <= s.d.keys()
    left = s.d.keys() - set(retired)
    live = (s.free & clique(left)) - set(reserved)
    e = "".join(lists) + "".join(pending)
    assert len(e) == 2 * len(s.free - live)
    assert {edge(e[i : i + 2]) for i in range(0, len(e), 2)} == s.free - live

    # Lists are length two (a concession) or four (a red-blue split).
    # At any given coordinate take its worst orientation independently.
    def upper(C):
        cost = sum(s.d[x] for x in C)
        for row in lists:
            assert len(row) in (2, 4)
            cost += abs(sum(x in C for x in row[:2]) - sum(x in C for x in row[2:]))
        return cost

    if pending:
        # The two deferred edges each cost one in the SAME retired group.
        # N13 guarantees opposite colors on them, therefore omit both costs.
        assert len(pending) == 2
        assert any(all(len(set(p) & set(g)) == 1 for p in pending) for g in groups)
        tips = set("".join(pending)) & left
        assert len(tips) == 2
    if any(upper(g) > 0 for g in groups):
        return None
    t = Board({x: upper(x) for x in left}, live)
    if pending:
        if (
            len(left) != 13
            or t.missing
            or t.coordinates() != tips
            or sorted(t.d[x] for x in tips) != [-1, 1]
        ):
            return None
    return t


def plans(s, cuts, encoded):
    """Build concrete lists without testing scores at intermediate removals."""
    groups = [edge(c[:2]) for c in cuts]
    remaining = set(s.d)
    rows = []
    for c, g in zip(cuts, groups):
        assert set(g) <= remaining and len(c) in ((2, 4) if encoded else (2,))
        remaining -= set(g)
        common, lone = [], {}
        for v in sorted(remaining):
            links = [edge(x + v) for x in g if edge(x + v) in s.free]
            if len(links) == 2:
                common.append("".join(links))
            elif links:
                lone[v] = links[0]
        rows.append((g, common, lone, c[2:]))

    def generate(j, lists, held):
        if j == len(rows):
            yield lists, tuple(held.values())
            return
        g, common, lone, code = rows[j]
        lists = lists + common
        if set(held).intersection(g):
            lists = lists + ["".join(held.values())]
            held = {}
        if held:
            if encoded:
                assert len(code) == 2 and set(code) == held.keys()
            options = [""]
        elif encoded:
            assert not code or (len(set(code)) == 2 and set(code) <= lone.keys())
            options = [code]
        else:
            options = [""] + list(combinations(lone, 2))
        for option in options:
            singles = [e for x, e in lone.items() if x not in option]
            if g in s.free:
                singles = [g + (singles.pop() if singles else "")] + singles
            take = {v: lone[v] for v in option}
            yield from generate(j + 1, lists + singles, held or take)

    for lists, pending in generate(0, [], {}):
        if encoded:
            assert not pending
        t = bound(s, groups, lists, pending)
        if t:
            yield t, "N13" if pending else names.get(t.signature())


def final(s):
    # Reconstruct the endgame without the 41 equal splits from final17.py.
    # A denotes the fresh vertex t. The two exceptional lists use 7A and 34.
    groups = ["02", "19", "34", "56"]
    classes = {x: g for g in groups for x in g}
    outside = s.free - clique(s.d.keys() - classes.keys())
    lists = ["277A", "3435"]
    pool = defaultdict(list)
    for e in sorted(outside - {"27", "34", "35"}):
        pool[tuple(sorted(classes.get(v, v) for v in e))].append(e)
    for edges in pool.values():
        assert len(edges) % 2 == 0
        lists += [a + b for a, b in zip(edges[::2], edges[1::2])]
    assert len(lists) == 43
    t = bound(s, groups, lists, reserved=["7A"])
    assert t and t.missing == {"78", "7A"} and len(t.d) == 9
    assert all(t.d[v] <= sum(v in e for e in t.missing) for v in t.d)
    return "9W"


def tables():
    # Read only multiline table literals. Apply the two definitive
    # replacements and the formerly conditional continuations explicitly.
    def strings(name):
        text = (ROOT / (name + ".py")).read_text()
        return [
            s.strip().upper()
            for s in re.findall(r'"""\s*\n([0-9][0-9].*?)"""', text, re.S)
        ]

    third, early, fourth = strings("close17")
    fifth, b26, b16, _ = strings("after15")
    seventh, b35, b36, b07 = strings("after16")
    raw = {
        "first": "01 02",
        "second": "03 13 13\n12 13 02\n23 12 01\n34 12 01 25\n13 14",
        "third": third,
        "early": early,
        "fourth": fourth.replace("15 ?", "15 45"),
        "fifth": fifth.replace("46 12\n", "46 16\n"),
        "26": b26,
        "16": b16.replace("06 ?", "06 56"),
        "seventh": seventh,
        "35": b35,
        "36": b36,
        "07": b07.replace("78 68", "78 19"),
    }
    links = {
        ("first", "01"): "second",
        ("second", "13"): "third",
        ("third", "03"): "fourth",
        ("third", "15"): "early",
        ("fourth", "15"): "fifth",
        ("fifth", "26"): "26",
        ("fifth", "16"): "16",
        ("fifth", "46"): "46:",
        ("16", "06"): "seventh",
        ("seventh", "35"): "35",
        ("seventh", "36"): "36",
        ("seventh", "07"): "07",
        ("07", "78"): "W-end",
    }
    # Auxiliary choices are transcribed directly from the proofs.
    raw.update(
        {
            "13ordinary": "01 02 02",
            "9P": "01 02\n12 03",
            "11Q": "02 34 34\n23 45 45",
            "11Z": "03 12 12\n34 12 12\n12 34 34\n13 45 45",
            "13Q": "02 12 12\n23 02",
            "13Qnext": "03 12 02\n13 03 03\n14 03 23\n04 03 23\n45 13 02 13",
            "15I": "02 03 13\n12 02 12\n23 04 01",
            "15D": "13 04 04 12\n34 05 05 12\n01 02 02\n03 01 01",
            "shift": "01 02 12\n02 01 01\n12 01 01\n23 01 01",
        }
    )
    links.update({("13Q", "23"): "13Qnext", ("9P", "01"): "9P1", ("9P", "12"): "9M-"})
    by = defaultdict(list)
    for node, lines in raw.items():
        for line in lines.splitlines():
            r, b, *cuts = line.split()
            if node == "third" and r == "15":
                cuts = ["35"]
            by[node].append((r, b, cuts, links.get((node, r)), None))
    for line in (ROOT / "reply46.txt").read_text().splitlines():
        path, *cuts, dest = line.split()
        assert len(path) >= 4 and len(path) % 4 == 0
        child = "46:" + path if dest == ">" else None
        assert child or dest[0] == "="
        by["46:" + path[:-4]].append((path[-4:-2], path[-2:], cuts, child, dest[1:]))
    return by


TABLE = tables()
# Permutations of currently occupied labels in addition to fresh renaming.
SWAPS = {
    "fourth": ("03",),
    "fifth": ("03",),
    "26": ("03",),
    "16": ("03",),
    "11Q": ("01",),
    "13Q": ("01",),
    "11Z": ("12",),
    "15D": ("12",),
    "13Qnext": ("02", "13"),
}


def transport(s, node, source, target):
    """Map the displayed red edge to the actual legal edge by a full bijection."""
    A = s.coordinates()
    assert source in s.free
    for flip in range(1 + (node in SWAPS)):
        fixed = {v: v for v in A}
        if flip:
            for a, b in SWAPS[node]:
                fixed[a], fixed[b] = b, a
        for orient in (target, target[::-1]):
            want = dict(zip(source, orient))
            if any(want[x] != fixed[x] for x in want.keys() & A):
                continue
            if any(want[x] in A for x in want.keys() - A):
                continue
            p = {**fixed, **want}
            p.update(
                zip(sorted(s.d.keys() - p.keys()), sorted(s.d.keys() - set(p.values())))
            )
            assert p.keys() == set(p.values()) == s.d.keys()
            assert all(s.d[p[v]] == s.d[v] for v in s.d)
            assert {edge(p[a] + p[b]) for a, b in s.free} == s.free
            assert edge("".join(p[v] for v in source)) == target
            return p


def lower(s, goal):
    # The blue spoke lowered one leaf from +1 to -1. Raise it for comparison.
    assert len(s.d) == 9 and len(s.missing) == 2
    assert all(s.d[v] <= sum(v in e for e in s.missing) for v in s.d)
    assert (len(set("".join(s.missing))) == 3) == (goal == "9W")


seen = set()
summary = {}
weights = Counter()


def visit(node, s, factor=1):
    assert node in TABLE and node not in seen, node
    seen.add(node)
    encoded = node.startswith("46:")
    counts = Counter()
    children = {}
    use = Counter()
    for r in sorted(s.free):
        # Red choices drive the loop. Never derive them by expanding a table.
        matches = [
            (i, p)
            for i, (red, *_) in enumerate(TABLE[node])
            if (p := transport(s, node, red, r)) is not None
        ]
        assert len(matches) == 1, (node, r, matches)
        i, p = matches[0]
        use[i] += 1
        red, blue, cuts, child, goal = TABLE[node][i]
        ren = lambda word: "".join(p[v] for v in word)
        played = s.moved(r, ren(blue))
        if child == "W-end":
            assert not cuts
            key = final(played.back(p))
        elif child in ("9P1", "9M-"):
            assert not cuts
            key = "9W" if child == "9P1" else "9M"
            lower(played, key)
        else:
            mapped = list(map(ren, cuts))
            candidate = None
            for t, kind in plans(played, mapped, encoded):
                if child and kind != "N13":
                    # Relabel to the next table's coordinates.
                    u = t.back(p)
                    if child in children:
                        prev = children[child]
                        assert prev.d == u.d and prev.free == u.free
                    children[child] = u
                    candidate = child
                    break
                if not child and kind and (not goal or goal == kind):
                    candidate = kind
                    break
            assert candidate, (node, r, red, blue, cuts, goal)
            key = candidate
        counts[key] += 1
        if key not in children and factor:
            weights[key] += factor
    assert set(use) == set(range(len(TABLE[node]))), node
    summary[node] = (len(s.free), len(use), counts)
    for child, t in children.items():
        visit(child, t, factor * counts[child])


def pending_game():
    # Pending exterior moves incident only at 0 (+1) and 1 (-1).
    # Opposite colors keep the retired sum unchanged. Include attacks
    # on either individual pending move as well as all clique moves.
    s = start(13, [1, -1])
    counts = Counter()

    def assign(t, red, blue):
        assert {red, blue} == set("01")
        d = t.d.copy()
        d[red] += 1
        d[blue] -= 1
        return Board(d, t.free)

    for r in sorted(s.free | {"0", "1"}):
        if r == "0":
            shifted = assign(s, "0", "1")
            assert shifted.d == start(13, [2, -2]).d
            visit("shift", shifted, 0)
            k = "shift"
        elif r == "1":
            k = names[assign(s, "1", "0").signature()]
            assert k == "13ordinary"
        elif r == "01":
            # Blue answers with pending move 0, conceding pending move 1.
            k = names[assign(s.moved(r), "1", "0").signature()]
            assert k == "13Q"
        else:
            # One blue reply works regardless of which pending move
            # eventually becomes red. Withdraw 01 in both orientations.
            played = s.moved(r, "01")
            k = "11P" if set(r) & set("01") else "11Q"
            for a, b in ("01", "10"):
                assert any(
                    key == k for _, key in plans(assign(played, a, b), ["01"], False)
                )
        counts[k] += 1
    summary["N13"] = (len(s.free) + 2, 0, counts)


def bases():
    # P11 with a split spoke round and then the first AB interruption.
    qx = GOALS["11P"].moved("01", "02")
    assert names[qx.signature()] == "11QX"
    assert any(key == "9T" for _, key in plans(qx.moved("12", "34"), ["34"], False))
    lower(GOALS["9P1"], "9W")
    # Concede an edge to reach a two-red preload.
    assert names[GOALS["9Q"].moved("23").signature()] == "9M"
    return {"11P", "11QX", "9T", "9P1", "9Q", "9W", "9M", "9D", "9J"}


def star():
    # Only the root declarations of the P11 reader, read as data.
    raw = (
        (ROOT / "replay15.cpp")
        .read_text()
        .split("const Line lines[] = {")[1]
        .split("};")[0]
    )
    pattern = r'\{([0-4]),"([a-k]{2})","([a-k]{2})","([a-k]{2})"\}'
    rows = re.findall(pattern, raw)
    assert len(rows) == 23 and not re.sub(pattern, "", raw).replace(",", "").strip()
    used = Counter()
    spoke = Counter()
    leaf = Counter()
    tri = 0
    s = GOALS["11P"]
    for k in range(5):
        A = LABELS[1 : 2 * k + 1 : 2]
        B = LABELS[2 : 2 * k + 1 : 2]
        C = LABELS[2 * k + 1 : 11]
        assert s.missing == {"0" + x for x in A + B}
        assert s.d == {v: 2 * (v == "0") + (v in A) - (v in B) for v in s.d}

        # A map fills all three leaf classes, preserving the center.
        def extend(want):
            p = {"0": "0", **want}
            for group in (A, B, C):
                left = set(group) - p.keys()
                right = set(group) - set(p.values())
                p.update(zip(sorted(left), sorted(right)))
            assert p.keys() == set(p.values()) == s.d.keys()
            assert s.back(p).d == s.d and s.back(p).free == s.free
            return p

        for r in sorted(s.free):
            if "0" in r:
                other = next(x for x in C if x not in r)
                p = extend({C[0]: r[1], C[1]: other})
                t = s.moved(r, "0" + other).back(p)
                u = s.moved("0" + C[0], "0" + C[1])
                assert t.d == u.d and t.free == u.free
                spoke[k] += 1
                continue
            candidates = {}
            for i, (rounds, a, b, c) in enumerate(rows):
                if int(rounds) != k:
                    continue

                def digits(word):
                    return "".join(LABELS[ord(x) - ord("a")] for x in word)

                for target in (r, r[::-1]):
                    want = dict(zip(digits(a), target))
                    if len(want) != 2 or not all(
                        any(x in g and y in g for g in (A, B, C))
                        for x, y in want.items()
                    ):
                        continue
                    p = extend(want)
                    blue, cut = (edge("".join(p[x] for x in digits(w))) for w in (b, c))
                    candidates[i] = (blue, cut)
                    break
            assert len(candidates) == 1
            i, (blue, cut) = candidates.popitem()
            used[i] += 1
            leaf[k] += 1
            t = s.moved(r, blue)
            lists = [cut] if cut in t.free else []
            for v in sorted(t.d.keys() - set(cut)):
                links = [edge(x + v) for x in cut if edge(x + v) in t.free]
                assert len(links) != 1
                if links:
                    lists.append("".join(links))
            u = bound(t, [cut], lists)
            assert u and len(u.d) == 9
            if k == 1 and r == "12":
                assert names[u.signature()] == "9T"
                tri += 1
        s = s.moved("0" + C[0], "0" + C[1])
    assert tri == 1 and len(used) == 23
    assert list(leaf.values()) == [45] * 5 and list(spoke.values()) == [10, 8, 6, 4, 2]
    assert s.d["0"] == 2 and s.free == clique(LABELS[1:11])
    assert sorted(s.d[v] for v in LABELS[1:11]) == [-1] * 5 + [1] * 5
    print(
        "P11 spokes, interruptions, rows",
        sum(spoke.values()),
        sum(leaf.values()),
        len(used),
    )


def main():
    star()
    visit("first", start(17))
    trunk = set(seen)
    for n in sorted(GOALS.keys() & TABLE.keys()):
        visit(n, GOALS[n], 0)
    pending_game()
    assert seen == TABLE.keys()
    proved = bases()
    todo = set(summary)
    while todo:
        ready = {k for k in todo if summary[k][2].keys() <= proved}
        assert ready, todo
        todo -= ready
        proved |= ready
    for node, (n, rows, counts) in summary.items():
        assert sum(counts.values()) == n
        print(node, n, rows, " ".join(f"{x}={counts[x]}" for x in sorted(counts)))
    branch = {n for n in trunk if n.startswith("46:")}

    def totals(nodes):
        return (
            len(nodes),
            sum(summary[n][0] for n in nodes),
            sum(summary[n][1] for n in nodes),
        )

    assert totals(branch) == (15, 1391, 241)
    print("nodes, legal reds, rows")
    print("46/16", *totals(branch))
    print("whole opening", *totals(trunk))
    print("auxiliaries", *totals(summary.keys() - trunk))
    print(
        "labeled opening histories, counting only active red moves",
        sum(weights.values()),
    )
    print("OK")


if __name__ == "__main__":
    main()
