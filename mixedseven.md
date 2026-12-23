# Arbitrary mixtures of groups on at most seven vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [adaptive commitment setting](rectangles.md) in the maximum-degree game. Bob may now choose groups of **any sizes from one to seven**, with no restriction on the mixture and at most $k$ vertices left over. Require him to guarantee a nonpositive final score sum on each group and to win the comparison on the individual vertices.

**Theorem.** For $2\le k=o(n)$ Alice can prevent a commitment for at least
```math
 (1-o(1))\frac{n^2}{9604k}
```
moves. This gives a quadratic delay for every fixed $k$, using the bound for $k=2$ also for zero or one uncovered vertex. In fact the theorem allows larger groups too if the number of vertices in all such groups plus the uncovered vertices is at most $k$. Just discard those groups.

## Proof

Use [the small-set strategy](smallset.md) to play inside a fixed set of $p$ vertices with maximum red degree at most $d$. Test a commitment after a complete round, allowing Bob one extra reply when needed. Every group has current sum at most zero. Indeed Alice can preserve a positive sum by taking free edges of greatest incidence with that group. The total deficit of the groups is at most $kd$ since all scores sum to zero. At most $p$ groups touch the red support. Every other group that has a blue incidence contributes an integer deficit of at least one. Thus at most $p+kd$ groups have seen any play.

Every union of untouched groups must have an even number of internal edges. Such a union has current sum zero and must finish at most at zero. If its internal edge count were odd, Alice could start by choosing internal edges as long as possible. Each red gain of two would require a blue reply inside the union, since Alice can preserve any positive sum. This is impossible by parity.

Consequently an untouched group can have only one, four or five vertices. At most one can have odd size, since two such groups would have an odd number of edges between them. All but at most
```math
  q_0=7(p+kd)+5+k
```
vertices are therefore in untouched groups of four. Even if we forget every other promise, the [untouched-group lemma](rectangles.md#a-position-with-many-untouched-groups) rules out a win with these guarantees when $7q_0\le n-24$ for all sufficiently large $n$. This is a strategy for the same opening regardless of which group sizes are declared. Separate bounds for homogeneous partitions alone would not give this conclusion.

Take $T=\lfloor(n-59-7k)/49\rfloor$, $p=\lfloor T/2\rfloor$ and $d=\lfloor T/(2k)\rfloor-1$. Then $7q_0\le n-24$, $2d\le p-1$ and $d$ tends to infinity. The longer opening in the small-set proof guarantees at least $pd-p\sqrt{2d}-2$ moves, giving the result. The restriction on seven comes from the untouched groups. At size eight a second size divisible by four becomes possible.

## Stronger bound

With [the improved control of the remaining vertices](topcolumns.md) the same reasoning gives at least
```math
 (1-o(1))\frac{n^2}{196k+672}
```
moves for every $0\le k=o(n)$.

In fact let $B$ be the largest individual deficit and $q$ the number of vertices outside the untouched groups of four. Then
```math
 q+4B\le 7p+(7k+24)d+k+12 .
```
If a vertex at $-B$ belongs to a group, write $c$ for its group's deficit, so $B\le c+6d$. At most $kd-c$ other groups without red incidences can have been touched. Count seven vertices for the exceptional group and at most five in one untouched odd group. Thus $q\le7(p+kd-c+1)+k+5$, and adding $4B$ gives the bound since $c\ge0$. If the vertex lies outside all groups their combined deficit is at most $kd-B$, which also suffices.

Put $N=\lfloor n-k-12-4n^{3/4}\rfloor$, $p=\lfloor N/14\rfloor$ and $d=\lfloor N/(14k+48)\rfloor$. For large $n$ we have $2d\le p-1$ and $q+4B\le n-4n^{3/4}$. Hence the number of untouched groups of four is at least $B+n^{3/4}$. The improved argument after commitment uses only these groups and the maximum deficit $B$. Applying it and the same long opening proves the stronger bound.
