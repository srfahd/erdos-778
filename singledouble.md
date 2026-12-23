# Two adjacent groups of nearest neutral vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Continue [the three-arm argument](singletripod.md). In its
enlarged board $A$ we in fact have $c'<2z$. In particular
there are at least seven unlinked vertices of score two.

Suppose $c'=2z$. Each unlinked vertex of score two then has
a unique nearest neutral vertex in $A$, and each neutral is
chosen by exactly two of them. Otherwise changing one choice
or simply counting would violate the nearest-neutral bound.
Call the vertices making these choices tips and write $w(x)$
for the choice of tip $x$, with distance $r_x$. All distances
below are within $A$. Put
```math
    L=\min_{x,\ u\ne w(x)}
            \bigl(\operatorname{dist}(x,u)-r_x\bigr)
            \quad\text{over tips and neutral vertices}.
```
We have $L\ge1$. Tips $x,y$ with different choices are at
distance at least $r_x+r_y+L$, since a shortest path meets
some neutral which cannot be the choice of both.

## Selecting the tree

Choose $x,u$ attaining $L$, and write $w=w(x)$. Take a
shortest path from $x$ to $u$. Its only possible intermediate
neutral is $w$, by minimality of $L$.

* If the path avoids $w$, join it to shortest paths to $u$
  from the two tips choosing $u$. All three routes between
  tips are geodesics by the distance bounds. As before all
  internal arm vertices have score one and are unlinked.
  Indeed an earlier mark would be reachable from the tip
  without passing through a neutral.

* Otherwise $w,u$ have distance $L$. Join the two arms from
  each pair of tips to its own neutral and connect the two
  neutrals by the intervening geodesic. All routes between
  tips are geodesics, so this is an isometric tree, meaning
  that it preserves all distances in $A$. The connector has
  no internal neutral. If it contains a mark inside, truncate
  at the first one from $w$, retaining the two tip arms at
  $w$. This gives a three-arm tree with the same distance
  property. Otherwise keep the full four-arm tree.

Thus the chosen tree $T$ is isometric and in particular
induced. The ends have score two after a permitted spoke
sweep. If an end of the truncated tree is a linked mark take
its spoke first. Every vertex of degree two on $T$ has score
one, and every vertex of degree three has score zero.
At least two of the three arms in the smaller trees and all
four in the larger are ordinary tip arms, from a tip to its
unique nearest neutral.

A vertex on an ordinary tip arm other than the neutral
endpoint has no linked neighbor in $A$ by the
[arm property](singletripod.md#three-arms). It has no
neutral neighbor in $A$ outside the tree either, since
that gives another neutral at most as close to its tip
as its chosen one.

## Orienting the moves

In the three-arm case play as before, sending from the ends
inwards to the central neutral. In the four-arm case choose
a final edge anywhere on the connector between the two
neutrals. On each side send towards its endpoint, then take
the final edge. Each vertex sends once, after receiving all
its incoming messages, except the central vertex in the
first case or the ends of the final edge in the second.
Here sending means playing the edge towards the center or
final edge in red.

As before, when previous blue replies have hit the senders,
the next sender reaches score three. Each vertex receives
exactly its internal degree in red incidences, and all prior
answers at other senders miss that vertex. On the final
move two vertices reach three. We use the same last attack
at any $y$ missed when first reaching three. Keep the notation
$m=|C|,B=B_C,k=k_C$ of
[the component estimate](singletripod.md#bounding-the-cost).
The component $C$ contributes to $Q$ at most
```math
                e(C)-\sum_{i\in C}(\Delta_i+2)+B+k,
```
and to $d'$ the same without $k$. We shall again show that
the former is nonpositive and the latter negative.

## The subtree of counted senders

We claim
```math
                 B\le m+3,\qquad B+k\le m+6.
```
Assume $B\ge2$ and let $H$ be the smallest subtree of $T$
containing all counted senders. Write $a$ for its number of
edges, $p$ for its number of leaves and $N=a+1-B$ for its
number of vertices other than counted senders. Each leaf
is a counted sender and $2\le p\le4$.

Every tree in $A$ joining the $p$ leaves has at least $a$
edges. For two leaves use their distance, and for three use
half the sum of their distances. For four, $H$ has two
vertices of degree three separated by $l\ge1$ edges.
The three ways of pairing leaves give sums of two path
lengths $a-l,a+l,a+l$. In any tree joining them, reduce
to the minimal subtree of size $a'$ on these leaves. These
leaves still have degree one when joined by their respective
blue edges into $C$, as in both constructions below.

Its three sums likewise have values $a'-l',a'+l',a'+l'$
with $l'\ge0$, allowing a single degree-four vertex.
Indeed one pairing avoids the connector, the other two
traverse it twice. As the distances can only increase, the
average of the smallest and largest sums gives $a'\ge a$.
A four-arm star, with $l'=0$, even has $a'\ge a+1$.
This also gives the general lower bound if a terminal
is internal, by adjoining a zero-length edge there.

Join the $p$ leaves by their blue edges into $C$ and a
spanning tree on $C$. Thus $a\le m-1+p$. If $p=4$
then both vertices of degree three lie in $H$, as does the
entire connector, so $N\ge2$ by the choice of final edge.
Hence $B=a+1-N\le m+3$ in all cases.

When $k>0$, join the $p$ leaves by way of $y$ as in
[the previous bound](singletripod.md#bounding-the-cost).
Using the $k$ edges from $y$ and $m-k$ more in $C$, and
keeping only the paths to $y$ from these leaves via their
blue contacts, gives
```math
          a\le m-k+2p,\qquad B+k\le m+2p+1-N.
```
For two leaves this suffices. For $p=3,4$ the only concern
is equality with $N=0,2$ respectively. Equality requires
the joining tree to use $p$ distinct edges at $y$, so it
is a subdivided star there. For four leaves this contradicts
the strict improvement just proved. For three leaves,
equality means all three distances in the joining tree
are the original distances. As $y$ is on every joining
path, it therefore lies on shortest paths between all
three pairs in $A$. Since $y$ itself lies in the isometric
tree $T$, it belongs to $H$. This contradicts $N=0$ since
$y$ is not a counted sender.

## The remaining sizes

For $m\ge6$ use $e(C)\le\sum_{i\in C}\Delta_i$ as before,
giving a contribution to $Q$ at most $6-m$ and to $d'$
at most $3-m$.

For $2\le m\le5$ the bound for $d'$ is
$\binom m2-4m+m+3<0$. The bound for $Q$ is
```math
             \binom m2-4m+\min(2m+3,m+6),
```
giving $0,0,0,1$. In the last case equality requires
$B+k=11$ and hence $p\ge3$, since for two leaves the
second estimate gives at most $m+5$. With at least three
leaves some counted sender lies on an ordinary arm outside
its neutral endpoint. Its blue reply cannot hit a neutral
or linked vertex, and thus $\Delta_i\ge3$ somewhere in
$C$. This improves the bound by one.

Finally if $m=1$ all $B+k$ indicated vertices of $T$ are
distinct and pairwise within distance two through the single
vertex in $C$. Thus they lie in a star of $T$ and number at
most four. This gives a nonpositive contribution to $Q$.
For $d'$ only $B=4$ needs attention. The full star then
contains a counted sender on an ordinary arm, again giving
$\Delta_i\ge3$ and strict negativity.

The same [last attack](singledistance.md#four-cuts)
contradicts strictness. Hence equality $c'=2z$ is impossible.
Together with $c'\ge z+3$ this gives $z\ge4$ and $c'\ge7$.
