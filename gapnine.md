# A one-repeat obstruction to the independent transfer by nine

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider the [independent transfer test](gapodd.md)
with **four pairs** and **bound three**.

**Theorem.** For odd $m\ge13$, in $K_{m+9}$ Alice can
prevent the following plan.

* After any blue move Bob designates a core of order $m$
  containing just one played edge, which is blue. He divides
  the remaining nine vertices into four pairs and a singleton.
* On the free edges outside the core, with Alice next, Bob
  can guarantee simultaneously that each core vertex gets a
  total score of at most one from outside, each pair finishes
  with nonpositive sum, and the singleton finishes at most
  three. His replies on these edges may be arbitrary.

Scores are red minus blue. Alice needs at most one repeated
red endpoint before the plan becomes impossible. Thus the
[matching defense](gapmatcheven.md) is sharp in this sense.
The theorem leaves open strategies using information from
core play or different constraints on the exterior.

## First moves

After 01 in red, if the first blue meets it take two fresh
vertices. If the blue is disjoint join one endpoint of it
to a fresh vertex. By reordering the two reds and renaming,
the position is now
```text
01/02 34
```
with Bob to play. No commitment was possible after just
the first blue. With the blue inside the core there would
be no exterior blue, so at least three pairs would have
their own edges free and no negative sum to protect them.

Use the [records](gapnine.txt) with the following rule.
Each line gives an entire history, alternating red and blue,
ending in a prescribed red. Each move gives its endpoints
in increasing order. New names in order are 0 through 9,
then a, b and so on. Every new vertex gets the next name,
so a blue using one or two new vertices is covered by one
choice of names. The line for a position is selected by
the moves preceding its last red. If there is no record,
continue on two fresh vertices per red as long as possible,
with the fallback below.

For the second blue the records use symmetry under exchanging
3 and 4, with these five representatives.

| Second blue | Third red |
| --- | --- |
| 03 or 04 | 56 |
| 13 or 14 | 56 |
| 15 | 26 |
| 35 or 45 | 67 |
| 56 | 57 |

For 04, 14 or 45 exchange 3 and 4 before using the records.
All other second blues use the fresh continuation. The line
with second blue 35 and third blue 14 leads to the
[worked example](deflectgap.md).

## Bounds on the commitment time

The records allow either a red matching or a single endpoint
used twice. In the latter case the repeated endpoint has
already met blue. All later fresh reds preserve this property.

With a repeated endpoint the argument of the
[worked example](deflectgap.md#necessary-conditions-for-the-finite-test)
applies verbatim with that endpoint in place of 1. Its use of
the earlier blue 14 was only to bound the score at 1 by one.
At a possible commitment there are at most ten red edges,
since eleven require at least ten exterior vertices. Moreover
the exterior together with all touched core vertices has
size at most 21, by the same count including the exclusion
of equality at 22.

For a matching we have a shorter bound, **seven red edges**.
Use the [necessary matching conditions](gapmatching.md#necessary-conditions-against-a-matching)
up to the step before applying parity to $h$. In their
notation $d_v=z=1$, all pairs have occupied pair edges,
$d_i=-a_i$ and $a\le2$. Any balanced row with one red
and one blue meets just one pair, by the
[two-move argument](gapmatching.md#the-structure-of-the-colored-edges).
Indeed after closing the $a$ rows all pair sums are zero,
so Alice could exhaust the links between two different
pairs before playing the two single links in such a row.
This argument works also for $a=0,2$.

At least two pairs have $a_i=0$. Each has total signed
sum zero from edges within the exterior, since all its
played crossings to the core are balanced. Its own edge
is occupied and hence there must be at least two internal
red incidences at that pair. The four incidences on these
two pairs require at least two internal reds in total.
As each red uses an exterior vertex and each internal
red uses a second one, a matching has size at most seven.
In this case there are no negative rows and the exterior
together with all touched core vertices has size at most
$9+7+2=18$.

Consequently play on two fresh vertices only needs to be
tested up to the stated bounds. If fewer than two are
available, use the last fresh vertex if present, with any
vertex missed by red. All $m+9\ge22$ vertices are then
touched. Continue to extend the red edges on vertices
missed so far, always preserving the matching or the single
repetition. If no such move exists with $s\le10$ reds,
the missed vertices form a blue clique. A prospective
core can include at most $s$ vertices met by red, so it
would contain at least $m-s\ge3$ vertices from the clique.
Thus even a later commitment is impossible.

## Certificate

The [verifier](gapnine.cpp) recursively checks a position
just after a prescribed red, beginning with 01/02 34.
It checks all moves for legality, including the single
repetition condition and the previous blue at its vertex.
It then asks which blue moves could lead to a commitment
against the fresh continuation. For every such move it
checks that immediate commitment is impossible and requires
a record for the next red, recursing there. Thus if the
blue move does not require a record, the fresh continuation
is already sufficient.

For each possible commitment round use the
[enumeration and residual game](deflectgap.md#enumeration-and-residual-game).
When no endpoint has been repeated, skip no row in the
lower bound on additional blue moves which uses tight rows
other than the repeated endpoint. In this case $d_v+z\le2$
and $A\le0$, so no negative row or free pair edge is
allowed. In both cases the enumeration uses at most 22
vertices. Indeed the exterior, all prefix vertices and
all further red endpoints already fit into 21 vertices at
a commitment by the bounds above. The additional name
allows for one new core row without red receiving a blue
link. Any further names for endpoints of the core opening
do not affect the outside scores or moves.

The subset recursion for chronology overestimates the
possible first blues. From each passing candidate take all
its additional blues disjoint from all later reds. If the
core opening is still needed, include every possible pair
of old core endpoints and allow one or two fresh endpoints
as well. The actual first blue must be included since it
precedes all these fresh reds. The verifier checks the
eight possible second blues before applying the symmetry
in the table.

Run with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 gapnine.cpp -o "$work/gapnine"
"$work/gapnine" < gapnine.txt
```

The first two count columns give the number of red prefixes
at each round, including 01/02 34. The last two count
prospective commitments at that round, summed across
prefixes, passing and entering the residual test. Passing
here only requires viability against further fresh reds.
None passes in the round of its own prefix.

| Round | Matching | Repeated | Passing | Tested |
| ---: | ---: | ---: | ---: | ---: |
| 2 | 1 | 0 | 0 | 0 |
| 3 | 5 | 0 | 0 | 0 |
| 4 | 48 | 1 | 0 | 0 |
| 5 | 159 | 38 | 160 | 564 |
| 6 | 161 | 82 | 2496 | 92850 |
| 7 | 0 | 644 | 9840 | 1248992 |
| 8 | 0 | 0 | 0 | 267112 |
| 9 | 0 | 0 | 0 | 116056 |
| 10 | 0 | 0 | 0 | 0 |
| Total | 374 | 765 | 12496 | 1725574 |

All 1138 records are used exactly once. This proves the
theorem.
