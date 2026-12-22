# Two red edges after transferring two points

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the signed comparison from [the order-sixteen proof](win16.md) of [Erdős 778(iii)](https://www.erdosproblems.com/778). Consider the auxiliary task H on twelve instead of ten. Start with two extra points at $x$ and minus two at $y$, all other scores zero. Two distinct edges are colored red. Bob plays next. He needs maximum plus minimum at most zero.

**Proposition.** Bob wins for at least 2,045 of the 2,145 unordered pairs of red edges. The following two conditions suffice separately.

1. Neither edge meets $y$ and at most one meets $x$.
2. At least one edge is $ya$ with $a$ outside $x,y$.

In the first case choose $t$ outside the two red edges and the two marked vertices. Take $yt$ blue and withdraw its endpoints, splitting crossings to every other vertex. The withdrawn sum is minus four so one of these odd scores is at most minus three.

Among the ten remaining vertices with two holes, Bob needs three blue incidences everywhere except at $x$ where four suffice. Indeed the crossing splits contribute zero to signed scores, so the final score at $v$ is nine plus the mark if present less twice its blue degree on the ten. Reserve a split of two edges from $x$ to untouched vertices. The remaining four holes have maximum degree at most three. Apply the [four-hole lemma](paths18.md), which supplies three blue incidences everywhere in addition to the one at $x$ from the split. This gives the required comparison by the withdrawn pair.

In the second case regard $ya$ as the first red edge. Its endpoints now have scores minus one and one. They may be withdrawn immediately, splitting their crossings to every other vertex. The remaining board is the [marked ten](joint.md) with the mark at $x$. If the other red edge is a crossing, answer with its mate. Otherwise use it as the first red move in the marked game. This works whichever edge was actually played first, as neither had been answered before the stated position.

All these strategies use [interleaving](adaptive.md#1-a-stronger-game) if the game is part of a larger board. Run `python3 -B shift12.py` to [check the transitions](shift12.py) on all unordered pairs. The cases cover 1,440 and 605 choices respectively. This leaves 100 choices outside the proof. They are $xa,xb$ (45 choices), $xy,xa$ (10) and $xy,ab$ (45), with $x,y,a,b$ distinct as applicable.
