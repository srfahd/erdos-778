# Three geodesic arms to a common neutral vertex

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the single-vertex conditions and marks](singlegeo.md).
Write $c$ for the number of unlinked vertices of score two.
An exterior vertex of score zero is called neutral.

**Theorem.** We have $c\ge6$. More precisely, there is a
connected induced exterior graph $A$ with $c'$ unlinked
vertices of score two and $z$ neutral vertices such that
```math
                c'\ge z+3,\qquad c'\le2z.
```
All its vertices have nonnegative score. Every linked
vertex there is a mark. Each unlinked vertex of score two in $A$
has at least one nearest neutral vertex in $A$, and no
neutral vertex is nearest for three of them.

## The enlarged board

Use the connected minimal failed test board of
[the exterior test](singlegeo.md#the-exterior-test),
with all original exterior edges restored. For this
initial set we have
```math
     2(c'-z)-\delta\ge5,\qquad
     \delta=\sum_{i\in A}\Delta_i-e(A)\ge0.
```
If a nonempty set $Z$ of positive original demands outside
$A$ in the exterior satisfies
```math
             e(Z)+e(Z,A)\ge\sum_{i\in Z}(\Delta_i+2),
```
add it to $A$. We may take $Z$ connected by additivity,
and it must meet $A$ by an edge since
$e(Z)\le\sum_{i\in Z}\Delta_i$. Each added vertex has
nonnegative score by assumption on the slacks. Any linked
vertex among them has score one by
[the sweep restriction](singledistance.md).

The value of $\delta$ decreases by at least $2|Z|$, so
the first inequality persists. Continue until no such
$Z$ remains. In particular $c'\ge z+3$ in the final $A$.

The [propagation lemma](singlegeo.md#a-propagation-lemma)
still applies. Indeed the only use of $\delta\le1$ was to
ensure that any nonempty $Z$ of still demanded vertices
outside $A$ contributes at most minus one. This now follows
from the stopping rule. Thus every shortest path in $A$
from an unlinked vertex of score two to any other mark
contains a neutral vertex inside, as otherwise its prefix
to the first other mark gives the forbidden path.

## Three arms

Suppose some neutral $w$ is a nearest neutral in $A$ for
three distinct unlinked vertices of score two. Take shortest
paths to $w$ from the three vertices. The union of any two
is a geodesic. Indeed every shortest path between their
starts passes through a neutral vertex and is thus at least
as long as the route through $w$.

These paths form an induced tree with three arms. Each
internal vertex of an arm has score one and is unlinked.
In fact no vertex of an arm except $w$ can have a linked
neighbor in $A$. Such a neighbor would be a mark reachable
from the start in at most its distance to $w$, whereas
passing through a neutral vertex first needs another step.

Use a compulsory sweep. The tree is unchanged, since
$w$ too is unlinked. Indeed every neutral in $A$ has
positive original demand, so the slack condition excludes a
spoke there. Alice takes the edges on each arm in turn,
from its tip towards $w$. Call the end farther from $w$
the sender of that edge. We claim every blue reply must
hit its sender. Consequently it misses all unprocessed
vertices since the tree is induced and the edge just crossed
is taken. Each sender reaches three, and so does $w$ on the
third arrival. Missing one of these scores will give the
final attack.

## Bounding the cost

Suppose the previous replies hit their senders, and the
last blue move $h$ misses $y$, a sender just reaching
three or $w$ on the final arrival. Use the same sets
$X,U,Z,C$, component charges $B_C,k_C$ and deficiencies
$d'(X),Q(X)$ as in
[the path attack](singlegeo.md#the-attack-after-a-missed-reply).
The same bound holds. Each earlier blue move has a distinct
sender, and when its sender belongs to $U$ its cost is still
covered by that sender's red move. Thus $Z$ contributes at
most minus one if nonempty, we pay one for $h$, and each
component $C$ contributes at most
```math
          e(C)-\sum_{i\in C}(\Delta_i+2)+B_C+k_C
```
to $Q(X)$, or the same without $k_C$ to $d'(X)$.

Set $m=|C|$, $B=B_C$, $k=k_C$. The $B$ senders outside
$U$ whose blue replies went to $C$ are distinct vertices
of the arms, excluding $w$. We claim
```math
                    B\le m+2,\qquad B+k\le m+6.
```
For each occupied arm take the counted sender farthest
from $w$. If there are two or three occupied arms,
$B$ is at most the sum of their farthest distances from
$w$. This sum is a lower bound for the size in edges
of any tree in $A$ connecting the selected senders.
For two use their distance, and for three use half the
sum of the three pairwise distances, since each tree edge
is on at most two of the connecting paths. If there is
just one occupied arm instead select the two extreme
senders. Their distance plus one bounds $B$, including
when they coincide.

Use a spanning tree of $C$ and the blue edges from
the selected senders into $C$. Its size is at most $m+2$,
or $m+1$ for one occupied arm. This proves the first bound.
For the second assume $k>0$. Use instead the $k$ edges from
$y$ to $C$ and attach the remaining vertices of $C$ by a
forest of $m-k$ edges. In connecting the selected senders
via $y$ at most one edge at $y$ per selected sender is
needed. Thus at most $m-k+6$ edges suffice, or $m-k+4$
for one arm. The bounds also hold with no occupied arm.

For $m\ge6$ the original Hall bound on $C$ gives a
contribution at most
```math
                -2m+B+k\le 6-m\le0
```
to $Q(X)$, strictly negative without $k$ for $d'(X)$.

For $m\le5$ the contribution without $k$ is at most
$\binom m2-4m+m+2<0$. Including $k$ it is at most
```math
          \binom m2-4m+\min(2m+2,m+6),
```
which for $m=1,2,3,4,5$ gives $0,-1,-1,0,1$.
Equality in the last case requires $B+k=11$ and hence
$B\ge6$. At least one counted sender is then at distance
at least two from $w$, as only three senders could have
distance one. Its blue reply cannot have hit a neutral
vertex, since that would shorten the distance from the
start of its arm to a nearest neutral. Nor can that
reply hit a linked vertex by the arm property. Thus at
least one vertex of $C$ has slack $\Delta_i\ge3$, improving
the bound to zero.

After including $h$ this gives $d'(X)\le0$ and $Q(X)\le1$
for every nonempty $X$. Taking an edge at $y$ into the
smallest positive set for $Q$ if present now gives
[the attack](singledistance.md#four-cuts), a contradiction.

Consequently any choice of one nearest neutral per unlinked
vertex of score two in $A$ uses each neutral at most twice.
This proves $c'\le2z$. Together with $c'\ge z+3$ this gives
$z\ge3$ and $c\ge c'\ge6$.
