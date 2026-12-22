# How late can Bob be forced to choose his minimum?

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778) let $D_v$ be red degree minus blue degree. Bob needs $\max D+\min D\le0$. A useful way to win is to bound the maximum and guarantee a sufficiently negative score on [one of two chosen vertices](joint.md). How large a set of candidates might Bob need to name in advance?

At any position call $S$ a **witness set** for a continuation strategy if every play against that strategy ends with
```math
 \max_v D_v+\min_{w\in S}D_w\le0.
```
The strategy is allowed to change its threshold as often as it likes. Knowing the identity of a vertex attaining the minimum is sufficient. The condition also allows using any vertex in $S$ that offsets the maximum.

**Theorem.** For every integer $n\ge9$, put $`k=\lfloor(n-1)/2\rfloor`$. There is a legal position of $K_n$ with Alice next and $k-1$ complete rounds left in which Bob wins. For any $0\le r\le k-1$, the smallest size of a witness set Bob can guarantee to name after $r$ further rounds is exactly $k-r$. Thus in such a position he may need all but one of the remaining complete rounds before he can name a pair.

This is a result about legal positions, with both players' moves in the prefix specified. We do not assert that Alice can force that prefix against a winning strategy from the empty board.

## The path

Let $`\delta=\binom n2\bmod 2`$ and $t=k-\delta$. The free edges form the path

```math
 x_1,b_1,x_2,b_2,\ldots,x_{k-1},b_{k-1},x_k
```

plus, if $\delta=1$, a disjoint edge $PQ$. The two end vertices start at $1-t$, the other $x$ vertices at $2-t$, and all the $b$ vertices at $t$. All scores outside the path are between $2-t$ and $t$ after counting $PQ$ as red. Even if that edge goes to Bob, every outside score stays at least $-t$.

Every $x$ has final score at least $-t$. If Bob ever lets Alice take both edges at one $b$, its score becomes $t+2$ and Alice wins. Thus whenever she opens the two edges at a fresh $b$, Bob must take the other. Any violation lets Alice take the remaining edge there on her next turn.

Bob can ensure one edge of each color at every $b$. He always replies on the other edge of the pair Alice opens. If she takes $PQ$ or completes a pair started earlier by Bob, he starts a fresh pair whenever he has a move. This works since there is just one possible extra edge and it is used before Bob needs to start a pair. He takes one edge at a different $b$ on each of his $k-1$ turns. If present, $PQ$ ends up red.

Draw an arrow on the edge $x_i x_{i+1}$ of a new path toward the endpoint that received the blue incidence at $b_i$. A vertex with every incident arrow pointing toward it has final score $-t$, while every other $x$ has score $2-t$ or $4-t$. There is always a sink, as a directed walk along arrows in the finite path must stop. The maximum is $t$, attained at every $b$, so Bob wins and the sinks are precisely the witnesses on the completed board.

After $r$ rounds remove the $r$ already oriented edges of the new path, leaving $r+1$ intervals, counting isolated vertices. Mark the tail of each already oriented edge. There is an interval containing no such tail. Every arrow already assigned at its boundary points inwards. After the other arrows are assigned this interval must contain a sink. Bob can name the whole interval, which has at most $k-r$ vertices since each other interval is nonempty.

Conversely, Alice can orient the first $r$ edges consecutively toward the right. She opens each pair at its left endpoint, forcing Bob to take the right one. Every one of $x_{r+1},\ldots,x_k$ can now be made the **unique** sink by orienting all remaining edges toward that vertex in the same manner, leaving $PQ$ until the very end when present. Thus Bob must include all $k-r$ candidates. This proves the claimed exact size.

## A legal history

Use additional vertices $P,Q$ and, for even $n$, one further vertex $R$. Write $B$ for the set of vertices labeled $b_i$. First describe the red edges, provisionally including $PQ$. Let $`q=\lceil k/2\rceil`$.

* On the two sides $(x_1,\ldots,x_k)$ and $(b_1,\ldots,b_{k-1},Q)$ take the $q$-regular bipartite graph joining vertex $i$ of the second list to $x_{i+2},\ldots,x_{i+q+1}$ with indices read modulo $k$. This avoids the path since $q\le k-2$.
* Take the clique on $B$, deleting a perfect matching within $B$ if $k$ is odd. Join $P$ to every vertex in $B$ and to $Q$.
* When present, join $R$ to $Q$ and also to all the $x$ vertices if $k$ is even or to all of $B$ if $k$ is odd.

Leave the path free, also leaving $PQ$ free if $\delta=1$. Color the rest blue. To check the scores, the provisional red degrees at the $x$ and $b$ vertices are $q+[n\text{ even and }k\text{ even}]$ and $q+k-1-[k\text{ odd}]+[n\text{ even and }k\text{ odd}]$ respectively. The brackets are indicators. At $P,Q$ they are $k,q+1+[n\text{ even}]$, and at $R$ the degree is $k+[k\text{ even}]$. Subtracting the blue degrees gives the stated scores along the path and the following provisional outside scores.

| $n\bmod 4$ | $t$ | $P$ | $Q$ | $R$ |
| --- | --- | --- | --- | --- |
| 0 | $k$ | −1 | $4-t$ | −1 |
| 1 | $k$ | 0 | $2-t$ | |
| 2 | $k-1$ | −1 | $2-t$ | 1 |
| 3 | $k-1$ | 0 | $2-t$ | |

The path scores sum to $2k-2-t$. Adding the provisional outside scores gives $2\delta$. Leaving $PQ$ uncolored when $\delta=1$ makes the sum zero, so equal numbers of red and blue edges have been used. Interleave them in any order within each color, starting with red, to realize this position.

## A three-candidate example inside D

In [the auxiliary game T](responses.md), the following legal sequence begins with D followed by `03,89,16,67`. Alice's edges and Bob's replies alternate from left to right.

```text
34 56 35 68 06 69 36 03 89 16 67 78 59 45 49 39 79 29 57
28 47 27 58 19 48 17 18 15 25 14 38 09 37 08 46 07 26 05
```

The free path is `0,4,2,3,1` and the scores in vertex order are $(-2,-2,-1,3,3,1,1,1,1,-1)$. The same path argument applies because all other scores have absolute value one. On this board Bob wins and must keep three possible witnesses before the last two rounds. This continuation gives neither player a guarantee at D itself.

Run `python3 -B witnesses.py` to check the construction, the finite example and the exact bound on small paths.

For an additional independent minimax check, run `python3 -B verify_witnesses.py` with Python 3.10 or later. This checks orders 9 through 16 from the displayed positions. At a terminal board record every singleton that works. At a blue turn take the union of the families of sufficient sets in the children. At a red turn combine one sufficient set per child by taking their union, since the announced set must work against every choice. Retain inclusion-minimal sets. The optimum at a later announcement time propagates by minimization on blue turns and maximization on red turns. This allows all legal moves, including those outside the proposed strategy. The all-orders argument above is independent of these checks.
