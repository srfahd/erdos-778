# Six missing assignments with independent negative scores

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence notation](incidence.md), with both strategy hypotheses. All initial scores are at least minus one. Let $K$ be the smallest set attaining the maximum deficiency $D$ within the positive demands.

**Theorem.** Suppose $D\le6$. If the vertices of score minus one in $K$ form an independent set, the game belongs to [the two-center family](twoactive.md#the-family-and-its-application). The conclusion still holds if these vertices become independent after deleting the endpoints of some edge of $K$.

By [the five-unit bound](fiveforest.md) assume $D=6$. Write $2r$ for the number of moves and $n$ for the number of active vertices. Then $2r+2-2n=d(V)\le6$, hence $n\ge r-2$. We take $r\ge8$ by [finite classification](twoactive.md). As always, assign to $K$ all incident edges. The exterior has pair assignments by deficiency subtraction.

## The opening

Use the maximal blocks of cost one in $K$, as in [the five-unit argument](fiveforest.md#a-good-opening). If there is no good edge, the six separate boards of deficiency one each allow a saving, impossible by [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible) since the initial demand is at most $r+3$.

If the negative vertices are independent take any good edge. If an edge $e$ would make them independent by endpoint deletion and is good, take it. Its ends are either dropped or no longer negative. If $e$ lies inside a block $P$ with a crossing to $K\setminus P$, take the crossing instead. The complement of $P$ has lost just one unit of deficiency from five. Thus it still contains a smallest set of maximum deficiency four, and the negative vertices in that set were already independent. The crossing is good since distinct blocks are disjoint.

The last possibility is an entire component of deficiency one containing $e$. In that case initiate the complement with any good edge. The original component remains untouched, but is cyclic and has a saving by the cycle criterion. The rest of the board of $K$ originally had independent negative vertices.

The new maximum $p$ within $K$ is three or four. Indeed a good opening meets every set of deficiency five and the full set loses three. Choose $M$ minimal of deficiency $p$, assigning all other demands in disjoint pairs by subtraction. Except for the separate cyclic component just noted, $M$ has independent vertices of slack one.

In fact the exceptional component also causes no problem. When it occurs $M$ includes the whole component and there is at least one other component, since $p\ge3$. Thus $M$ is of the disconnected form in [the reply lemma](fourthboard.md#several-original-components). That argument does not require independence within a separate component of deficiency one. The same holds for [the initial disconnected board at deficiency three](thirdboard.md#a-disconnected-initial-board).

## Playing on the designated board

Fix Bob's strict second-player strategy. After the opening, Bob moves next, with $k=r-1$ red moves left and $B=2r-1-n$ remaining demand. The difference is $B-k=r-n$.

If $n\ge r-1$, we have $B\le k+1$. For $p=4$ apply [the residual consequence at four units](fourthboard.md#consequence-for-the-residual-game). For $p=3$ the components of $M$ are designated boards of [the count lemma](counttasks.md). If $B=k+1$ then $n=k$, so the single-board clause also applies.

It remains to consider $n=r-2$. Now $B=k+2$. There are $p-3$ unassigned exterior moves. Before Bob plays in $M$ or takes an unassigned exterior move, split the exterior pairs subject to [the earlier opportunity rule](fourbelow.md#an-earlier-opportunity-for-the-second-saving). Namely, when a blue opening at a list head $u$ leaves an edge $uv$ to a live vertex, Alice takes that different edge. Here all vertices of $M$ are live, as are exterior heads with untouched pairs.

* If the first such opportunity is a crossing to $M$, discard the opened pair at $u$. The red crossing brings the deficiency of $M$ from $p$ to $p-1$, with no proper subset exceeding $p-1$. Decompose a smallest set attaining this maximum into its minimal components, pairing off the rest. The surviving slacks are positive.
* For an opportunity wholly exterior, delete two assigned positions at each of its ends, including the blue opening and the red edge if assigned. The exterior still admits a pairing and $M$ is unchanged.
* Without an earlier opportunity use [the reply lemma](fourthboard.md) when Bob enters $M$. If he takes an unassigned exterior move we necessarily have $p=4$, so initiating $M$ by the lemma also leaves at least one designated board.

In the first two alternatives, any component still to be handled at deficiency three either has independent vertices of slack one or is disconnected as above. Indeed a separate exceptional component of deficiency one can contribute only a component of deficiency one to the selected maximum. If the crossing met it, that component now admits a pairing. Other components cannot acquire any new negative vertex from a red crossing.

## Counting the remaining demands

This second red saving brings $B-k$ to one, since intervening split pairs decrease both counts equally. If a board of deficiency four remains unchanged, use [the residual consequence](fourthboard.md#consequence-for-the-residual-game) directly. If at least two designated boards remain, use [the count lemma](counttasks.md).

For one designated board of type 1, 2 or 3, restore the initial exterior splits for counting, as in [the single-board clause](counttasks.md#the-single-board-case-with-the-vertex-count). The counted position then has $k=r-2=n\ge6$ red moves left and $B=k+1$. The argument in that clause uses $n\ge7$. Here the case $n=6$ would require $r=8$ and $16$ edges on six vertices, impossible. Every restored split keeps its list head. No endpoint of an exterior red saving or the exterior endpoint of a red crossing had any pair split earlier, since that edge would have offered an earlier opportunity. Likewise no earlier mate gained an extra incidence at a demanded vertex. The new designated set lies inside $M$, and any new exterior lists formed within $M$ were live throughout the prefix. Thus every opportunity during the restored splits would have been one in the original play, impossible. The single-board clause therefore gives the final contradiction.
