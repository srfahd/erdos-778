# A unique common neighbor forces a tight pattern

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Continue [the exterior distance test](peaknear.md). Suppose two
peaks $x,z$ have just one common neighbor $y$ on the exterior.
Let $U=C(x,y)$ and $V=C(z,y)$, where $C$ denotes common
neighbors. Inside $U\cup V$ there are exactly four edges, forming
two edge-disjoint paths of length two. Up to interchanging $x,z$
both their middle vertices lie in $U$. Let $A$ be the four to six
vertices supporting these edges. The induced graph on $A$ and
$x,y,z$ has no further edges besides the four, the two from each
vertex of $A$ specified by membership in $U,V$, and $xy,yz$. This set is tight for the
original exterior demands.

Indeed prescribe the third peak's blue link as before. Use the same
two demands increased by one. The local result below says the only
possible failure contains exactly this pattern. Its exterior edges
number $2+4+2a=2(a+3)$ for $a=|A|$. On this set the original slacks
are all two, since these additional vertices touch a peak,
have exterior degree at least three, and cannot themselves be peaks.
All positive local demands other than those at $x,z$ have slack
two by the original hypothesis and the three peak scores.
Original exterior Hall gives tightness and excludes any extra edges
on this set or within $U\cup V$ outside the pattern. Indeed any
vertex of $U\cup V$ supporting an additional internal edge also has
slack two and two neighbors among $x,y,z$.

## Rules and notation

Use the [local incidence game](fourlocal.md), with Alice seeking red
incidences as second player. Restrict to demanded vertices and allow
singles. Write $D$ for maximum deficiency, use zero and one for slacks
zero and one, and call vertices of slack at least two high. In every
lemma below unspecified slacks are high. All graphs considered are
simple on the internal edges. Write $C(a,b)$ for the common neighbors
of $a,b$. The low graph consists of the zeros and ones, with their
induced edges.

