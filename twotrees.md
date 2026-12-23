# Two trees are necessary with more vertices than rounds

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [incidence notation](borderhall.md), with $2r$ moves on $n>r$ active vertices. Assume Bob can force a strict win as second player but cannot force a heavy win as first player. Suppose the maximum deficiency is two. Let $Y$ be the set of positive demands and $K$ the intersection of its subsets with deficiency two. Set $Z=V\setminus Y$, where $V$ consists of the active vertices.

**Theorem.** If $|K|>1$, its induced graph has exactly two connected components. Each component with at least two vertices is a tree in which every vertex has slack equal to its degree in that tree minus one. A singleton component has slack minus one. These statements require no lower bound on initial scores.

Take $r\ge8$ by [the finite classification](twoactive.md). As usual $d(K)=2$. For nonempty $P\subseteq K$ put $c(P)=2-d(K\setminus P)$. This is a positive submodular cost on nonempty subsets, and maximal cost-one sets are pairwise disjoint as in [the three-unit proof](threefailure.md#choosing-the-opening). An edge within $K$ is good if no set of cost one contains both endpoints.

## Excluding good edges

Suppose there is a good edge $xy$. An opening there meets every set $X\subseteq Y$ of deficiency one since $d(X\cap K)\ge d(X)$ and $K\setminus X$ therefore has cost at most one, with cost zero for the empty set. All sets of deficiency two contain both ends. Hence the remaining demands admit a pairing.

By [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible) and [the argument with one opening](zeroslack.md#an-opening-and-three-moves-left-unassigned), $n=r+1$ and exactly two vertices $A,B$ still have positive demands. They each have demand at least two and must meet at least $2r-2$ free edges. This holds for every good opening regardless of the initial slacks, since every such opening leaves a pairing. In particular $A,B$ survive every good opening.

If $xy$ touches the pair, then $A,B$ originally met $2r-1$ edges and are universal. There is only one further edge and $|Y|\le3$. All vertices in $Z$ have $W_i=1$ and degree at most two except possibly the ends of that edge. Thus at most five vertices can have $l_i+|s_i|>2$. By [the projection theorem](projective.md) the board is in the two-center family, where the maximum deficiency is zero. This is impossible.

Thus $xy$ misses both $A,B$, and $Y$ consists of $A,B,x,y$, with original demands one at $x,y$. There is at most one edge in $Z$ since all but at most one free edge meet $A,B$ after the opening. Consequently
```math
 d(Y)=d(V)+e(Z)=e(Z)\le1.
```
So $K$ is proper in $Y$. Of the possible edges meeting $A,B$ at most one is missing. In particular each of $x,y$ has degree at least two including $xy$, giving $t_x,t_y\ge0$. Since $d(K)=2$ and $x,y$ belong to $K$, it must contain exactly one of $A,B$, say $A$.

Here $t_A\ge0$ since the opening missed $A$ and the remaining demands admit a pairing. Both $Ax,Ay$ must be present. Otherwise there are two edges on $K$ and one of $x,y$ is joined to both $A$ and $B$, giving slack at least one there. This would give $d(K)\le1$. Now at least one of $Ax,Ay$ is good, since the maximal cost-one sets are disjoint and $xy$ is good. This contradicts the impossibility of a good opening touching $A,B$.

## Separating the parts

Without a good edge, each connected component of $K$ of size at least two lies in a single maximal cost-one set. Every component has strictly positive deficiency, by minimality of $K$. With $|K|>1$ it follows that there are exactly two components of deficiency one. Indeed a single component would put all of $K$ in a cost-one set, although $c(K)=2$. No proper subset of either component can have positive deficiency, since adjoining the other component would contradict minimality of $K$.

Give each component every move meeting it, treating edges to the outside as singles. These boards are disjoint. The remaining demands outside $K$ can be paired on the remaining moves, since their new deficiency on $X$ is $d(X\cup K)-d(K)\le0$.

Suppose a component $C$ contains a cycle. Every vertex there has nonnegative slack by minimality, and the [one-unit criterion](tightpath.md) gives a saving even with Bob starting there. If the other component has an edge, Alice opens with it and pairs the remaining demands there. This saves two moves against total demand at most $r$, impossible by timing. Hence the other component is a singleton $z$ with $t_z=-1$.

## A cycle and a singleton

Alice opens at $z$ and sets aside all its remaining moves in pairs. Splitting them exactly gives final score minus two at $z$. Ignore any benefit outside a board when counting demands, as in [the one-unit proof](almosthall.md). Use the strategy for $C$ and the exterior pairs. The one guaranteed saving already forces $n=r+1$ by timing.

Follow the cycle strategy until its first designated saving. More explicitly, on a bridge split use the option of keeping a cyclic part and replying in the other part. If this reply itself serves two demands on its board, it gives an additional saving along with the eventual one on the cyclic part, impossible by timing. Set aside the repaired part with its pair assignments. Continue until an internal red move on the current cyclic board leaves all demands there pairable. This happens after finitely many splits. On a free turn when Alice initiates a cyclic board she may take any internal edge for this purpose. Answer any intervening blue opening of an assigned pair by its mate.

Write $L$ for this last cyclic board. No earlier red move touched its vertices. Indeed earlier red moves were on disjoint boards, and every split separating the current part from the other one used the sole crossing in blue. The slacks on $L$ are nonnegative and its deficiency is one before its first move. If Alice can initiate it and $|L|=3$, its three edges form a triangle with slack sum two. Take the edge avoiding a vertex of zero slack.

Immediately after this red saving all remaining tasks have pair assignments. After $j$ red moves so far the remaining counted demand is $r-j-1$, with $2(r-j)+1$ moves free. As in [the three unassigned moves lemma](nopending.md), an additional saving would contradict timing. Consequently every free edge between still demanded vertices goes blue in the split strategy. Alice can choose either of two unassigned moves after Bob takes the first of the three. She can then split all pairs exactly.

Every vertex of $L$ still demanded after the saving must receive an additional red incidence. Indeed all demands are met so the outcome is light, with $z$ already at minus two. No red from any other list can supply this extra since edges between demanded vertices are blue. Thus the sole red unassigned edge must meet every such vertex. There are at least $|L|-2$ of them, yet that edge can meet at most one. This leaves only the triangle.

If Alice initiated this triangle the untouched zero-slack vertex has all its remaining incidences assigned to it, so it cannot receive an extra. Otherwise let $B$ be the sum of demands on the triangle before Bob moved there. It had $2B-1$ moves on its board. After Bob's move and Alice's saving it has $2B-3$ moves, of which $2B-4$ are assigned there. Thus at most one unassigned move meets the triangle. Alice can choose a red unassigned move avoiding it, again a contradiction.

Neither component can therefore contain a cycle. The [tree characterization](tightpath.md) gives the claimed slacks for both nonsingleton components, and a singleton of deficiency one has slack minus one.
