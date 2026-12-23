# Classification with two missing assignments

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [residual game](twoactive.md) with $2r>0$ edges and $n$ active vertices. Assume Bob can force a strict win playing second but cannot force a heavy win playing first. At each active vertex write $l_i$ for its degree, $s_i$ for its initial score,
```math
 b_i=(l_i-s_i)/2-1,\qquad t_i=s_i+2,\qquad
 d(X)=2\sum_{i\in X} b_i-I(X)=e(X)-\sum_{i\in X}t_i.
```
Here $I(X)$ counts edges meeting $X$ and $e(X)$ counts edges within $X$.

**Theorem.** If the minimum initial score is at least minus one and $\max_X d(X)\le2$, the game belongs to [the two-center family](twoactive.md#the-family-and-its-application). No bound on the number of moves is required.

By [the cases through deficiency one](onefailure.md) and [the theorem for more vertices than rounds](twofailure.md), it suffices to exclude maximum two with $n\le r$. We have $d(V)=2r+2-2n$ on the set $V$ of all active vertices, so $n=r$. Assume $r\ge7$ by [the finite classification](twoactive.md). All $t_i\ge1$. The positive demands lie on $Y$ and sum to $r+1$. Every other demand is zero.

## Choosing the first two red moves

The intersection $K$ of the subsets of $Y$ of deficiency two has deficiency two, by supermodularity. The family is nonempty since dropping vertices of zero demand cannot decrease deficiency. Thus $|Y|\ge|K|\ge4$ by simplicity and $e(K)\ge |K|+2$.

Call a red opening $e$ admissible if both ends are in $Y$, it meets $K$, and at least two eligible edges remain, meaning edges with two ends still demanded. After any opening within $Y$ the remaining demand is $r-1$, with $2r-1$ moves left. Thus on the remaining demanded vertices the deficiency is at least minus one, and their slacks are all positive. If $|Y|\ge5$, at least three demanded vertices remain, hence at least two eligible edges. If $|Y|=4$, then $K=Y$ induces a complete graph and every slack there is one. An opening touching a vertex of demand at least two leaves at least three demanded vertices and works. In particular admissible openings always exist since the total demand exceeds four.

Fix a strict second-player strategy of Bob. Open with any admissible $e$. The maximum remaining deficiency is at most one since every set of deficiency two met the opening. Let $h$ be Bob's reply. As in [the second saving](thirdsaving.md#the-second-saving), Alice can take an eligible $f$ so that the maximum is still at most one, with at most one slack zero except possibly two zeros isolated from all eligible edges. Recall the choice. If any sets of deficiency one met $h$ just before it was taken, their intersection meets $h$. Choose **any** eligible edge still available at an endpoint in this intersection. Such a choice exists for at least one of these endpoints. Otherwise choose any eligible edge sharing an endpoint with $h$ if possible, and any eligible edge if not.

If the resulting maximum is one, [the incidence lemma](almosthall.md) gives a third saving, first setting aside isolated zeros if needed. This is impossible by [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible). Thus the remaining demands admit a pairing.

By [the three unassigned moves lemma](nopending.md), at most two vertices still have positive demand. One vertex cannot account for $2(r-3)>r-1$ assigned edges. Exactly two therefore remain. They meet at least $2r-4$ of the $2r-3$ free edges. This holds for **every** $f$ chosen by the rule above.

## An opening meeting all possible pairs

Call a pair of vertices of $Y$ a candidate if it meets at least $2r-4$ edges on the original board. By the preceding paragraph at least one exists. Each member has degree at least $r-2$. A member of degree at most $r-3$ could account for at most $r-3$ edges and its partner for at most $r-2$ further edges. Every candidate meets $K$, since at most four edges miss the pair and $K$ spans at least six edges.

Any two candidates intersect. Otherwise together they meet at least $2(2r-4)-4>2r$ edges since only four edges can meet two disjoint pairs. Thus either all candidates share a vertex or they are the three pairs on a triangle of vertices. Indeed given two intersecting pairs, a pair avoiding the common vertex must join their two other ends.

Call a vertex universal if adjacent to every other active vertex. A pair meets at most $2r-3$ edges, with equality only if both vertices are universal. There cannot be three universal vertices since they would meet $3r-6>2r$ edges.

If a candidate consists of two universal vertices $A,B$, choose $e=AB$. It meets every candidate. Otherwise, when there is a common vertex, take an edge joining it to a vertex of $K$. This is possible since it misses at most one neighbor and $|K|\ge4$. In the triangle case take an edge between two vertices of the triangle. At least one such edge exists by the degree bound, and every such pair meets $K$. All these choices are admissible. In the four-vertex case the candidate vertex touched has degree at least $r-2\ge5$ and slack one, hence demand at least two.

The pair still demanded after $e,h,f$ must be a candidate. Since it meets $e$ and must still meet at least $2r-4$ free edges, it originally met $2r-3$. Therefore the only possibility is the universal pair $A,B$, with opening $AB$. Neither $h$ nor $f$ can meet this pair.

## Choosing the second red edge again

Both $A$ and $B$ were still demanded after $AB$, since they survived some legal choice of $f$. If $h$ has an end still demanded just before that blue move, choose such an end in the required intersection when the rule calls for it. Take its edge to $A$. The edge is free and eligible by universality and since $h$ misses $A,B$.

If neither end is demanded, take any eligible edge at $A$. There is another demanded vertex besides $A,B$, since otherwise there would have been no eligible edge after $AB$. This choice again follows the rule.

The new $f$ meets the unique possible surviving pair. That contradicts the necessary count of incident edges, completing the proof.
