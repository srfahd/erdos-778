# Two adjacent unit slacks at deficiency four

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](almosthall.md), with Alice seeking red
incidence demands, Bob moving first and single moves allowed.
Restrict to positive demands. Write $D$ for the maximum deficiency,
computed as internal edges minus total slack. A zero is a vertex of
slack zero and a one is a vertex of slack one.

**Lemma.** Alice can meet all demands in each of the following
cases. All unspecified slacks must be at least two.

| Upper bound on $D$ | Slacks allowed below two |
| --- | --- |
| 2 | Two nonadjacent zeros |
| 3 | One zero and one vertex of slack one |
| 4 | Two vertices of slack one, possibly adjacent, and no zero |
| 4 | One zero and no ones |

Any listed low vertices may be absent. No additional bound on the
number of red moves used to meet demands is asserted.

## Earlier bounds

Use Hall for maximum zero. For positive maximum give its smallest
maximizing set every incident move, treating crossings as singles.
The rest can be paired separately by [deficiency subtraction](almosthall.md).
The components of this set are minimal for their own positive
deficiencies, summing to the maximum. Here minimal means every
proper subset has smaller deficiency. Second-player solutions on
these boards combine by responding on the same board. Alice may
also initiate any such solution by taking an extra move and keeping
it free in the simulation. An extra red can never impede meeting
the demands. An exhausted demand can be dropped, with all remaining
edges from it counted as singles at other ends. This does not lower
the maximum since deleting a vertex of nonpositive remaining demand
from a set cannot decrease deficiency.

We use the following second-player results.

* At maximum one the [cycle criterion](tightpath.md) suffices unless
  a minimal board is a tree with slack equal to internal degree
  minus one. With nonnegative slacks such a tree needs at least
  two zeros. With exactly two zeros it must be a path joining them
  through ones.
* At maximum two use the [positive case](secondboard.md) or
  [one zero with acyclic low component](lowforest.md), when the
  graph on zeros and ones is a forest.
* At maximum three with positive slacks and at most three ones
  the [pseudoforest result](thirdboard.md) applies, including its
  reductions to smaller boards.

We can thus prove each row just for a connected minimal board of
exactly its displayed deficiency $d$, using the earlier rows and
the above results on smaller deficiencies. Use induction on size
within a row.

