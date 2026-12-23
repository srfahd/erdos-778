# Degree two on one side of the defect component

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Assume both properties in [the residual game](twoactive.md). Use the free component $H$ and possible negative vertices $D$ of [the cover theorem](defectcover.md).

**Theorem.** If $D$ is independent and every vertex of $H$ outside $D$ has degree two, the graph and scores belong to [the two-center family](twoactive.md#the-family-and-its-application). Initially no condition is imposed on the rest of the board.

Write $L=V(H)\setminus D$ and let $C$ denote the rest of the board outside $H$. Every edge in $H$ joins $D$ to $L$, and every vertex in $L$ has score zero initially since $1\le W_i\le l_i-1$ there. The number of free edges in $H$ is even, and hence so is the number in $C$.

## Reducing to one move per odd vertex

At each $i\in D$ pair its incident edges, leaving just one when its degree is odd. Omit the paired moves by [projection of the two second-player strategies](contraction.md#removing-pairs). Keep the unpaired moves and all edges in $C$. Write $q$ for the number of unpaired moves, which is even.

In every completion splitting the omitted pairs, the final scores on $D$ are determined by the retained coloring. They equal the initial scores at even-degree vertices and differ from the initial scores by a unit at odd-degree vertices. The scores on $L$ are always between minus two and two. Thus the heavy-win test is determined by the retained coloring alone. Both projected strategies apply even if the remaining board is empty.

When the remaining board is nonempty, let the projected strategy for Alice start with any prescribed red edge by [the exact spare move](criticaltime.md#a-prescribed-red-edge), and use Bob's projected strict strategy as second player. The resulting coloring precludes a heavy outcome and in its completion under Bob's strategy it must be light. Exchanging the roles of the two strategies lets us prescribe a blue edge as well. If the remaining board is empty the two simulated completions agree on $D$ and the same light conclusion holds directly.

All even-degree vertices in $D$ therefore started at zero or minus two. Each odd-degree vertex in $D$ started at minus one, since either color on its unique retained move must allow a score of zero or minus two.

## Eliminating the rest of the board

Pair the $q$ retained moves arbitrarily and project again onto $C$. Now the scores on $D$ are all zero or minus two, with a minus two at exactly half the odd-degree vertices. The heavy test depends only on $C$. An outcome for the two projected strategies with Alice first must again be light in Bob's simulated completion. This includes the case of empty $C$. Since its unique negative vertex lies in $D$, the initial scores in $D$ sum to minus two, $q\le2$, and the scores in $C$ initially sum to zero.

Against any opponent on $C$ the projected Bob strategy therefore gives a strict win in $C$ or all zeros in $C$. Indeed a heavy win needs its minimum in $C$ and a light win has its only negative vertex in $D$. If $C$ contains an edge, an all-zero ending is impossible. Alice could exchange the last two moves, since Bob must take the remaining edge. This gives maximum two and minimum minus two in $C$, violating the guarantee. Every strict win on $C$ has minimum at most minus four by its zero sum and even scores. Thus Bob can force a heavy win as second player on $C$ and also as first by the spare move. This contradicts Alice's projected ability to prevent it. So $C$ has only isolates.

## Applying the pairing classification

All edges are now between $D$ and $L$. Only vertices of $D$ can have positive demand $W_i-1$. Each of them has $s_i\ge-2$ and hence
```math
 2(W_i-1)\le l_i.
```
Their incident edge sets are disjoint. Thus [the pairing classification](hallactive.md) applies, giving the claimed result.
