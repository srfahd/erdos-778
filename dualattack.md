# Trees forcing a high score

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](incidence.md) with both strategy hypotheses. Assume all initial scores are at least minus three. Suppose an induced tree $P$ satisfies
```math
 s_i=3-d_i\quad(i\in P),
```
where $d_i$ is the degree in the tree. For example $P$ can be an induced path of any length with scores two at the ends and one inside.

**Test.** There must exist a set $X$ of active vertices outside $P$ with
```math
 d(X)+e(X,P)>2|X|,
\tag{1}
```
where $d(X)$ is the original red deficiency and $e(X,P)$ counts crossings. Moreover, for **each** vertex $w$ outside $P$ adjacent to every vertex of $P$, there must be such an $X$ even after adding two to the right side when $w\in X$.

In fact for each version, if the maximum excess over the corresponding right side is one, its smallest maximizing set must induce a tree, possibly on one vertex. This conclusion and the test need no bound on the overall deficiency.

## Attacking inside the tree

Every vertex in $P$ has an odd positive number of crossings since $s_i$ has the parity of the total degree $l_i$. At each tree vertex keep one crossing as a single and pair the others. If the optional $w$ was chosen, use the crossing to $w$ as the single at every tree vertex.

Split the pairs. On the tree with one single per vertex write $a_i,h_i$ for the red and blue incidences. The final score is
```math
 4-2h_i=2-2d_i+2a_i.
```
A floor of minus four thus requires $\max(0,d_i-3)$ red incidences. These demands have a disjoint assignment of twice their amounts. Indeed on positive demands the slack is $7-d_i\ge1$ by the initial score bound, and every induced subgraph of a tree is a forest.

Alice playing first on the tree can attain this floor and reach four somewhere. Use [the two untouched components argument](dualforest.md#blue-play-with-two-untouched-components), with red as the attacking color. In an untouched component of the free forest the remaining red demand is the current degree in that component minus three truncated at zero. Thus when a blue move spoils such a component and requires repair at a list head, that head previously had at least four free tree edges. A different red tree edge there restores the assignment and separates another untouched part, exactly as in that proof. At success some vertex has all its reduced moves red. In particular at least one link to the optional $w$ is red.

## The outside demand

To give Alice a floor of minus four everywhere else, put $R=V\setminus P$ and on its internal edges use the red demands
```math
 c_j=\max(0,b_j-1-\epsilon_j),
```
where $\epsilon_j=1$ for the optional $w$ and zero otherwise. This accounts only for the guaranteed crossing if applicable. These are sufficient by the original score formula. The two strategies combine by [interleaving](connected.md#combining-strategies) even if some moves change from blue to red. Hence Alice cannot meet those demands as second player on $R$, since her combined strategy would contradict strictness.

On positive $c_j$ the new deficiency on $X$ equals
```math
 d(X)+e(X,P)-2|X|-2\sum_{j\in X}\epsilon_j.
```
Thus the Hall test must fail. Deleting any vertex with $c_j=0$ from a set cannot lower this expression, since its contribution to the untruncated demand is nonpositive. This proves (1), and the smallest maximizer of the expression when positive lies among the positive demands. If the maximum is one and no singleton has positive deficiency, [the exact one-unit criterion](tightpath.md) gives the final assertion. With a positive singleton it holds immediately.

## After cutting the tree

There is a further necessary test for **each** edge $e$ of $P$. Alice can open there. Some blue reply $f$ must have the following property.

For every component $Q$ of $P-e$ missed by $f$, use the remaining free graph and the scores after $e,f$. Test (1) with $Q$ in place of $P$, including all choices of optional neighbor and the conclusion for maximum one. All these tests must hold.

Indeed at least one component is missed since $P$ was induced and $e$ is no longer free. In each missed component the score at the endpoint of $e$ is increased by one and the tree degree drops by one. Thus the same tree identity and degree bound apply there. On the other vertices use updated demands $b_j$ from the same score formula, including former active vertices that are now isolated. The outside argument used only the strict second-player guarantee, which is preserved after Alice's opening and the reply of a strict strategy. It did not use any bound on the outside scores, nor nonnegativity of the untruncated demands. Thus the tests apply independently for every missed component.

## A distance consequence

Suppose the maximum deficiency is at most two and the free graph has girth $g$, taking $g=\infty$ for a forest. Then any two vertices of score two in the graph induced by the positive scores are at distance at least $g-2$ there. If all scores are at least minus two, the bound is **$2g-4$**. In the forest case both conclusions mean at most one vertex of score two per positive component.

Indeed scores are at most two by [the upper score test](upperhall.md). Use a shortest path $P$ between two closest such vertices in a positive component. It is induced and all its internal scores are one. If every outside vertex has at most one neighbor in $P$, (1) is impossible. A singleton has $d(X)\le1$, and larger sets have $d(X)\le2\le |X|$. Thus an exterior vertex and a segment of the path form a cycle of length at most $|E(P)|+2$.

For the stronger bound, open with a middle edge of $P$. Each side has length at most $\lfloor |E(P)|/2\rfloor$. After one blue reply deficiency on any given set has increased by at most one. For a singleton its initial value is at most zero, for a pair at most one by simplicity, and for larger sets at most two. Hence the new deficiency on every set is at most its size. Apply the cut test on a missed side. Some vertex must have at least two neighbors there. This gives a cycle of length at most $\lfloor |E(P)|/2\rfloor+2$, proving the claim.