We use the same [minimal boards and openings](fourlocal.md#earlier-bounds).
It suffices in each argument to work on a connected minimal board of
the indicated deficiency. If a zero is missing from C or E, use [the basic lemma](fourlocal.md) directly.
A single blue move at one vertex can be
answered internally there. This reduces maximum deficiency by at least
one without any increase in the low graph. On an internal blue move
at a zero one may remove the zero if pendant, and otherwise respond
on any other internal edge at the zero, again reducing the maximum
by at least one.

After an internal blue move missing all zeros, if still connected
the board is minimal at one higher deficiency. Choosing a good edge
now leaves maximum at most one below the initial deficiency.
Recall that when selecting a vertex we can hit it or exclude it
from the smallest maximizing set. Likewise we may specify an edge
to take if good, and otherwise leave its block, excluding both
ends. All subsequent slack restrictions concern the new smallest
maximizing set.

Throughout use the cycle criterion at maximum one, and at maximum
two the [low forest lemma](lowforest.md) if there is at most one zero,
the low graph is a pseudoforest and the component of the zero, if
present, is a tree. We will also use [the separated cases](isolow.md)
and [the distance lemma](peaknear.md).

## Two units

We may allow one zero and two ones even if they induce a
triangle. If the minimal board has total excess above one at least
two this is [the excess lemma](secondzero.md). Otherwise simplicity
and the slacks force a clique of order four with slacks $0,1,1,2$.
A blue single is immediate as above. For an internal blue move at
the zero, answer at it towards a one, leaving at most two zeros and
no low path. For a blue edge joining the ones, take an edge between
two zeros if good, and otherwise leave its block, leaving at most
one zero in the new smallest maximizer. For any other blue edge
select a zero with the same conclusion.

**A.** With $D\le2$ allow zeros $x,z$ and one vertex $y$ of slack
one, the only possible low edge being $zy$. Require at most one
high vertex seeing all three.

An internal blue move at $x$ or $z$ other than $zy$ can be answered
at the same zero, taking $zy$ if possible at $z$. No low path
between the zeros remains. In the pendant case there is one zero
and at most two ones.

On blue $zy$ take a red edge at $z$ to the unique common high
neighbor if present and any available internal edge at $z$
otherwise. This excludes the only possible three-leaf obstruction,
with three independent zeros and no ones. Removing a pendant $z$
leaves two nonadjacent zeros with no ones, covered by [the first
local result](fourlocal.md).

After blue misses both zeros, if the board stays connected, with
two zeros select one. With three zeros use the edge $zy$ when
available, taking it or leaving its block. If unavailable, the low
graph has at most the two edges from the high endpoint of the blue
move to the old zeros. Use [the three-zero opening](lowforest.md#opening-a-connected-board-of-deficiency-three).
On a bridge initiate the deficiency-two side if the other is cyclic.
If the latter is a tree it consumes at least two zeros. Initiate the
tree. At most one zero persists on the other side, with at most
two ones. This proves A.

**B.** With $D\le2$ allow zeros $x,z$ with no common neighbor,
and two ones $y,v$. The low edges are contained in $zy,yv$. Require that if
$yv$ exists then at most one high vertex sees all of $x,y,v$.

If the edge $zy$ is absent use [the distance lemma](peaknear.md).
On blue $zy$ respond internally at $z$ if possible. No path or
three-arm tree survives since the three zeros are independent and
the sole possible one can meet only $y$. A branch would therefore
need to meet both $x,z$. If $z$ was pendant, removing it leaves
the two zeros $x,y$ and one vertex $v$ of slack one. Apply A.

On another internal blue move at $z$ take $zy$. On an internal
blue move at $x$ answer internally there if possible. In either
case $x$ is isolated in the resulting low graph since the opposing
zeros had no common neighbor. If $x$ was pendant its removal
leaves one zero and at most three ones. Here $z$ can only see $y$
among these, so its low component could contain a triangle on the
ones if both $v,y$ meet the other endpoint of the blue move.

In this remaining configuration reduce as usual to a minimal board
of deficiency two. If the triangle or its attachment vanishes,
the low forest result applies. Otherwise an internal blue move at
the zero can be answered there, taking the attachment if still
possible, leaving no path. Removing a pendant zero leaves a zero
and two ones as treated above. A blue move inside the triangle
creates three zeros, leaving the attachment. Take the attachment
if good or leave its block otherwise. This prevents a low path
between any two surviving zeros. Other internal blue moves away
from the zero create at most one new zero, so select a zero or
use the usual bridge split with at most two zeros overall.

Return to B. On an internal blue move missing both zeros, if the
board stays connected and $y$ becomes a zero, take $zy$ if good,
or leave its block otherwise. If $v$ also became a zero, it is
isolated in the new low graph since $yv$ was taken. If only $v$
became a new zero, take $zy$ if good or leave its block otherwise,
so $v$ is again isolated since its only other potential low neighbor
was separated from it by the blue move. With just the original two
zeros select one. In a bridge split initiate the deficiency-two
side if the other is cyclic. Otherwise initiate the tree. With
four zeros the blue edge was $yv$, so this tree needs $z,y$ and
the other side has at most two independent zeros and no ones.
With three zeros the other side has at most one zero and two ones.
With two zeros the other side has positive slacks. This proves B.

**C.** With $D\le2$ allow three independent zeros $x,y,z$.
Suppose $C(x,z)$ is empty and the bipartite graph between
$U=C(x,y)$ and $V=C(z,y)$ has maximum degree one.

There is initially no path or three-arm obstruction, so the case
of a blue single is immediate. Suppose blue takes an internal edge
from a zero $a$ to $u$. This $u$ could touch at most one of the
other two zeros. If it does, call this zero $b$ and the remaining
zero $c$. At most one high vertex $w$ sees all three of $a,c,u$.
Indeed if $y=a$ this follows from the bipartite degree condition,
and otherwise it follows from $C(x,z)$ empty. For a pendant $a$
we need instead the same bound for $b,c,u$, which follows by
interchanging $a,b$. Hence after pendant removal apply A. Otherwise
reply on $aw$ if $w$ exists and any internal edge at $a$ if not.
There is no possible low path or three-arm tree left. Indeed a
branch using $u$ as an intermediate vertex towards $b$ would
need the removed $aw$. This argument needs $u$ to have slack
one after blue to create that arm. If $u$ has no such neighbor
$b$, use any internal reply or remove a pendant zero.

For a blue edge missing the zeros write $u,v$ for its ends.
In the connected case take a good edge selecting $y$ unless there
is a low path $xuyvz$ up to interchanging $u,v$. This is the only
possible form of a low path between $x,z$. In that event $yu$
is itself good by [the cost test](cuttrees.md#good-edges) applied
at $y$ on this path. Taking it prevents such a path after the move.
If the blue edge was a bridge, a deficiency-one tree uses at least
two zeros and its initiation leaves at most one zero and one one
on the other side.
If the side of deficiency one is cyclic, initiate
the other side to restore Hall there. This proves C.

## Three units

**D.** With $D\le3$ allow two nonadjacent zeros $x,z$ and
suppose $C(x,z)$ induces a graph of maximum degree one.
For an internal blue move $xv$ answer at $x$ if possible.
Then any high vertex seeing $x,z,v$ was adjacent to $v$ within
$C(x,z)$ if $v$ sees $z$. Apply A if $v$ becomes a one
adjacent to $z$, and the independent case otherwise. Removing
a pendant zero leaves a zero and at most one one at three.
If blue misses both zeros use a good opening selecting a zero
when the board remains connected. At most one zero persists,
with at most three ones. If the two ends of the blue move
are both adjacent to both zeros, take an edge between one of
these ends and a zero if good, and otherwise leave its block.
In all other cases use the same choice whenever any such edge
is present. Then there are at most two ones. If none is present
the low graph is independent. A bridge split gives one plus
three or two plus two. In the first split a tree uses both
zeros and the other side has positive slacks with at most one
one. Otherwise initiate the side of deficiency three selecting
a zero. In the second split initiate a side with more zeros,
leaving at most one zero and one one on the other. This proves D.

**The low path.** With $D\le3$ allow a zero $z$ and ones $y,v$,
with low edges $zy,yv$. Require at most one high vertex seeing
all three. On blue $zy$ answer at $z$ if possible, leaving case A,
or remove a pendant zero leaving at most one zero and one one.
Against other internal moves at $z$ take $zy$. On an internal
blue move missing $z$ in the connected case use a good opening.
If no new zero appeared select $z$. If $y$ became a zero use $zy$
or leave its block. If $v$ also became a zero it is isolated in
the low graph. If only $v$ became a new zero again use $zy$ or
leave its block. As in B this isolates $v$, and the low graph is
a forest. On a bridge in a split one plus three, initiate the
tree if present. It consumes two zeros and if three were present
the blue move joined the ones, leaving at most one zero and no
ones. For a cyclic smaller side initiate the larger selecting a
zero. At most two zeros could lie in that side. For two plus two,
initiate the side with more zeros, breaking ties in favor of the
side with $z$. The other has at most one zero and two ones.
A blue single is immediate as before.

**E.** With $D\le3$ allow zeros $x,z$ with no common neighbor,
and one vertex $y$ of slack one. The only possible low edge is
$zy$. Let $U=C(x,y)$ and $V=C(z,y)$. Require
* the graph induced by $U$ to have maximum degree one,
* each vertex of $U$ to have at most one neighbor in $V$,
* the bipartite graph between $U,V$ to have maximum degree one
  after removing at most one vertex of $V$.

If $zy$ is absent use [the distance result](peaknear.md).
A blue single is covered by A.

On blue $zy$ remove a pendant $z$ and use D at $x,y$ if applicable.
Otherwise answer at $z$ to the chosen vertex of $V$ if needed,
or any internal neighbor. Use C. On any other internal blue move
at $z$ take $zy$ and use the independent case.

If blue takes $xv$ answer at $x$ and use B with possible new
one $v$. Indeed $v$ cannot be adjacent to $z$. If $yv$ exists
then $v\in U$ before the blue move, hence it has at most one
neighbor in $U$. If $x$ was pendant, removing it gives a zero
$z$, one $y$, and possibly one $v$. Use [the separated](isolow.md)
or [nonadjacent ones](peakfree.md) case, or the low path just
proved. In the last case the condition used there concerns high
vertices seeing $z,y,v$, that is, neighbors of $v$ in $V$.
This holds by the second requirement.

For an internal blue move missing both zeros, in the connected
case use $zy$ or leave its block. If $y$ became a zero, only $x$
can remain one of the zeros. Otherwise the low graph is a forest,
since the two ends of the blue move cannot see both $x,z$ and
are nonadjacent to each other. On a bridge in a split two plus
two initiate the side with $z$. The other has at most one zero
and one one. In a split one plus three, if the smaller side is
cyclic initiate the larger selecting a zero, using $zy$ or leaving
its block if three zeros are present there. If the smaller side
is a tree it consumes at least two zeros. When three are present
the other side has at most one zero and one one, otherwise it
has positive slacks with at most two ones.

## Four units

First suppose there is one zero $z$, one vertex $y$ of slack one
and $D\le4$. We claim that if Alice cannot meet all demands then
$zy$ is present and the graph on $C(z,y)$ still has a vertex of
degree at least two after any single vertex deletion. When $zy$
is absent this is [the separated case](isolow.md).

On blue $zy$, removing a pendant $z$ leaves just one zero, as
in [the basic four-unit lemma](fourlocal.md). Otherwise Alice may
answer at $z$ to any common neighbor. If one deletion suffices to
bring maximum degree down to one, make it this way and use D,
choosing an arbitrary internal reply when no deletion is needed.
On other internal blue moves meeting $z$ take $zy$ and apply the
basic lemma at three. For a blue internal move missing $z$ and
leaving the board connected use $zy$ if good or leave its block
otherwise. The result has positive slacks with at most three ones,
solved at three units. On a bridge initiate the side containing
$z,y$ in a split two plus three, leaving a positive-slack side
with at most one one. For one plus four initiate the tree if
present, otherwise the side of deficiency four. An initiation at
three or four can always use $zy$ if present or leave its block,
giving positive slacks in the smallest maximizing set. This
proves the claim.

Finally take $D\le4$, zeros $x,z$ nonadjacent, no ones and **all
other slacks equal to two**. Suppose $`C(x,z)=\{y\}`$, and write
$U=C(x,y), V=C(z,y)$. Since $x,z$ have no other common neighbor,
$U,V$ are disjoint. We claim the obstruction in the first
paragraph is necessary for failure. If reduction loses $y$ or a
zero use [the distance result](peaknear.md), and at lower deficiency
use D. By counting deficiency on $`\{x,y,z\}\cup U\cup V`$ we have
$e(U\cup V)\le4$.

After deleting at most one vertex of $U$ its remaining graph
satisfies the requirements of E, unless there is already the
stated obstruction. Indeed if a vertex of $U$ has two neighbors
both in $U$ or both in $V$, remove it. Only two edges at most
remain, so failure now needs two further edges with common end
in $U$, giving the obstruction. Otherwise each vertex of $U$
has at most one neighbor in each part. Only two vertices of $V$
having at least two neighbors each in $U$ could cause failure
with no deletion. This again uses all four edges, and deleting
a neighbor of the first of these two leaves the desired conditions.
The same reasoning applies with $U,V$ exchanged.

On blue $xy$ answer towards that vertex of $U$ if needed,
or internally at $x$ otherwise, and use E since $x,z$ now have
no common neighbor. Removing a pendant $x$ instead leaves just
$z,y$ low, and the preceding four-unit claim works since
$C(z,y)=V$ has maximum degree one after at most one deletion.
On blue $xv$ with $v\ne y$, take $xy$, leaving $x,z$ with
no common neighbor and at most one one $v$ isolated in the low
graph. This is [the distance result](peaknear.md).

After blue $uv$ missing both zeros, if still connected take
$xy$ or leave its block if one endpoint is $y$. This leaves
one zero with at most two ones. If both persist they are
$x$ and the other endpoint, and the latter cannot see both
$x,z$ since it is not $y$. Thus either the ones are nonadjacent
or the zero is isolated in the low graph. Use [the separated](isolow.md)
or [nonadjacent case](peakfree.md). If $y$ was missed, use
the same argument whenever any edge from a zero to $u,v$ is
present. If none is present, select $x$, leaving at most one zero
and three ones, all independent, as in [the distance result](peaknear.md).

On a bridge in a split one plus four, a tree consumes both
zeros so its initiation leaves positive slacks with at most
one one. Otherwise initiate the side of deficiency four selecting
a zero if possible, leaving at most one zero and two ones.
In a split two plus three initiate the side of deficiency three
selecting a zero unless both are on the smaller side. If so,
initiate that smaller side restoring Hall, and use the positive
slack result on the other. This proves the claimed obstruction.
