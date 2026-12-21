# A six-clique opening for the biased clique game

Fahd AfwAllah · 21 December 2026 · [AI disclosure](README.md)

**Theorem.** In the second game of [Erdős problem 778](https://www.erdosproblems.com/778), Bob wins for every $21\le n\le41$.

Alice colors one free edge of $K_n$ red, then Bob colors two free edges blue, until the board is full. A player with fewer edges available takes all that remain. Bob needs his largest clique to be strictly larger than Alice's. This extends [the earlier note](proof.md) on 8 through 20. The finite computations in this proof are in [six.py](six.py) and [extra.py](extra.py). Both use only integer arithmetic. Sections 1–5 prove the claim through 40. Section 6 treats 41.

## 1. Opening

Write $A_i,B_i$ for the two turns in round $i$. Name the first red edge $02$ and color $01,12$ blue. The anchors are 0 and 1. Maintain a set $S$ of $t$ recruits outside $0,1,2$ with both edges to the anchors blue, initially empty. Just after $A_{t+2}$, test whether the free graph on $S$ contains either of these graphs as a subgraph.

* Six vertices with all edges except possibly one.
* Seven vertices with all edges except possibly a matching of size three.

If so, Bob uses the four-turn strategy of Section 2 to build a blue four-clique on these vertices. Together with the anchors this makes a blue six-clique. Otherwise he recruits another vertex, avoiding both endpoints of $A_2$ and requiring all its edges to the anchors and $S$ to be free. He colors both edges to the anchors and repeats.

Before a successful test, at most $t-1$ red edges are internal to $S$ when $t\ge1$. Both endpoints must have been recruited before the edge was played, so the first possible such move is $A_4$. If the test fails on $u=6,7,8,9,10$ vertices, at least $2u-10$ internal red edges are needed. For six vertices this is immediate. With at most three edges on seven vertices, they form a matching or removing a vertex of degree at least two leaves at most one edge. For $8\le u\le10$, a graph with $2u-11$ edges has a vertex of degree at least two. Deleting it would contradict the preceding bound, as failure persists under vertex deletion. Graphs with fewer edges can first be padded to this edge count.

It follows that the test succeeds by $t=10$. To check recruitment, there are $n-3-t$ candidates. The two endpoints of $A_2$ and at most one exclusion per move $A_3,\ldots,A_{t+2}$ rule out at most $2+t$ candidates. Each internal red edge saves one exclusion. For $0\le t\le5$ we have $18-t>2+t$, and for $6\le t\le9$ we have $18-t>2+t-(2t-10)$.

## 2. Two local games

Using local labels starting at 0, the following first turns work.

| Order | Edges treated as missing | Blue first turn |
| --- | --- | --- |
| 6 | 01 | 02, 34 |
| 7 | 01, 23, 45 | 06, 16 |

The function `four_turns` checks both rows. Its state is a list of sets of edges still needed for each possible blue four-clique. It starts with all four-sets avoiding the missing edges. Bob can finish if a target needs at most two edges. Otherwise the search tries pairs drawn from the union of the targets. A blue pair is deleted from each target, then targets too large to finish in the remaining turns are discarded. Alice's reply deletes every target containing her chosen edge.

If any target now needs at most two edges, Alice must hit every such target at once, or Bob wins on his next turn. Consequently it suffices to try the intersection of those targets. When there is no immediate threat, try the whole union of the remaining targets. A move elsewhere leaves all targets unchanged and is no better for Alice than deleting some of them. The program accepts a blue choice only if all required red replies allow a win. With one blue turn left, any reply hitting all immediate threats defeats this choice. Restricting the blue choices in the search is harmless for a positive certificate. If extra blue moves are available, Bob can take arbitrary free edges. This also applies if he finishes early.

By $B_{t+5}$ the blue six-clique is complete. We bound the red danger immediately after $A_{t+6}$. There are plenty of edges for these turns since $t\le10$ and $n\ge21$.

## 3. How many recruits must red edges touch?

Among the first $t-1$ recruits the previous failed test gives at least $\ell=2t-12$ internal red edges. For $t=6$ we simply use zero. Lower bounds $s$ for the number of recruits touched by these edges are as follows.

| $t$ | 6 | 7 | 8 | 9 | 10 |
| --- | --- | --- | --- | --- | --- |
| $\ell$ | 0 | 2 | 4 | 6 | 8 |
| $s$ | 0 | 3 | 4 | 6 | 8 |

The first three columns are immediate. For $t=10$ the failed test on nine vertices has exactly eight red edges. No vertex has degree above two, by the bound on eight vertices after deletion. Thus at least eight recruits are touched.

For $t=9$ the failed test on eight vertices has six or seven red edges. With six, maximum degree is at most two by deletion, as required. With seven, maximum degree is at most three. On at most five nonisolated vertices the degrees must then be $3,3,3,3,2$. Some two of the degree-three vertices are nonadjacent, since otherwise the fifth would be isolated. Deleting those two leaves only one red edge on six vertices, a contradiction.

## 4. Shifting while preserving the number of nonisolated vertices

Let $U(v,q,h)$ be the maximum, over red graphs with $q$ edges and exactly $h$ nonisolated vertices on $v$ vertices, of the sum of $3^r$ over all six-sets, where $r$ counts their red edges. Blue edges are disregarded here.

For $i<j$ shift every edge $jx$ with $x\ne i$ and $ix$ absent to $ix$. As in [Section 5 of the previous note](proof.md), pair sets containing exactly one of $i,j$ by exchanging them. The sum of their edge counts stays constant, and the count for the set containing $i$ becomes at least the old maximum. Convexity shows the sum of weights cannot decrease. Sets containing both or neither keep their weights.

Use only shifts between vertices at distance one or two. The edge $ij$ or a common neighbor keeps both vertices nonisolated and connected. Every moved neighbor remains in the same component. Iterate until stable, which is possible since every nontrivial shift decreases the sum of endpoint labels.

In each nontrivial component its least vertex $i$ is now universal. Otherwise a shortest path from $i$ to a nonneighbor starts $i,x,y$, with $iy$ absent. Shifting from $x$ to $i$ would move $xy$, a contradiction. Thus all pairs in the component have distance at most two and the component is fully shifted.

Relabel a component in its inherited order from 0. Its positive forward row lengths form a strictly decreasing partition of its edge count. Indeed each row is an initial segment of the later vertices, and every preceding row reaches at least as far. A first row of length $a$ means exactly $a+1$ vertices. Conversely each such partition specifies a connected shifted graph on that many vertices.

The function `graphs` enumerates multisets of these partitions totaling $q$ edges. For each component take the polynomial whose coefficient of degree $j$ sums the weights over its $j$-sets. Multiply the polynomials, discarding degrees above six, and include $(1+x)^{v-h}$ for the isolates. The degree-six coefficient gives the weight sum since internal edge counts add across components. Maximizing at each $h$ gives `support_maxima`.

The helper `value` evaluates coefficients by excluding or including the least remaining vertex. A vertex carries a mark count for neighbors already included. Inclusion multiplies by three to the power of that count and increments counts on the initial segment of later neighbors.

## 5. Upper bound and defense

A live set contains no blue edge. Sum $3^r$ over all live six-sets to obtain $P$. In this section assume $n\le40$. Pad the board to 40 vertices with free edges, which can only increase $P$. Let $d$ be the sum of the red degrees of the anchors and $y$ the red degree of vertex 0. We have $1\le y\le d$ since $02$ is red and $01$ is blue.

The graph on the 38 nonanchors has $q=t+6-d\ge\ell$ red edges. Let $h$ count its nonisolated vertices. We have $h\ge s$, and $h\ge s+2$ if $d=1$, since then $A_2$ avoids the anchors and its endpoints were excluded from $S$. At most $e$ red edges among nonanchors have both ends outside $S$, where

```math
 e=\min\left(q-\ell,\binom{h-s}{2}\right).
```

The sum on nonanchors is at most $U(38,q,h)-D$, with

```math
 D=\binom{38}{6}-\binom{34}{6}-4\binom{34}{5}.
```

Indeed $D$ counts six-sets containing at least two vertices of Bob's blue four-clique in $S$. Each counted at least once in weight before imposing the blue exclusions.

For the other sets, let $T(v,5,e,b)$ denote the maximum weight sum over five-sets on $v$ vertices with $e$ red edges and $b$ marked vertices, counting a mark like an extra internal red edge. As in [Section 5 of the previous note](proof.md), unrestricted shifts with simultaneous shifting of the marks leave an initial segment of marked vertices and a shifted graph. The function `link` uses this enumeration. Extra edges or marks can only increase the sum.

A live set containing 0 avoids 1 and $S$. A live set containing 1 also avoids 2. Thus

```math
 P\le U(38,q,h)-D+T(38-t,5,e,y)+T(37-t,5,e,d-y).
```

For the second link we may still use all $d-y$ marks, as $12$ is blue. The function `bound` maximizes the right side over the stated ranges, yielding the following upper bounds.

| $t$ | Upper bound |
| --- | ---: |
| 6 | 11,144,343 |
| 7 | 11,088,451 |
| 8 | 14,030,663 |
| 9 | 14,152,959 |
| 10 | 14,284,712 |

All are below $3^{15}=14,348,907$. Bob now takes a free edge of maximum load twice per turn, recomputing after each choice. The load is the sum of the current weights of live six-sets containing the edge. Each blue edge removes its load and cannot increase any other load. Alice adds twice the load of her chosen edge, at most what Bob just removed. A short last blue turn can only help. Thus $P$ remains below the weight of a single red six-clique, and Bob wins.

## 6. One more vertex

**Addendum.** Bob also wins at $n=41$.

Repeat the calculation of Section 5 with 39 nonanchors, keeping the component list for each shifted graph. The function `exceptional` in [extra.py](extra.py) checks every row before taking the maximum over component lists. Only seven rows give a bound of at least $3^{15}$. Each has a component $H$ with six vertices and thirteen edges, and at most two other nontrivial components, each a single edge. Since the shifts of Section 4 preserve component vertex sets and internal edge counts, the original red graph on the nonanchors in such a case has this same description. The sum of the two anchor terms is at most $395703$ in all seven rows.

Bob can compute $P$ directly after $A_{t+6}$. If it is below the threshold he uses the usual defense. Otherwise the shifted bound must also exceed or equal the threshold, so the exceptional description applies. Bob colors the two nonred edges of $H$ blue, taking any spare choices elsewhere if either is already blue.

After Alice's next move the contribution of sets containing an anchor is at most $3\cdot395703$. For the other sets we keep only the two blue exclusions in $H$. Before Alice's move the red edges outside $H$ on the nonanchors form a matching of size at most two. Enlarge it to size two for the estimate. Alice's next edge has an endpoint outside $H$, since all edges of $H$ are colored. If her edge avoids the anchors, mark one such endpoint. Counting the mark as an extra red edge in every set containing it bounds the effect of her move. If her edge meets an anchor we may still mark any nonanchor outside $H$ for an upper bound.

The two blue edges in $H$ meet or are disjoint. The marked vertex lies on the matching or off it. For each of these four cases `contribution` enumerates subsets of the six vertices of $H$, four matching endpoints and one further vertex, filling to size six from 28 isolated vertices. The largest sum is $13042779$. We have

```math
 P\le13042779+3\cdot395703=14229888<14348907.
```

Bob can therefore use the same greedy defense from here.
