# Components under the row allowance

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Apply [the arbitrary-surplus test](fullbonus.md), with the
fresh-row hypothesis there and a pairing satisfying the test.
Consider only already colored outside edges. A nontrivial
component contains whole pairs of labels since each pair edge
is occupied. Write $p$ for its number of such pairs, $s$ for
its number of core vertices, $e$ for its edge count and $c$
for the excess of red edges over blue in the component.
Then
```math
     c\ge0,\quad c\equiv p\pmod2,\quad
     e\ge3p+2s-2-2c,\qquad \sum_{\text{components}}c=b.
```
Indeed the row scores in the component sum to $2c$, since
pair scores all vanish. Contract each pair and remove its
own edge. There are at least $p+s-1$ distinct links between
the contracted vertices. Those between two pairs have even
multiplicity. Each row has at most its score in links of
multiplicity one, so at most $2c$ such links occur. These
single links also have even total number by row-score parity.
Thus all multiplicities together sum to at least
$2(p+s-1)-2c$ and to an even number. Restoring the $p$
pair edges proves the claims.

## Forests

Every tree component is obtained from a tree on core vertices
by replacing each edge with a new blue pair edge and red links
from the two old endpoints to that pair. The two red links
may hit either distinct members of the pair or the same one.
Indeed there can be no parallel links after contraction in a
tree. All row links therefore have multiplicity one, so all
are red by the row condition. Every pair must have a blue edge
and exactly two red links to distinct rows to give sum zero.
Suppressing these degree-two contracted vertices gives the
tree on core vertices. Conversely any such replacement
satisfies the component conditions of the test.

## A red matching

If the red edges form a matching, the played outside edges
must consist exactly of the following disjoint components.

* $b$ paths of length three in red, blue, red order, with
  the two exterior labels paired by the blue edge and the
  two endpoints in the core.
* $(k-2b)/4$ components of the two kinds from the
  [balanced test](exactpairs.md#structure-of-the-played-edges).
  Each consists of two exterior pairs with their internal
  edges in the same color and two edges of the other color
  between them.

Conversely any such pattern satisfying the matching
hypothesis passes the test.

To see necessity, every pair has at most two red incidences,
so at most four colored incidences in all. Two are used
by its own edge and two of the other color are needed to
cancel it. If the latter two join pairs, both must lead
to the same pair by even multiplicity, giving the second
type of component. Otherwise both lead to rows. They
cannot both be blue, since every nonempty row needs a
red link and in a balanced row containing one red and one
blue both must meet partners. Those partners would already
carry an internal red. Thus both links are red and hit
distinct rows and distinct members of this pair. No other
link in either row is possible, since a blue would have
to touch this pair too. This gives the first type of
component. Counting the red excess finishes the proof.
