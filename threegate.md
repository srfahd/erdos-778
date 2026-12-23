# Tests at nine crossings in case III

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [case III of the transfer](thirdcore.md) while the core
is unfinished. Bob can force a strict win as second player
in the remaining core, which has a positive even number of
edges. Assume no new spoke or move on $qy$ has been made.
Call $x$ open if only its original red $vx$ has been played,
and closed if $px,qx$ have split. The pair $pv,qv$ may be
free or split. The $m-2$ ordinary rows consist of $f$ fresh
rows and the others have split their edges to $p,q$. Write
$t$ for the current score at $p$.

**Lemma.** In each of the first five rows and the ninth below, Bob wins
after the indicated red move. In each of the sixth through eighth
rows Bob wins after that move **if the remaining core has
the two-center form**. Here $z$ is any fresh ordinary row
before the move.

| $f$ | $x$ | $pv,qv$ | $t$ | Red | Center placements | Core boards | Largest board |
|---:|---|---|---:|---|---:|---:|---:|
| 1 | open | split | 1 | $qz$ | 7 | 70 | 18 |
| 2 | open | split | 0 | $qz$ | 11 | 200 | 22 |
| 1 | closed | free | 1 | $qz$ | 7 | 70 | 18 |
| 2 | open | free | 1 | $qz$ | 11 | 200 | 24 |
| 3 | open | free | 0 | $qz$ | 16 | 544 | 30 |
| 1 | open | free | 2 | $qz$ | 7 | 70 | 20 |
| 0 | open | free | 1 | $qx$ | 4 | 23 | 14 |
| 0 | open | free | 1 | $vy$ | 4 | 23 | 14 |
| 0 | open | free | 1 | $qv$ | 4 | 23 | 14 |

## The exterior position

The exterior scores at $v,p,q$ before the red move are
$1,t,-1-t$. The row scores at $x,y$ are one each.
The open row at $x$ has edges to $p,q$ and the row at $y$
has edges to $v,q$. The ordinary split rows have score zero
and just their spokes to $v$ free.

* After $qz$ the exterior scores become $1,t,-t$. Row $z$
  scores one with edges to $v,p$.
* After $qx$ in the seventh case the exterior scores become
  $1,1,-1$. Row $x$ scores two with only $px$ free.
* After $vy$ in the eighth case the exterior scores become
  $2,1,-2$. Row $y$ scores two with only $qy$ free.
* After $qv$ in the ninth case the exterior scores become $2,1,-1$ and $pv$ remains free.

In every case Bob moves next, with even numbers of both
exterior and core moves left.

## Starting inside the core

For each of the first five cases and the ninth, if Bob can force a heavy
win by playing first in the core, he starts there. Outside he
plays second. Check by minimax that every row can be held
to one or less, with either all exterior scores at most three
or their maximum and minimum having nonpositive sum. For the
ordinary split rows pair off the free spokes except for one
if their count is odd. These pairs preserve the exterior
scores and each row contributes at most one.

A heavy win has maximum plus minimum at most minus two,
with minimum at most minus four. Adding the row contributions
preserves a nonpositive comparison on the core and a minimum
at most minus three, covering all exterior vertices in the
first alternative. Combine the two strategies by [ordinary
interleaving](connected.md#combining-strategies). If the core
fills on a red move, one extra blue outside is allowed as in
that argument.

## Retaining the core

Otherwise the [classification](linked.md) gives a two-center
core. In the sixth through eighth cases this is assumed directly.
Try every placement of the centers up to permutation of the
ordinary split rows. Outside the centers, every core vertex
is either isolated there or a column, with one link to each
center. Both kinds have core score zero. Try every subset of
the remaining labeled rows as columns, including a closed
$x$ when present among the noncenters.

The ordinary split rows outside the centers fall into the
same two classes, columns and isolates. Keep the parity
remainder in each class and remove the other rows in pairs.
Split the two spokes at $v$ within each pair. When removing a
pair of columns split their links at each center separately.
Each omitted pair has opposite final scores and makes no
further contribution to retained vertices. If no column would
remain, keep two from among the split columns. Two must exist
since the core is unfinished.

This only requires the parity of the number of ordinary
split rows outside the centers. Try both parities for the
number of split columns there. The parity for the isolated
ones follows. The retained columns have the original total
column parity. The center scores are $(-1,-1)$ for an odd
number and $(-2,0)$ for an even number. In the latter case
try both orientations unless the two centers are both split
rows and therefore interchangeable. These choices give the
board counts and largest edge counts in the table.

## Reducing to at most ten moves

Seek a matching of at most four vertex pairs in each such
board. Treat each pair and each remaining singleton as one
block. Group edges by the unordered pair of blocks at their
ends. Within each group split successive pairs of edges,
keeping the last edge free when the size is odd. This
preserves the total score of each block.

Bob plays first on the remaining moves. After those moves
let $d_i$ be the scores ignoring the reserved pairs of moves.
In the final position a singleton vertex still scores $d_i$.
A vertex in a matched pair scores at most $d_i+h_i$, where
$h_i$ counts the reserved pairs of moves with exactly one
of their two edges at $i$.

For a matched vertex pair $i,j$ write $c=d_i+d_j$. The
final scores are odd and their sum is $c$, so at least one
is at most the greatest odd integer at most $c/2$. Minimize
these bounds and the singleton scores to obtain an upper
bound $L$ on the minimum. To bound the maximum, omit pairs
with $c\le0$, as they cover one another. Require every
singleton score and both individual upper bounds from every
pair of positive total to be at most $-L$. This suffices
for a nonpositive comparison.

Every reserved pair of moves can be handled by answering
the first move on it with the other one. If only pairs are
left when Bob must start, he opens a pair and renews on
each capture. All pairs split, including those from the
earlier removal of ordinary split rows.

## Verification

~~~sh
c++ -O3 -std=c++17 threegate.cpp -o /tmp/threegate
/tmp/threegate
~~~

The [verifier](threegate.cpp) labels $v,p,q$ by $0,1,2$ and
specifies rows by score and mask of free edges to those
vertices, with bit values 1, 2, 4. For each two-center
board it finds a matching leaving at most ten moves and
passing the comparison above. The alternating search requires
success for all red moves and at least one blue move. The
transposition table uses the full pair of masks for remaining
moves and red moves, checking the serial number of the test as
well. A collision only evicts an entry. The three leading
counts per line reproduce the last three columns of the
table. The final field counts recursive calls.
