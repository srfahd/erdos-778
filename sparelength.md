# How long a spare must survive

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [residual game](twoactive.md) with its two strategy
hypotheses. Call the position critical. Suppose there is a
critical position outside the two-center family, and choose one
having the fewest free edges $2r$. Then $r\ge8$ by the
[finite classification](twoactive.md).

**Lemma.** On any set of $2j$ edges, give $j$ edges to each color
and update the initial scores accordingly. If the remaining game
is critical, then
```math
                         5j\ge r-1
```
provided $0<j<r$. In fact, if $L$ is the ordinary side of the
remaining two-center family then
```math
               \sum_{i\in L}a_i\ge |L|-1,
```
where $a_i$ counts the removed edges touching $i$.

Indeed minimality forces the remaining graph to be the classified
family apart from isolates, with $|L|=r-j$. Each untouched vertex
of $L$ is a vertex of degree two and score zero in the original
game. Two such vertices have the same neighbors, contrary to
[the contraction theorem](contraction.md) for a smallest
counterexample. This proves the incidence bound, and
$\sum_L a_i\le4j$ gives the numerical bound.

## A bound using the deficiency

With $D$ the [original deficiency](incidence.md), one also has
```math
                        3j\ge r-D-3.
```
In particular for deficiency two both $j\ge (r-1)/5$ and
$j\ge (r-5)/3$ are necessary.

Write $u$ for the number of removed blue incidences at vertices
in $L$. Let $X$ consist of the two remaining centers and all
vertices of $L$ not incident to a removed blue edge. Its deficiency
on the remaining board is minus two since each ordinary vertex has
slack two and two center edges, and the center slacks sum to two.

Restoring the removed moves adds one to the deficiency on $X$ for
each restored red incidence there, plus one more for each restored
red edge internal to $X$. It subtracts one per restored blue edge
meeting $X$. There are at least $|L|-u-1$ restored red incidences
there, since at most one ordinary vertex is untouched. Blue edges
meeting $X$ must touch a center and hence number at most $2j-u$.
Thus
```math
 D\ge -2+|L|-u-1-(2j-u)=r-3j-3.
```

## Consequences for replies

Consider Bob's possible second-player strategies for a strict win
and Alice's possible second-player strategies preventing a heavy
win. We allow all such strategies.

* They cannot use opposite orders of the same two initial moves,
  with the same final colors of those two moves. Otherwise the
  remaining position would be critical with $j=1$, impossible.
  More generally the same obstruction applies whenever prefixes
  of these two strategies produce identical colored sets at the
  end of round $j$ with $0<5j<r-1$.
* In particular take any pair of distinct edges $e,f$. If Bob can
  answer red $e$ by blue $f$ for his strict objective, then on
  the resulting board Bob **playing first** forces a heavy win.
  Dually if Alice can answer blue $f$ by red $e$ for her objective,
  then Alice playing first on that board can prevent a strict win.
  These follow by determinacy. Drawing arrows between red and blue
  copies of every edge for these permitted replies gives a directed
  bipartite graph with positive outdegrees and no two-cycle.
* Let either strategy take a prescribed opening as an extra move
  and play it against any of the opposite strategies by the
  [exact spare rule](criticaltime.md#a-prescribed-red-edge).
  At round $j$ the simulated second player may ask for the spare
  only if $5j\ge r-1$. Indeed the actual play has just completed
  $2j$ moves. Crediting that request in the simulation gives
  the identical colored sets before a replacement is made.
  This reasoning applies to every request for the spare,
  even after replacements. The request ending the simulation
  satisfies the bound trivially.

These are restrictions on a minimum counterexample, not an
exclusion of directed cycles of length four or more.
