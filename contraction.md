# Contracting two neighbors in the residual game

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the residual game](twoactive.md) with $g>0$ even free edges, even final scores and initial score sum minus two. The two properties are a strict win for Bob as second player and no forced heavy win for him as first player. Call a vertex small if $U_i,W_i\le1$, equivalently if all possible final scores there lie between minus two and two when the remaining edges are colored arbitrarily.

**Theorem.** Assume both properties. If the board is a smallest counterexample by edge count to [the two-center classification](twoactive.md), every vertex has at most one small neighbor. Here and below isolates are allowed. In particular a smallest counterexample contains no degree-one vertex with a common neighbor with another small vertex, and the graph induced by the small vertices has at most one edge.

## Removing pairs

For both properties there is a strategy for the player moving second, Bob forcing a strict win and Alice preventing a heavy win. Fix disjoint pairs of moves to omit. Either strategy can be projected to the remaining board when the player still moves second. Whenever the simulated reply is in an omitted pair, give its mate to the simulated opponent and keep reading replies until one is on the remaining board. All omitted pairs are then either untouched or split. The remaining board has even size, so there is always room for the second-player reply there. When that board fills, the simulated opponent starts any unplayed pairs. They can all be split by opening one, answering every fresh choice by its mate and renewing on a capture. This gives a completion following the strategy in which all omitted pairs split.

Let $x,y$ be distinct small neighbors of $z$. By [the light-coloring condition](twoactive.md#reducing-to-a-finite-list), an active small vertex has degree one and score minus one or degree two and score zero. Suppose first that $xy$ is an edge. Then $x,y$ have degree two. Omit the pair $zx,zy$. With this pair split, scores on all other vertices are determined by the remaining coloring alone, since the two contributions at $z$ cancel.

The heavy test in these completions is also determined entirely by the other vertices. A minimum at most minus four must be elsewhere, and if there is such a minimum, neither $x$ nor $y$ with score at most two can violate strictness. Project both second-player strategies. Start the projected Alice strategy with a prescribed red $xy$, using [the exact spare move on an even board](criticaltime.md#a-prescribed-red-edge). Against the projected Bob strategy the resulting coloring prevents a heavy outcome in **either** simulated completion. Yet the completion for Bob's strategy has a score two at one of $x,y$, since $xy$ is red and exactly one of $zx,zy$ is red. This contradicts strictness.

Suppose now that $xy$ is absent. There are two possibilities.

* If the vertices share another neighbor $w$, both have degree two. Omit both pairs $zx,zy$ and $wx,wy$, deleting $x,y$. The score sum remains minus two.
* Otherwise omit just $zx,zy$ and identify $x,y$ as one vertex with the sum of their initial scores. This gives a simple graph because there is no edge $xy$ and no other common neighbor. The new vertex has remaining degree $0,1$ or $2$ and score $-2,-1$ or $0$, respectively.

The new graph has the required parity and initial sum. Assume it has at least one edge. The heavy test is again identical before and after reduction for every completion splitting the omitted pairs. The unaffected vertices have the same scores, and the two old vertices and the possible new vertex always score between minus two and two. Also, a light outcome before reduction gives a strict win after reduction. In the identification case the score at the new vertex is exactly the sum of the two old final scores. In the deletion case the two old scores sum to zero, so in any light outcome they were both zero. Projecting the two strategies now proves both properties on the reduced graph.

## Returning from the smaller graph

By [the finite classification](twoactive.md) a smallest counterexample has at least fourteen edges. Thus either reduction gives a smaller graph having both properties. Its active part is $K_{2,r}$ for $r\ge5$, with centers $a,b$.

Take two vertices on the side of size $r$ avoiding $z$ and the identified vertex, or avoiding $z,w$ in the deletion case. Both were already small vertices of degree two with neighbors $a,b$ in the original graph. Indeed the only changed incidences involved the listed vertices, and an identified vertex cannot be a center since its degree is at most two.

Apply the deletion case directly to these two vertices in the original graph. This is another smaller graph with both properties. It also belongs to the two-center family. Its vertices $a,b$ still have degrees at least $r-2\ge3$, so they are exactly its centers. Restoring the deleted two vertices therefore adds two ordinary vertices of score zero with these same neighbors. The center scores are unchanged and the parity of the number of ordinary vertices is unchanged. This gives the two-center family in the original graph, a contradiction.

## Edges between small vertices

We already know that the edges between small vertices form a matching. Suppose two such edges $xy,uv$ exist. Omit them as a pair and identify $x$ with $u$ and $y$ with $v$. Each new vertex has score equal to its remaining degree minus two, with degree at most two. The new graph is simple. No endpoint of one pair was adjacent to an endpoint of the other, and two small vertices have no common neighbor. At each new vertex the old scores sum to the new score whenever the omitted pair splits. All other scores stay unchanged. The same projection and reconstruction apply, avoiding the two identified vertices when selecting the two ordinary vertices. This proves the last assertion.
