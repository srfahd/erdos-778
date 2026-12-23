# A separated zero and unit slack

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game and local rules](fourlocal.md), with
Alice seeking her demands as second player. The low graph is
induced by vertices of slack zero or one. Unspecified slacks
are at least two.

**Lemma.** Alice can meet all demands also in these three cases.

| Maximum deficiency at most | Additional slacks permitted |
| --- | --- |
| 2 | Two zeros and one vertex of slack one, all three independent |
| 3 | One zero and two ones, the zero isolated in the low graph |
| 4 | One zero and one vertex of slack one, nonadjacent |

Any listed low vertices may be absent. Again no requirement on
the number of her moves is imposed.

Use [the same reductions](fourlocal.md#earlier-bounds).
It suffices in each row to handle the exact displayed maximum $d$
on a connected minimal board. Throughout, at deficiency two use
the [low forest lemma](lowforest.md) if there is at most one zero
and the low graph is a forest. At deficiency three with positive
slacks use [the pseudoforest result](thirdboard.md) when every
component of the low graph contains at most one cycle.

On a blue single answer by an internal edge at its vertex.
The new maximum is at most $d-1$. There are no new low vertices
and all adjacencies among them were present before. For $d=2$
if both zeros persist there is no low path between them.
For $d=3$ if the zero persists the low graph is a forest.
For $d=4$ the result follows from [the previous lemma](fourlocal.md).

## An internal blue move at a zero

Write the edge as $xv$ with $x$ a zero. The other end $v$
was high in every row. If $x$ had internal degree one, take a
single there, pair off all its remaining moves and remove $x$.
This leaves the same maximum $d$ and only the slack of $v$
drops by one elsewhere, by [the pendant argument](fourlocal.md#a-blue-edge-meeting-a-zero).
In row two of the table this gives positive slacks with at most
three ones. In row three it gives positive slacks with at most
two ones. In row one we have just one remaining zero with at most
two ones and no triangle in the low graph, since the original
vertex of slack one was not adjacent to the surviving zero.

Otherwise take another internal edge at $x$, restoring its
slack and leaving maximum at most $d-1$. As $xv$ was used,
$x$ is isolated in the new low graph.

* At $d=2$ this excludes any path obstruction.
* At $d=3$ there is just one zero. The other low vertices
  number at most three. Their graph is a pseudoforest and
  the component of the zero is acyclic.
* At $d=4$ we have just the conditions of the preceding row.

## An internal blue move missing every zero

First suppose play remains connected. In the new minimal board
of deficiency $d+1$ take a good edge, leaving maximum at most
$d-1$. Recall that selecting a vertex ensures it is touched by
this red edge or excluded from the smallest maximizing set.
The following descriptions of remaining low vertices refer to
that set after the reply.

* At $d=2$ if there are at most two zeros after the blue move,
  select a zero if possible. Otherwise the vertex of slack one
  has become a third zero and it is isolated in the low graph.
  The other two zeros are nonadjacent and there is at most one
  vertex of slack one. Thus the low graph is a forest with
  the three zeros not all in the same component. Use
  [the three-zero opening](lowforest.md#opening-a-connected-board-of-deficiency-three)
  in place of the ordinary good edge to obtain the pairing or
  cycle criterion.
* At $d=3$ if two new zeros appeared then the three zeros are
  independent and there are no ones. Select one of these zeros,
  leaving at most two zeros and one vertex of slack one,
  independent as required for the first row.
  If just one new zero appeared, select it. If the original
  zero persists its only possible low neighbor is the other
  endpoint of the blue move. Among the at most three other low
  vertices a triangle is impossible as the blue edge is gone.
  Thus the low forest result applies. If no new zero appeared
  select the original zero if present to obtain positive slacks.
* At $d=4$ select the original zero if present. If a new zero
  appeared and persists, its only possible low neighbors are
  the original zero and the other endpoint of the blue move.
  Neither adjacency is available, so use the second row.
  With positive slacks there can be up to four ones. Four
  requires both original low vertices and the two ends of the
  blue move, hence two missing edges among them. This is a
  pseudoforest as a simple graph on at most four vertices
  with at most four edges.

## Blue bridges

When the internal blue move missing all zeros was a bridge,
each side is minimal for its own positive deficiency. The two
deficiencies sum to $d+1$.

* At $d=2$ if the deficiency-one side is cyclic, initiate
  the other side with a good edge restoring Hall. Otherwise
  initiate that tree with any edge. It uses at least two
  zeros. The other side has positive slacks, or there were
  three zeros and the other side has at most one zero and at
  most one vertex of slack one.
* At $d=3$ each side contains at most two zeros, since at most
  one new zero can occur on each side. In a split one plus
  three, the former side either contains a cycle or uses two
  zeros in a tree. For a cycle initiate the latter with a
  good edge selecting a zero if possible, leaving maximum one
  with at most one zero. For a tree initiate the tree. Three
  zeros in total would be independent with no ones, excluding
  this tree, so the other side has positive slacks with at most
  two ones. For a split two plus two restore Hall on a side with
  more zeros, breaking ties arbitrarily. The other side has
  at most one zero. If one persists, the low graph is a forest.
  Indeed if two new zeros appeared there were no ones. For
  just one new zero, there are at most two ones. The old zero
  was not adjacent to the original ones, and the new zero is
  separated from the other endpoint of the blue edge.
* At $d=4$ the two zeros, when both present, cannot be joined
  by any low path. They were originally nonadjacent, and the
  only possible remaining vertex of slack one is the endpoint
  separated from the new zero by the bridge deletion.
  For a split one plus four the former side must be cyclic.
  Initiate the latter by a good edge selecting a zero if
  possible. This leaves maximum two and positive slacks,
  unless both zeros were on this side. In that case the
  other bridge endpoint is on the cyclic side, leaving at
  most one zero and one vertex of slack one after the reply.
  For a split two plus three, if both zeros are on the
  deficiency-two side, initiate it with a good edge restoring
  Hall. The other side has positive slacks with at most one
  vertex of slack one. Otherwise initiate the deficiency-three
  side selecting a zero if possible, leaving maximum one with
  at most one zero. The other side has at most one zero.
  Its low graph is acyclic if this zero persists, since the
  original low vertices were nonadjacent and the newly created
  zero, if present, was separated from the other bridge end.

This proves all three rows.
