# Three cuts of a positive path

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](incidence.md) with both strategy hypotheses. Assume maximum deficiency two and all initial scores at least minus two. In particular the smallest maximizer on the positive demands consists of two nonsingleton trees by [the two-tree reduction](cyclicboard.md). Write $t_i=s_i+2$ and call a vertex with $t_i=0$ a zero.

**Theorem.** Two vertices of initial score two are at distance at least four in the positive subgraph. Let $P$ be an induced path with scores two at the ends and one inside, of length at most seven. Split it at a middle edge into parts of sizes differing by at most one. At least one of the following must hold.

* Some zero is adjacent to at least three vertices of $P$.
* Two adjacent zeros have two neighbors each in $P$, all on one side for one zero and all on the other side for the other.

In the second case the two zeros are one of the two deficient trees. The test applies separately to either choice of a middle edge.

## Preparing the last attack

As in [the positive path argument](positivepaths.md), Alice seeks a score at least four and a floor of minus four. The latter requires $c_i=\max(0,b_i-1)$ red incidences at each vertex. Keep the actual remaining demands by subtracting red incidences and truncating at zero. Suppose it is Alice's turn and a vertex $y$ has score three. It has at least one free edge by parity. If it has $l$ edges still free, winning there requires $(l+1)/2$ further red incidences.

For a set $X$ of $m>0$ other vertices still requiring positive demand for the floor, let $d'(X)$ be the current deficiency for the floor and put
```math
 Q(X)=d'(X)+\deg_X^{\rm free}(y),\qquad Q(\varnothing)=0.
```
After taking $yz$ in red, the new deficiency on $`X\cup\{y\}`$ for the winning targets is at most $Q(X)$, improved by two if $z\in X$ and all vertices considered are still demanded. Indeed the target at $y$ alone had deficiency one and the red edge removes that unit. On $X$ alone the new deficiency is at most $d'(X)$.

Thus if $d'(X)\le0$ and $Q(X)\le1$ for every $X$, Alice wins. For a positive maximum, take the free edge $yz$ into the smallest maximizer of $Q$. This hits every positive set by supermodularity, and such an edge exists by the bound on $d'$. Otherwise take any free edge at $y$. Apply Hall to the remaining targets.

After $j$ complete rounds we have
```math
 d'(X)\le d(X)-2m+j,\qquad
 Q(X)\le d(X)-m+j.
```
For the first inequality we may count just the blue moves meeting $X$ in place of $j$, and subtract at least one per red move meeting $X$. All sets considered lie in the original positive demands. We have $d(X)\le m-1$ by simplicity and $D=2$. In fact $d(X)\le1$ for $m\le3$ since a maximizer would contain the two nonsingleton trees. This proves the attack when $j\le2$.

## Choosing the cuts

A current piece of the path is either a singleton with score three, or a path with scores two at the ends and one inside. On a nonsingleton take a middle edge in red. Both pieces now have the required scores and the blue reply can hit at most one piece because the path was induced. Repeating on a missed piece reaches a singleton in at most two rounds if the path started with at most four vertices. This proves the distance bound by taking a shortest path between closest vertices of score two in the positive graph, using [the upper score test](upperhall.md).

Now suppose $P$ has at most eight vertices and neither exception holds. Make the first cut with blue reply $h_1$. We can choose a missed piece $H$ such that each zero on $h_1$ has at most one neighbor in $H$. Indeed if $h_1$ hit one piece this follows from the first exception being absent. If it missed both, at most one choice is forbidden by each zero. The only possible conflict is the second exception. Adjacent zeros have deficiency one together, so by intersection with the smallest maximizer they contain an entire tree, necessarily just this edge.

Cut $H$ with blue reply $h_2$. If some zero $u$ lies on both replies, choose a missed piece $J$ that has **no** neighbor of $u$. This is possible because $u$ has at most one neighbor in $H$, already on the other side if $h_2$ hits $H$. Otherwise take any missed piece $J$. We may assume $J$ is an edge because a singleton already gives the attack. Cut that edge with reply $h_3$ and take $y$ to be a missed singleton. If $h_3$ joins two zeros, choose $y$ not adjacent to the zero on both $h_1,h_3$ if there is one. Indeed $h_3$ then misses both choices and that zero has at most one neighbor in $H$.

## Three different blue moves

Suppose first that no zero belongs to all three replies. Then $d'(X)\le0$ for every $X$. This follows from the bounds above for $m\ge2$ or for a singleton of positive slack, and uses the supposition for a zero singleton. Likewise $Q(X)\le2$, with equality possible only at $m=2$, on two adjacent zeros both still adjacent to $y$. In fact a singleton has $Q\le1$ by the bound on $d'$, and at $m=3$ we have $d(X)\le1$.

If the maximum is two, let $C$ be a maximizing pair. Every positive set intersects $C$ in a positive set by supermodularity. Hence Alice can take $yz$ with $z\in C$ hitting them all unless **both** singletons in $C$ are positive. That would require at least two blue incidences at each, forcing one of the replies to be the edge on $C$, and the other two replies to hit different ends of that edge. If the edge on $C$ was $h_1$ or $h_2$, a zero in $C$ common to those replies has no neighbor in $J$. If it was $h_3$, a zero in $C$ common to $h_1,h_3$ is not adjacent to $y$. Both alternatives contradict the equality conditions. Thus the attack succeeds.

## Three replies at one zero

Suppose a zero $u$ belongs to all three replies. It has no neighbor in $J$, so neither endpoint was hit by the last reply. While the latest blue move meets $u$, starting with $h_3$, play any remaining edge there in red. Such an edge exists since $u$ has even initial degree and an odd number of played edges there at each of these turns. Eventually a blue move misses $u$. It hits at most one endpoint of $J$, so choose the other as $y$ with score three.

There were $z\ge3$ blue moves at $u$ and $z-2$ red moves there. For $X$ missing $u$, at most $`e(X,\{u\})`$ of these blue moves meet $X$, by simplicity, and
```math
 d(X)+e(X,\{u\})=d(X\cup\{u\})\le2.
```
Allowing for the last blue gives $d'(X)\le3-2m$ and $Q(X)\le3-m$, sufficient when $m\ge2$. For a singleton use $d(X)\le0$ and at most one link to $u$, giving $d'(X)\le0$ and $Q(X)\le1$.

For $X$ containing $u$, the counted moves increase the deficiency by at most $z+1-(z-2)=3$. Thus $d'(X)\le d(X)-2m+3\le2-m$. Since $y$ misses $u$ this gives $Q(X)\le1$. For the singleton $u$ the last blue is irrelevant and $`d'(\{u\})\le0`$. The last attack again succeeds.

