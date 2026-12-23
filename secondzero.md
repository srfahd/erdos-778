# Deficiency two with a zero and two units of excess slack

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [local incidence game](almosthall.md). Assume nonnegative slacks and maximum deficiency two. Let $M$ be the smallest set attaining that maximum.

**Theorem.** Suppose $M$ has just one zero of slack and
```math
 L=\sum_{i\in M}\max(t_i-1,0)\ge2.
```
Alice can meet all demands using at most their sum minus one of her moves, even with Bob starting. This extends [the positive slack case](secondboard.md). [The separate-board examples](limitboard.md) show that the result fails in general at both $L=0$ and $L=1$.

Give $M$ every move meeting it, treating crossings as singles there. Pair the remaining demands outside $M$ by deficiency subtraction as in the positive slack case. We give a strategy in $M$, by induction on its size, keeping the same interleaving rule with any assigned pairs. Each vertex of $M$ has internal degree at least its slack plus one. We have $|M|\ge4$ by simplicity and the slacks.

If $M$ is disconnected, its two parts have deficiency one each with every proper subset of nonpositive deficiency. Both have at most one zero, so [the one-unit lemma](almosthall.md) saves one move in each.

If Alice initiates a connected $M$, she can take an internal edge not contained in any subset whose deletion lowers the deficiency by just one. Such an edge exists by the disjointness of maximal cost-one sets and connectivity. It meets every set of deficiency one and restores Hall on the whole board. If Bob opens with a single, reply with any internal edge at its vertex. The maximum left is at most one and there is at most one zero. Thus a pairing or the one-unit lemma completes this case.

## The blue edge meets the zero

Write the edge as $zy$ with $t_z=0$. If $z$ has internal degree one, take a single at $z$ and pair its other remaining incidences. This is possible since the total degree at $z$ was twice its positive demand. The remaining board on $`M\setminus\{z\}`$ has deficiency two, with every proper subset of deficiency at most one. Indeed the new deficiency on any such set $X$ is the old deficiency on $`X\cup\{z\}`$. The only slack change there is a decrease by one at $y$. If all slacks are now positive apply [the positive slack lemma](secondboard.md). Otherwise $y$ is the only zero and $L$ did not change, so use induction.

Suppose the internal degree at $z$ is at least two. Every set of deficiency one meeting $zy$ contains $z$. In fact if such a set contained $y$ but missed $z$, adding $z$ would give deficiency at least two. This would require the set to be $`M\setminus\{z\}`$, whose original deficiency is at most zero.

So replying on any other internal edge at $z$ leaves maximum deficiency at most one. If $t_y\ge2$ there is still at most one zero, which suffices. If $t_y=1$ the only possible zeros are $z,y$. A tree obstruction would be a path joining them through vertices of slack one. The original component of $z$ on vertices of slack at most one had at most one cycle, since it missed a higher-slack vertex and its deficiency equaled its cycle rank. If an alternative low path between $z,y$ existed besides the blue edge it was unique. Choose the red edge at $z$ on that path if so. No tree obstruction remains, so use a pairing or the [cycle criterion](tightpath.md).

## The blue edge misses the zero

After the blue move the board $H$ has deficiency three, all proper subsets having deficiency at most two. The slacks are nonnegative. Let $q$ count the new zeros, including the original one. At most $3-q$ units of $L$ have been lost. The new excess is therefore at least $q-1$.

If $H$ is connected, [the tree-cutting lemma](cuttrees.md) gives an internal move after which a pairing or the cycle criterion suffices.

Otherwise the blue edge was a bridge. The two components have deficiencies one and two by minimality, and neither has a proper subset attaining its deficiency. If the component of deficiency one contains a cycle, save a move there by the cycle criterion. Initiate the other component with the internal opening restoring Hall as above. Both tasks are possible since Alice has the turn.

If the component of deficiency one is a tree, initiate it with any edge to restore Hall there. Its slacks equal its tree degrees minus one. At least two zeros are there, leaving at most one on the component of deficiency two. If the latter has positive slacks use the positive slack lemma. If it has a zero there were three zeros in total and the tree is a path, contributing nothing to the excess. So the remaining component still has excess at least two and induction applies. This proves the theorem.

## A consequence for the residual game

Use both strategy assumptions of [the residual problem](borderhall.md). Suppose Bob is next with $2B+1$ moves free and the remaining demands sum to $B$. Suppose a subset $M$ of the demanded vertices is minimal of deficiency two, no earlier red incidences on it were ignored, and the demands outside $M$ admit an assignment of pairs using moves missing $M$. Then $M$ cannot have the slacks in the theorem, nor can they all be positive.

Indeed, giving $M$ all its incidences leaves three unassigned exterior moves. Alice answers exterior pairs by their mates until Bob plays in $M$ or takes an unassigned move, in which case she initiates $M$. Two savings would contradict [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible).

In the strategy above, all cases that avoid two savings therefore end in an internal red move leaving pair assignments. The reduction at a zero of internal degree one may be repeated before this happens. Each time, its component of deficiency two is smaller, and its remaining vertices have not been touched by any extra red move. The counts $2B+1,B$ decrease by two and one respectively. For a resulting positive-slack board the same description holds by [the proof for that case](secondboard.md).

At the final internal red move the current minimal board still has at least four vertices, and at most one of the three unassigned moves is on it. Indeed with demand sum $b$ it had $2b-2$ moves before being started, and after the saving it requires $2b-4$ assigned moves. By [the three-move argument](nopending.md#clearing-the-eligible-edges), Alice can split all lists and choose her unassigned red outside this board. At least two vertices on it still have positive demand after the saving. They receive no extra incidence and both finish at minus two, contradicting strictness.
