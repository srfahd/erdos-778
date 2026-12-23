# Locating the positive demands when the number of vertices equals the number of rounds

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence notation](twofailure.md). Suppose the residual game has $r$ active vertices and $2r$ edges. Assume Bob can force a strict win as second player but cannot force a heavy win as first player. Suppose every initial score is at least minus one and the maximum deficiency is two.

**Theorem.** At most six active vertices of nonnegative initial score have positive demand. In fact write
```math
 Y=\{i:b_i>0\},\qquad H=\{i\in Y:t_i\ge2\},\qquad t_i=s_i+2,
```
and let $K$ be the intersection of the sets of deficiency two inside $Y$. For **every** opening edge $xy$ within $K$, let $b'_i$ denote the demand left after this red move. From the vertices in $H$ with $b'_i>0$ one can delete at most two with $b'_i=1$ so that the sum of the **original** $t_i$ over the others is at most five.

## The second saving

The total demand is $r+1$. The set $K$ exists by supermodularity and contains an edge, as [before](twofailure.md). Alice opens on any such $xy$. The new maximum deficiency is at most one and every remaining slack is positive. We drop vertices with no remaining demand, keeping one-ended moves and ignoring moves with neither endpoint left. Call an edge with two remaining ends eligible.

The number of moves still on the board, including ignored ones, is $2r-1$. The remaining demand is $r-1$. Thus for the full set of remaining vertices the deficiency is at least minus one. If there is at most one eligible edge, the sum of the remaining slacks is at most two. This already implies the bound. Otherwise consider Bob's first answer $h$.

Alice can take an eligible $f$ such that the new maximum deficiency is at most one, sharing an endpoint with $h$ whenever an eligible edge other than $h$ does. To see this, consider the family of sets of deficiency one meeting $h$ just before it is taken. If empty, choose freely subject to the sharing rule. Otherwise their intersection $J$ has deficiency one and meets $h$. Indeed two such sets have intersection and union of deficiency one, with no edge joining the two differences. This follows from the [deficiency identity](almosthall.md#the-first-reply-on-the-minimal-board), and shows the intersection meets $h$. Iterate.

Some end of $h$ in $J$ has a neighbor inside $J$ on an edge other than $h$. If only one end belongs to $J$, removing it shows its degree there is at least its positive slack. If both belong and have only each other as neighbors inside, removing both increases the deficiency, impossible. Take such an edge for $f$. Every set raised to two by $h$ loses at least one by $f$, proving the claim.

After $f$, among the vertices still demanded, at most one has lost any slack relative to its original value, and it has lost at most one. The only possible exception is when $h$ had two demanded ends but no other eligible edge met either of them. In this case they have no remaining eligible edge, so any slack lost there cannot propagate. We address their contribution to the count below.

## Peeling vertices of zero slack

After the first two red moves the demand left is $r-3$ and there are $2r-3$ moves. Hence the deficiency of the full remaining set is at least minus three. If the maximum is one, [the one-unit lemma](almosthall.md) gives a third saving. In the exceptional situation with two isolated ends, put aside each isolated zero first, pairing all its single moves. This does not affect the deficiency of any remaining set or the maximum one. Such a saving would reach all demands in $r-2$ moves, contradicting [the timing restriction](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible). Therefore the maximum is zero.

While a vertex of zero slack has at most one eligible edge, assign every remaining incidence there to its own demand, in pairs. Remove that vertex and its assigned moves. The deficiency on any remaining set is its prior deficiency together with the removed vertex, so the maximum stays zero and the deficiency of the full remaining set stays unchanged.

An isolated zero affects no other vertex. Otherwise the removal reduces the slack at one neighbor by one. If this produces a new zero, continue. In the ordinary case there is at most one such chain, starting at an end of $h$. Every vertex removed had original slack one. Among vertices still present when this stops, at most one has lost one unit of slack from its original value, and no other slack has decreased. In the exceptional case the only possible zeros were isolated and the two ends of $h$ stay isolated if retained.

## Counting what remains

At most one eligible edge can remain. Otherwise Alice answers all blue openings of pairs set aside by their mates. On the first blue move elsewhere, consider the tight sets of remaining demanded vertices that met this move. If there are none, take any available eligible edge. Otherwise the tight intersection meets the move by the same identity as above. If it contains a zero, there were at least two eligible edges incident to that zero, so take one still available. If it has no zero, it had at least three internal edges by simplicity and tightness. Take any still available. This restores the pairing condition while saving one more red move. Continuing on the new pairs and those set aside would again contradict the timing restriction.

Thus the sum of remaining slacks is at most four, or at most three if no eligible edge remains. The vertices in $H$ still demanded after $f$ all survived peeling. In the ordinary case the sum of their original slacks is at most five. In the exceptional case the same follows unless two of these vertices lost one unit each and one eligible edge remains. Both vertices are then isolated from eligible edges, and each end of the remaining eligible edge has positive slack unaffected by either loss. These two ends each cost at least one of the four units. All four slacks must be one, so only the two isolated vertices can belong to $H$ and their original slacks sum to four.

The second red move could exhaust at most two demands equal to one after the first red. All remaining vertices of $H$ have original slack at least two each, hence there are at most two of them. The opening could also exhaust at most two demands. This proves both conclusions.
