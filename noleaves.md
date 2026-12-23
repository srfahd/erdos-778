# A four-edge exchange excludes leaves

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the residual game](incidence.md) with both strategy hypotheses.

**Theorem.** With at least four free edges every active vertex
has degree at least two.

Fix any strict second-player strategy of Bob. In any light play
of this strategy let $w$ be the vertex ending at minus two.
If $w$ received no red move, **both** of the last two blue
moves met $w$.

Indeed suppose one of those two blue edges, $b$, missed $w$.
Write $e$ for the other blue and $a,f$ for the two reds in
the last four moves. Change Alice's choice when those four
edges remained to $b$. She can ensure that $e$ still goes
blue. If Bob plays it now she takes either remaining edge.
If Bob instead takes one of $a,f$, she takes the other and
leaves him $e$. Thus compared to the original play precisely
$b$ and one edge in $`\{a,f\}`$ change colors. Neither touches
$w$. Some endpoint of $b$ gains two by simplicity and
no vertex drops below minus two, contradicting strictness.

Now let $w$ be a leaf, with edge $e$. Its initial score
is minus one by [the light outcome bounds](twoactive.md#reducing-to-a-finite-list).
There is a light play of this very strategy in which $e$
is blue. Indeed start Bob with $e$ as an extra move against
Alice's second-player strategy preventing a heavy result.
Use Bob's fixed strategy on the simulated board, renewing
his extra blue move when requested. The even size gives
exact agreement at the end by [the spare rule](criticaltime.md#a-prescribed-red-edge)
with colors exchanged. The result is strict and not heavy,
hence light. But its unique negative vertex $w$ received no
red and only one blue, contradicting the exchange.

## A score of minus four

Assume maximum deficiency two and $s_v=-4$.
There must be another active vertex $i$ with $b_i>0$ and
```math
                \Delta_i=s_i+2-\mathbf1_{i\sim v}\le1.
```
Otherwise every other active vertex of positive demand
has nonnegative score. The others have $s_i=l_i-2\ge0$
by the theorem, which applies since $v$ itself needs
degree at least four. Thus all scores apart from $v$ sum
to two with none negative. This contradicts
[the compulsory sweep result](singlefinish.md), which
requires at least two scores of two under these hypotheses.
