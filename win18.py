"""Verify the composition of the order-eighteen strategy before its subgames."""

from collections import Counter
from pathlib import Path
import after15
import after16
import close17
import q13
from q13 import start, edges, play
from reply46 import decode, remove, terminal

# The first three readers use order 17 and verify spare fresh labels.
# The additional vertex stays untouched, with all crossings split at
# each withdrawal. The two exceptional red orbits at 07 use paths18.
q13.opening()
close17.cases(win=True)
after15.cases(win=True)
after16.cases(win=True)

original = Path(__file__).with_name("reply46two.txt").read_text().splitlines()
replacements = {
    "27": "17",
    "175718": "2B",
    "175728": "12",
    "175748": "68",
    "175758": "78",
}


def node(pos, history=""):
    d, holes = pos
    fresh = {i for i in d if d[i] == 0 and all(i not in f for f in holes)}
    assert len(fresh) >= 2
    remaining = edges(d) - holes
    count = Counter()
    for line in original:
        seq, *cuts, label = line.split()
        if seq[:-4] != history:
            continue
        r = decode(seq[-4:-2])
        group = {f for f in edges(d) - holes if set(f) - fresh == set(r) - fresh}
        assert r in group and group <= remaining
        remaining -= group
        if seq[:-2] in replacements:
            b = replacements[seq[:-2]]
            play(pos, r, decode(b))
            assert history in ("", "1757")
            count[seq[-4:-2] + "/" + b] += len(group)
            continue
        v = play(pos, r, decode(seq[-2:]))
        w, u = remove(v, cuts)
        if label == ">":
            assert not cuts and seq in ("2524", "2624", "1757")
            node((w, u), seq)
        else:
            assert w[17] == 0 and all(17 not in f for f in u)
            assert label in ("=13ordinary", "=13Q", "=11P", "=11Q", "=11QX")
            terminal(({i: v for i, v in w.items() if i != 17}, u), label)
            retained[label] += 1
        count[label] += len(group)
    assert not remaining
    print(history or "46/16", sum(count.values()), count)


opening = start(18)
for turn in "0102 1314 0323 1545 4616".split():
    opening = play(opening, decode(turn[:2]), decode(turn[2:]))
retained = Counter()
node(opening)
assert retained == {"=13ordinary": 4, "=13Q": 14, "=11P": 16, "=11Q": 35, "=11QX": 1}
print("Retained terminals, before the extra vertex", retained)
