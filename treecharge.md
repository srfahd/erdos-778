# Twice the deficit for pairs outside the red support

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [small-set obstruction](smallset.md) for the maximum-degree game.
Suppose it is Alice's turn after an equal number of moves by both
players. Bob guarantees nonpositive sums of final red-minus-blue degrees
on a fixed family of disjoint vertex pairs against every continuation.
As before we can discard nonnegative initial bonuses.

Let $P$ contain all endpoints of all red edges played so far. Let $U$
be the set of uncovered vertices. Write $r$ for the number of specified
pairs wholly outside $P$.

**Theorem.** The current total of the ordinary red degrees on $U$ is
at least $2r$. In particular, if $|P|=p$, $|U|\le k$ and all red degrees
are at most $d\ge2$, then
```math
n\le 2p+(d-1)k.
```
This strengthens the former necessary condition with $2d-1$ in place
of $d-1$.

## An induced tree obstruction

For a specified pair $i$, let $D_i$ be the negative of its current
signed score sum. Let $l_i$ be one if its internal edge is free and
zero otherwise. The slack $s_i=D_i-l_i$ is nonnegative by the
[one-pair test](smallset.md). This is necessary also at all subsequent
Alice turns if Bob maintains his guarantee.

On the specified pairs form a graph joining two whenever the number
of free edges between their members is odd.

**Lemma.** No vertex subset induces a tree $T$ on at least two nodes
with $s_i\le \deg_T(i)-1$ at every node.

Indeed a leaf $u$ has slack zero. Alice takes a free edge between
$u$ and its neighbour $v$. Bob has to touch $u$ since otherwise
its slack would be negative. If he replies between $u$ and $v$, the
induced graph and slacks are unchanged, with two fewer free moves.

Otherwise $s_v$ drops by one. If it was zero, Bob already fails.
Thus we may assume $\deg_T(v)\ge2$.

* On an internal edge of $u$ or an edge from $u$ to a vertex outside
  the tree, discard the leaf $u$. Its old neighbour has lost one in
  both degree and slack, so the remaining tree has the same property.
* On an edge between $u$ and another tree node $w\ne v$, the leaf
  moves from $v$ to $w$. The number of free edges between $u$ and $v$
  was odd and is now even. Between $u$ and $w$ the reverse holds since
  the original tree was induced. Both degree and slack at $w$ increase
  by one, and the slack of $u$ stays zero. Again the tree has the
  same property.

This contradicts finiteness by repeating with any current leaf. A
nontrivial tree always provides a free edge, and a last red move
without the required blue reply would itself violate a guarantee.

## Charging components

On the $r$ pairs outside $P$, form a multigraph with one edge for
each previously played edge joining two of those pairs. Include a loop
for a played edge internal to a pair. All these moves were blue.
For a connected component on $t$ nodes with $e$ edges, counting loops,
let $b$ count previously played edges from its vertices to the rest of
the original board. These are blue as well. Then
```math
\sum_{i\text{ in component}} D_i=2e+b.
```
This is at least $2t$ unless $e=t-1$ and $b\le1$. In this case the
component is a simple tree, possibly an isolated node. Every internal
pair edge is free. Between two nodes there were originally four
crossings, so the tree is also induced on its nodes in the graph
of odd free crossing counts.

The case $b=0$ is impossible. An isolated node would have negative
slack and on a larger tree all slacks would equal the tree degrees
minus one. Thus only trees with one outgoing blue edge remain, each
one unit short of $2t$.

If the edge leads to an uncovered vertex, charge this unit to the
blue degree of that vertex. Otherwise the destination is a specified
pair $Y$ meeting $P$. Suppose $a$ such tree components have their
single outgoing edges to $Y$. Then $s_Y\ge a$. Indeed for $a>0$
the union of these trees and $Y$ is an induced tree in the graph
of odd free crossing counts. Each branch has exactly one edge to
$Y$ and every other node has slack equal to its degree in this
larger tree minus one. The lemma therefore requires $s_Y>a-1$.

Thus all shortfalls can be paid by the deficits of pairs meeting
$P$ and blue degrees on $U$. In the whole position the score sum
is zero, so
```math
2r\le\sum_i D_i+\sum_{u\in U}\deg_B(u)
=\sum_{u\in U}\deg_R(u).
```
If $j=|U|$ and $i=|U\cap P|$ then $r\ge (n-j)/2-p+i$ and the
right hand side is at most $id$. This gives
$n\le 2p+j+i(d-2)\le 2p+(d-1)k$.

## Consequence for the deadline

Use the [longer strategy](smallset.md) with $d\ge2$, $2d\le p-1$ and
$2p+(d-1)k<n$. It prevents commitment through at least
$pd-p\sqrt{2d}-2$ moves.

* For $4\le k=o(n)$ use $p=\lfloor n/4\rfloor$ and
  $d=\lfloor n/(2k)\rfloor-1$. The delay is at least
  $(1-o(1))n^2/(8k)$.
* For $1\le k\le3$ use $p=\lfloor2n/(4+k)\rfloor$ and
  $d=\lfloor n/(4+k)\rfloor-1$. The delay is at least
  $(1-o(1))2n^2/(4+k)^2$.
* For $k=0$ the earlier $(1-o(1))n^2/8$ bound applies.

These are restrictions on commitments to disjoint pairs, with no
conclusion about unrestricted strategies in the original game.

## Checks

Run `python3 -B treecharge.py` with assertions enabled. [The program](treecharge.py) checks the finite game on each labelled tree with two to five vertices and one extra move per vertex, either a loop or a single incidence. It verifies 4, 24, 256 and 4,000 cases respectively. It also tests partial pairings after one and two rounds on orders five through eight, with all red moves within the first three vertices. Of 624, 2,703, 9,918 and 33,087 cases passing the one-pair bound, 0, 36, 216 and 2,700 respectively violate the proposed charging inequality. All these violations contain the forbidden tree. These examples are checks on the proof.
