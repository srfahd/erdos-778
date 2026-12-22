# At most one interruption of an initial star

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem for [Erdős 778(iii)](https://www.erdosproblems.com/778).**

For every $n$ at least six, Bob may answer the first red edge $xy$ by $xz$ with $z$ fresh. He has a strategy winning every play in which at most one further red move misses $x$ while any edge at $x$ remains free. After the last spoke the play may be completely arbitrary. The result holds also for $n$ congruent to two or three modulo four.

## Signed symmetry and terminal exchanges

Write $d$ for the vector of signed degrees (red minus blue) and $F$ for the sum of its largest and smallest entries. In any game with free graph $G$ and initial scores $c$, an automorphism carrying $c$ to $-c$ allows Bob moving first to force $F$ at most zero. Indeed, otherwise Alice moving second could force a strict red victory, and by reversing labels and colors Bob moving second could force a strict blue victory. Bob moving first can steal the latter strategy by taking any edge as an extra move, keeping it free in the simulation. If that strategy requests an already blue edge take another spare. This only decreases actual scores. The first-player nonpositive bound contradicts the purported strict red win.

Two elementary refinements will be used. Altering one score by a nonnegative amount $h$ increases $F$ by at most $h$ on a set of at least two vertices. Indeed each sum of two distinct scores increases by at most $h$ and $F$ is the maximum, over the first vertex, of the minimum such sum over the second vertex.

Also if Bob moving first has a strategy giving $F$ at most zero on an odd board of at least three remaining moves, he can exclude a final vector of all zeros. At his turn with three edges left, if some completion with two blue edges and one red gives all zeros, take that red edge in blue. Either subsequent completion exchanges the colors on two distinct edges relative to the zero vector. It therefore has maximum two and minimum minus two. If there is no such completion follow the original strategy. On an even board with Bob moving first and at least two moves, use the same argument with two free edges. Bob takes the edge assigned to red in the zero completion and leaves the other edge to red.

## Maintaining the signed symmetry

Bob answers each red spoke by a free spoke except in the final case below. After $j$ such rounds the leaves have $j$ positive and $j$ negative signs each of magnitude one, with the remaining $r = n - 1 - 2j$ leaves fresh. Before any interruption every edge between leaves is free. If the sole interruption occurs, $j$ is at least one and $r$ is positive. Alice plays an edge $ab$ between leaves. Bob answers with a disjoint edge $cd$ between leaves, arranging that in the envisaged split of the star the signs on $c$ and $d$ are the opposites of those on $a$ and $b$ in some order. Here the envisaged split has equal numbers of both signs when $n$ is odd and a single extra positive when $n$ is even. This is possible as follows.

* If just one fresh leaf remains, count it positive. Two positive endpoints have at least two unused negatives available and conversely. Oppositely signed endpoints have an unused pair of opposite signs, as $j$ is at least two.
* With at least two fresh leaves, if $a$ and $b$ are both fresh reserve their spokes as a split and take one previously positive and one previously negative vertex for $c$ and $d$.
* If just one of $a$ and $b$ is fresh use a second fresh leaf for one endpoint of the reply and reserve their spokes as a split. Choose the other endpoint opposite in sign to the previously signed endpoint.
* If both are signed, use opposite signs on two other signed leaves whenever possible. The only exception has $j=1$ and opposite signs. Choose two fresh leaves for $c$ and $d$ and split their spokes.

There is at most one prescribed split. If Alice plays the first of its two spokes Bob takes the other. On an unrelated spoke he takes another unrelated spoke when possible. If only the two prescribed spokes remain after her move, he takes one, leaving the other red. In odd order the very last intended blue spoke may instead be played as described below. An additional red interruption is outside the hypothesis until that decision.

With all intended spoke colors assigned, the remaining free graph on the leaves is complete except for $ab$ and $cd$ in the interruption case. The endpoint signs were opposite, so sending $a$ and $b$ to their matched partners $c$ and $d$ and conversely exchanges the two occupied edges. Their score contributions including the interruption reverse. The untouched leaves can be paired by opposite signs except for the one excess positive leaf in even order. This also applies without an interruption.

## Even order

Alice takes the last spoke in the envisaged split. The center has score one and Bob plays first on the leaves. Ignore the excess positive sign at one leaf off the interruption edges, fixing that vertex under the permutation. By signed symmetry Bob can guarantee $F$ at most zero on the leaves. Restoring the sign raises $F$ by at most one. Since all actual final scores are odd $F$ is even and is still nonpositive. There is a leaf of score at most minus one, so the center is covered too.

## Odd order

Consider Bob's turn when the intended last blue spoke $xu$ remains and all other spokes are occupied. If the signed game on the leaves after completing the split is a Bob win with Alice next, finish the split. The center is zero and the result follows.

Otherwise Alice can force $F$ at least two as the first player on those leaves. By signed symmetry Bob can force $F$ at most minus two when he starts the same game. Instead of taking $xu$, start that game now and concede $xu$ to red. This raises only the score of $u$ among the leaves, by two. Thus Bob moving first can force $F$ at most zero on the resulting leaf game. At this order the free board on the leaves has at least three edges. Exclude all zeros by the final exchange lemma applied to the resulting game. As the final leaf scores are even at least one is at most minus two. This covers the center's score two.

In this last strategy an actual red choice of $xu$ signals a simulated pass. Bob takes any spare real core edge leaving it free for the simulation. Any unavailable simulated blue choice is likewise replaced. If the real game ends first, finish the simulation hypothetically. If the leaf game fills with the conceded spoke still available, the player to move takes it. When that player is Bob, as happens for $n$ congruent to one modulo four if Alice always played on the leaves, both endpoint scores decrease by two relative to the simulated red concession. The bounds $F$ at most zero and minimum at most minus two are preserved under all resulting score decreases.

Thus against this strategy any winning play by Alice must interrupt the chosen star at least twice before it is full. The case distinction uses determinacy of the finite game on the leaves. Computing the winner of that smaller game is unnecessary for this existence claim.

## More interruptions with a partial involution

There is a stronger stopping rule. Keep an involution on a subset of the leaves, initially empty. Every interruption edge and its reply will be exchanged by that involution. Partners are required to receive opposite spoke colors. A pair of fresh leaves can be committed as partners before either spoke is taken by reserving those spokes as a split. Uncommitted leaves consist of equal numbers of positive and negative signed leaves and any remaining fresh leaves. An unmatched final positive is allowed when $n$ is even.

On an interruption $uv$ extend the involution to the endpoints not yet covered, using disjoint partners outside $u$ and $v$. Each newly formed pair may use two leaves already of opposite signs, or two fresh leaves with a prescribed split of their spokes. When one fresh uncommitted leaf is left in even order, its spoke can be reserved red and that leaf treated as positive. Answer with the image of $uv$. Every occupied leaf edge is already within the committed set and its image occupied. Consequently the requested blue edge is free unless $uv$ itself is a partner pair, which is an obstruction to this rule.

On an ordinary spoke follow the prescribed split if one exists. Otherwise use another uncommitted fresh leaf if possible, maintaining equal numbers of unused signs. When Alice takes the sole unrelated spoke and only prescribed splits remain, Bob opens a prescribed split in blue. Its other spoke can be reserved red. If Alice claims that red singleton with more prescribed pairs still free, repeat. No prescribed split is disturbed. This rule produces the envisaged split. In odd order this singleton issue never arises.

At any time the star is finished as before, with Bob free to change the last blue spoke into a start in the core. The signed symmetry now follows from the invariant on the involution and the pairing of the uncommitted leaves. For an odd number of leaves a single positive uncommitted leaf is fixed. The same terminal exchange works with any number of free edges at least two on an even board or three on an odd board. The internal edges of all final partner pairs are free, because no interruption or reply was a fixed edge. There are at least three such edges in odd order, as $n$ is at least seven then.

As a result there is no a priori fixed bound on the number of interruptions in this version. The rule can fail if Alice takes an edge joining current partners or if no compatible partners exist for the new endpoints. For the very first interruption, when there are not enough separate companions of the required signs, the earlier one-interruption argument permits deferring the matching of the two ends of the new edge until a prescribed split has been played. In that case this stronger stopping rule is not claimed for subsequent interruptions before resolving that ambiguity.

## Illustrations

The proof for arbitrary order above needs no computation. The [finite check](starinterrupt.py) can be run with `python3 -B starinterrupt.py`, keeping assertions enabled. It tests 740,216 choices of the interruption for orders 6 through 60. For orders 6 through 11 it additionally follows 311,877 spoke continuations to a sign-reversing permutation, and checks 4,716 exchanges with two edges and 159,066 with three. It also checks 691,793 simulations of the one-spoke concession with one to eight remaining leaf moves.
