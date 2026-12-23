# Interleaving columns

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Take an even number $k\ge2$ of labels with integer initial scores
$d_i$ of a common parity and sum $S\ge0$. Use $t$ columns of one
move at every label. On each turn Alice chooses any remaining
move, adding one to its label. Bob must reply in the **same**
column, subtracting one at his chosen label. The distinction
from [finishing each column](columnheat.md) is that Alice can
open several columns before finishing any of them.

**Theorem.** Suppose
```math
             t\ \ge\ \frac{k(6-\min d)-S}{2}.
```
Bob can ensure final $F=\max d+\min d\le0$ if and only if the
multiset of initial scores is invariant under negation. In
particular, **any** strictly positive initial sum lets Alice
force $F>0$ under this bound.

Symmetry suffices for Bob by fixing a pairing of labels with
opposite scores and splitting their two links in each column.
There are evenly many zero labels. For the converse assume
asymmetry. If $F>0$ initially, Alice opens at a maximum in each
column. Its score rises by one and every other score falls by
at most one per column. Hence assume $F\le0$, in particular
$\max d\le-\min d$. The case $k=2$ is already settled, since
$F=S$ there.

## A prescribed number of openings at each label

Put $B=6-\min d$. Use exactly
```math
     N_i=(B-d_i)/2\ge3
```
columns with first move at label $i$, leaving surplus columns
untouched. These are integers by parity and their sum is
$(kB-S)/2$. Open all these columns in succession and let $C_y$
count first replies at $y$.

For any choice of $y$ Alice can take $y$ in every column of
this batch except the $C_y$ where Bob has already taken it.
Indeed it is either her opening or is available as her second
move in that column. Every $i\ne y$ already has $N_i$ red
links and may get $r_i$ further ones. At the end of the batch
the sum of the two scores at $y,i$ will therefore be
```math
          d_y-2C_y+B+2r_i .
```
If $C_y<(B+d_y)/2$ for some $y$, all these sums are positive
and hence $F>0$. This persists through all surplus columns by
the opening rule above.

Otherwise summing the inequalities gives
```math
      (kB-S)/2=\sum_y C_y\ \ge\ (kB+S)/2.
```
Hence $S=0$ and $C_y=(B+d_y)/2\ge3$ for every $y$.

## Getting one more red link at every other label

Suppose the $C_y$ columns answered at some $y$ have at least
two different opening labels. Each $i\ne y$ has at least one
free link in these columns. At most one label has just one
such link, since two labels each accounting for $C_y-1$
openings would require $2(C_y-1)>C_y$.

For each $i\ne y$ with at least two available links in these
columns, pair two of them. Take the exceptional link as the
first move if it exists. Whenever Bob opens an intact pair,
take the other on the next turn. Use any other turns freely
within these columns until complete. This works even though a
pair uses two columns. Its remaining member is a free move,
and each column has even free size at every Alice turn.
Every pair thus contains at least one red link.

Consequently $r_i\ge1$ simultaneously, giving the required
strict inequalities after finishing the rest of the batch by
the rule for $y$.

It remains only that for every $y$ all its $C_y$ first replies
followed an opening at a single label $i(y)$. The map $y\mapsto
i(y)$ is onto since each label was used for an opening. It is
therefore a permutation, giving $N_{i(y)}=C_y$ for all $y$.
Thus $d_{i(y)}=-d_y$ throughout, contradicting asymmetry.
This proves the theorem.
