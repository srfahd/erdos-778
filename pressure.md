# A link from score two to a deficient tree

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](incidence.md) with both strategy hypotheses and maximum deficiency two. Suppose the smallest maximizer $K$ among the vertices $Y$ with positive demand is the disjoint union of two trees $T_1,T_2$, **both having at least two vertices**, with $t_i=\deg_K(i)-1$ on $K$. Write $O=V\setminus K$ and $P=Y\setminus K$. On $O$, take the original demands and use only edges within $O$. Call a subset of $P$ tight if its deficiency on this board is zero. This board has a Hall assignment by [deficiency subtraction](twotrees.md#separating-the-parts).

**Theorem.** Suppose $v\in O$ has initial score two and has a unique neighbor $x$ in $T_1$. Then opening $vx$ forces any strict second-player strategy to answer $vz$ for some $z\in P$ belonging to a tight set avoiding $v$.

If $n=r$, in particular $v$ must have such a neighbor of positive demand despite the presence of the other tree. More generally, if $Y=K$, no vertex of score two outside the trees may have exactly one neighbor in either tree.

## The forced response

We have $n\ge r$ by the deficiency of $V$ and may take $r\ge8$ by [finite classification](twoactive.md). All slacks are nonnegative, since on $O$ each is at least the number of links to $K$. The reply must meet $v$. Otherwise Alice takes a second edge at $v$ and pairs to reach score at least four there and a floor of minus four elsewhere. Indeed her red targets are $b_v+3$ and $\max(0,b_i-1)$ elsewhere. For any nonempty set $X$ of $m$ other still demanded vertices the new deficiency is at most
```math
 d(X)-2m+1\le0.
```
Adding $v$ increases this upper bound by at most $m$, since its new slack for the target is zero. The result is nonpositive as $d(X)\le\min(2,\binom m2)\le m-1$. The singleton at $v$ is itself tight. This contradicts strictness.

Write the blue move as $vz$. It cannot go into $T_1$. Suppose it goes into $T_2$, or it goes into $O$ without meeting a tight set avoiding $v$. In either case Alice can play a next red edge $uw$ of $T_2$ so that all remaining demands admit a pairing. If $z\in T_2$ choose $u=z$. Otherwise take any edge of $T_2$.

Indeed assign to each tree all its incident moves. Each starts with deficiency one and every proper subset has deficiency at most zero. The red link repairs $T_1$. The internal red edge repairs $T_2$, since any blue move there hit $u$ and the red move lowers the deficiency of the whole tree by three. On $O$ the only possible loss of a move is the blue edge $vz$ itself. Every tight set it meets then contains $v$ and gets a credit from the opening. This proves the pairing claim.

## Two large lists

Put $a=n-r$ and $\eta=1$ if $v\in Y$, zero otherwise. The total initial demand is $2r+1-n=r+1-a$. The two red moves used $3+\eta$ demand incidences, leaving $r-2-a-\eta$. By [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible) we must have $a+\eta\le1$.

We show that there is a pair $C\subset Y$ such that, writing $B=\sum_{i\in Y\setminus C} b_i$ and $`j=|C\cap\{x,u,w\}|`$,
```math
 B\le\begin{cases}
 3+\eta-j & a+\eta=1,\\ 5-j & a+\eta=0.
 \end{cases}
\tag{1}
```
For $a+\eta=1$ the remaining assignment has three unassigned moves, with another saving impossible by timing. The [clearing and extras argument](nopending.md#clearing-the-eligible-edges) leaves at most two demanded vertices. That argument uses only the assignment, timing, and the light outcome when all demands are met. Its cleared edges between still demanded vertices are blue, and the one unassigned red move can give an extra to at most one such vertex. The initial credit at $v$ if $\eta=0$ is at a vertex outside these lists. Nor can a single list supply $2(r-3)>n-1$ moves. Take the two demanded vertices as $C$. All original demands outside $C$ were met by the two red moves, giving (1).

If $a+\eta=0$ we have one unassigned move. Use [the waiting argument](onefree.md#waiting-for-a-third-saving). For clarity, the following are the counts needed here, since now $n=r$. At this point there are at least two demanded vertices as $2(r-2)>n-1$. Answer every blue opening of a pair by its mate until the first opportunity to take an edge between live heads, incident to the head of the blue opening if that move was assigned. A head is live when it still has an untouched pair. A free edge between initially demanded vertices keeps all pairs at its ends intact up to this opportunity. Otherwise a move at one of those heads would have offered this very edge. In particular any earlier such edge was taken in blue, and no earlier mate gave an extra to another demanded vertex. The first unassigned blue move, if reached without an opportunity, would therefore leave all the heads at minus two by splitting the pairs, impossible in a light outcome.

Take the offered red edge at the first opportunity. From the two lists discard two entries each, including the last blue and red moves if assigned. This leaves three unassigned moves, with a further saving impossible. As in [the count of extras](onefree.md#counting-possible-extras), take as $C$ the original heads at the start of the wait except those endpoints of the offered edge whose demand at the start of the wait was one. Any exhausted head in $C$ had all its edges to other heads cleared in blue. For the other members of $C$ the same clearing argument applies from now on. Thus only the one unassigned red can give an extra to a member of $C$, and to at most one. Hence $|C|\le2$. Before counting the splits during the wait, demands totaling $r-4$ remain on $C$ after the offered edge. As $2(r-4)>n-1$ there must be two members. This gives (1), allowing two more credits outside $C$ for the offered edge.

## Capacity on the original graph

Write $k=|K|$, $p=|P|$ and $`A=Y\cup\{v\}`$. A vertex of $C$ has at most $n-|A|$ neighbors outside $A$. Its total degree is $2b_i+t_i$. Thus by (1)
```math
 \sum_{i\in C}(\deg_A(i)-t_i)
 \ge 2|A|+2-4a-2B\ge 2k+2p-6+2j .
\tag{2}
```
Here $|A|=k+p+1-\eta$.

A vertex of $K$ contributes at most $p+2$, since its tree degree is $t_i+1$. A vertex of $P$ contributes at most $p$, since $t_i$ already covers its links to $K$. Therefore $4\le k\le5$.

For $k=5$ equality forces $j=0$ and both members of $C$ in $K$ adjacent to $v$ with $v\notin Y$. But only $x$ in $T_1$ is such a neighbor, and at most one vertex of $T_2$ lies outside $`\{u,w\}`$.

For $k=4$ the two trees are edges. Every neighbor of $v$ in $K$ belongs to $`\{x,u,w\}`$. Thus the left side in (2) is at most $2p+2+j$, giving $j=0$. Now at most one member can lie in $K$ and the upper bound falls to $2p+1$, also impossible. This proves the theorem.
