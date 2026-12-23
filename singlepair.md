# An exterior assignment with two choices per vertex

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Assume [the residual strategy hypotheses](incidence.md) with
maximum deficiency two and a vertex $v$ of score minus four.
Let $O$ consist of the other active vertices and suppose
```math
          \Delta_i=s_i+2-\mathbf1_{i\sim v}\ge2
                   \quad(i\in O,\ b_i>0).
```
Use [the notation for spokes](singlepressure.md).
We give a necessary condition involving only pair assignments
after deleting one exterior edge. It does not impose an upper
bound on the number of vertices of score two.

For any exterior edge $h$ consider the graph $F$ of exterior
edges other than $h$. Assign any of its edges to their endpoints,
with no edge assigned twice. Require each vertex to have an
even number $2k_i$ of edges assigned to it. Write $u_i$ for the
number of incident edges assigned to other vertices. Call vertex
$i$ exposed if $k_i<b_i+s_i-1$.

**Theorem.** For at least one choice of $h$ no such assignment
can satisfy both
```math
     k_i\ge b_i-1\quad(i\in O),\qquad
     u_i+\mathbf1_{\{i\sim v\text{ or }i\in h\}}\le1
                  \quad(i\text{ exposed}).
```
In particular **some exterior demand is at least two**.
Indeed otherwise one can take the empty assignment for every $h$.

## The interrupted simulation

From [the departure proof](singlefinish.md) we know that any
strict second-player strategy for Bob must follow this rule.
If Alice opens on a spoke to a vertex of positive demand in $O$
when possible, otherwise any spoke, and continues on spokes,
Bob answers on spokes until all have been used. This rule
does not require the exterior test of that theorem. The bound
$g\le2$ used there already follows from the cost of a first
blue departure when $g\ge3$, independently of the test.

Fix such a strategy $\sigma$ of Bob and a second-player strategy
$\tau$ of Alice preventing a heavy outcome. Start game I with
the prescribed red opening and play against $\sigma$. Feed the
blue moves to $\tau$ in game II, where the opening stays free.
Use [the exact spare rule](criticaltime.md#a-prescribed-red-edge).
While the spokes last in I copy the red responses on spokes.
Whenever the spare itself is requested, replace it in I by a
free spoke if one remains.

At some such step, possibly just after the last blue spoke
in I, the response from $\tau$ must be an exterior edge $h$.
Indeed, otherwise the last blue spoke elicits the spare itself,
and the two games agree exactly after the entire star. The
opposing strategies now give an immediate contradiction since
the score at $v$ is fixed at minus four, so strictness implies
a heavy outcome.

Stop the copying at this response. In I we have equal numbers
of red and blue spokes, no exterior move yet, and Alice to play.
In II the blue spokes are the same, one red spoke is missing,
$h$ is red and Bob is next. Give Bob in II one more spoke,
available by parity. Prefer a spoke to an end of $h$ still free
in I. Now in I have Alice finish the sweep, her first choice
being a spoke to the other end of $h$ if still available in both
games. The compulsory replies apply throughout. In particular
**at each end of $h$ any spoke blue in I is also blue in II**.
Indeed at most one spoke to these ends could still be free in
both games after the extra blue, and Alice takes it in I.

## A projected attack

Suppose an assignment exists for this $h$. Pair off its lists
separately at each vertex. Write $F_0$ for the remaining edges
of $F$. This set has odd size since the original exterior had
even size. In II all free moves outside $F_0$ are the listed
pairs and an even number of spokes, which we also pair.

Project $\tau$ to a first-player strategy on $F_0$. Whenever
it opens an omitted pair in II, answer with the mate and ask
it to move again. After $F_0$ fills on red, Bob can split any
remaining pairs exactly by opening one, answering every fresh
pair by its mate and renewing on capture of his outstanding
mate. This gives a genuine outcome against $\tau$. The star
has two more blues than reds, hence $v$ finishes at minus six.
Some $i\in O$ must finish at six or more, since otherwise the
outcome would be heavy. Its upper bound
```math
 s_i+l_i-2k_i=2(b_i+s_i+1-k_i)
```
makes $i$ exposed.

In I Alice now plays this projected strategy on $F_0$, splitting
all listed pairs and conceding $h$ to blue. These instructions
suffice by [monotone interleaving](adaptive.md#1-a-stronger-game)
with colors exchanged. In particular if blue takes $h$ early
Alice passes virtually, taking a real red spare. The comparison
below uses the simulated terminal coloring with $h$ blue.

Every exterior vertex has at least $k_i\ge b_i-1$ red
incidences, giving a floor of minus four. The same floor holds
at $v$. Compare to II with the identical play on $F_0$. At the
exposed high vertex the pairs on its own list contribute the
same in both games. Pairs on other lists can cost at most
$2u_i$ points. The spoke and $h$ together can cost at most
two if either occurs, by our choice of spokes. Thus its score
is still at least four. This contradicts $\sigma$.

## A local obstruction

Set
```math
 C=\{i\in O:s_i\ge1,\ b_i+s_i\ge2\},\qquad
 W=\{i\in O\setminus C:b_i\ge2\}.
```
At least one of the following holds.

* Some $i\in C$ with $b_i\ge2$ has at least $\Delta_i+2$
  neighbors in $C$.
* Some nonempty $X\subseteq W$ satisfies
  $e(X)+e(X,C)\ge 4|X|$. Therefore $e(X,C)\ge2|X|$.

In particular some vertex of demand at least two has at
least two neighbors in $C$.

Indeed set $k_i=\max(0,b_i-1)$ everywhere. The exposed
vertices are precisely $C$. If the first case fails, even
after deleting $h$ there are at least $2k_i$ edges from
each $i\in C$ to vertices outside $C$, by the definition
of $\Delta_i$. Use these for the lists in $C$.

Every vertex of $W$ has score zero and no spoke by
$\Delta_i\ge2$, hence exterior degree $2k_i+4$. If the
second case fails, after excluding all edges meeting $C$
and deleting $h$, the number of moves incident with any
nonempty $X\subseteq W$ is at least
```math
          \sum_{i\in X}2k_i+4|X|-e(X)-e(X,C)-1
                     \ge\sum_{i\in X}2k_i .
```
Hall supplies all remaining lists, and $u_i=0$ on $C$,
contradicting the theorem. Finally $e(X)\le2|X|$ for
$X\subseteq W$ by the original deficiency bound on
$`X\cup\{v\}`$.
