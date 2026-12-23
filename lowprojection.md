# Ruling out witnesses on a short list at almost every order

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [Erdős 778(iii)](https://www.erdosproblems.com/778) and the
[notation for projection](peakprojection.md). In a position with
$t$ claimed edges, let $M$ be the largest absolute difference of
the two current degrees at a vertex. Write
$D_n=2a_n-(n-1)$ for the [single maximum value](singlepeak.md).
A proposed list of vertices succeeds if the player can guarantee
a witness there in every continuation. A witness for Alice has
red degree strictly above every blue degree. A witness for Bob
has blue degree at least every red degree.

**Theorem.** Set $\lambda=\log n/\sqrt n$. Apart from a set of
orders of density zero, the following holds simultaneously for
all positions with either color next and all integers $s\ge1$.
Assume $n\ge s+\sqrt{(t+1)/\lambda}+2$. If
```math
               M<D_n-4-(2+\lambda)s-3\sqrt{(t+1)\lambda},
```
neither player can succeed with a list of at most $s$ vertices.

In particular, for $t\to\infty$ with $t=o(n)$ and $s=o(\sqrt t)$,
the error from $D_n$ in this threshold is $o(\sqrt t)$.
For $t=o(n^{3/2}/\log n)$ and $s=o(\sqrt n)$ the error is
$o(\sqrt n)$ and hence $o(D_n)$ by the [degree bound](walkpeaks.md).
In both regimes the size assumption holds for all large orders.

## Transfer at every order

Choose an integer $u\ge0$. Fix any list of at most $s$ vertices
of a proposed winner. Remove the list and also all vertices outside
it whose old degree in the proposing player's color is greater
than $u$. At most $t+1$ incidences in that color have been played,
so the remaining order $m$ satisfies
```math
                   n-m\le s+\frac{t+1}{u+1}.
```
Assume $m\ge2$.

The opponent of the proposing player acts on three disjoint sets
of free moves.

* At each listed vertex split the free edges from it to **every**
  unlisted vertex in pairs, conceding a possible last edge. This
  costs at most one at the listed vertex. Counting every free
  edge internal to the list against the opponent, the proposing
  player finishes with excess at most $M+s$ on the list.
* At each remaining vertex outside the removed set, split its free
  crossings to removed **unlisted** vertices, conceding at most one.
  Crossings from this vertex to listed vertices belong to the
  previous rule and are charged entirely against the opponent here.
* On the remaining clique play for $b_m$ in the opponent's color.
  Use the [same simulation](peakprojection.md) with old edges free
  virtually, interleaving by spare moves. At a vertex realizing the
  simulated guarantee, an old degree of $q$ in the proposing color
  within the clique costs at most $q$ in the opponent's degree.

At this vertex let $\beta$ count old edges of the proposing color
to removed unlisted vertices. Then $q+\beta\le u$, so the opponent
can secure an excess at least
```math
       2b_m-(m-1)-2q-\beta-1-s\ \ge\ D_m-2u-s-3 .
```
Here $b_m\ge a_m-1$. Thus
$M<D_m-2u-2s-3$ suffices to refute the proposed list.

## Controlling all earlier orders at once

Apart from $O(N/\sqrt{\log N})$ orders $4\le n\le N$ we have
```math
            D_n-D_m\le1+\frac{\log n}{\sqrt n}(n-m)
                \qquad(2\le m\le n).
```
Indeed $J_j=D_j-D_{j-2}$ is nonnegative for $j\ge4$ and
$\sum_{j=4}^N J_j=O(\sqrt{N\log N})$ by
[the single maximum count](singlepeak.md). Put $J_3=0$.
If the displayed bound fails at $m$, sum the jumps from $m$ to
$n$ when the difference of indices is even, or from $m+1$ to $n$
otherwise. In the latter case $D_{m+1}\le D_m+1$. Thus
```math
         \sum_{j=m+1}^n J_j>
           \frac{\log N}{\sqrt N}(n-m)
```
for $n\ge8$, since the coefficient decreases from that point.

Choose the greatest failing order $n$ and a witnessing interval
$(m,n]$. Discard all failing orders in that interval, then repeat
with the remaining greatest failing order, stopping below eight.
The selected intervals are disjoint and cover all failures from
eight onward. By the jump sum, their total length is
$O(N/\sqrt{\log N})$, as claimed.

At an order obeying this bound take $u=\lfloor\sqrt{(t+1)\lambda}\rfloor$.
The remaining order is at least two by hypothesis, and
```math
       D_n-D_m\le 1+\lambda s+\sqrt{(t+1)\lambda}.
```
Substitution in the all-orders transfer proves the theorem.
