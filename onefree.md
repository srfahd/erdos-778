# One unassigned move after two savings

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence notation](borderhall.md), with both strategy hypotheses. Let $n=r-1\ge6$ be the number of active vertices. Fix a strict second-player strategy for Bob. Suppose after red, blue, red, both red moves having met two still positive demands each, the remaining demands admit a Hall assignment. Write $D$ for their positive support and $b_i$ for their current values. Call a free edge within $D$ eligible.

**Lemma.** Such a Hall assignment is impossible.

There are $2n-1$ free edges. The remaining demands sum to $n-1$, so there is exactly one unassigned edge. Pair the assigned moves within each list. Put $q=|D|$. Each $2b_i$ is at most $n-1$ by the assignment. In fact $q\ge3$, since any two vertices meet at most $2n-3$ edges whereas the lists require $2n-2$.

## Waiting for a third saving

Before each blue move call a vertex live if it still has an untouched pair assigned to it. Alice answers blue openings of pairs by their mates until the first opportunity described here.

* If Bob opens a pair assigned to $u$, a different free edge $uv$ with $v$ live gives an opportunity.
* If Bob plays the unassigned edge, any other free edge between live vertices gives an opportunity.

As in [the argument for three unassigned moves](nopending.md#clearing-the-eligible-edges), until the first opportunity, every free eligible edge keeps both ends live, and every eligible edge that is played becomes blue. In particular neither endpoint of a still free eligible edge has yet used **any** of its assigned pairs. If Bob plays the unassigned move and offers no opportunity, all eligible edges are blue. Alice can split all remaining pairs, opening one herself when necessary. All $q$ vertices then finish at minus two with no heavy outcome possible, contradicting strictness.

At the first opportunity let Alice take **any** offered edge $uv$. Delete two positions in each of the untouched lists at $u$ and $v$, including the triggering blue move and $uv$ if assigned. This is possible by the definition of an opportunity. Pair the remaining positions in each list afresh.

There are now three unassigned moves. Indeed the total demand is one below the number of remaining red moves. A further saving is impossible by [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible). Thus the [clearing and splitting argument](nopending.md#clearing-the-eligible-edges) applies without change. Every edge between heads of remaining lists goes blue, and after Bob's first unassigned move Alice has either choice for the unassigned red move.

## Counting possible extras

Let $C$ be $D$ with just those ends of $uv$ deleted that had $b_i=1$ at the start of this lemma. Every vertex of $C$ must rely on the single unassigned red edge for any extra red incidence above its demand.

Indeed up to the opportunity no play added any extra incidence in $D$. The move $uv$ itself met two fresh demands. Any vertex of $C$ whose list is empty must have exhausted it before this opportunity, so **all** its original eligible edges are already blue. Every other member of $C$ has a live list, so any future red from another list at that vertex would be a red edge between heads of remaining lists.

The unassigned red move therefore gives at most one extra incidence within $C$, since edges between vertices of $C$ are blue. As at most one member can finish at minus two, $|C|\le2$. Thus $q\le4$. When $q=3$, at most one demand was one, since $n-3>(n-1)/2$. So in all cases $|C|=2$. Name these vertices $A,B$.

Every free edge missing $A,B$ after the opportunity is unassigned. At most one such edge is possible, since either choice of the unassigned red must meet $A,B$. Before the opportunity every split pair met $A,B$, as no pair at the deleted ends of $uv$ could yet be touched. Including the two moves of the opportunity, the original $2n-1$ edges in this lemma therefore had at most three missing $A,B$. In particular $A,B$ met at least $2n-4$ edges. If $q=3$, the red edge $uv$ itself met $A,B$, so at most **two** original edges missed $A,B$. Then $A,B$ met the maximum $2n-3$, hence were both adjacent to all others.

We will use [the intact links argument](intactpair.md) for an opportunity on the very first blue turn. Its proof up to and including the missing-link contradiction applies verbatim with $n$ in place of its number of vertices. There are $2n-3$ edges and demands of sum $n-3$ assigned at the two remaining vertices. Three moves are unassigned, and a fourth saving is impossible by timing. The argument only needs a common neighbor when one link is missing, available for $n\ge6$. Thus **every link** from $A,B$ to the other vertices is still free after an immediate opportunity.

## Ruling out the first blue move

If $q=3$, the unique vertex of demand one is the deleted vertex, so the two vertices $A,B$ were predetermined. They were adjacent to all others. The eligible graph is therefore a triangle and every first blue move offers an immediate opportunity. Taking $AB$ if offered would leave three vertices in $C$. Taking a link to the third vertex if offered contradicts the intact links requirement.

If $q=4$, both ends of any offered $uv$ must have demand one. Some vertex of $D$ has demand at least two because $n-1\ge5$. There can be no immediate opportunity. Otherwise, considering that particular choice $uv$, the vertex of higher demand is in $C$, so its links to $u,v$ remain free. But one of these links was an alternative opportunity, since the triggering move was unassigned or assigned at one end of $uv$. Taking that alternative would leave at least three vertices in $C$.

Finally consider the first opportunity, even if delayed. The pair $A,B$ obtained from it originally met at least $2n-4$ edges. Thus either all four links from $A,B$ to $u,v$ were present or just one was missing and $AB$ was present. Since $uv$ was also present, every vertex of $D$ originally had at least two eligible neighbors. Every possible first blue move therefore offered an immediate opportunity, the final contradiction.
