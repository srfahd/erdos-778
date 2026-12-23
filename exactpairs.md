# An exact criterion for withdrawing pairs without changing a balanced core

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [maximum-degree game](degree.md) of [Erdős 778(iii)](https://www.erdosproblems.com/778).
Take scores equal to red degree minus blue degree. Consider any
position just after a blue move. Choose a set of surviving vertices,
the core, containing equally many red and blue edges. Partition all
other vertices into $r$ pairs. A block means one of those pairs or
an individual core vertex.

An exterior edge is one not wholly inside the core. For a block
$B$ let $d_B$ be its current **exterior** score, the sum of the
scores on it counting only exterior edges. Write the type of an
exterior edge as the unordered pair of blocks at its ends, allowing
a repetition. An edge within a block contributes twice there.

**Theorem.** Bob can guarantee final exterior scores at most
zero on every block if and only if

1. every $d_B$ is already zero, and
2. every type has an even number of free edges.

This allows arbitrary play in the core. In particular Bob may
interleave a separate winning continuation there if one is
available. Only the exact block requirements are being tested.
Other strategies need not meet these requirements.

## Proof

The exterior comprises $2r$ links at each survivor and
$\binom{2r}{2}$ edges among the deleted vertices, the latter
number having parity $r$. We address odd $r$ separately below.

For even $r$, the number of free exterior edges is also even by
the balance assumptions. Alice keeps playing outside until those
edges fill. If Bob ever responds inside the core, Alice gets
strictly more than half of the free exterior edges. The final
sum over all blocks is then positive. Bob must therefore stay
outside and every final exterior score must equal zero.

For arbitrary real weights $w_B$, give each edge the sum of its
two endpoint weights. Alice takes a free exterior edge of
greatest weight at each turn. The change in $\sum_B w_B d_B$
in one round is nonnegative. Taking weights equal to the initial
$d_B$ shows that they must all have started at zero.

Now take distinct powers of three as weights. Different types
have distinct weights by uniqueness of base-three digits. In
order to finish at zero, Bob must match each red edge with
an edge of exactly the same weight. Thus each type has even
free multiplicity.

For odd $r$, the exterior has odd size with an even number of
edges already played. Alice can take more than half the remainder.
Also the two listed conditions cannot both hold, since the free
multiplicities sum to an odd number. This covers necessity.

Conversely, pair up the free edges within each type. Answer any
move on a pair with its mate. If only paired edges remain at a
blue turn, open a pair and renew whenever its mate is taken,
answering each other interruption by its mate. Every pair splits.
The exterior scores are unchanged, as desired.

## Structure of the played edges

Consider any nontrivial connected component of the graph of
**already colored exterior edges**. Let $p$ count removed
pairs in it and $s$ count survivors in it. Then
```math
                  p\ge2,\qquad p\equiv0\pmod2,
       \qquad e\ge 3p+2s-2
```
where $e$ is its edge count.

Indeed every internal edge of a pair has already been played
by the parity condition. Hence no pair straddles components.
Every type between different blocks also has even *played*
multiplicity, since it has either two or four potential edges.
The component has equally many red and blue edges because
its block scores sum to zero. Thus $p$ is even, and positive
since every exterior edge meets some pair. Contract the pairs.
The connected graph on $p+s$ blocks has at least $p+s-1$
distinct links, each representing at least two played edges.
Counting the $p$ internal edges gives the bound.

Consequently no such component is a tree. A unicyclic component
has $e=2p+s$, so $p=2,s=0$. It is a four-cycle or a triangle
with one pendant edge. The two internal edges must have the
same color, and both crossings the opposite color, by zero
block scores.

**While the red edges form a matching, all nontrivial exterior
components are of these two kinds.** In fact each pair has at
most two red incidences, so by balance it has at most four
incidences in all, including two internal. It is consequently
a leaf in the contracted graph. Likewise a survivor has at
most one red incidence and hence at most two incidences in
all, so it too is a leaf. A connected graph consisting of
leaves has just two vertices, necessarily both pairs. This
proves the assertion, including that no played edge joins a
removed and a retained vertex. If both colors are matchings,
only alternating four-cycles can occur.

Thus with a red matching the only such withdrawals are disjoint
unions of already isolated four-vertex components of the specified
form. The [opening reductions](descent.md) give instances of both
forms. This characterization concerns a balanced remaining core.
It is independent of the [obstruction with one blue core edge](fourfast.md).
