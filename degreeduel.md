# Interruptions of maximum degree two and beyond

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use either of two openings for [Erdős 778(iii)](https://www.erdosproblems.com/778).

* In [the two-center game](duel.md), $n\ge8$, the first red edge is $xy$, the $m=n-2$ leaves exclude $x,y$, and the spokes are the other edges at either center.
* In [the odd single-center game](duelodd.md), $n\ge11$ is odd. Answer $xy$ by blue $yt$. The $m=n-3$ leaves exclude $x,y,t$. Split the crossings at $y,t$ as in that proof and omit these pairs. The remaining spokes are the other edges at $x$, including $xt$.

An interruption is a red edge between leaves while a spoke remains free. Let $R$ be their graph on the $m$ leaves. After the last spoke there is no restriction.

**Theorem.** Bob wins in either setting if $R$ has maximum degree at most two. This includes any collection of disjoint paths and cycles, in particular two paths of length two together with any disjoint matching. At odd orders the single-center version leaves all moves touching $y,t$ unrestricted.

More generally, it suffices that

1. every triangle of $R$ is a connected component, and
2. no edge of $R$ dominates the leaves. An edge dominates if every other leaf is adjacent to at least one of its ends.

The two assumptions hold under the degree bound since $m\ge6$. They also allow high degrees, for instance in any disconnected triangle-free graph.

## An online version

Fix the partner involution arbitrarily, with one singleton allowed if $m$ is odd. Call a pair marked when its internal edge is red. Run the initial spoke and payment phases from [the two-center rule](lastmany.md) or [the one-center rule](duelodd.md#opening-and-payments). We give sufficient tests that apply to the actual interruption sequence. They do not require knowing the last interruption in advance.

* When a group of two marked pairs is formed, at most one of the two orbits of links between them may contain red edges. Keep this condition for that group until both of its payments are complete. No condition on the other links is needed.
* Stop at the same Bob turn as in [the linked proof](duel.md#the-last-loose-pair), before choosing a first single correction. If $n\equiv3\pmod4$, require that the number of red leaf edges so far be strictly less than $\binom m2/2$.
* If the stop leaves a single loose pair $A$ and one promised spoke $S$, the only possible further exception has all of the following properties. Bob takes $S$ in blue, the spoke misses $A$, and all $2(m-2)$ links from $A$ to other leaves were taken before $S$, exactly $m-2$ of them in red.

More precisely Bob has a strategy winning unless an earlier test fails or the stated exception occurs. In particular crossing the degree bound **after** the comparison begins is allowed outside that exception. Even crossing it before the comparison is harmless if the first two tests pass and the exception is avoided. If the last spoke is taken in red the third test imposes no condition.

To justify the first test, before grouping, ordinary interruptions are answered instantly by their partner images. Each used ordinary orbit is complete. Thus an unused orbit between the two marked pairs is available at formation. The [group switch](lastmany.md#paying-matched-pairs) on taking a reserved payment only needs the condition for that group. After both payments, neither edge can be taken in red, and every remaining ordinary orbit can be answered in the usual way. At the stop all groups are paid. The earlier count of promised spokes and payments is unchanged.

With no loose pair use ordinary signed symmetry. Otherwise count $S$ provisionally red. The free graph on the leaves is invariant under the partner involution $p$, and the current leaf vector satisfies $c+p(c)=2\mathbf1_A$. Run [the two-play schedule](duel.md#scheduling-the-moves). If no link from $A$ is free initially, take $S$ blue immediately on the first board and use its completion procedure with empty difference set. The leaf sets then agree and the second board still has its extra spoke.

For precision, suppose Alice can force both a strictly positive leaf comparison and avoidance of the exception. Run her strategy on both boards. The two linked vectors satisfy $u+v\le2\mathbf1_A$. The [equality argument](duel.md#the-contradiction) gives exact equality on $A$ and requires the two scores of $A$ to sum to two in each play. Thus $S$ in the first play was blue and missed $A$, since a red $S$ would produce a common blue link and a blue $S$ at $A$ would reduce one of its entries. All links in the first play were then already taken. If $L$ of those links were red, the sum on $A$ is
```math
 2+2L-2(m-2).
```
The internal red edge accounts for the two and the paired spokes cancel. Equality requires $L=m-2$, exactly the exception. This contradiction proves the assertion on the leaves.

## Centers and move counts

In even order the odd leaf scores cover the center scores, which are at most one. For odd order it suffices to exclude a final vector of all zeros on the leaves when a center still scores two. In the single-center version the two separated vertices cover one another. A last blue $S$ only helps. In the two-center version it gives center scores $0,0$ or $2,-2$, and in the single-center version the center then scores zero.

With no blue $S$, zero on every leaf is impossible for $n\equiv1\pmod4$, by the total score. For $n\equiv3\pmod4$ let $j$ be the number of red leaf edges at the stop. With no loose pair there remain $\binom m2-2j$ moves. With the loose pair there remain $\binom m2-2j+2$ moves including $S$. The counts are even, since Bob is next and the final move is red. The second test therefore gives at least two or four moves respectively.

Use [the last exchange](duelodd.md#covering-the-center). With a loose pair, at the Bob turn with four moves remaining, if $S$ is free and a completion to all zero leaf scores with $S$ red exists, take its sole red leaf edge in blue and take another leaf edge on the next blue turn. Every outcome then exchanges colors on two different leaf edges, with extrema two and minus two. If $S$ was taken earlier in red, use the ordinary terminal exchange on the leaves. These changes always give an actual win whenever made, so the conditional guarantee is preserved.

## The graph conditions imply the tests

Two red crossing edges in different orbits between two marked pairs share an endpoint. Together with the two red internal edges they make a triangle with an edge to a fourth vertex. This violates condition 1. Thus the grouping test holds.

Write $d_i$ for the interruption degrees. On an edge $ij$ in a triangle, $d_i+d_j=4<m$. On any other edge the two neighbor sets are disjoint, and the absence of domination again gives $d_i+d_j\le m-1$. These bounds remain true in every prefix. On the internal edge of $A$ they exclude the exception, which would require $d_i+d_j=m$ just before $S$.

Finally if $j$ edges of the graph have been played, sum the degree bounds on the prefix to obtain
```math
 4j^2/m\le\sum_i d_i^2\le (m-1)j,
```
where the degrees now refer to this prefix. Equality at $j=m(m-1)/4$ would give regular degree $(m-1)/2$. It is impossible for even $m$. For odd $m\ge7$ this degree $d$ is at least three, so the prefix is triangle-free. For any edge the two neighbor sets are independent sets of size $d$ leaving just one vertex $w$. The vertex $w$ must have neighbors in both sets, since otherwise the graph is regular bipartite with unequal parts. Each neighbor of $w$ in either set must avoid all neighbors of $w$ in the other set, but can miss at most one vertex there by its degree. Thus $w$ has at most one neighbor in each set, contradicting $d\ge3$. This proves the strict move-count bound and the theorem.

## Checks

Run `python3 -B degreeduel.py`. The [small test](degreeduel.py) considers all graphs on six labeled leaves. Of the 4,588 meeting the graph conditions, 1,858 have maximum degree at most two. It checks both inequalities and the orbit condition on 44,280 ordered choices of two disjoint red edges. The general proof is independent of the enumeration.
