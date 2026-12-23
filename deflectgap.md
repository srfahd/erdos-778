# A single repeated red endpoint after three rounds

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [independent commitment test](gapmatching.md) with
four pairs, bound three and odd $m\ge13$. Consider the
ordinary [matching defense](gapmatcheven.md) after
```text
01/02 34/35 67/14
```
where each pair of moves lists red first. Even from here
Bob might wish to change the pairs, or to use either 02 or
35 as the opening of a different core.

**Proposition.** Alice can now prevent every commitment
of the stated type. She needs only one repeated red endpoint.
No core, pair or singleton is prescribed. This result is
specific to the indicated opening.

## Play

Take **18**. Use fresh endpoints from now on with the
following exceptions.

* If the reply is 15, take **29**.
* If the reply is 48, take **59**. Against 13, 15 or 45
  on this move, take **2a** next, with $a$ fresh.

Continue to eleven reds if possible. Each red after 18
must miss all previous reds. The prescribed exceptions
use only named vertices and a fresh endpoint. When two
fresh endpoints are unavailable, use the last fresh
vertex if there is one, with any endpoint missed by red.
Otherwise keep the reds disjoint from all earlier reds
for as long as possible. We justify this fallback below.
Eleven reds require at least ten exterior vertices. If
Alice runs out of legal disjoint edges after $s\le10$
reds, the vertices missed by red form a blue clique.
A prospective core contains at most $s$ vertices met
by red, counting at most two on the path through 1.
Thus it would contain at least $m-s\ge3$ vertices of
the blue clique, precluding even a later commitment.

We test each prefix ending in a bold move, assuming that
all further reds through the possible commitment use two
fresh endpoints. The only possible next blue edges under
that assumption are among the ones causing the next
exception. In particular no commitment can precede that
exception, as the table below also checks.

## Necessary conditions for the finite test

For each prospective number $s\le10$ of rounds fix all red
edges and the blue edges of the specified prefix. Complete
the position with a candidate exterior of nine vertices,
pairs $1,\ldots,4$, singleton $v$ and further blue edges.
Exactly one blue and no red must lie within the core.

At commitment, omit the core blue. Write $d_i$ for each
pair sum, $d_v$ for the singleton score, and call rows at
score one tight. Let $t$ count these rows, $z$ count
those with the link to $v$ occupied and $a_i$ count those
with exactly one free link to pair $i$. Let $l_i$ be one
if the edge within that pair is free and zero otherwise.
Write $\Delta$ for the sum of absolute values of negative
row scores.

Each bound must hold already, by the
[maximum-incidence argument](gapmatching.md).
A red in a tight row forces a blue in the same row.
By playing the single remaining link at $i$ in each of
the $a_i$ rows, then taking the pair edge if free, Alice
can gain $a_i+l_i$ there. A separate attack takes the
remaining links at $v$ in tight rows. Hence
```math
        d_i+a_i+l_i\le0,\qquad d_v+t-z\le3.
```
Each tight row has an odd number of occupied links, so
$\sum a_i\ge t-z$. The total score over pairs, singleton
and rows is two. Thus
```math
     \Delta+\sum l_i\le d_v+z-2.
```
If $v\ne1$, then $d_v+z$ is at most twice its red
degree, hence at most two. If $v=1$, its score is at
most one by blue 14, and a tight row touching it by
a played link must do so in red, as the only repeated
red endpoint is 1. Thus $z\le2$. In particular $v$
has a red edge and at most one pair edge may be free.

This also justifies the fallback. The exceptions occur
early enough that the fresh choices are available. At any
possible commitment at most $9+s+\Delta+2\le22$ vertices
have been touched. These include the exterior, the core
rows with a red link, the rows with a blue but no red
link, and the opening endpoints. Equality would require
$s=10$, $\Delta=1$ and all red edges crossing. Then
$v=1$, $d_v=1$, $z=2$, $t\le4$ and all four pair edges
are occupied. Thus at most five of the ten blues cross.
The row sum would be at least five, whereas it equals
$t-\Delta\le3$. Hence a commitment can touch at most 21
vertices. As soon as Alice uses the fallback every vertex
has been touched, excluding all further commitments.

