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

The same conclusion holds for the original pair 03. Their scores before the mixed splits are one each. The 0B and 3B split preserves their sum, the edge 03 is taken and their remaining neighborhoods coincide, so cancellation gives $D_0+D_3\le2$. Any spare blue moves can only reduce the sum.

The numerical conditions alone do not force equality for every pair. Run `python3 -B margin08.py` for a [coloring](margin08.py) after 89 and 2B satisfying the splits and ten lower bounds with the original 08 omitted. Here $D_0=7$, $D_8=1$ and the minimum is minus three. This example does not prove that Alice can force that coloring.

For any prescribed **triple** in $S$, the [nine-row result](nineof12.md) likewise confines every red maximizer in a strict red win to that triple. Here B is chosen outside the triple. No restriction on vertex 1 is needed and the maximizer need not be unique.

Run `python3 -B transfer18.py` for the [label and score checks](transfer18.py) and `python3 -B pairbounds.py` for the bound on the two omitted vertices.

## Why the same independent projection does not close twelve rows

This is a limitation of a particular proof rule. Embed the 39 ordinary edges of the normalized AB model on any ten vertices. Credit only its ten promised blue degrees, nine threes and a two, and try to meet all residual demands independently on the remaining 21 edges with Alice starting. This cannot work, even with adaptive replies on the residual game.

The residual blue requirements sum to $47-29=18$. Thus the slacks $d_i-2r_i$, for residual degree $d_i$ and requirement $r_i$, sum to six. Any negative slack loses by a star sweep. Otherwise at most six vertices have positive slack. Each vertex outside the embedding has positive slack, since it retains the entire original degree, and needs at least three blue edges. Choose one such vertex $u$. It has at most five positive-slack neighbors. Alice first takes every edge from $u$ to a zero-slack neighbor $v$. Each time Bob must answer at $v$ or lose to a sweep there. If two zero-slack neighbors are adjacent, Alice can win immediately by taking their mutual edge and sweeping the endpoint not covered by the reply. Otherwise each forced reply misses every remaining zero-slack neighbor and cannot touch $u$. Alice now sweeps the at most five remaining edges of $u$, leaving Bob at most two of them.

For the normalized 12 model, there are 43 graph moves and four singles. The promised blue degree sum is 34 after six split credits. If one counts only those promised incidences and treats all 47 embedded moves as used, the other thirteen moves give at most twelve blue incidences against Alice starting. Thirteen incidences are needed, leaving a shortfall of one. Neither obstruction applies to strategies that coordinate the two games or exploit additional gains in the embedded moves.

## Delaying the choice of the ten vertices

Even if Bob may change his intended pair on every turn before committing, Alice can prevent the following plan. At some point select any ten vertices still admitting all 39 edges of the normalized AB model as **free** edges. Use just its 29 promised incidences. Require a separate winning continuation for the outstanding demands on the residual board, giving credit for every earlier blue move. No later gains from the 39 moves beyond the promise enter this rule.

First observe that in a simple graph with Alice next, any feasible list of demands has maximum free degree at most its total slack $L$. Here $s_i=d_i-2r_i$ for free degree $d_i$ and outstanding requirement $r_i$, and $L=\sum s_i$. Negative slack loses to a sweep. Two adjacent zero-slack vertices lose when Alice joins them. For any vertex $u$, Alice first takes its edges to zero-slack neighbors. Bob must reply at each such neighbor, so he misses $u$ and every remaining zero-slack neighbor. The number of other neighbors is at most $L-s_u$. Sweeping the edges still at $u$ then gives Bob at most $\lfloor(L-s_u)/2\rfloor$ of them. Thus feasibility requires $d_u=2r_u+s_u\le L$.

Alice starts a matching on the six ordinary vertices. After one round there is a free edge on the other four. After two rounds either the two remaining vertices are already joined in blue or Alice joins them immediately. Together with 03, 16 and 45 the unavailable edges now contain a matching of size six. Every set of ten vertices retains four disjoint unavailable edges. The six holes in the AB model have matching number three. Thus from this point on no embedding is possible.

Before that point, after $j\le2$ complete rounds, the residual game has $21-2j$ free edges. Its requirements sum to at least $47-29-2j$, so its total slack is at most six. At least one of the two vertices outside the embedding differs from 1. Its free degree is at least $11-1-2=8$ if ordinary, and at least $9-2=7$ otherwise, since Alice only touched ordinary vertices. This contradicts the preceding observation. If Bob commits just after a red move and plays first in the residual game, count this first reply in the preliminary rounds. If the residual game starts with Alice, the additional preliminary red edge can only decrease total slack and the same degree estimates apply.

The analogous independent rule with all 47 moves of the normalized 12 model still free also fails after $j$ complete rounds. With Alice starting, at most $12-2j$ more blue incidences are available on its $13-2j$ residual edges, and at least $13-2j$ are required. The same timing argument applies after a red move. These obstructions leave open a change of embedding that preserves an already played part of a verified strategy, or one exploiting actual gains beyond the guaranteed incidences.
