# When Hall's condition fails by just one

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the residual game](twoactive.md) and [the incident demands](hallactive.md). Suppose Bob can force a strict win as second player but cannot force a heavy win as first player. There are $g=2r>0$ edges and $n$ active vertices, forming a set $V$. Put
```math
 b_i=W_i-1,\qquad Y=\{i\in V:b_i>0\},\qquad
 d(X)=2\sum_{i\in X} b_i-I(X)=e(X)-\sum_{i\in X}(s_i+2)
```
for $X\subseteq V$, where $I(X)$ counts edges meeting $X$ and $e(X)$ counts edges inside $X$.

**Theorem.** If every initial score is at least minus one, then the maximum of $d(X)$ cannot be one. Consequently a maximum at most one under this score bound gives the [two-center classification](hallactive.md).

By [the finite classification](twoactive.md) and the validity of Hall's condition in that family it suffices to take $r\ge5$. Suppose the maximum is one. Recall that $b_i\ge0$, all isolates have score zero and the total demand $\sum b_i$ is $2r+1-n$. Since $d(V)=2r+2-2n\le1$, we have $n\ge r+1$.

## Starting inside a minimal deficient set

Only sets within $Y$ need be considered, since removing a zero-demand vertex cannot lower the deficiency. For all $A,B\subseteq Y$,
```math
 d(A\cap B)+d(A\cup B)=d(A)+d(B)+e(A\setminus B,B\setminus A),
```
where the last term counts edges between the two indicated sets. Thus every set of deficiency one in $Y$ contains the same nonempty smallest one $M$. Write $q=|M|$.

Inside $M$ the degree at $i$ is at least $s_i+3\ge2$ by removing $i$ and using minimality. Also $e(M)\ge q+1$, so $q\ge4$.

Alice starts with an edge $xy$ in $M$. Decrease both demands by one and remove the edge. For any set meeting this move the deficiency decreases by at least one, and by three if it contains both ends. All previously deficient sets in $Y$ contain both. Hence Hall's condition holds. Moreover every now tight set in $Y$ misses both ends.

If $n\ge r+2$, Alice can meet all remaining demands starting with Bob to move, using pairs as [in the timing argument](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible). This takes at most $1+(2r+1-n-2)\le r-2$ red moves in total, a contradiction. So $n=r+1$ and the total demand is $r$.

## Making a second saving

Call another edge within $Y$ eligible if both ends still have positive demand. There can be at most one eligible edge. Indeed suppose there are at least two. Let Bob take $h$. If no tight set within $Y$ meets $h$, Alice takes any available eligible edge. Otherwise all tight sets meeting $h$ have a common tight intersection meeting $h$. To see this, intersect any two of them using the displayed identity for the graph just before $h$. Both the intersection and union must be tight, and no edge runs between the differences. Thus the intersection meets $h$ too. Iterate.

This intersection misses $x,y$. Its internal edge count equals the sum of the original $s_i+2$ on it, at least its cardinality. It is nonempty and the graph is simple, so it contains at least three edges. Alice can take one other than $h$, necessarily eligible.

After that second red move Hall's condition holds. The blue move raised each deficiency by at most one. Every set it made deficient has been touched by the new red move, lowering its deficiency by at least one. Thus Alice reaches all demands within $2+(r-4)=r-2$ moves, impossible. This proves the claimed restriction on eligible edges.

## The shape of the smallest set

For any edge $xy$ of $M$ at most one edge in $M$ misses both ends. Write $d_i$ for the degrees inside $M$, with minimum $\delta$. Then $d_x+d_y\ge e(M)$ for every edge. If $q\ge5$, an edge at a minimum-degree vertex gives
```math
 q\delta/2\le e(M)\le \delta+q-1.
```
Hence $\delta=2$, $e(M)=q+1$ and a neighbor of a degree-two vertex is universal. The two edges outside that star must touch every other vertex. This requires $q=5$ and two disjoint edges. Each has degree sum four instead of at least six.

Thus $q=4$ and $M$ spans at least five edges. If some $b_x\ge2$ in $M$, open an edge $xy$ there. At least two edges of $M$ avoid $y$ and both are eligible. Hence each demand in $M$ is one. Furthermore there can be no edge within $Y$ outside the edges of $M$. Such an edge touches at most one vertex of $M$. Choose an edge of a four-cycle in $M$ avoiding that vertex. Both the opposite cycle edge and the extra edge would be eligible.

Since $d(Y)\ge d(V)=0$, we have
```math
 0\le d(Y)=1-\sum_{i\in Y\setminus M}(s_i+2).
```
So there is at most one vertex in $Y$ outside $M$. There must be one, since $r\ge5$. Its initial score is minus one and its demand is $r-4$, giving degree $2(r-4)+1$. But it only has neighbors outside $Y$, of which there are $r-4$. This contradiction proves the theorem.
