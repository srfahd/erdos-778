# The same obstruction for every larger even number of pairs

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [independent commitment test](gapnine.md), now with
$h$ exterior pairs, one singleton and a core of size $m$.
Keep bound three on the singleton, one on every core row,
and zero on every pair sum. Bob may choose his commitment
after any blue move with just one blue and no red in the
core, and use any outside strategy from there.

**Theorem.** Suppose $h\ge4$ is even and $m\ge 2h+4$ is odd.
On $K_{m+2h+1}$ Alice can prevent every such commitment.
She needs at most one repeated red endpoint. The same
[1138 records](gapnine.txt) work for every $h$ in this
range.

Together with the [matching obstruction](gapmatching.md)
and [matching defense](gapmatcheven.md), this distinguishes
the two parities. For odd $m\ge2h+4$ and $h\ge3$, a
matching suffices for Alice to prevent the plan exactly
when $h$ is odd. One repetition suffices in both parities.
This concerns that plan alone.

## Removing components at commitment

Use the opening, records and fresh continuation from the
[proof for four pairs](gapnine.md). For now suppose fresh
choices remain available. At any proposed commitment the
red edges form a matching except possibly for one vertex
used twice, which has met blue. By the
[component lemma](onepath.md), we can remove $(h-4)/2$
isolated four-vertex components of the colored graph.
Each consists of two exterior pairs, two red edges covering
the four vertices and two blue edges joining those reds.

After removal a viable commitment must remain viable on
the smaller board, now with just four pairs. Indeed the
colored moves removed give zero to the retained
coordinates. All removed free moves can be paired by their
incidences on retained coordinates. There are two free
edges inside each deleted component, sixteen between two
of them, and four from each to any retained vertex. Simulate
the original outside strategy. When it plays a removed
blue, answer by its mate in the simulation. It must
eventually answer on the smaller board when a reply is
needed. Unused deleted pairs at the end can be finished
with at least one red per pair, so keeping their scores
out can only help Bob.

This gives a colored position with equal numbers of reds
and blues. The former histories do not have to alternate
after deletion. The [four-pair bounds](gapnine.md#bounds-on-the-commitment-time)
depend only on the position. Thus the retained red count
is at most seven for a matching and ten with a repeated
endpoint. Before deletion there were at most $h+6$ reds.
The exterior together with all touched core vertices has
size at most $21+2(h-4)=2h+13$.

These facts also justify the original fallback. If only
one fresh vertex is left, use it with any vertex missed
by red. Once none remains, all $m+2h+1\ge2h+14$ vertices
have been touched. No commitment is possible as long as
the red condition persists. Keep extending on vertices
missed by red through $2h+3$ reds if possible. These
would require at least $2h+2$ exterior vertices, precluding
any later commitment too. If there are only $s\le 2h+2$
reds and no legal extension, the missed vertices form
a blue clique, and any core must contain at least
$m-s\ge3$ of them since $m$ is odd.

## Deleting moves from a prefix

Consider a recorded position just after a red. To test
a proposed next blue assume every later red up to
commitment uses two fresh endpoints. Every vertex of
a deleted component which is touched in the prefix
already has its red edge in that prefix. Otherwise a
later fresh red would have to meet that vertex.

The verifier therefore chooses a subset of prefix reds
to delete. They must be disjoint and no other colored
edge can leave their vertices. A deleted blue joins
two deleted reds. Each deleted red can have blue edges
to at most one other red, with multiplicity at most two.
The code permits every subset meeting these conditions,
independently of the number of components available.
It can overestimate Bob's choices.

Let $d$ be the number of deleted prefix reds less the
number of deleted prefix blues. This is nonnegative.
The retained prefix has red excess $1-d$. With $f$
further retained reds there must therefore be
$f+1-d$ further retained blues. Run the same four-pair
test with this adjusted number and the following change
in chronology.

Before each new retained red, let $i$ count the further
retained reds already played and $j$ the further deleted
reds already played. Since the prefix ended in red,
$i+j+1$ additional blues have been played. At most $j+d$
are deleted. Indeed in each removed component every blue
must follow both of its red edges if either is played
after the prefix. At any stage from the end of the prefix
onward the total blues played on the deleted components
cannot exceed the reds there. Thus at least $i+1-d$
additional retained blues must already be eligible, meaning
that they avoid every still unplayed red. As before, count
a still required core opening as always eligible. Use all
orders of the further retained reds in testing this bound.

## Recovering the next blue

A retained first blue avoids every later red, so it is
among the choices returned by the adjusted test. A first
blue which is deleted must join two deleted prefix reds.
If either of them has already met a blue, it can only
join the two already associated reds. If both are isolated,
allow any crossing. These rules cover all possibilities,
including first blues on vertices whose names disappear
in the reduction. When no prefix red is deleted, no prefix
blue or first additional blue can be deleted either. The
ordinary four-pair test then suffices.

On each of the 1139 red prefixes the
[verifier](gapnine.cpp) checks two facts for every
nonempty deletion. No candidate passes with zero further
retained reds. Every possible first blue from the passing
candidates already appears in the original four-pair list,
before symmetry. Thus immediate commitment is impossible,
and any deviation from the records is defeated by the
fresh continuation. The records use at most seven reds,
so their exceptional moves all fit on the given board.

Run with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 gapnine.cpp -o "$work/gapnine"
"$work/gapnine" --all-even < gapnine.txt
```

Besides the original table the run reports 1427 projections,
with 17104 passing out of 997470 additional residual tests.
