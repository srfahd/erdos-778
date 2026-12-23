# An obstruction to independent transfers by seven, eleven and larger odd gaps of this form

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the odd transfer test](gapodd.md). Here we allow the
remaining exterior vertex to reach **three**.

**Proposition.** Let $h\ge3$ be odd and $m\ge2h+4$.
On $K_{m+2h+1}$ Alice can prevent the following plan.
After a blue move Bob identifies a core of size $m$
containing exactly one played blue edge and no red edge.
He divides the other vertices into $h$ pairs and one vertex
$v$. On the outside edges, with Alice next, he must guarantee
simultaneously that each core row finishes with score at most
one, each pair has nonpositive final sum, and $v$ finishes at
most three. Bob may continue to vary all his replies.
For [even $h$ and odd $m$](gapmatcheven.md) a matching alone cannot prevent this plan.
The proposition concerns this particular strategy and leaves
open the implication between winners at the two orders.

## Necessary conditions against a matching

Let Alice's reds form a matching at the proposed commitment.
Suppose Bob can meet the bounds. At any Alice turn each bound
must already hold. Alice can preserve a score or group sum
by taking an edge of maximum incidence with its vertices.

Write $q$ for the current sum of the core row scores. A row is
the $2h+1$ edges from one core vertex to the exterior. Write $d_i$
for the current sum on pair $i$ and $d_v$ for the score at $v$.
The excess of red over blue on all outside edges is one, so
```math
                        \sum_i d_i+d_v=2-q.
```
Among rows with one red and no blue, count $a_i$ hitting pair
$i$ and $z$ hitting $v$, and put $a=\sum a_i$. Thus
$\Delta=a+z-q\ge0$, since every other row is nonpositive.

A red chosen in one of these rows forces a reply in it. Alice
can take the other edge to pair $i$ in each of its $a_i$ rows,
raising the pair sum by $a_i$. A free edge within this pair
would then give an additional net gain of one. If $l_i$ denotes
its availability, we get $d_i\le-a_i-l_i$. Separately, taking
the edge to $v$ in each of the $a$ rows gives $d_v\le3-a$.
Since the matching implies $d_v\le1$ and $z\le1$,
```math
 0\le\sum_i l_i\le\sum_i(-d_i-a_i)=d_v+z-2-\Delta\le0 .
```
Thus $d_v=z=1$, every other row not counted in $a+z$ is
balanced, $a\le2$, all $h$ pair interiors are occupied and
$d_i=-a_i$. No blue edge meets $v$.

Alice can now play out the $a$ rows. In each start on the
other edge of the pair hit by the first red. Answer any blue
on a complete pair of links by its mate. Once Bob takes the
link to $v$, split the remaining pairs as first player,
opening a new pair whenever Bob closes her outstanding one.
All blue replies must stay in this row. All the pair sums
are now zero. Hence the number of unplayed crossings between
any two pairs is even. Alice could take them in succession,
forcing replies of that same type. This number has not changed
since commitment.

At commitment, if $s$ is the number of reds and $r$ the number
of reds internal to the exterior, there were $s-r-q$ blue
crossings. Thus $s-1-(s-r-q)+r=a+2r$ internal edges were
played. These consist of the $h$ pair interiors and even
numbers between pairs. Thus $a$ is odd and $a=1$.

## The structure of the colored edges

In every originally balanced nonempty row the red and blue
must touch the same pair. Otherwise let the pairs be $i,j$.
After the above play Alice exhausts the edges between $i,j$,
then takes the remaining edge of the row at $i$. Bob has to
reply at $i$ and can touch neither $j$ nor the same row.
Now Alice takes the remaining edge at $j$ in that row. Bob
would have to answer both at $j$ and in the row, impossibly.

