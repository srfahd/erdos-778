# Unique maxima in the two exceptional lines at eighteen

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the positions [after red 89 or 9A](reply46two.md) in the approach to [Erdős 778(iii)](https://www.erdosproblems.com/778). Write $`S=V(K_{18})\setminus\{2,4,5,6,7\}`$. The labels in $S$ refer to the original eighteen vertices.

**Theorem.** For every prescribed pair in $S$ avoiding 1, Bob has a continuation in which any Alice win has a unique vertex of maximum red degree, in that prescribed pair, with signed score at least five. Hence a fixed winning Alice strategy here would admit at least eleven different **unique** maximizers among the twelve vertices of $S$ other than 1.

If the [second ten-vertex model](embed12.md) omitting 1 and 2 can also be won, the result extends to every pair in $S$ and at least twelve possible unique maximizers.

## Proof

Choose the fresh B outside the prescribed pair and use [the twelve-vertex reduction](outside18.md) with blue 2B. In the 89 case also choose the fresh $t$ outside that pair. The role of 1 in the reduced graph is played by the original 1. Protect the ten remaining rows by [the first model](tenof12.md) and [the embedding](embed12.md), using the second model only for the conditional statement.

The two omitted vertices are now denoted by $i,j$ in the **twelve-vertex labeling**. In the game for just the ten demands, the two free crossings from a protected vertex to $i,j$, when both exist, are identical singles. By [exact cancellation](split.md#why-the-lower-check-does-not-omit-any-blue-possibility) we may assume that Bob splits every such pair. The cancellation applies **after** the embedding. The free edge $ij$, if present, can be ignored in the demand game, or taken by Alice as a pass. Its contribution will be charged in full.

Write $N_i$ for the neighbors of $i$ in the six-edge missing graph and $s_i=|N_i|-2[i=1]$ for its initial score bound. For the final signed scores $D_i,D_j$ we have
```math
 D_i+D_j\le s_i+s_j+2[j\notin N_i]+
 |(N_i\triangle N_j)\setminus\{i,j\}|\le 8.
```
Indeed, the common free crossings cancel, and all other incidences can be charged as red. The [small table](pairbounds.py) computes the bound for all 66 choices in 17 orbits. Each withdrawn pair has nonpositive sum, one of the six withdrawn vertices has score at most minus three, and every protected score is at most three. In a strict red win every maximizer must therefore lie in the prescribed pair and have odd score at least five. The displayed bound precludes two such maximizers. If two eligible vertices were never unique maximizers under a winning red strategy, Bob could prescribe precisely them.

For a prescribed pair of originally fresh vertices the bound improves to **two**, by choosing their labels outside the missing graph. In any loss by this strategy the other member must be a global minimum, their sum must be exactly two, and the maximum red degree must exceed the maximum blue degree by exactly one. This follows since the winning maximum plus the global minimum is a positive even integer. In particular every pair of fresh vertices must be realizable as the two opposite extremes, allowing ties at the minimum.

For any prescribed **triple** in $S$, the [nine-row result](nineof12.md) likewise confines every red maximizer in a strict red win to that triple. Here B is chosen outside the triple. No restriction on vertex 1 is needed and the maximizer need not be unique.

Run `python3 -B transfer18.py` for the [label and score checks](transfer18.py) and `python3 -B pairbounds.py` for the bound on the two omitted vertices.

## Why the same independent projection does not close twelve rows

This is a limitation of a particular proof rule. Embed the 39 ordinary edges of the normalized AB model on any ten vertices. Credit only its ten promised blue degrees, nine threes and a two, and try to meet all residual demands independently on the remaining 21 edges with Alice starting. This cannot work, even with adaptive replies on the residual game.

The residual blue requirements sum to $47-29=18$. Thus the slacks $d_i-2r_i$, for residual degree $d_i$ and requirement $r_i$, sum to six. Any negative slack loses by a star sweep. Otherwise at most six vertices have positive slack. Each vertex outside the embedding has positive slack, since it retains the entire original degree, and needs at least three blue edges. Choose one such vertex $u$. It has at most five positive-slack neighbors. Alice first takes every edge from $u$ to a zero-slack neighbor $v$. Each time Bob must answer at $v$ or lose to a sweep there. If two zero-slack neighbors are adjacent, Alice can win immediately by taking their mutual edge and sweeping the endpoint not covered by the reply. Otherwise each forced reply misses every remaining zero-slack neighbor and cannot touch $u$. Alice now sweeps the at most five remaining edges of $u$, leaving Bob at most two of them.

For the normalized 12 model, there are 43 graph moves and four singles. The promised blue degree sum is 34 after six split credits. If one counts only those promised incidences and treats all 47 embedded moves as used, the other thirteen moves give at most twelve blue incidences against Alice starting. Thirteen incidences are needed, leaving a shortfall of one. Neither obstruction applies to strategies that coordinate the two games or exploit additional gains in the embedded moves.
