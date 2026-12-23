# Five missing assignments and a pseudoforest of negative scores

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence notation](incidence.md), including both strategy assumptions. All initial scores are at least minus one, so all slacks are positive. Let $K$ be the smallest set of maximum deficiency $D$ among the positive demands.

**Theorem.** Suppose $D\le5$. Consider the graph induced by the vertices of score minus one in $K$. If $K$ is connected, suppose this graph is a pseudoforest or becomes one after deleting the endpoints of some edge of $K$. A pseudoforest has at most one cycle per connected component. Then the game belongs to [the two-center family](twoactive.md#the-family-and-its-application).

Take $D=5$ by [the four-unit theorem](fourbelow.md), with $r\ge8$ by [finite classification](twoactive.md). Since $d(V)=2r+2-2n\le5$, we have $n\ge r-1$ and total demand $2r+1-n\le r+2$. Thus [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible) rules out four savings. As always, give $K$ every incident move and pair the exterior by deficiency subtraction.

## A good opening

As in [the opening argument](threefailure.md#choosing-the-opening), the maximal subsets $P$ of $K$ with $d(K\setminus P)=4$ are pairwise disjoint. An internal edge of $K$ is good if no such set contains both ends. If there are no good edges, $K$ consists of five separate boards of deficiency one, each of which gives a saving by [the one-unit lemma](almosthall.md). Call these maximal sets blocks. We may assume a good edge exists.

If $K$ is disconnected with a component of deficiency one, take any good edge. It misses that component since the component itself has cost one. If $K$ is disconnected without such a component, its components have deficiencies two and three by minimality. Take a good edge in the component of deficiency three, possible since a block containing that entire component would have cost at least three. In either disconnected case a separate component of positive deficiency remains untouched.

For connected $K$, Alice can choose a good opening that leaves a pseudoforest on the remaining vertices of slack one.

Indeed let $U$ be the vertices of slack one in $K$. A subset of $U$ has deficiency equal to its number of edges minus its number of vertices. Thus a pseudoforest is exactly the case where all these deficiencies are nonpositive. If this already holds, any good opening works. Otherwise let $a$ be the maximum deficiency within $U$.

* If $a=1$, all subsets of $U$ of positive deficiency contain their common intersection by supermodularity. This intersection has deficiency one and is connected by minimality. It contains a good edge by the same argument as in [the cost test](cuttrees.md#good-edges). Indeed if it lay in a single block of cost one, its union with the complement of the block would have deficiency at least five. This would require the whole of $K$ and no edges between the two parts, contrary to connectivity. Opening on a good edge in the intersection removes both its ends from the remaining graph of slack one, destroying every positive subset there.
* If $a\ge2$, take the edge whose endpoints can be deleted by hypothesis. It must be good. For if a block $P$ contained both endpoints, deleting $P$ from a set $W\subseteq U$ attaining $a$ would leave no positive deficiency. The deletion cost within $W$ would be at least two, impossible by [the cost test](cuttrees.md#good-edges), since the cost of $P$ on $K$ is one.

The maximum remaining deficiency $p$ on the board of $K$ is at most three. The full set there lost three and every set of deficiency four met the opening. All remaining slacks are positive. Choose a minimal set $M$ attaining $p$, assigning the demands outside $M$ by pairs on moves missing it. The board of $M$ has $2b-p$ moves where $b$ is its remaining demand.

If $p\le2$, apply [the argument after the opening for four units](fourzero.md#at-least-as-many-vertices-as-rounds). It uses just these board properties, the original total demand and $|K|\ge5$, which follows here from $e(K)\ge |K|+5$. In particular for $n=r-1$ use [the argument for a positive designated board](fourbelow.md#the-first-saving-and-the-designated-board), starting after its first red move.

## Starting the board of deficiency three

Thus $p=3$ and $|M|\ge5$. If $K$ was connected, the vertices of slack one in $M$ induce a pseudoforest. If $K$ was disconnected, then $M$ is disconnected too. Indeed any untouched component of positive deficiency is included in $M$, and in our choice at least one such component has deficiency one or two. In this case [the disconnected board argument](thirdboard.md#a-disconnected-initial-board) does not require the pseudoforest hypothesis.

Against a strict strategy of Bob, split the exterior pairs until the first blue move elsewhere, subject to the earlier opportunity below for $n=r-1$.

If Bob plays in $M$, [the first blue move lemma](thirdboard.md) gives at least two more savings on $M$. If he takes an unassigned exterior move, Alice can initiate $M$.

* On a connected $M$ use [the opening for deficiency three](lowforest.md#opening-a-connected-board-of-deficiency-three). It leaves a pairing or a minimal cyclic board of deficiency one with the rest pairable.
* If $M$ has components of deficiency one and two, start the latter with a good edge for its own deficiency two, leaving a pairing there. The former component stays cyclic and untouched. If there are three components of deficiency one, initiate one and save a move on each of the others too.

Thus when Alice initiates, either two more savings are possible in $M$ or her first internal move leaves pair assignments throughout. In the pairing case the assignment of the remaining demands of $M$ uses **all** its moves, since $2b-4$ moves are left for $b-2$ demands.

If $n\ge r$, two further savings contradict timing. In the pairing case even one further saving suffices for $n>r$. For $n=r$ there are three unassigned moves, all outside $M$. The [three-move argument](nopending.md#clearing-the-eligible-edges) forces each of the at least $|M|-2$ remaining demands on $M$ to receive no extra incidence, impossible. No earlier exterior split has touched $M$.

## One fewer vertex than rounds

For $n=r-1$, after the first red move the $2r-1$ free moves have total demand $r$. There are two unassigned exterior moves.

Before the first blue move in $M$ or on these two moves, use [the earlier opportunity rule](fourbelow.md#an-earlier-opportunity-for-the-second-saving). When Bob opens an exterior pair at $u$ with a different free edge $uv$ to a live vertex, take that edge instead of the mate. The live vertices are the members of $M$ and heads with untouched exterior pairs.

If $v\in M$ remove the opened pair at $u$. This red single on $M$ leaves positive slacks and maximum deficiency exactly two, since its full set loses one and no proper subset previously exceeded two. Apply [the two-unit obstruction](secondzero.md#a-consequence-for-the-residual-game) to a minimal board attaining two, assigning the remaining demands by deficiency subtraction. Indeed we have now saved twice so there are $2B+1$ free moves for $B$ remaining demands.

If $v$ is exterior, delete two assigned positions at either end, including Bob's new move and $uv$ if assigned. Now play the board of $M$ as in the preceding section, splitting the remaining exterior pairs. Two savings in $M$ would give four overall. In the alternative case the internal reply leaves three unassigned moves, all outside $M$, again impossible.

Finally assume no earlier opportunity occurred. If Bob starts in $M$, take the reply of [the first blue move lemma](thirdboard.md). Two further savings after this reply are impossible. Otherwise we have $2B+1$ free moves for $B$ demands with a minimal cyclic board of deficiency one, or a board of deficiency two meeting [the residual obstruction](secondzero.md#a-consequence-for-the-residual-game) or its [acyclic extension](lowforest.md). All other demands have pair assignments off that board. Each case contradicts the corresponding obstruction, using [the cyclic lemma](cyclicboard.md) in the first case.

If Bob takes an unassigned exterior move, initiate $M$ as before. Two further savings after this initiation contradict timing. A single remaining cyclic board of deficiency one gives the same cyclic contradiction. If a pairing remains, use [restoration and one unassigned move](fourbelow.md#restoring-the-initial-exterior-pairs). Indeed the second red saving lies wholly in $M$, the triggering blue move was unassigned, and the initial exterior pairs were split without opportunity. Restoring those pairs for counting gives exactly $2n-1$ free moves for $n-1$ demands. No new earlier opportunity is created, since the endpoints of the internal saving retained their full demands until then. Thus [one unassigned move](onefree.md) gives the final contradiction.