It follows that the pair $X$ hit by the single row counted in
$a$ has internal signed sum $-2$, and all the other pairs have
internal sum zero. Write $`X=\{x,y\}`$, with $x$ hit by that row.
The edge $xy$ must be blue. There is at most one further
internal red incidence at $X$. If present it requires one
further blue incidence to the same other pair by parity.
But a pair of internal sum zero has at most two internal red
incidences by matching and hence at most four colored internal
incidences. Its pair edge uses two, so any other colored
internal edges must both have the opposite color. Thus $xy$
is the only colored internal edge at $X$.

All other pairs form isolated four-vertex components.
Indeed each pair needs two further internal edges of the
other color to offset its own edge. By even crossing counts
they lead to a single other pair, which therefore belongs to
the same component. Each such pair has two internal red
incidences, so all four vertices have already met red. No
played row can meet them by the row description. Their two
matching red edges are joined by two distinct blue crossings,
either disjoint or meeting.

Besides these $(h-1)/2$ components the reds are one edge at
$v$ to the core, one at $x$ to the core and optionally one
from $y$ to the core in a balanced row with a blue to $x$.
The blues outside the components are precisely $xy$, that
optional blue and the one core opening. Thus commitment
requires exactly $h+1$ or $h+2$ rounds.

## Avoiding the patterns

Use the following matching strategy. Fresh means untouched
by either color.

* After the first red, if the blue is incident, take two fresh
  vertices. If disjoint, join one of its endpoints to a fresh
  vertex. Relabel the two red edges in either order as $01,34$
  so the first blue is $02$.
* Take two fresh vertices on the third red except in the next
  two cases. If the second blue is $56$ on fresh vertices,
  take $57$. If it is $15$ with $5$ fresh, take $26$.
  New labels denote fresh vertices.
* Take two fresh vertices on the fourth red with two exceptions.
  After $15/26$ in blue/red order and a blue $06$ or $12$,
  join $5$ to a fresh vertex. If the second and third blues
  both run between $01$ and $34$ and share an endpoint, join
  $2$ to a fresh vertex.
* From red move five through $h+2$, always take two fresh
  vertices.

The first two reds and first blue together use just five
vertices. Thus at most $4(h+1)-1$ vertices have been touched
before any indicated red move from the third onward, and
$m+2h+1\ge4h+5$. The exceptions use legal free edges and
keep the reds disjoint.

## A bounded test of the first four rounds

At a proposed commitment there have been at least four
rounds. Call the first four reds early. No other red can
meet a vertex touched by the first four blues. Thus every
four-vertex component touched by an early blue has both
its reds early, since each blue in it joins the two reds.

At least one component has both reds early, since at most
three blues are outside the components. If only one such
component exists then at least two of the first four blues
are outside the components. At least one of these touches
$x$, so the red at $x$ is early too. Consequently at most
two components contain any early red in either case.

Keep only components containing an early red, together with
the edges on or incident to $x,y,v$ and the core opening.
No edge in the first four rounds is lost. Up to labeling,
this leaves just the following possibilities.

* One or two four-vertex components, each with either choice
  for its two blue crossings.
* The edges outside these components described above, with or
  without the optional balanced row. The core opening can use
  any two of the two or three named core endpoints together
  with two new vertices.

The [enumerator](gapmatching.py) tries every ordered selection
of four reds from these patterns. It retains only cases with
at least four blues disjoint from all later reds, and tries
all ordered triples from those blues. The fourth blue need
only be available, since the four red choices see just the
first three blues. The program checks the stated strategy,
allowing either endpoint when an unnamed endpoint is called
for. Run `python3 -B gapmatching.py`. For patterns containing
four, five, six and seven reds it tests respectively 6912,
21888, 72576 and 114048 such histories. None passes.

Finally Alice continues the matching up to $2h+2$ red edges,
which would require too many exterior endpoints. If the matching
cannot be extended after $s\le2h+1$ rounds, all vertices missed
by red form a blue clique. Any permitted core must include at
least $m-s\ge3$ vertices from that clique, impossible even
later. This proves the proposition.