These inequalities allow the following early rejections.

* Before adding the further exterior blues use $z_0$,
  counting rows with score **at least** one and an occupied
  link to $v$, and current quantities $d_v^0,\Delta_0$.
  Each additional blue decreases $d_v^0$ by one if it
  could increase $z_0$. Negative row costs cannot decrease.
  Thus $A=d_v^0+z_0-2-\Delta_0$ bounds the number of free
  pair edges at commitment plus any increase in negative
  row costs. In particular $0\le A\le1$ is necessary.
  Reject a further blue at a row when its score is less
  than $1-A$. If that score is already negative the blue
  adds a unit to the negative cost and $A=0$.
* After deciding all pair edges, in $a_i$ count just
  tight rows other than row 1. Each such row has only one
  red and no blue. The sum of the positive parts of
  $d_i+a_i+l_i$ must be at most twice the number of blues
  still to assign. Each blue can reduce it by at most two,
  by its pair incidences and possibly by ending one tight
  row.

## Enumeration and residual game

The [verifier](deflectgap.cpp) chooses the exterior subset
of the vertices named in the prefix. Each later red must
have one or two exterior endpoints. Up to renaming these
fresh edges and their ends only the number with both
endpoints exterior matters. Add new vertices to the
exterior as needed, and retain one additional core
vertex. This suffices since at most one core vertex having
no red can receive any blue crossing, by $\Delta\le1$.
If not already present, allow one unrestricted core blue
at any time. Its endpoints are immaterial to the outside
scores.

Try every possible singleton and pairing, deciding which
pair edges are blue before assigning the other exterior
blues in all combinations. For chronology, keep the set
of later reds already played. To play another of these
reds, there must be a blue not incident with any later
red still to come, including that next one. Count eligible
additional blues, including any needed core opening, and
require strictly more than the size of the set. All
earlier additional blues are included in this count.
Try every ordering by this subset recursion.

For a proposed commitment use one coordinate per pair,
one for $v$ and one per row. Each free outside edge is
a move with the corresponding two incidences. Use the
[parallel cancellation and local checks](forcedpairs.md#bounding-the-remaining-game-in-terms-of-the-excess-alone).
Cancel duplicate moves in twos. This preserves Bob's
ability to guarantee all ceilings. Bob can split the
removed moves, and in the other direction Alice can
answer a simulated blue on such a pair with its mate.
Any pairs unused at the end of the smaller game can be
finished with at least one red in each. In each remaining
untouched row this leaves a single move at $v$ with an
automatic row bound. These moves too can be canceled
in twos, leaving at most one since $m$ is odd.

On this small graph use minimax with all red choices
and every possible reply. The code also rejects a vertex
of negative remaining allowance, an edge joining two
vertices without allowance, or any vertex with fewer
units than the number of its neighbors without allowance
plus its own loop if present. Indeed a red edge between
two vertices at their ceilings cannot be answered at
both. To test the last condition take the edges to those
neighbors in turn, forcing replies at them, then take
the loop if present. None of those replies could hit a
different such neighbor or the tested vertex.

Run with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 deflectgap.cpp -o "$work/deflectgap"
"$work/deflectgap"
```

Here are counts passing the residual test among candidates
entering it. Omitted values of $s$ have no candidates
entering the test. The last column collects every
remaining possibility for the first additional blue, by
excluding moves meeting any later red.

| Suffix from 18 | $s=5$ | $s=6$ | $s=7$ | $s=8$ | $s=9$ | First blue |
| --- | ---: | ---: | ---: | ---: | ---: | --- |
| 18 | 0/12 | 16/196 | 0/2232 | 0/3864 | | 15, 48 |
| 18/15 29 | | | 0/16 | | | none |
| 18/48 59 | | | 24/1412 | 0/11396 | 0/7584 | 13, 15, 45 |
| 18/48 59/13 2a | | | 0/142 | 0/1176 | 0/356 | none |
| 18/48 59/15 2a | | | 0/108 | 0/1100 | 0/356 | none |
| 18/48 59/45 2a | | | 0/10 | 0/476 | 0/356 | none |

Thus at every surviving first blue Alice can immediately
change her fresh continuation as prescribed. This proves
the proposition.
