# Removing four-vertex components after a repeated red endpoint

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [independent transfer test](gapmatching.md) with
bound three and **even** $h\ge4$. Suppose Bob can commit
when the red edges form a matching except possibly for
one vertex $r$ in two red edges. If $r$ exists assume it
has also met blue.

**Proposition.** Apart from at most four exterior pairs,
all pairs form isolated four-vertex components of the
colored graph. Each component consists of two disjoint
red edges and two blue edges joining them. The blue edges
may share an endpoint.

The proof concerns the colored position at commitment.
It does not assume Bob fixed the pairs earlier.

## Tight rows and the possible extra unit

Call the last exterior vertex $v$. As in the
[one-repeat test](deflectgap.md#necessary-conditions-for-the-finite-test),
a row comprises the crossings at one core vertex. There
are $t$ tight rows, of score one, of which $z$ have the
link to $v$ occupied. Write $a_i$ for the number of tight
rows with a single free link to pair $i$, and $a=\sum a_i$.
Let $l_i$ indicate a free edge within pair $i$, write
$d_i,d_v$ for the pair and singleton scores and $\Delta$
for the absolute sum of negative row scores. The earlier
argument uses only that rows have odd size and gives
```math
 e_i=-d_i-a_i\ge l_i,\qquad d_v+t-z\le3,\qquad
 \sum_i e_i+\Delta+a-(t-z)=d_v+z-2\le1.
```
Here $a-(t-z)$ is nonnegative and even by row parity.
So $a=t-z$. Each tight row missing the link to $v$ in
its played set has exactly one odd count among its
played links to pairs. All counts in any other tight
row are even. Call the $a$ occupied links at these odd
counts **marked links**. A marked link need not be red.

Alice can finish the $a$ rows leaving the pair sums
exactly $-e_i$. In each start on the remaining link of
the marked pair. Until Bob takes the link to $v$,
answer a blue opening of two links at one pair by the
mate. The replies stay in the row. When Bob takes the
link to $v$, finish the remaining complete pairs of
links starting with those at the current upper bound,
forcing same-pair replies. If some other pairs have
not yet reached their upper bound because of marks
in later rows, use the following rule for them as well.
After opening any complete pair, if Bob instead opens
another complete pair, take its mate immediately. Repeat
until Bob closes the outstanding pair. This works even
when a pair has an extra unit of slack.

Let $E$ denote the pair with $e_E=1$, if present.
There is at most one.
Between distinct pairs the count of played edges is
even except possibly on one link of pairs involving $E$.
If $l_E=1$ there is no exception. Indeed cancel parallel
moves in twos as in the
[residual game](deflectgap.md#enumeration-and-residual-game).
An odd count leaves one move between the two pair
coordinates. Such a move cannot join two coordinates
already at their bounds. At $E$ the number of such
neighbors plus the loop indicator cannot exceed one.

A balanced row with one red and one blue reaching
distinct pairs must therefore meet $E$. Otherwise,
after the cancellations, Alice takes the remaining
link to one of the two saturated pairs. The forced
reply there misses both the other pair and the row,
so taking the remaining link to the other pair forces
an impossible reply in both places. If $l_E=1$, the
row cannot even meet $E$ and another pair in this way.
Take the single link to the other pair first. Bob
cannot touch $E$ on his forced reply. Now take the
link to $E$ in that row. The reply must stay in the
row, leaving $E$ at its bound with its own edge free.

## Counting the exceptional pairs

Make a multigraph on the pairs, using the played edges
between distinct pairs. For pair $i$ let $g_i$ be its
degree. Let $b_i$ count its played links to rows and to
$v$ **other than marked links**. Put $\rho_i=1$ if the
pair contains $r$, zero otherwise. Since the pair has at
most $2+\rho_i$ red incidences, its total colored degree
is at most $4+2\rho_i+a_i+e_i$. Subtracting the internal
edge and the external links gives
```math
                 g_i\le2+2\rho_i+e_i+2l_i-b_i.
```
Call $E$ and the pair containing $r$ distinguished,
when present. They cannot both occur, as $E$ requires
$d_v+z=3$ and hence $v=r$.

Consider components of the multigraph without a
distinguished pair. They are isolated vertices or
two vertices joined by two edges. Give each marked
link weight one for red, two for blue. Give every
other link to a row or to $v$ weight one half, except
that a red and blue in a balanced row meeting the same
pair both get weight zero.

* An isolated vertex needs weight at least one.
  Its occupied internal edge contributes two in absolute
  value, so without a marked link at least two links of
  nonzero weight are needed.
* In a two-vertex component both $b_i$ vanish. With no
  marked link, the own edge of each pair is canceled
  by the two edges between pairs, and the colors give
  precisely a four-vertex component as stated. Neither
  pair contains $r$, so the reds are disjoint. Otherwise
  the weight is at least two. To see this, one lone
  red marked link would force the internal edge of
  its pair blue by the red incidence bound. The two
  edges between pairs must then have opposite colors
  to give sum minus one at that pair. They cannot
  cancel the other pair's own edge.

Thus it suffices to add up weights outside any
distinguished component, counting the size of that
component separately.

## When the singleton is not repeated

Suppose first $v$ is not the repeated vertex. Then
$d_v+z=2$ since $d_v+z$ is at most twice the red degree
at $v$. Every played link at $v$ is in a tight row,
$\Delta=0$, and $E$ is absent. A blue link at $v$ is
possible only to the repeated vertex in the core,
since its row needs two reds.

If $r$ is absent or in an exterior pair, $d_v=1$ and
$a\le2$. Only the marked links have positive weight,
all red. The possible distinguished pair has degree at
most four, so its component contains at most three pairs.
Thus at most five pairs lie outside the stated four-vertex
components. This count is even since $h$ is even, giving
at most four.

If $r$ is in the core, there is no distinguished pair.
When $d_v=0$, its row has two reds and the blue link to
$v$. Its reds go to the same pair by the tight-row parity.
They cost one in total, in addition to $a\le3$ red marks.
Otherwise $d_v=1$ and $a\le2$. Only the row at $r$ can
add weight beyond the $a$ units for marks. A balanced
such row has four links and adds at most two. A tight
one has three links and adds at most two as well, even
if it contains a blue mark.

## When the singleton is repeated

Let $v=r$. Then $z\le2$ and $d_v\le1$, so $d_v$ is
zero or one. All marks are red.

First suppose $E$ is absent. Apart from marks, only
the following links to pairs can have nonzero weight.

* An incidence at $v$ outside its $z$ tight rows can
  contribute one such link outside negative rows.
  Count it directly when it joins $v$ to a pair.
  In a balanced row count the other link of the row
  instead. This allows at most $4-d_v-z$ links.
* If $\Delta=1$ the unique negative row can have up
  to three links to pairs.

For $d_v+z=2$ this gives weight at most $a+1\le4$.
For $d_v+z=3$ it gives at most $a+2\le4$.

Finally suppose $E$ is present. We have $d_v=1$,
$z=2$, $a\le2$ and $\Delta=0$. Let $u$ count the
neighbors of $E$. Each such neighbor has no further
neighbor, since it has degree at most two and any
other link would have even multiplicity. Therefore
the distinguished component has size $1+u$. The only
nonmarked contributions to weight outside this
component come from the single remaining incidence
at $v$ and from balanced rows joining $E$ to another
pair.

If $l_E=1$, the latter rows are impossible. All
multiplicities between pairs are even and $g_E\le5$,
so $u\le2$. This gives at most $a+3+1/2$ exceptional
pairs. If $l_E=0$, the number of such rows is at most
$b_E$. Since $2u-1\le g_E\le3-b_E$, the bound is
```math
          a+1+u+(1+b_E)/2\le a+7/2.
```
In both cases the number is at most five and hence at
most four by parity. This proves the proposition.
