# Interruptions, the three-vertex transfer and limits on pairing

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

These partial results concern the third question of [Erdős 778](https://www.erdosproblems.com/778). Alice opens in red on $K_n$. Players alternate claiming one edge each until the board fills. Bob needs his maximum degree to be at least Alice's. For the final signed degrees $d_v$ equal to red minus blue, this means
```math
 \max_v d_v+\min_v d_v\le0.
```

## Four sufficient conditions on red play

Call the ends of Alice's first edge the centers. An interruption is a red move off both centers while even one edge at a center remains unclaimed. After all edges at the centers are taken, play is unrestricted. Write $R$ for the graph of interruptions on the other vertices.

For every order from four, **each** of the following restrictions separately gives Bob a winning strategy.

1. [At most four interruptions](allfour.md). The last exception is a triangle with a pendant edge. Delay the choice of one endpoint of a blue payment. Then compare two possible payments, or in one case two ways of playing after a common payment.
2. [Any disjoint union of stars](forest.md). The centers of the stars need not be specified.
3. [Maximum degree at most two in $R$](degreeduel.md). This allows any collection of disjoint paths and cycles.
4. [One orbit per block](tenmoves.md). Fix a partition of the other vertices into pairs, with one singleton if necessary. Between any two pairs the red edges in $R$ must be a matching. Both edges of a perfect matching are allowed. Edges within pairs or at the singleton are unrestricted.

These are separate strategies. A single policy handling an unknown union of the four classes is not asserted. The small orders follow from the [finite proofs](README.md#results-by-question). The orbit argument also has a version for odd orders from nine using only one center and two other unrestricted vertices. Its local step uses a game of ten moves on two copies. Blue is allowed to switch which play to continue when it is Blue's turn in both.

## The missing residue

In [the transfer by three vertices](degree.md), one residue remains. If Alice can win on $K_m$ with $m\ge7$ congruent to three modulo four, Bob wins on $K_{m+3}$ under the following condition. After the prescribed two rounds, at most $(m-3)/2$ further red moves in the ordinary rows occur before the core fills. The [exact restriction and proof](earlygap.md) give two more precise necessary events for the strategy to fail. The [residual game](incidence.md) describes the main obstacle when the last ordinary spoke is taken early. These facts leave the unconditional lower density at three quarters.

## Why the restrictions matter

* The [sequential column obstruction](obstruction.md) persists even when [actual opposite leaf colorings](matchedleaves.md) with the right edge counts are required. The scheduling assumptions of that comparison are important.
* [Complementary outcomes](complement.md) need not be connected in the exchange graph. Even [just one complementary pair](pairsize.md) is possible on arbitrarily large abstract boards. This does not impose the full symmetries of the degree game.
* [Committing to pairs](adaptivecover.md) whose score sums must stay nonpositive can require a superlinear number of moves even if the choices are adaptive and a small set of vertices is left over with no individual score bound. Bob must still win.

## Reproduction

Run `sh checkgeneral.sh` with Python 3.10 or later and assertions enabled. It groups the short checks of the general arguments. Some are illustrations. The proof of four interruptions uses finite tables, and the transfer uses finite terminal comparisons. For the finite base orders and the separate classification of small residual graphs use the instructions linked from the individual proofs.
