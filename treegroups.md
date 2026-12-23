# The tree obstruction for groups of arbitrary size

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider the same [commitment problem](treecharge.md) after an equal
number of moves. Now Bob specifies disjoint nonempty groups of vertices
and must guarantee a nonpositive final score sum on each one. The set
$U$ is left outside these groups. Assume no initial bonuses, which again
only weakens the required guarantees when discarding nonnegative ones.

Let $P$ contain all endpoints of the red edges, and let $g_j$ count
the specified groups disjoint from $P$ whose sizes are congruent to
$j$ modulo four. No upper bound on the sizes is required. Then
```math
\sum_{u\in U}\deg_R(u)\ge g_1+2g_2+2g_3-2.
```
If the groups are all even, the error term two may be omitted.

## The same induced tree

For any group $i$, let $D_i$ be minus its current score sum and
$l_i$ the parity, either zero or one, of its number of free internal
edges. Again $s_i=D_i-l_i\ge0$. Indeed Alice can preserve the sum by
choosing edges in order of greatest incidence with this group. If
the number of free internal edges is odd, at some point a two-unit
gain must be followed by at most one unit of loss or no response.

The induced-tree lemma therefore holds without change for the graph
whose adjacencies indicate an odd number of free crossing edges.
On a red crossing from a tight leaf, no internal parity changes.
Bob must answer at that leaf. If he takes an internal edge, discard
the leaf as before. If he takes a crossing the same updates of degree
and slack apply.

## The even groups

On the $g_2$ groups use the same multigraph of previously played
blue edges. Their initial internal edge counts are odd and all
initial crossing counts with any other group are even. The component
argument of [the pair case](treecharge.md) applies verbatim. Each
component on $t$ nodes has total deficit at least $2t$, except
possibly a tree with one outgoing blue edge whose deficit is $2t-1$.
Charge these one-unit shortfalls to their destinations.

For a group $Y$ outside this multigraph let $a_Y$ count the blue
edges so charged to it. Then $s_Y\ge a_Y$ since the tree branches
incident to $Y$ would otherwise yield the forbidden induced tree.
For edges charged to uncovered vertices use their blue degrees as
before.

## The odd groups

If $Y$ is an odd group disjoint from $P$, put $b_Y=D_Y-a_Y$. This
is the number of its other blue incidences. If its size is three
modulo four then $b_Y\ge1$. Otherwise $b_Y=0$ would mean there was
no internal play and $l_Y=1$, contradicting $s_Y\ge a_Y$.
Moreover equality $b_Y=1$ implies there was no internal play either,
since an internal blue costs two, and then $s_Y=a_Y$.

For size one modulo four the case $b_Y=0$ similarly gives $s_Y=a_Y$,
since the initial internal edge count was even. Call a group in
either minimum case exceptional.

Between two exceptional groups the remaining number of crossings
must be even. Otherwise these two groups, each with all its charged
branches, would induce a forbidden tree. No branch can touch the
other group by a played edge since its only outgoing edge is charged
to its own group. All its other crossing counts were initially even.

Since a crossing between two odd groups had an odd number of edges
initially, each exceptional group must spend one of its other blue
incidences on every other exceptional group. There can therefore
be at most two exceptional groups. With two, both have size three
modulo four. It follows that
```math
\sum_{Y\text{ odd outside }P} b_Y\ge g_1+2g_3-2.
```
Adding the even-group count with its charges and using the total
score identity proves the theorem.

## Delay

If a commitment must include at least $g$ groups of size not divisible
by four, at most $p$ of these can meet the red support on $p$ vertices.
The bound gives $kd\ge g-p-2$ under a maximum red degree $d$ and at
most $k$ uncovered vertices. Thus one may apply the longer strategy
of [the small-set proof](smallset.md) whenever
$2d\le p-1$ and $p+kd+2<g$. This gives a quadratic delay for linearly
many such groups and fixed $k$. The [separate bound for odd
groups](covergroups.md) uses a different play and does not require
a bound on group sizes either.
