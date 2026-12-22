"""Verify the stored strategies and count covered three-round histories in T."""
from collections import defaultdict
from itertools import combinations, permutations, product
from pathlib import Path
import lzma
import os
import subprocess
import sys
import tempfile

if not __debug__:
    raise RuntimeError("Enable assertions")

vertices = range(10)
edges = {f"{i}{j}" for i, j in combinations(vertices, 2)}
initial = edges - {"01", "02", "12"}


def normal(e):
    assert len(e) == 2
    return "".join(sorted(e))


def board(sequence):
    free = initial.copy()
    scores = [2, 2] + [0] * 8
    for t, e in enumerate(sequence):
        free.remove(normal(e))
        for v in e:
            scores[int(v)] += 1 - 2 * (t % 2)
    return free, scores


def relabel(e, mapping):
    return normal("".join(str(mapping[int(v)]) for v in e))


def profile(position):
    # Sorting is a filter. Acceptance requires a complete bijection below.
    free, scores = position
    nb = [[] for _ in vertices]
    for e in edges - free:
        i, j = map(int, e)
        nb[i].append(j)
        nb[j].append(i)
    key = [(scores[i], len(nb[i])) for i in vertices]
    return tuple((key[i], tuple(sorted(key[j] for j in nb[i]))) for i in vertices)


def isomorphism(src, dst):
    sf, ss = src
    df, ds = dst
    p, q = profile(src), profile(dst)
    order = sorted(vertices, key=lambda i: p.count(p[i]))
    m = {}

    def visit(k):
        if k == 10:
            assert set(m.values()) == set(vertices)
            assert all(ss[i] == ds[m[i]] for i in vertices)
            assert {relabel(e, m) for e in sf} == df
            return "".join(str(m[i]) for i in vertices)
        i = order[k]
        for j in vertices:
            if j in m.values() or p[i] != q[j]:
                continue
            if all((normal(f"{i}{a}") in sf) == (normal(f"{j}{b}") in df)
                   for a, b in m.items()):
                m[i] = j
                result = visit(k + 1)
                if result:
                    return result
                del m[i]
        return None

    return visit(0)


class Book:
    def __init__(self):
        self.by_profile = defaultdict(list)

    def add(self, seq):
        assert len(seq) % 2 == 0
        pos = board(seq)
        bucket = self.by_profile[tuple(sorted(profile(pos)))]
        if not any(isomorphism(pos, old) for old, _ in bucket):
            bucket.append((pos, seq))

    def lookup(self, seq):
        pos = board(seq)
        for old, target in self.by_profile.get(tuple(sorted(profile(pos))), ()):
            mapping = isomorphism(pos, old)
            if mapping:
                return target, mapping
        return None

    def reply(self, seq):
        for edge in sorted(board(seq)[0]):
            proof = self.lookup(seq + (edge,))
            if proof:
                if "--paths" in sys.argv:
                    print(*seq, edge, "=>", *proof[0], proof[1])
                return edge
        return None


def group(seq, classes):
    free, score = board(seq)
    for blocks in product(*(permutations(c) for c in classes)):
        m = dict(zip(vertices, vertices))
        for c, target in zip(classes, blocks):
            m.update(zip(map(int, c), map(int, target)))
        assert set(m.values()) == set(vertices)
        assert [score[m[i]] for i in vertices] == score
        assert {relabel(e, m) for e in free} == free
        yield m


def sizes(seq, classes, representatives):
    symmetries = list(group(seq, classes))
    left = board(seq)[0]
    result = {}
    for edge in representatives:
        orbit = {relabel(edge, m) for m in symmetries}
        assert orbit <= left
        left -= orbit
        result[edge] = len(orbit)
    assert not left
    return result


def read_book(book, name, args, output):
    partial = args[-1].startswith("except=")
    prefix = tuple(map(normal, args[:-1] if partial else args))
    if not partial:
        book.add(prefix)
    for line in output.splitlines():
        if line.startswith("BOOK "):
            # Each proper descendant has no turn restriction left.
            book.add(prefix + tuple(line.split()[1:]))
        if line.startswith("Verified "):
            print(name, line, flush=True)


def stars(book, output):
    paths = []
    for line in output.splitlines():
        moves, rest = line.split(" 1 nodes ")
        paths.append(tuple(moves.split()))
    assert len(paths) == 19
    branch = ("03", "04", "14", "13", "05", "06")
    tails = [p for p in paths if len(p) == 8]
    assert len(tails) == 12 and all(p[:6] == branch for p in tails)
    sizes(branch, ["234", "789"], [p[-2] for p in tails])
    book.add(branch)
    for p in paths:
        book.add(p)


def certificates(directory, book):
    def run(*cmd, **opts):
        return subprocess.run(cmd, check=True, text=True, **opts)

    for name in ("replayT", "auditT", "twostars"):
        run(os.getenv("CXX", "c++"), "-O3", "-std=c++17", name + ".cpp",
            "-o", directory / name)
    for row in Path("triangle.txt").read_text().splitlines():
        name, depth, _, *args = row.split()
        path = directory / name
        path.write_bytes(lzma.decompress(Path("certificates/triangle", name + ".xz").read_bytes()))
        output = run(directory / "replayT", path, depth, *args,
                     env=dict(os.environ, BOOK_T="1"), stdout=subprocess.PIPE).stdout
        run(directory / "auditT", path, depth, *args)
        read_book(book, name, args, output)
        path.unlink()
    stars(book, run(directory / "twostars", stdout=subprocess.PIPE).stdout)


def count(book):
    roots = sizes((), ["01", "3456789"], ["03", "23", "34"])
    sizes(("23",), ["01", "456789"], ["03", "04", "24", "34", "45"])
    sizes(("34",), ["01", "34", "56789"], ["03", "05", "23", "25", "35", "56"])
    sizes(("03",), ["456789"], ["04", "13", "14", "23", "24", "34", "45"])
    assert book.lookup(("23", "45"))
    total = roots["23"] * 40 * 38
    rows = {
        ("03", "04"): (["56789"], "05/06 13/14 14/13 15/14 23/45 24/34 25/46 34/25 35/46 45/34 56/47"),
        ("34", "56"): (["01", "34", "56", "789"], "03/85 05/06 07/96 23/97 25/96 27/85 35/86 37/85 57/86 78/52"),
    }
    for start, (classes, choices) in rows.items():
        lines = [pair.split("/") for pair in choices.split()]
        weights = sizes(start, classes, [r for r, b in lines])
        subtotal = 0
        for r, b in lines:
            seq = start + (r, normal(b))
            missing = []
            if not book.lookup(seq):
                missing = [e for e in sorted(board(seq)[0]) if not book.reply(seq + (e,))]
            if start[0] == "03" and r[0] in "01":
                assert not any(e[0] in "01" for e in missing)
            print(*seq, "weight", weights[r], "covered", 38 - len(missing), "uncovered", *missing)
            subtotal += weights[r] * (38 - len(missing))
        print(start, subtotal, "of", 40 * 38)
        total += roots[start[0]] * subtotal
    print("Three-round histories with a certified continuation", total, "of", 42 * 40 * 38)


if __name__ == "__main__":
    os.chdir(Path(__file__).resolve().parent)
    book = Book()
    with tempfile.TemporaryDirectory() as work:
        certificates(Path(work), book)
    count(book)
