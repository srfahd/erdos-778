# Distances between three linked peaks

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Assume [the three linked peaks case](peakfree.md). Then **each two
peaks have a common neighbor on the exterior**.

Indeed choose two peaks $x,z$ and in [the common comparison](peaklinks.md)
prescribe the blue link to the third. For all exterior moves let Alice
use the usual red assignment in I, and require Bob in II to meet the
same demands increased by one at $x,z$. As before the maximum deficiency
is at most four. The only possible slacks below two are the two zeros
$x,z$, already nonadjacent. If these zeros have no common neighbor,
the last row of the following lemma supplies Bob's strategy, impossible.

## Local result

Use [the incidence game and conventions](fourlocal.md), with Alice
seeking red incidences as second player. She can meet her demands under
each of the following bounds. Unspecified slacks are at least two,
and listed low vertices may be missing. Here the low graph is induced
by vertices of slack zero or one.

| Maximum deficiency | Low vertices and restrictions |
| --- | --- |
| 2 | Two zeros with distance at least three, and two ones. Both zeros are isolated in the low graph. |
| 3 | One zero and three ones, all four independent. |
| 3 | Two zeros with distance at least three, and one vertex of slack one. All three are independent. |
| 4 | Two zeros with distance at least three. |

Distance refers to the internal graph on all demanded vertices and may
be infinite. In particular no vertex is adjacent to both zeros. We can
work successively on connected minimal boards of the stated deficiency,
using the earlier rows and usual results at lower deficiencies.
A single blue move at one vertex can be answered by an internal red
edge there, lowering maximum deficiency by at least one with no new
low vertices or edges. At maximum one we use the cycle criterion.
Two surviving zeros in row one cannot be linked by a low path.
At maximum two we use [the low component result](lowforest.md)
for at most one zero, with low graph a pseudoforest and the component
of the zero a tree if present.

## A blue edge meeting a zero

If the zero is pendant use [the pendant rule](fourlocal.md#a-blue-edge-meeting-a-zero).
Otherwise answer internally there to leave maximum at most one less.
The only new low vertex is potentially the other endpoint $u$ of
the blue edge. It would have slack one and cannot be adjacent to
the other zero.

* In row one a nonpendant zero remains isolated in the low graph,
  excluding a path. Removing a pendant zero leaves at most three
  ones and the other zero is isolated.
* In row two the low graph is contained in a star centered at $u$,
  with the attacked zero isolated if it persists. With a pendant
  zero removed use [the pseudoforest lemma](thirdboard.md) at three.
* In row three both zeros remain isolated in the low graph. Use
  row one, or [the one-zero case](isolow.md) at three upon pendant
  removal.
* In row four use row three, or [the separated case](isolow.md)
  at four upon pendant removal.

## Row one, a blue edge missing both zeros

If the edge is internal and the board remains connected it is now
minimal of deficiency three. With at most two zeros after the blue
move use [the opening for two zeros](lowforest.md#opening-a-connected-board-of-deficiency-three).

If there are now three zeros, the blue edge joined a one to a high
vertex $u$. The newly created zero may still meet the other original
one, but not $u$. Only $u$ can join one of the original zeros in
the low graph, and cannot join both. The low graph is therefore a
forest with the three zeros not all connected. Use the three-zero
opening of the same lemma.

If there are four zeros, the blue edge joined the two ones. The four
are independent and no ones remain. Take a good edge selecting one
of the new zeros. This leaves maximum at most one, with at most
three zeros in its smallest maximizing set. Any vertex now of slack
one is isolated in the low graph. A tree obstruction would thus
require a branch of slack two adjacent to all three remaining zeros,
including both original zeros. This is impossible.

If instead the blue edge was a bridge the two deficiencies are
one and two. A cyclic side of deficiency one can play second while
a good edge restores Hall on the other side. If the side of
deficiency one is a tree it uses at least two zeros. Initiate the
tree. If no zero remains on the other side use the positive-slack
lemma. With three or four zeros in total, the low graph is a forest
as above. Four zeros with two remaining on this other side is
impossible since a tree with two zeros requires a low path.

## Rows two and three, a blue edge missing every zero

First suppose the board remains connected. It is now minimal at four.
Use a good edge [selecting a vertex](fourlocal.md#earlier-bounds),
leaving maximum at most two. We discuss the vertices in the new
smallest maximizing set.

In row two, if only the original zero is present, select it. With
positive slacks the result follows. Otherwise the blue edge joined
a one to a high vertex $u$. Select the new zero. If the old zero
persists the low graph is contained in a star centered at $u$.

In row three write $x,z$ for the original zeros and $y$ for
the original one.

* If the blue edge was $yu$, there are now three independent
  zeros and $u$ might be a one. If $xu$ or $zu$ is present take it
  if good. Otherwise leave its block, excluding both endpoints
  from the smallest maximizing set. The remaining zeros are
  independent with at most one isolated one, covered by [the
  independent case](isolow.md). If neither edge is present,
  select $y$. At most the two original zeros and two ones remain,
  all independent, so row one applies.
* Otherwise the blue edge $uv$ has two high endpoints.
  If a zero is adjacent to either endpoint, say $xu$ is present,
  take it if good or leave the block containing it otherwise.
  At most $z$ remains a zero. The low graph is contained in a
  star centered at $v$ since $x,y,z$ were independent. If no such
  adjacency exists select $x$, leaving $z$ isolated and possible
  additional low edges only at $y$. Again the low graph is a forest.

For a bridge in either row there are at most three zeros after the
blue move. In each side the low graph is a forest since its only
possible edges are at the endpoint of the deleted bridge. In a split
two plus two initiate the side with more zeros, breaking ties
arbitrarily. The other side has at most one zero. For one plus
three, if the side of deficiency one is a tree it consumes at least
two zeros. Initiate the tree, leaving at most one zero on the
other side. Three zeros can arise only in row three on a blue $yu$,
when $y$ is isolated in the low graph and the original zeros have
no common neighbor. No tree with two or three zeros is then possible.
With at most two zeros in total the other side has positive slacks
and the pseudoforest lemma applies.

If the side of deficiency one is cyclic, initiate the other side
selecting a zero when possible. This leaves maximum one with at most
one zero in the smallest maximizing set unless all three were on
this side. In that case $u$ is on the other side of the bridge,
so the three were independent with no ones present. Selecting one
leaves no low path.

## Row four, a blue edge missing both zeros

Write $uv$ for the blue edge. If the board stays connected,
take a good edge on this board of deficiency five, leaving maximum
at most three. If $xu$ is present up to symmetry, take it if good,
or leave its block as before. In the new smallest maximizing set
at most $z$ remains a zero, with possible ones $x,v$. Either
$v$ misses $x$, covered by [the nonadjacent ones lemma](peakfree.md),
or $v$ misses $z$, making $z$ isolated in the low graph,
covered by [the separated case](isolow.md). If there is no such
$xu$ up to symmetry, select $x$. There is at most one zero $z$
with three ones, all independent as required for row two.

On a bridge the sides have deficiencies one plus four or two
plus three. At deficiency one a tree is impossible, since only
one bridge endpoint is available on that side and it cannot
join both zeros. Initiate the side of deficiency four selecting
a zero if possible. This leaves maximum at most two with at most
one zero and at most two ones. The low graph is acyclic since
the original zeros are nonadjacent. In the other split initiate
the side of deficiency three selecting a zero if possible,
leaving at most one zero at maximum one. The side of deficiency
two can play second with at most one zero and at most one one.
If instead both zeros are there, initiate that side to restore
Hall and apply the positive pseudoforest result on the other.

This proves all four rows.
