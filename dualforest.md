# Attacking a tree while bounding every score

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](incidence.md) with both strategy hypotheses. Suppose the maximum deficiency is two and the smallest maximizer in the demanded vertices consists of [two disjoint trees](twotrees.md), including the possibility of a single vertex for either tree. At each tree vertex the slack is its degree in its tree minus one. Fix either tree $T$.

**Theorem.** Write $d_i$ for the degree in $T$. Then
```math
 e_T(X)\le\sum_{i\in X}(5-d_i)\qquad(X\subseteq T).
\tag{1}
```
Moreover, in the game on all edges meeting $T$, ignoring their effects outside it, Bob playing first can simultaneously force a minimum at most minus four and a maximum at most two on $T$.

This gives a second necessary test on the complement $R=V\setminus T$ of **each** tree. Give vertex $j\in R$ the modified initial score $s'_j=s_j+|N(j)\cap T|$. Optionally choose one vertex of $R$ adjacent to every vertex in $T$ and subtract two from its modified score. In the game on edges within $R$, starting with those scores, Alice playing first must be able to force both a maximum at least four and a nonnegative sum of the two extrema. In particular for each of these choices there exists $X\subseteq R$ with
```math
 e_R(X)>\sum_{j\in X}(2-s'_j).
\tag{2}
```

## Reduction to one single per vertex

Since $l_i=2b_i+d_i-1$, each tree vertex has $2b_i-1$ links to the exterior of the two trees. Keep one such link $f_i$ as a single at $i$ and divide the rest into pairs at $i$. With one move of each color in every pair, the score on $T$ is
```math
 s_i+2a_i-(d_i+1)=2a_i-4,
```
where $a_i$ is the red incidence count in the reduced game on the tree edges and singles. A ceiling of two is equivalent to at least $p_i=\max(0,d_i-2)$ blue incidences there. The condition for disjoint lists of $2p_i$ moves at the vertices is precisely (1). Indeed on positive demands the slack of this blue assignment is $(d_i+1)-2p_i=5-d_i$. Deleting a vertex with $p_i=0$ from a violating set preserves the violation since its internal degree is at most $d_i\le 5-d_i$.

Suppose (1) fails. A minimal violating set on positive demands is connected, hence a tree. For a singleton, Alice plays there as often as possible. Since the blue slack is negative, Bob cannot reach its demand. Otherwise, each vertex of the violating set has degree within the set at least its blue slack plus one, by minimality. Removing a leaf shows the deficiency is exactly one, since singleton slacks are nonnegative. By summing the degrees, every blue slack equals the degree in this smaller tree minus one. Thus [the tree strategy with colors exchanged](tightpath.md#bob-against-the-tree) lets Alice starting here prevent the blue assignment at some vertex, even if Bob passes. In either case some score reaches four or more at completion.

Alice can do this with a floor of minus four everywhere. Both trees have this floor by splitting the indicated pairs, independently of the remaining colors. Outside the trees she can even reach all the original red demands by a disjoint pairing on edges missing both trees, by [deficiency subtraction](twotrees.md#separating-the-parts). The boards do not compete for moves and the guarantees are monotone in Alice's color, so the [ordinary interleaving rule](connected.md#combining-strategies) applies. This contradicts strictness, proving (1).

## Blue play with two untouched components

Use (1) in the reduced game on $T$. A component of the forest of still free tree edges is untouched if none of its vertices has yet received a red move and every single in it is free. Before success Bob uses singles only in the repair below, or to obtain success. A success is a vertex with all its moves blue.

Keep a disjoint assignment of twice each remaining blue demand on the free moves, lowering the demands for actual blue incidences and truncating them at zero. A blue move always preserves feasibility. One may discard its assigned entry if any and trim lists at its ends.

Whenever Bob is to move with the assignment feasible and an untouched component present, take the single of an isolated untouched vertex if available. This is a success and Bob can finish the blue demands by pairing. Otherwise take a tree edge of an untouched component. This increases the number of untouched components by one. In particular Bob starts this way or has immediate success.

Until success, **after each blue move there are at least two untouched components and the assignment is feasible**. To see the induction, consider a red move.

* If it leaves feasibility, at most one untouched component was lost. Use the preceding rule.
* If it destroys feasibility, it belonged to a list in the previous assignment, say at $u$. Any free blue move at $u$ restores feasibility. For instance take another member of that list, which has even positive length. More generally, if the blue move belongs to a different list its own head receives a blue incidence too, so both lists can be trimmed. If no untouched component was lost, take a member of the list at $u$.
* Otherwise the red move was in a previously untouched component. The remaining demand at $u$ just before that move equals the internal degree of $u$ in that component minus two, truncated at zero. Indeed all previously taken moves at $u$ were blue tree edges. As the demand is positive, at least three tree edges were free there. Play a different tree edge at $u$. The part on its far side is untouched, since the original component was a tree and the red move was incident to $u$. Thus the number of untouched components is restored.

Finiteness now forces success. The pairing guarantee gives the ceiling, and the vertex with no red incidence scores minus four. Restore the omitted link pairs by answering moves in them separately. If the optional exterior vertex was chosen, designate each $f_i$ to be the link to it. At least one of these links is blue. All these guarantees are preserved by any extra blue moves under interleaving.

## Consequence for the complement

If Alice lacks the asserted strategy on $R$, Bob as second player there can force either maximum at most two or a strict comparison on $R$ by determinacy and even final scores. Combine this with his first-player strategy on $T$. At every vertex of $R$ the actual contribution from links to $T$ is bounded above by the allowance in $s'_j$. The bounds on $T$ then give a heavy win on the entire game, which is impossible. If (2) fails on every subset, [Hall's condition](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible) already lets Bob enforce the ceiling of two on $R$ by pairing for blue demands $\max(0,(\deg_R(j)+s'_j)/2-1)$. This proves (2).
