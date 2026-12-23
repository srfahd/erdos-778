# A limit on independent transfers by an odd number of vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider [Erdős 778(iii)](https://www.erdosproblems.com/778). Suppose Bob can play first and win strictly on a core of order $m$. Let $t$ be the final largest blue-minus-red score there before exterior contributions. Each core vertex gaining at most one in red-minus-blue score from outside preserves the nonpositive comparison on the core, since the strict victory there gave a margin of at least two in signed scores. In particular the full game has some score at most $1-t$. On adding $2h+1$ vertices it would suffice to keep $h$ exterior pairs at nonpositive sums and the last exterior vertex at score at most $t-1$.

The [degree count](degree.md) gives $t\ge 3$ when $m$ is even, $t\ge 4$ when $m\equiv1\pmod4$, and $t\ge2$ when $m\equiv3\pmod4$. We test the bounds one and two. The [strategy with a stronger degree guarantee](gapfive.md#what-suffices) gives $t\ge4$ in the second odd residue too. Thus the bound three, outside this obstruction, suffices for every odd $m\ge5$ when such a strict win exists.

**Proposition.** Fix $h\ge1$ and $m\ge 2h+4$. Set $L=2$ if $h$ is even, $L=1$ if $h$ is odd. On $K_{m+2h+1}$ Alice can prevent the following plan.

* At some point just after a blue move, choose a core of order $m$ with exactly one blue edge played in it and no red edge. This includes starting the core on the move of commitment and retaining an earlier blue move as the opening.
* Partition the $2h+1$ other vertices into $h$ pairs and one vertex $v$. With Alice next on the free exterior edges, use any strategy there to guarantee that each core vertex gains at most one from outside, the final sums on all pairs are nonpositive and $v$ finishes at most $L$.

All scores are red minus blue. Exterior edges are those with at least one endpoint off the core. A row is the $2h+1$ edges to one core vertex. The exterior strategy may be adaptive. The statement includes the obstructions with three extra vertices and bound one, or five extra vertices and bound two. It assumes nothing about the winner of the ordinary game on $m$.

## Opening

Alice makes a matching. If her first move is 01 and the reply is disjoint, call the reply 23 and take 24. If the reply is incident, take an edge on two untouched vertices. Through red move $h+1$ take all remaining red edges on two untouched vertices. This is possible since after $h$ rounds at most $4h$ vertices have been touched and the board has at least $4h+5$ vertices.

Continue the matching for up to $2h+2$ red moves. A matching of this size requires too many exterior vertices. If the matching cannot be extended after $s\le 2h+1$ red moves, all vertices missed by red form a blue clique. Any exterior must include at least $s$ matched endpoints, so the core includes at least $m-s\ge3$ vertices from that blue clique. Such a core is impossible even later.

Suppose Bob commits after $s$ rounds. Let $\ell$ count internal exterior red edges and $k$ count blue crossings. Put $q=s-\ell-k$, the current sum of the row contributions. The sum of the exterior scores is $2-q$ since there are $s-1$ blue exterior edges. Write $d_i$ for the current sum on pair $i$ and $d_v$ for the current singleton score.

## Forced replies

At every Alice turn each score or sum subject to an upper bound must already be at most that bound. Otherwise Alice keeps taking a remaining edge of greatest weight at that coordinate, counting both ends of a pair's internal edge. Each red move scores at least as much there as the next blue move costs. A pair at its bound cannot have its internal edge free, as Alice could then gain two and Bob recover only one. When Alice touches a coordinate at its bound, Bob must answer at that coordinate.

Let $R$ be the number of rows with a single red edge and no blue. The matching gives $R\ge q$. Write $a_i,z$ for the numbers of these rows whose red edge is at pair $i$ and at $v$ respectively. Put $a=\sum_i a_i$. In particular $z\le1$. Alice can consume the $2h$ remaining edges in any of these rows with all blue replies forced in that row. Thus to attack pair $i$ she can take the unique remaining edge at that pair in each of its $a_i$ rows. Against $v$ she can take the unique remaining edge at $v$ in each of the $a$ rows. Considering these attacks separately gives
```math
d_i\le-a_i,\qquad d_v\le L-a.
```
Hence $q\ge2-L+2a$. Also $q\ge1$ since $d_v\le1$ by the matching. As $q\le R=a+z$, the only possibilities are

* $q=1$, $a=0$, $z=1$,
* $q=2$, $a=1$, $z=1$, $L=2$.

## Two units

This case requires even $h$. Name the pair with $a_i=1$ the first pair. Equality holds in all the bounds, so $d_1=-1$, $d_i=0$ on all other pairs and $d_v=1$. No blue edge has touched $v$.

Alice exhausts the row whose red edge meets the first pair. She starts with the other edge to that pair and answers any blue edge to another pair with the mate in the same row. The blue moves must stay in the row. When Bob takes the edge to $v$, the remaining edges come in complete pairs. Opening one forces its mate since the pair and row are both at their bounds. Thus all the pair sums end at zero.

Their $h$ internal edges must already be occupied. The remaining number of edges between any two pairs must be even. Indeed Alice can take those edges in succession, forcing replies of the same type. Since no internal exterior edge at $v$ has been played, this accounts for all played internal exterior edges and their number is even. But its value is
```math
s-1-k+\ell=1+2\ell.
```

## One unit

We have $R=q=1$. Thus every blue crossing lies in a different row containing red. The matching already uses $v$ in the red-only row, so $d_v\le1$. The sum $2-q=1$ forces $d_v=1$ and every pair sum zero. No blue edge meets $v$.

In any row containing one red and one blue edge, both must meet the same pair. Otherwise let the two pairs be $i,j$. Alice first exhausts the edges between $i,j$, forcing responses of the same type. She then takes the remaining edge in the row at $i$. Bob must answer at $i$, and can touch neither $j$ nor the same row. Now Alice takes the remaining edge at $j$ in that row. Bob must answer both at $j$ and in that row, which is impossible.

It follows that the crossings contribute zero on each pair. The pair's internal edge is occupied because its sum is at the bound. If it is blue then two red incidences inside the exterior are needed to compensate. If it is red then those two incidences are already present. The matching therefore uses every paired vertex in an internal red edge. Hence $\ell=h$, $s=h+1$ and $k=0$. Every exterior blue edge must have both endpoints in the red matching.

By Alice's opening the first blue edge has an endpoint outside her first $h+1$ reds. It must therefore be the core blue edge. If it is disjoint from 01, the red edge 24 has to be the crossing and 4 must be $v$. If it is incident to 01, then 01 is the crossing. In either case the second blue edge has to join two endpoints of internal red edges. All red moves numbered 3 through $h+1$ use vertices untouched by the second blue move. Only the two endpoints of the earlier internal red edge remain possible, but their edge is occupied.

The contradiction proves the proposition. This gives no obstruction to strategies using later information about the core play or comparing the exterior scores without designated nonpositive pairs.
