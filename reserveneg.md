# Testing the exterior when the core has more red edges

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Keep the notation and objectives of [the reserve argument](reserve.md).
In fact the test here works with **any** excess $b$ in the core.
The labels are the $k$ exterior vertices and their scores are $d_i$.

On the finite board of free outside edges **excluding** the $t$
fresh rows, play a residual game, Alice first. Finish this board.
For distinct labels $i,j$ the payoff to Alice is the **increase**
in $d_i+d_j$, replaced by $+\infty$ if any nonfresh row finishes
positive. Denote the minimax value by $v_{ij}$. The values may
use different strategies for different pairs. A finite value lies
in $[0,2h]$, since Alice can greedily maximize the number of
endpoints in $`\{i,j\}`$ at every turn. An empty residual board
has value zero if all rows are nonpositive.

**Theorem.** Put $M=D+h$. Suppose
```math
                  t\ge k(2M+1)+4(kM+1).
```
If Bob can ensure nonpositive rows and $F_X\le0$, there is
a pairing of the labels such that
```math
                    d_i+d_j+v_{ij}\le0
```
on every pair. In particular these scalar constraints are
necessary even though Bob need never declare a pairing.

For $k=2$ only one pair exists and fresh rows contribute zero
to its sum if split. Otherwise Alice can force a positive row.
For any $k$ if a value is infinite Alice can first finish
all fresh rows and then force a positive row. As in the
[reserve argument](reserve.md), work on the outside board
alone, simulating blue moves there if necessary. A red move in
a fresh row currently at zero forces a blue response there,
since Alice can play out any positive row for a positive
final score. Assume henceforth that $k\ge4$ and all values
are finite.

## Identifying the pair

As in [the interleaved rows argument](interlace.md), open
$N=2M+1$ rows at each label and keep them pending. Write
$m_{iy}$ for the number opened at $i$ and answered at $y$,
and $C_y=\sum_i m_{iy}$. For any choice of $y$, Alice can get
the red link to $y$ in every fresh row except the $C_y$
already answered there. Thus if $l\ne y$ gets $r_l$ red
links in addition to its $N$ openings, the sum on $y,l$
after the fresh rows is
```math
               d_y+d_l+2(N-C_y+r_l).
```
If $C_y<N-M$ for some $y$ this is strictly positive even after
the worst possible residual loss of $2h$. Having positive sums
with all other labels implies $F_X>0$. Hence suppose
$N-M\le C_y\le N+(k-1)M$ throughout, the upper bound by summing.

For each choice of $y$ let
```math
         b_l=\max\left(0,C_y+1-N-
             \left\lceil\frac{d_y+d_l+v_{yl}}{2}\right\rceil\right)
                   \quad(l\ne y).
```
This many extra red links at $l$ suffice for a strictly positive
sum on $y,l$ if Alice plays the residual game for this pair.

Suppose for some $y$ we have simultaneously
```math
               b_l\le C_y-m_{ly}+N-m_{yl}\qquad(l\ne y).
```
The right side counts rows among the $C_y$ answered at $y$
and the $N$ opened at $y$ in which the link to $l$ is free.
Keep both sets pending.

Open $4B$ more rows at $y$, where $B=kM+1$. For all but at
most one label $l\ne y$, at least $2B$ links to $l$ are still
free in these extra rows, since only $4B$ replies have been
made. For each such $l$ form $B$ disjoint pairs of its free
links. Finish just these extra rows, taking a mate whenever
Bob opens an intact pair, moving freely otherwise. Each row
has even free size on every red turn, so all these moves are
legal. Thus $r_l\ge B$ at every such $l$. This suffices even
with the worst possible residual loss $2h$.

For the single exceptional $l$, if any, get $r_l\ge b_l$ by
taking $l$ as second red in available pending rows of the two
reserved sets. Complete the fresh rows with $y$ red wherever
available, then play the residual game for the exceptional
pair, or arbitrarily if there is none. This proves the claimed
strict alternative.

Therefore if Bob succeeds, for every $y$ some $l\ne y$ satisfies
```math
        m_{ly}+m_{yl}\ge 2N+
                   \left\lceil\frac{d_y+d_l+v_{yl}}{2}\right\rceil.
```
As neither count exceeds $N$, we obtain $d_y+d_l+v_{yl}\le0$.
Moreover both counts are at least $N-M>N/2$. Only one partner
can meet this bound at any label, since each label opens only
$N$ rows. These partners are mutual, proving the theorem.

## Computing the residual values without game search

If some row is already positive then all values are infinite.
Otherwise fix $i,j$ and classify a free edge by its weight,
the number of endpoints among $i,j$. Let

* $n_0$ count nonfresh rows at score zero with exactly one
  free link to $i,j$,
* $a$ be one if $ij$ is free and zero otherwise, and
* $q$ count free internal edges of weight one together with
  negative rows having exactly one free link to $i,j$.

Then
```math
                   v_{ij}=n_0+a+((q-a)\bmod 2).
```
For a lower bound Alice first plays all zero rows. In each
such row containing just one link of weight one, she takes
it first. In each row with two she takes at least one.
Bob must reply in the same row or concede a positive row.
Among the remaining edges she greedily plays in order of
nonincreasing weight. In the sorted list, each red choice
is at least as large as the corresponding odd-indexed entry,
while all weights will eventually be used. Thus the sum
of alternating weights, starting positive, is a lower bound.
There is one weight two if $a=1$, and the count of ones has
the same parity as $q$. This gives the formula's lower bound.

For an upper bound Bob splits pairs. In each row first pair
the two weight-one links if both are free. In a zero row pair
all remaining links arbitrarily. In a negative row pair
weight-zero links among themselves as far as possible.
This leaves at most one weight-one link and at most one
weight-zero link per negative row. Both can occur only in
a row with an even number of free links, hence with score
at most $-2$. Therefore every row bound holds even if all
these leftover links turn red.

Collect the $q$ remaining weight-one edges and the free
weight-two edge if present. Pair off consecutive edges in
nonincreasing order, allowing an unpaired last edge.
Splitting these pairs gives at most $a+((q-a)\bmod 2)$
on them, including the possible last edge. Zero rows
contribute at most $n_0$, proving the formula.

At completion the two scores have the same parity. Equivalently
$d_i+d_j+n_0+q$ is even by counting incidences among free
edges. Thus the theorem's test simplifies to
```math
                       d_i+d_j+n_0+a\le0.
```

## An exact test with balanced rows and no free internal edges

Suppose now that every row has score zero and every internal
edge has been colored. Write $A_i$ for the set of rows where
label $i$ still has a free link. Then
```math
                          v_{ij}=|A_i\mathbin{\triangle} A_j|.
```
The necessary test is now sufficient. Choose a pairing passing
it, and in every row pair the two links of each exterior pair
whenever both are free. Pair leftover links arbitrarily within
the row. Splitting all these edge pairs preserves the rows
and increases each exterior pair sum by at most its displayed
bound, simultaneously. The partner of a maximum certifies
$F_X\le0$.
