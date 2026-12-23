# Excluding a cycle with an isolated demand

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](incidence.md) with $2r$ edges, $n=r$ active vertices, both strategy hypotheses and maximum deficiency two.

**Proposition.** The smallest maximizer in the positive demands $Y$ is either a singleton of slack minus two or the disjoint union of two trees. A one-vertex tree is allowed. At each tree vertex the slack equals its degree in its tree minus one.

We may take $r\ge8$ by [the finite classification](twoactive.md). By [the cyclic board result](cyclicboard.md#application-at-two-missing-assignments) it remains to exclude a minimal board $S$ of deficiency one containing a cycle together with a singleton $z$ of slack minus one having no neighbor in $Y$. Put $q=|Y|\ge4$ and write $b_z$ for the demand at $z$. Its degree is $2b_z-1\le r-q$.

## Fixing the negative score

Play against a strict second-player strategy. Alice opens at $z$ and sets aside the other edges there in pairs, to be split exactly. This fixes the final score at $z$ at minus two, and no move at $z$ affects any other demand. Whenever Bob initiates one of these pairs, Alice answers by its mate. We can suppress these turns. If pairs at $z$ remain after the last blue move elsewhere, Alice opens one, answers fresh openings by their mates and opens a new pair whenever Bob closes hers.

On the remaining moves, with Bob next, the total demand is $k=r+1-b_z$ and the move count is $2k-1$. In particular
```math
 2k\ge r+q+1.
```
Give $S$ all edges meeting it and the exterior the other moves. By deficiency subtraction the exterior has a Hall assignment. Every exterior edge is assigned since $S$ has deficiency one. Pair each exterior list.

## The first saving

Before Bob plays in $S$, answer each exterior opening by its mate, with the following exception. If Bob opens a pair at $u$ with a different free edge $uv$ to a vertex of $S$ or to an exterior vertex with an untouched pair, take $uv$. Stop at this first opportunity. As in [the earlier opportunity argument](fourbelow.md#an-earlier-opportunity-for-the-second-saving), before this happens each free edge joining two demanded vertices keeps all exterior pairs at its ends untouched. No earlier mate gave an extra incidence at a demanded vertex.

If $v$ is exterior, delete two list entries at each of $u,v$, including Bob's move and $uv$ if assigned. The exterior still has a pairing. After this saving, with $B$ total demands remaining, there are $2B+1$ moves. Now [the cyclic board lemma](cyclicboard.md) on $S$ gives a contradiction. Suppressed pairs at $z$ may simply be included in the exterior for that lemma, adding one demand and two moves each.

If $v$ belongs to $S$, remove the opened pair at $u$. The red crossing serves one demand on $S$, restoring Hall there by minimality. Retain this case for the last count.

Otherwise Bob first plays in $S$. Use [the cycle strategy](tightpath.md#alice-when-there-is-a-cycle). In its ordinary case Alice can take an internal edge restoring Hall. Retain this case also.

In the bridge case, keep a cyclic side and answer at the endpoint $x$ on the other side. If that side has an internal edge at $x$, take it. The side is repaired by pairing, and the retained cyclic side is minimal of deficiency one. Again apply the cyclic board lemma with $2B+1$ moves. If there is no such edge, that side consists of $x$ alone by connectivity. Its initial slack is zero by minimality and its internal degree one before the bridge. After Bob takes the bridge Alice takes any remaining move at $x$. All other moves at $x$ are now exactly enough to pair for its remaining demand.

This last option fixes a second final score at minus two. Indeed no move at $x$ was played before the bridge. Alice can meet every remaining demand by the cycle strategy on the retained side and by splitting the other pairs. She answers all blue openings of pairs, and uses the strategy on the cyclic side when Bob plays there. Each further bridge split produces only more pairs and a smaller cyclic side until all remaining demands have pair assignments. She can then split all pairs exactly, pairing spare moves arbitrarily and leaving one spare for Bob if needed. This keeps both $x$ and $z$ at minus two, contradicting strictness since meeting all demands forces a light outcome.

## Counting after the saving

In the two retained cases there are now pair assignments. For counting only, restore the split exterior pairs preceding the saving as in [the restoration argument](fourbelow.md#restoring-the-initial-exterior-pairs). Continue to omit all moves at $z$. Thus $2k-3$ edges remain with demand $k-2$ and just one unassigned edge. No restored pair was assigned at an endpoint of the red saving. In particular removing the two moves of that round before counting the earlier splits creates no earlier opportunity. Any such opportunity would have triggered the exception above with at least the same live vertices. The same split responses remain valid. All strategy changes below therefore occur in the actual game after the saving.

Let $D$ be the vertices with positive demands in this count. Follow [the one unassigned move argument](onefree.md#waiting-for-a-third-saving), which uses only pair splitting and timing up to the bound on the number of vertices needing extras. If there is no opportunity, the single unassigned move goes blue, and every vertex of $D$ gets exactly its demand, impossible since $k-2>0$ and $z$ is already negative.

At the first opportunity a red edge meets two demands and leaves three unassigned moves. A further saving contradicts [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible), since the initial sum of demands was $r+1$. As in [the count of extras](onefree.md#counting-possible-extras), delete from $D$ just the endpoints of this red edge whose demands in the restored count were one. Every remaining vertex needs an extra red incidence because $z$ is negative. Only the single unassigned red move can supply it, and it can do so for at most one such vertex.

There must be exactly one such vertex $w$, since $k-2>2$ and at most two demands of one were deleted. All pair splits before this opportunity were at $w$, since the deleted ends of the offered edge retained all their pairs up to this point. After the opportunity every remaining pair is also at $w$. At most one of the three unassigned moves can miss $w$, since Alice can choose either of the two left after Bob takes the first. Including the two moves of the opportunity, at most three of the $2k-3$ edges in the restored count miss $w$. Thus $w$ meets at least
```math
 2k-6\ge r+q-5\ge r-1
```
edges away from $z$, impossible on $r$ active vertices. This proves the proposition.
