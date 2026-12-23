# Charging a blue incidence outside the red support

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

For the [mixture of groups of sizes one through seven](mixedseven.md) in [Erdős 778(iii)](https://www.erdosproblems.com/778), we improve the delay to at least
```math
    (1-o(1))\frac{n^2}{140k+672}
```
moves for $0\le k=o(n)$. As before, Bob must promise nonpositive sums on each declared group and a win on the individual scores. Larger groups may be ignored if the total number of their vertices and the uncovered vertices is at most $k$.

## The count

Use the [long opening](smallset.md#a-longer-strategy) with all red edges on $p$ vertices and red degrees at most $d$. Test a commitment after a complete round, allowing Bob one extra reply when necessary. Let $U$ be the set left uncovered. For each group $Y$ let $D_Y$ be the negative of its current score sum, and $l_Y$ the parity of the number of free internal edges. Write $s_Y=D_Y-l_Y$. By [the induced tree obstruction for groups](treegroups.md#the-same-induced-tree), these slacks are nonnegative. In the graph where an edge represents an odd number of free crossings, no induced tree with at least two nodes can have every slack strictly below the degree in that tree.

Let $B$ be the greatest individual deficit and $q$ the number of vertices outside untouched groups of four. We claim
```math
 q+4B\le 7p+(5k+24)d+k+17.
```

Consider the groups of size six with no red incidence and $D_Y=1$. Each has just one blue incidence and that edge leaves the group. All its internal edges are free, so its slack is zero. Its blue edge cannot go to another such group, since the free crossing count would then be odd and both slacks would be zero.

For every such group of six, charge one unit to the destination of its blue edge. This destination can be a group or a vertex of $U$. Write $a_Y$ for the number of units sent to group $Y$. We have $a_Y\le s_Y$. Indeed the sending groups have even size and their only played edges are the individual links to $Y$. Thus $Y$ and its senders induce a star with zero slack on the leaves. The induced tree obstruction proves the bound, including the trivial case of no senders by nonnegativity. Each vertex $u\in U$ receives at most its blue degree.

For each other touched group $Y$ missing red, count its vertices and the charges it receives. We have
```math
                  |Y|+a_Y\le5D_Y
```
apart from exceptions of total excess at most five. In fact for $D_Y\ge2$ we have $7+D_Y\le5D_Y$. At $D_Y=1$ the following are the only possible failures.

* A group of size seven has all internal edges free and slack zero. It receives no charge. Between any two such groups a crossing has been played, since otherwise their odd crossing count and zero slacks give a forbidden edge. Each has only one played incidence, so there are at most two such groups, with excess two each.
* A group of size five can fail only when it receives one charge. Its sole blue edge then comes from a sending group of six. There can be at most one such recipient. Indeed two recipients and their two senders induce a path on four nodes. The two recipients have an odd number of free crossings between them, and each has slack one. The two senders have slack zero. This is a forbidden tree. The excess at one recipient is one.

To sum these bounds, allow $7p$ for all groups touched by red, at most $k$ for $U$, and at most five for any untouched group outside the untouched fours, by the [parity argument](mixedseven.md#proof). For the remaining vertices use a budget of five units per unit of group deficit and five per blue incidence on $U$. Each sending group pays five for itself and its sixth unit is counted at the destination. Groups touched by red need pay only $a_Y\le D_Y$ out of their deficit budget.

Account also for $4B$. If a vertex of score $-B$ lies in a group $Y$, count up to seven extra vertices for that group, so its budget can be used solely for $4B$ and the charges it receives. Since each other vertex scores at most $d$,
```math
                4B+a_Y\le 4D_Y+24d+D_Y .
```
If $Y$ is itself a sender, keep its outgoing charge at the destination. The seven extra units already cover the vertices for which its own budget would have paid. If the vertex lies in $U$, its blue degree covers $B$ and also separately bounds the charges it receives, so the fivefold budget there suffices.

Finally, by total score zero,
```math
  \sum_Y D_Y+\sum_{u\in U}\deg_B(u)
     =\sum_{u\in U}\deg_R(u)\le kd .
```
The fixed allowances of five for an untouched group, five for exceptions and seven for the group of the lowest vertex give the claimed count.

## Deadline

Put $N=\lfloor n-k-17-4n^{3/4}\rfloor$ and take
```math
         p=\lfloor N/14\rfloor,\qquad d=\lfloor N/(10k+48)\rfloor.
```
Then $q+4B\le n-4n^{3/4}$. There are at least $B+n^{3/4}$ untouched groups of four. By [the improved rectangle strategy](topcolumns.md#scores-at-commitment) this suffices to rule out the commitment for sufficiently large $n$. We have $p<n/2$, $2d\le p-1$ and $d\to\infty$. The opening guarantees at least $pd-p\sqrt{2d}-2$ moves, giving the result.
