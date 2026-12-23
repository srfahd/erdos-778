# A diamond on twelve and a bound for four red edges

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game](win18.md#1-scores) of [Erdős 778(iii)](https://www.erdosproblems.com/778).
A red edge adds one to both scores and a blue one subtracts one.
Call a pair covered if its final sum is nonpositive.

**Lemma.** On twelve vertices let exactly the edges 01, 02, 03,
12 and 13 be already played, all in red. With Bob next, he can
cover one pair and keep every other final score at most three.

A fresh pair immediately would leave the [impossible uniform
requirement](tight.md#the-diamond-of-five-holes) of three blue
incidences at every vertex of a ten with a diamond missing.
Instead **take 23**. Vertices 0 and 1 now score three, and 2
and 3 score one. Call the eight vertices outside 0123 ordinary.

## Two rows

A row is the eight edges from 0 or 1 to the ordinary vertices.
While Alice plays in the two rows answer in the same row. The
choice of column can depend on both rows. At the first red edge
$f$ outside the rows, take the edge between two ordinary vertices
$a,b$ off $f$ and withdraw this pair. Here are the exact conditions
on these choices.

Split the two crossings from $a,b$ to each survivor outside 0 and
1. At each row consider the two spokes reaching $a,b$.

* If both are free, split them.
* If just one is free, split it with a free spoke of that row going
  to a surviving vertex. Charge that surviving endpoint one point
  for the spoke, regardless of orientation.
* If neither is free, keep the scores as they are.

Require at least one of the four spokes into $a,b$ to be already
blue or guaranteed blue by a split of two into that pair. Together
with the internal blue edge, this puts their sum at most at
$-2+4-2=0$. All splits can use
[interleaving](adaptive.md#1-a-stronger-game).

Plays already made in each row have zero total at 0 or 1. The
additional splits there have zero total as well. Thus in the free
graph on ten, Bob needs half the remaining degree in blue at each
of 0 and 1. At every other vertex the common crossing splits cancel.
On ten a total of three blue incidences suffices by $9-2\cdot3=3$,
including the blue 23 and previous blue spokes, counting charged
spokes as red. Alice moves next in this graph.

## Verification

Run the following with assertions enabled.

```sh
python3 -B diamond12.py
work=$(mktemp -d)
c++ -O3 -std=c++17 diamond12.cpp -o "$work/check"
"$work/check" < diamond12.txt
```

The [180 codes](diamond12.txt) specify only the smaller tasks to be
verified. In each code the first digit 1 means $f=24$ and 0 means
$f=45$, relabeling ordinary vertices and exchanging 2 and 3. Each
of the next six digits is $3x+y$ for a surviving ordinary vertex,
in order 4 through 9. The states $x,y$ of its spokes from 0,1 are
0 for free, 1 for red or charged, 2 for blue. The [first check](diamond12.py)
tests both possible types of $f$ for every choice of its ordinary
endpoints, then every possible red spoke and the existence of an
answer. Before $f$ it identifies positions only by exchanging rows
and permuting columns. At $f$ it searches the admissible withdrawals
and splits, ordering the ordinary endpoints of $f$ first in the
code. It visited 72 states including unsuccessful trials.

The [degree check](diamond12.cpp) initializes the remaining graph
directly from each code and uses the [fixed-demand recursion](tenof12.md#direct-verification).
All 180 tasks passed, with 107,680,392 verified red choices and
5,043,381 misses in one run. This proves the lemma.

## Four and three red edges

**Corollary.** For four preplayed red edges of maximum degree at
most three on twelve, Alice next, Bob can keep all scores at most
three outside disjoint covered pairs. The same holds for three
preplayed red edges of maximum degree at most two on fourteen.

For twelve use the [four-hole proof](holes19.md), subtracting
the initial unit at every vertex. Its nonpositive pair sums only
improve, and its individual bound goes from four to three. For
the two excluded shapes, a four-cycle and a triangle with a pendant
edge, use [the extension at the twelve-vertex stage](diamond19.md#a-game-on-fourteen)
with the following change. There are no links. The proof with an
initial unit at each vertex uses no savings from links before a
diamond. For a four-cycle simply wait for the fifth red edge. For a
triangle with a pendant edge use the spoke rule at its degree-three
vertex. With one or more completed spoke splits the same reductions
there apply. When there are no such splits and the fifth red gives
a diamond, use the present lemma directly on twelve. At that point
no moves are reserved. This proves the first assertion.

On fourteen, after the next red move join two untouched vertices
in blue. They exist since four edges meet at most eight vertices.
Withdraw their pair at sum minus two by splitting the crossings
to each survivor. The remaining twelve have four red edges with
maximum degree at most three. Apply the first assertion.

## Consequence for twenty

Both responses of [the two withdrawals](paths18.md#the-two-withdrawals)
after 16/12 work on twenty as well, using 78/49 and 89/4A.
For the two extra fresh vertices every additional crossing is
paired with its mate, keeping the three withdrawn sums zero,
minus two and minus four. Fourteen survivors have precisely
06, 07 and the latest red. The corollary applies, and the pair of
sum minus four contains a score at most minus three by odd parity.
Every pair covers its own maximum.
