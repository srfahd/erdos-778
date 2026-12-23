"""Independent audit of the transfers in close78, sym78 and last59."""

from collections import defaultdict
from functools import lru_cache
from itertools import combinations, permutations, product
from pathlib import Path
import re

V = "0123456789A"
edges = {i + j for i, j in combinations(V, 2)}
start = (
    (2, 2, 2, -1, -1, -1, -1, 0, 0, 0, 0),
    frozenset(edges - set("01 02 03 04 05 06 12".split())),
)


def move(b, e, color):
    x, f = b
    assert e in f
    y = list(x)
    for i in e:
        y[V.index(i)] += color
    return tuple(y), f - {e}


@lru_cache(None)
def board(h):
    if not h:
        return start
    return move(board(h[:-2]), h[-2:], 1 if len(h) % 4 else -1)


def profile(b):
    x, f = b
    adj = [[] for _ in V]
    for e in f:
        i, j = (V.index(v) for v in e)
        adj[i].append(j)
        adj[j].append(i)
    return tuple(
        (x[i], tuple(sorted((x[j], len(adj[j])) for j in a))) for i, a in enumerate(adj)
    )


def key(b):
    return tuple(sorted(profile(b)))


def equivalent(a, b):
    if a == b:
        return True
    p, q = profile(a), profile(b)
    labels = sorted(set(p))
    left = [[v for v, c in zip(V, p) if c == t] for t in labels]
    right = [[v for v, c in zip(V, q) if c == t] for t in labels]
    for seq in product(*(permutations(group) for group in right)):
        m = {i: j for g, h in zip(left, seq) for i, j in zip(g, h)}
        if all("".join(sorted((m[i], m[j]))) in b[1] for i, j in a[1]):
            return True
    return False


def find(x, pool):
    return any(equivalent(x, y) for y in pool.get(key(x), []))


def split(code):
    h = ""
    for i in "012":
        r = code % 3
        code //= 3
        h += ("", i + "9" + i + "A", i + "A" + i + "9")[r]
    return h


def project(b):
    x, f = b
    singles = tuple(i for i in V[:9] if (i + "9" in f) != (i + "A" in f))
    assert "9A" not in f and x[9] + x[10] + len(singles) <= 0
    return x[:9], frozenset(e for e in f if e[1] < "9"), singles


def stages(name):
    text = Path(name + ".cpp").read_text().split("int main(")[0]
    # clang-format can split any long C++ string into adjacent literals.
    text = re.sub(r'"\s+"', "", text)
    base = re.search(r'const string base\d+ = "([0-9A]+)"', text)[1]
    rows = re.findall(r'\{"([0-9A]*)",\s*"([0-9A ]+)",\s*"([0-9A ]*)"\}', text)
    return base, rows


positions, terminals = defaultdict(list), defaultdict(list)
checks = []
ordinary = 0


def insert(h, pool):
    b = board(h)
    pool[key(b)].append(b)


for name, limits in [
    ("sym78", [9, 27, 27, 27] + [1] * 5),
    ("close78", [9] * 15),
    ("last59", [1] * 5),
]:
    base, rows = stages(name)
    assert len(rows) == len(limits)
    for (path, exits, others), bound in zip(rows, limits):
        h = base + path
        for code in range(bound):
            g = h + split(code)
            insert(g, positions)
            todo = set(board(g)[1])
            for w in exits.split():
                if w[:2] in todo:
                    todo.remove(w[:2])
                    if code:
                        assert w[4:] == "9A"
                        assert project(board(g + w[:4])) == project(board(h + w[:4]))
                    ordinary += 1
            assert todo == set(others.split()) & set(board(g)[1])
            for e in todo:
                checks.append(g + e)
    if name == "sym78":
        for j in range(3):
            for i in range(limits[j]):
                if j or i not in (5, 7):
                    insert(base + rows[j][0] + split(i) + "37", terminals)
        for i in range(27):
            insert(base + "070817182737" + split(i) + "47", terminals)
        insert(base + "090A1A19372707081718475767", terminals)
    if name == "close78":
        for i in range(9):
            for p, r in (
                ("6727070817183747", "57"),
                ("6727080718176848", "58"),
                ("67270807181728485868", "26"),
            ):
                insert(base + p + split(i) + r, terminals)
    if name == "last59":
        for r in ["35", "56", "57", "59", "4559355657", "4559575635", "4559563557"]:
            insert(base + r, terminals)

direct = 0
for h in checks:
    x = board(h)
    if find(x, terminals):
        direct += 1
    else:
        assert any(find(move(x, e, -1), positions) for e in sorted(x[1])), h
print("stage records", sum(map(len, positions.values())))
print("ordinary", ordinary, "terminals", direct, "transfers", len(checks) - direct)
