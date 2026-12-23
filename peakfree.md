# Three linked peaks must be independent

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In the situation of [three linked peaks](peaklinks.md), no two
of them are adjacent. Indeed suppose two are adjacent. In the
[exterior comparison](outsidepair.md#an-asymmetric-projection-test)
play the ordinary red assignment in I and have Bob start in II
on that edge, aiming at $b_i+\max(0,s_i)$ blue incidences as in
[the preceding proof](peaklinks.md#exactly-two-linked-peaks).
The same count leaves maximum deficiency at most three. The two
endpoints, if still demanded, have slack one and are no longer
adjacent. The third peak has slack zero. All other slacks on
positive demands are at least two. The lemma below gives Bob
the required incidences, contradicting the comparison.

## A zero and two nonadjacent ones

In [the local game](fourlocal.md) let Alice seek red incidences
as second player. Suppose the maximum deficiency is at most three.
Allow one zero of slack and two vertices of slack one, the latter
two nonadjacent. Require all other slacks to be at least two.
Then she can meet her demands.

Only a connected minimal board of deficiency three with all
three low vertices present needs attention. Indeed at lower
deficiency the low graph is a forest with just one zero at most,
and missing low vertices are covered by [the previous local results](fourlocal.md).
Write $x$ for the zero, $y,z$ for the two ones.
After a blue single answer by an internal edge at its vertex.
As before the new maximum is at most two and the low graph is
still a forest with at most one zero.

### A blue edge touching the zero

If $x$ had internal degree one, remove it by [the pendant rule](fourlocal.md#a-blue-edge-meeting-a-zero).
We obtain positive slacks with at most three ones, or one zero
and one vertex of slack one, both covered at deficiency three.

Otherwise reply by an internal edge at $x$, choosing an edge to
$y,z$ if still possible. The maximum drops to at most two.

* If Bob played $xy$, the two zeros are now $x,y$. The remaining
  potential one $z$ is adjacent to neither, since the free edge
  $xz$ was taken if present. Apply [the independent case](isolow.md).
  The same reasoning applies to $xz$ in blue.
* Otherwise the only additional one may be the other endpoint
  $v$ of Bob's edge. If Alice can play $xy$ or $xz$ this leaves
  at most two ones, with no possible low triangle as $xv$ was
  taken. If she cannot, $x$ is isolated in the low graph.
  In both cases use [the low component result](lowforest.md),
  since even three ones induce a pseudoforest.

### A blue edge missing the zero

If the remaining board is connected it is minimal of deficiency
four. Take a good edge, leaving maximum at most two. If no new
zero appeared, select $x$ as in [the block argument](fourlocal.md#earlier-bounds),
obtaining positive slacks in the smallest maximizing set.
Otherwise the blue move was $yv$ up to symmetry with $v$ of
original slack at least two.

If $xy$ is available and good, play it, giving positive slacks.
If available but not good, both zeros lie in the same block,
so select $x$ by leaving this block, excluding both zeros.
If unavailable, again select $x$. Should $y$ persist as a zero,
it is isolated in the new low graph since $yx,yz,yv$ are all
unavailable. The other low vertices number at most three,
so the low component result applies.

If the blue edge was a bridge, the sides are minimal with
deficiencies one plus three or two plus two. In the first split
if the side of deficiency one is a tree, it uses both zeros.
Initiate the tree at any edge, leaving the other side with positive
slacks and at most two ones. If the side of deficiency one is
cyclic, initiate the other by a good opening selecting a zero if
possible. This leaves maximum one with at most one zero.

For a split two plus two restore Hall by a good opening on the
side containing $x$. If the other side has a zero it is $y$ up
to symmetry, nonadjacent to $z$ and separated by the bridge
deletion from the only other potential one. Again apply the low
component result. This proves the lemma.
