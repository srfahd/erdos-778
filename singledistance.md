# Separation of high vertices after a compulsory sweep

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Assume [the same conditions](singlepair.md) on the incidence
game. Call the neighbors of $v$ linked, and all other exterior
vertices unlinked. Consider all sweeps of the star starting on
a spoke to a vertex of positive demand when possible. Bob plays
by any fixed strict second-player strategy.

**Theorem.** After every such sweep all exterior scores are
at most two. In the subgraph induced by the vertices then of
positive score any two scores of two are at distance at least
sixteen.

These statements are about the initial scores of the completely
unplayed exterior game, with spokes already counted. They imply
the following restrictions on the original exterior graph.

* No linked score of two has positive demand. There is at most
  one linked score of two, and if present its spoke must be the
  first blue answer.
* Mark the unlinked vertices of score two and the linked vertices
  of score one and positive demand. Join marks if they have an
  exterior path of length at most fifteen with all internal
  vertices unlinked and of positive score. The resulting graph
  is a matching, with all its edges between linked vertices.
  On opening at one end of any such edge the forced answer is
  at its other end.

Indeed, the [compulsory sweep](singlepair.md#the-interrupted-simulation)
gives Alice any allowed red opening, a blue spoke in answer
and every second choice on spokes thereafter. Thus any linked
score of two of positive demand can be raised to three.
The same is true without that demand if no linked demands
exist, or if the first blue answer misses the vertex when
there is one. For the second assertion note that each red
spoke to a linked mark promotes it to two. Alice can take
any two by starting at one and immediately taking the other,
unless Bob's first answer preempts the latter. An unlinked mark
is already at two independently of the sweep.

## Four cuts

Alice starts the exterior game, with $v$ fixed at minus four.
It suffices for her to attain a score of four somewhere and
a floor of minus four everywhere. As in
[the path argument](pathseven.md#preparing-the-last-attack),
suppose after at most four complete exterior rounds there is
a vertex $y$ of current score three. Each other vertex requires
at most $\max(0,b_i-1)$ red incidences in the exterior for
the floor, with credit also for any already red spokes.

For a set $X$ of $m>0$ other vertices still requiring positive
demand, the current deficiency for the floor satisfies
```math
 d'(X)\le e(X)-\sum_{i\in X}(\Delta_i+2)+4
           \le\min\left(-2m,\binom m2-4m\right)+4.
```
Here the original deficiency on $`X\cup\{v\}`$ is at most two,
so $e(X)\le\sum_{i\in X}\Delta_i$. Each red move can only help
while each blue move costs at most one. These inequalities give
$d'(X)\le0$ and $Q(X)=d'(X)+\deg_X^{\rm free}(y)\le1$,
using simplicity for $m\le3$ and the other bound thereafter.

As $y$ has odd free degree, Alice takes a free edge at $y$.
She chooses its other end in the smallest positive set of $Q$
if one exists. Such a set has a free neighbor of $y$ by the
bound on $d'$ and is contained in every positive set by
supermodularity with $Q(\varnothing)=0$. This gives Hall at
the new target of four at $y$ and the floor elsewhere. Indeed
the deficiency for $y$ alone was one, now zero, and including
$X$ adds at most $Q(X)$, improved by two if the chosen end
belongs to $X$. Splitting an assignment meets both targets.

Immediately after the sweep the highest possible score is three
by [the initial bound](upperhall.md), and the attack excludes
three. If the distance claim fails take a shortest offending
path in the positive graph. Its ends are at two, its internal
vertices at one, and it has no chord. Cut a middle edge in red.
The two pieces have the same form, counting a singleton as
having score three. Blue misses one entire piece since the
only edge between the pieces has already been used. Continue
on such a piece. The number of vertices falls to at most half,
rounded up, at each step. Within four rounds we reach the attack
above, a contradiction.