An internal move by Bob raises the deficiency of the whole board
by one and that of any subset by at most one. Hence the new board
is minimal at $d+1$. If it separates, the two sides are minimal
for positive deficiencies summing to $d+1$.
On a connected minimal board of deficiency $p\ge2$ with nonnegative
slacks Alice can use [the block argument](fourthboard.md#internal-openings-and-positive-slacks)
to take a good edge, leaving maximum at most $p-2$. In particular
she can select a vertex to be hit or excluded. If it lies outside
all blocks, take an incident edge. Otherwise take an edge leaving
its block. The complement of that block had deficiency $p-1$ and
now has $p-2$, so when this is positive the smallest maximizing set
excludes the selected vertex.

## A blue single

Reply on an internal edge at its vertex, available by minimality.
Every set touched by the single is touched by the reply. The whole
board loses two units of deficiency and the maximum is at most
$d-1$. Slacks cannot decrease. At $d=2$ if both zeros persist
they are nonadjacent with no ones between them. At $d=3$ if
the zero persists at most one vertex has slack one. At $d=4$
the slacks are positive with at most two ones. All are covered
above.

## A blue edge meeting a zero

Here $d=2$ or 3. Let the edge be $xy$ with $x$ a zero. The other
endpoint was not a zero.

If the internal degree of $x$ was one, take a single at $x$ and
pair all its remaining incidences. This suffices at $x$ since its
original total degree was twice its demand. After removing $x$ the
board is again minimal at $d$. Indeed for every subset the new
deficiency equals its old deficiency with $x$ added. The only slack
change is a drop by one at $y$. For $d=2$ there is now at most one
zero and at most one vertex of slack one. For $d=3$ either the
unique one became zero and all others have slack at least two,
so induction applies, or the slacks are positive with at most
two ones.

Otherwise take another internal edge at $x$. Every original set
of deficiency $d-1$ meeting $xy$ contained $x$. If one contained
$y$ alone of these two ends, adding $x$ would give deficiency at
least $d$, requiring the enlarged set to be the whole board.
But deleting $x$ from the original board costs at least two.
Thus the maximum after the two moves is at most $d-1$. The slack
at $x$ is restored.

* At $d=2$ the only possible one is $y$, and $xy$ has gone.
  There is no low path between the zeros.
* At $d=3$ if $y$ becomes a zero then there are two nonadjacent
  zeros and no ones, covered by the first row. Otherwise there
  is one zero and at most two ones. Their induced graph is
  acyclic since if there are two ones one of them is $y$.

## An internal blue move missing all zeros

Suppose first the new board is connected. Use a good edge on
this board of deficiency $d+1$.

* At $d=2$ select a zero if present. There is at most one zero
  in the remaining smallest maximizing set, enough at maximum one.
* At $d=3$ if a new zero appeared, select it. Among the remaining
  vertices of the smallest maximizing set there is at most one
  zero and at most two ones when that zero persists. If all three
  are present, two are the endpoints of the blue move, now
  nonadjacent. Thus when needed the low graph is acyclic.
  If no new zero appeared, select the original zero if present
  and use positive slacks.
* At $d=4$ select a zero if one appeared. If two appeared,
  no one remained just after the blue move. Consequently there
  will be at most one zero and at most one vertex of slack one if
  the zero persists, suitable for the second row. If just one
  appeared, there are at most three ones once it is touched or
  excluded. If no zero appeared there may be four ones. Select
  one of them when there are four, leaving at most three.
  Whenever no zero remains, use the result for at most three ones.

If the blue edge was a bridge, each side has its own new
deficiency. Apply the following rules independently to the
sides, initiating one of them.

* At $d=2$ this is a split one plus two. A side of deficiency
  one containing a cycle can play second while a good opening
  restores Hall on the other. If instead it is a tree, it
  uses both zeros, leaving positive slacks on the other side.
  Initiate the tree at any internal edge to restore Hall.
* At $d=3$ suppose the split is one plus three. Again a tree
  at deficiency one uses both zeros, and the other side has
  positive slacks with at most two ones. If the deficiency-one
  side is cyclic, initiate the other by a good edge selecting
  one zero if possible. This leaves maximum one with at most
  one zero. For a split two plus two, restore Hall on a side
  containing at least as many zeros as the other and play second
  on the other. If this latter side still has a zero there were
  two after the blue move and at most one vertex of slack one
  anywhere, as required.
* At $d=4$ each side has at most one zero, and a side with
  a zero has at most one vertex of slack one. For a split
  one plus four play second on the cyclic smaller side, and use
  a good opening on the other, selecting its zero if any.
  This leaves maximum two with positive slacks in the smallest
  maximizing set. For two plus three use a good opening in
  the latter, leaving maximum one with at most one zero.
  The deficiency-two side can play second.

## The remaining row at four

Suppose there is one zero and no ones at $d=4$ on a connected
minimal board. With a blue single answer as above. The result has
maximum at most three with one zero or positive slacks with at most
one vertex of slack one. With a blue edge meeting the zero use the
same rule as for three. Removing the pendant zero leaves a minimal
board at four, now with positive slacks and at most one vertex of
slack one. Otherwise the internal reply leaves maximum at most
three with at most one zero and one vertex of slack one.

After an internal blue move missing the zero, if the board is still
connected use a good opening selecting the zero. At most three
vertices of slack one remain, with no zeros in the smallest
maximizing set. If the blue move was a bridge each side has at
most one zero and at most one vertex of slack one, so the same
two bridge cases at four apply verbatim.

This proves the lemma.
