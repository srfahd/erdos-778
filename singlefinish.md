# Finishing the two compulsory star sweeps

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Work under the assumptions and notation of [the compulsory sweeps](singlepressure.md).
In particular $v$ has score minus four, $D=2$, and the exterior
test and $\Delta_i\ge2$ on the demanded vertices of $O$ hold.

**Theorem.** No such game exists. Thus with this exterior slack
condition a score of minus four requires at least two vertices of
score two. If there are exactly two, at least one must neighbor
the negative vertex.

We keep the same two second-player strategies and prescribe Alice
an opening at a demanded neighbor of $v$ if possible, otherwise at
any neighbor. In [the opposition](singlepressure.md#contradiction-by-exact-opposition)
Bob has to be the first to leave the spokes, or the two strategies
give incompatible outcomes. Suppose he departs on round $j$ and
Alice takes another spoke as in that proof. Use $g=n-r$, $c$ as
there and $u=g+c$. Every vertex of $O$ receives at most one spoke,
and $c\ge1$ if $v$ has a demanded neighbor. We can assume
$0\le g\le2$, $r\ge8$ and $2a\le r+g-1$.

Write $P$ for the original demanded vertices in $O$, with
$q=|P|$. Let $B=r-a-g$ count their total original demands.
There are $2B+2g$ exterior edges before Bob's departure $h$.
By counting incidences with $P$,
```math
     \binom q2\ge e(P)\ge \sum_{i\in P}\Delta_i-2g\ge2q-2g.
```
In particular $B>0$. For $g=0$ we have $q\ge5$, for $g=1$
we have $q\ge4$. In the latter case the only alternative would
be just one head requiring exterior degree at least $2B+2
=2r-2a\ge r$, exceeding $|O|-1=r-1$.

After the extra spoke we have Bob to play, total remaining
red demand $N=(a-j)+(B-c)$ and $2N+2u-1$ moves. Keep every
remaining spoke assigned to $v$ and give $O$ only exterior
moves. The latter have positive slacks on remaining demands
and maximum deficiency at most one, as in the previous proof.

## A waiting rule

Here and below a head is a vertex of positive remaining demand.
Consider such a stage with $u=1$, thus $2N+1$ moves left,
Bob next. Assume that the remaining assignments are either
ordinary pairs throughout, or one connected minimal board $M$
of deficiency one with positive slacks and assignments in pairs
elsewhere. Give $M$ all its incidences in its own board, which
consists only of exterior edges. Remaining spokes are paired
at $v$ to finish it at minus two, even if a spoke also goes
to a vertex of $M$. If no spoke is free, $v$ is already at minus
two. Count every red incidence at each current head up to this
stage. We claim at most **three exterior heads** are possible.

Use [the waiting rule](onefree.md) on the paired assignments.
Wait for an opportunity to save one red, answering blue openings
of pairs by their mates until then. More precisely:

* A blue opening of an untouched pair at one head allows a
  saving if another free edge goes from that head to a live
  head, meaning one with an untouched pair, or a head in $M$.
  If both are ordinary paired heads take the edge and trim both
  lists as in the waiting rule. If $M$ is present this already
  contradicts [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible),
  since $M$ gives one further saving by [the one-unit lemma](almosthall.md).
  If one head lies in $M$, take the edge, trim the paired
  head's list, and pair the remaining demands of $M$. A single
  red at one of its vertices suffices by minimality.
* A blue move in $M$ permits a red internal edge leaving the
  remaining demands pairable, or already gives two savings.
  Indeed the only separate case in [the one-unit proof](almosthall.md#when-the-two-tight-sets-are-disjoint)
  is a bridge. With positive slacks each end had at least two
  internal moves. Use an internal reply on the repaired side
  and take the additional saving on the other side.
* On an unassigned blue move initiate $M$ by any internal
  edge if present. Otherwise take any free edge between live
  heads, if one exists, trimming both lists.

Before the opportunity, no pair at an end of a still available
edge between heads could have been touched. This follows by
considering the first such contact, since any other opening at
that head would itself offer the edge. Thus every previously
played edge between heads went blue. If the unique unassigned
move without $M$ were taken without an opportunity, all edges
between heads would already be blue. Splitting all assignments
then gives every head minus two, impossible for four heads.

At the first opportunity producing a single saving, the new
lists leave exactly three unassigned moves. A further saving
is impossible by timing. Apply [the three-move argument](nopending.md#clearing-the-eligible-edges).
All edges between the new heads are blue in split play, and a
single red unassigned edge supplies an extra incidence to at most
one head. Include in this count also the heads exhausted in the
wait, since they had no edges left to other heads before the
saving. In particular at most two of the original heads apart
from the two ends of the saving are possible, since every head
without an extra finishes at minus two.

With four exterior heads and $v$ still active there would be
five heads before the saving, impossible. With $v$ exhausted
its final score is already minus two, so even two other heads
needing extras are impossible. This proves the claim.

## Cases with a credit or a surplus vertex

At $u=1$ the waiting rule applies immediately by deficiency
subtraction. There are at least $q-c\ge4$ exterior heads,
a contradiction. The previous proof excludes $u>2$ and $u=2$
with $g=0$. At $u=2$ with $g>0$ the same
[three unassigned moves](singlepressure.md#three-unassigned-moves)
show that at most one exterior head remains, since all spokes
are paired at $v$ and a one-unit board already contradicts
timing. This rules out $g=1,c=1$. At $g=2,c=0$ we have $q=1$
and $v$ has no demanded neighbor, by choice of opening.

Write $w$ for this sole exterior head. Its exterior degree is
at least $2B+2$, leaving at most two edges avoiding both $v,w$.
All other vertices have $b_i=0$. Unless at least four of them
have degree at least three, use [the five-vertex projection](projective.md)
since all vertices of degree at most two with zero demand have
$l_i+|s_i|\le2$. Thus the remaining two edges are disjoint, and
all four ends have degree three, score one and edges to both
$v,w$. The score at $w$ is zero by $l_w=2B+2$.

Bob can now win heavily as first player. Take one of those two
edges and split the two spokes at $v$ to its ends. Split also the
corresponding two links at $w$. Denote the other edge by $xy$.
On $xy,vx,vy,wx,wy$, as second player obtain at least one blue
incidence at each of $v,x,y$. If Alice plays $vx$, take $vy$
and pair $xy,wx$. If she plays $wx$, take $vx$ and pair $xy,wy$.
Use symmetry for $y$. If she plays $xy$, take $vx$ and pair
$vy,wy$.
Split all other spokes at $v$ and all other links
at $w$ in pairs separately. This keeps $v$ at most minus four
and every other score at most two, a contradiction.

## No credit and no surplus vertex

The remaining possibility has $g=c=0$, so no spoke reaches $P$.
Now $q\ge5$ and the original $2B$ exterior edges were all assigned
to heads in $P$. Thus after Bob's exterior move $h$ the maximum
deficiency there is exactly one, attained on $P$. Give its smallest
maximizing set $M$ every exterior edge meeting it. Every other
exterior move is assigned to a head outside $M$, since $M$ uses
exactly one fewer edge than twice its demand. No spoke reaches
any of these heads.

Answer intervening blue spokes by mates. Consider the first further
exterior blue move $f$.

* If it does not meet $M$, it was assigned at some head $x$
  outside $M$. This head has positive exterior slack even after
  $h$, so some other free exterior edge $xy$ at $x$ is not in
  its list. Its other end lies in $P$, since it either meets $M$
  or belongs to the list at $y$. Take $xy$, trimming lists at
  the ends outside $M$. When $y\in M$ the move restores Hall
  there too. Otherwise the task on $M$ is unchanged.
* If $f$ meets $M$, use an internal response leaving pair
  assignments as in the one-unit lemma, except for the disjoint
  bridge case treated below.

Either produces a waiting-rule position with $u=1$, since Alice
met two demands and the moves decreased by two. All remaining
exterior demands are exact. Thus $q\ge6$ gives an immediate
contradiction, apart from the bridge case.

At $q=5$ the graph on $P$ is complete and all $\Delta_i=2$
there. Every nonempty proper subset has deficiency at most
minus two before $h$, so $M=P$ and **any** remaining internal
response to $f$ restores Hall. Some head has demand at least
two since the graph is [connected](connected.md) and $P$ must
have an exterior edge going outside $P$. Indeed a vertex
incident with one has degree greater than four and slack two.
Choose a free edge at this head within $P$, possible after at
most two deletions. The waiting rule again excludes the four
or more surviving heads.

## The disjoint bridge case

After $h$ the two sides of the exceptional bridge in $M$ are
tight. When blue $f$ uses this bridge, use an internal response
on one side to restore Hall there. On the other side $Y$ the
minimal task of deficiency one remains. This returns to $2N+1$
moves and $N$ remaining demands, with only pairs outside $Y$ and
possibly some unassigned moves.

After $h,f$ there is at most one zero in $Y$. It could only
be the endpoint common to $h$ and $f$. Also $|Y|\ge5$, since
$\Delta_i\ge2$ and the deficiency on $Y$ is at most
$\binom{|Y|}2-2|Y|+2$ after losing these two moves.
No earlier red met $Y$.

Answer every new opening of a paired assignment outside $Y$
by its mate, until blue enters $Y$ or takes an unassigned move.
These splits give no extra incidence inside $Y$, as all edges
touching $Y$ still free at this point were reserved for its task.
On an unassigned blue move initiate the task.

As before we get an internal red saving leaving only assignments,
or two savings contradicting timing, except possibly for a
disjoint bridge with a pendant zero $z$ on the side to repair.
Indeed one can choose the side containing the zero if present,
and an endpoint of positive slack or internal degree at least
two allows an internal reply on that side. In the pendant case
take a single at $z$ and pair off its other remaining incidences.
The residual board on $`Y\setminus\{z\}`$ is minimal of deficiency
one since each new deficiency on $X$ equals the previous one
on $`X\cup\{z\}`$. All its slacks are now positive. In fact only
the neighbor on the last bridge suffered a decrease. That
vertex was on neither $h$ nor $f$, as both met $z$ and the
graph is simple.

Continue the same procedure with the smaller task. There is
no second pendant exception. At the final internal saving the
task still has at least four heads and none has received any
earlier red incidence. The credit at the removed pendant vertex
could reach no surviving head of the task. After the saving
the lists leave three moves unassigned, all exterior since
every spoke is still paired at $v$ or has already split.
At least two heads of the task survive. By the clearing argument
they cannot both receive the required extra while $v$ is
already committed to minus two. This final contradiction
proves the theorem.
