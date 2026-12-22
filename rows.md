# A limit on when Bob can fix a core

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778), Alice and Bob alternate claiming one edge of a complete graph, starting with Alice. Alice wins if her final maximum degree in red exceeds Bob's in blue.

**Theorem.** Let $r\ge2$, $m\ge2r+2$ and $n=m+2r$. Suppose Bob fixes a core of $m$ vertices, one exceptional vertex $x$ in it and an exterior set $S$ of the other $2r$ vertices. He does this either before play or just after the first round, in which case $S$ must contain both played edges. Suppose his strategy guarantees, against all plays, at least $r$ blue edges from each ordinary core vertex (each core vertex other than $x$) to $S$. Alice can beat that strategy in the actual game.

The defeating play may depend on the strategy and the partition it chooses. There are no restrictions on how Bob plays after the commitment except the stated guarantees. He can vary the partners in $S$, play inside the core, or use the edges at $x$ as he wishes. The theorem includes a six-vertex exterior and an eight-vertex core at order 14. It does not exclude a later choice of the core or a strategy with a weaker crossing condition.

## 1. Playing the rows

Call the edges from one ordinary core vertex to $S$ a row. While Alice plays an untouched row to completion, Bob must always answer in it. At a first deviation Alice would already be one edge ahead in that row after Bob's turn. The remaining odd number of edges there gives her at least one more edge than Bob if she keeps playing there, violating his guarantee.

Choose $u$ in $S$. If a round has been played, choose an endpoint of the red edge untouched by the blue one. Alice processes all $m-1$ rows. In each, she first takes the edge to $u$. Put $W=S$ with $u$ removed. Count red incidences at the $2r-1$ vertices of $W$ from the first $2r+1$ rows only. In any further rows Alice can play arbitrarily after taking the edge to $u$.

Use the first $2r-1$ rows for a round robin on $W$. Label $W$ by residues modulo $2r-1$. In row $i$, pair $i-j$ with $i+j$ for $1\le j\le r-1$, leaving $i$ unpaired. Each unordered pair occurs exactly once, since two is invertible modulo $2r-1$. After taking the edge to $u$, Alice faces Bob moving first on this list. She takes the mate of Bob's choice when available, otherwise any remaining edge in the row. This ensures at least one red edge per pair. Thus one may regard each pair of vertices of $W$ as awarding a point to one of them.

For the next two rows Alice uses the following rule after taking the edge to $u$. Order $W$ by increasing red count at the start of the row and always take the first available vertex. Among the first $k$ in this order she gets at least $\lfloor k/2\rfloor$ points, since Bob precedes each of her choices by just one choice.

Write $c_i$ for the resulting counts and $C_k$ for the sum of the $k$ smallest. We claim the following bounds whenever the indices exist.

```math
 C_2\ge2,\quad C_3\ge5,\quad C_4\ge8,\quad C_5\ge11,
 \qquad C_k\ge \binom{k}{2}\quad(k\ge6).
```

Indeed, for any fixed $k$-set $I$ its internal pairs award $\binom{k}{2}$ points to it. When this is its current total, all its members have at most $k-1$ points and every outsider has at least $k$. So it gains at least $\lfloor k/2\rfloor$ in the next ordered row. This suffices for $k=2,5$.

For $k=3,4$ also consider a set with exactly one point above its internal total. Each outsider has at least $k-1$ points and at most one has fewer than $k$. For $k=4$ the two smallest scores in $I$ are at most two because the total is seven. Alice gets at least one of the first two vertices, both in $I$. For $k=3$ the total is four. If there is no outsider the gain is immediate. Otherwise the same argument applies if two scores in $I$ are below two. In the remaining case the scores are $0,2,2$ and at least three of the first four vertices belong to $I$, so Alice gets at least one. Therefore two ordered rows suffice in every case.

## 2. Completing a star

Let $v$ be a vertex of smallest count in $W$. Alice takes $uv$ if still free. If it is already red she skips this instruction. It cannot be blue. On each of her turns she takes a free edge at $u$ until its star is full.

On the $2r$ edges from $u$ to $W$ and $x$, Alice obtains $r+z$ edges with $z\ge0$. This count includes any opening edge at $u$. Indeed the first player on the free part of this star is Alice, and any preassigned edge there is red. At her next turn, exactly $2z$ blue edges have been spent outside the star and the rows, by equality of the move counts, and no red edge there has been taken. There is such a turn since the remaining region contains at least the two cliques of orders $2r$ and $2r+2$ meeting just at $x$, with at most $2r$ blue edges spent.

Alice has red degree $m-1+r+z$ at $u$. For a strict win it suffices that every red degree be at least $r+1-z$, since the total degree at each vertex is $m+2r-1$. The vertices of $W$ have at least $b_i=c_i+[i=v]$ red incidences, using brackets for the indicator. The ordinary core vertices have $r$ each.

## 3. Reserving edges

Work first as if the $2z$ blue edges were available. In the complete graph on $W$ and $x$ give each $i$ in $W$ a disjoint list of $2\delta_i$ incident edges, where $\delta_i=\max(0,r+1-b_i)$. Shorten one list of largest positive demand by one if there is any. Also reserve one edge incident to $x$ for $x$ itself, disjoint from all the lists.

To prove existence, let $B_k$ be the sum of the $k$ smallest $b_i$. If a minimizing set includes $v$, then $B_k\ge C_k+1$. If it excludes $v$, then $B_k\ge k C_{k+1}/(k+1)$ by averaging the smallest $k+1$ original counts after dropping a smallest one. Hence

```math
 B_k\ge \left\lceil\frac{k(k+5)-2}{4}\right\rceil .
```

For $k=1,\ldots,6$ the required integers are $1,3,6,9,12,16$, directly from Section 1. For $k\ge7$ the internal pair bound suffices.

For $k$ up to the number of positive demands the largest possible total list length on $k$ vertices of $W$ is

```math
 2k(r+1)-2B_k-1\le k(4r-k-1)/2.
```

The right side counts the edges incident to a specified $k$-set in $K_{2r}$. Adding $x$ to this set increases that count by at least one unless the set is all of $W$. In the latter case the lists leave a spare edge even before adding $x$. Indeed the total of the $b_i$ is $(2r+1)(r-1)+1$ so if all demands are positive their sum is $2r-1$. Then $4r-3<\binom{2r}{2}$ for $r\ge2$. Zero demands can be omitted. Hall's marriage theorem applied to copies of vertices and their incident edges gives the reservation.

Give $x$ an additional $2r+1$ edges to ordinary core vertices. Within the ordinary core, which has at least five vertices, reserve two edges per vertex by using the edges one and two steps forward in a cyclic order. These lists are all disjoint.

Now remove the $2z$ blue edges. Each list still supplies twice the remaining demand, truncated at zero, except that the one shortened list may lack one edge. If so Alice takes one edge there immediately. Pair enough remaining edges within each list to secure the other required incidences. On each turn Alice answers any blue move in an intact pair by taking its mate and otherwise plays arbitrarily. This guarantees at least one edge per pair. Alice wins, proving the theorem.
