# Linking the plays on four edges and the last spoke

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

For [Erdős 778(iii)](https://www.erdosproblems.com/778), let Alice start with $xy$. The other $m=n-2$ vertices are leaves. Call the remaining edges at $x,y$ spokes. Fix any pairing of the leaves, with one singleton if necessary. Write $p$ for the involution exchanging partners and fixing the singleton. An interruption is a red edge among leaves played while any spoke is free.

**Theorem.** For every $n\ge8$, Bob wins under the following condition alone. Between any two nonsingleton pairs, the red interruptions are contained in one orbit of $p$. In a block with rows $a,a'$ and columns $z,z'$ Alice can take both $az,a'z'$ or both $az',a'z$, but cannot mix the two lists. There is no restriction on interruptions joining partners, on interruptions touching the singleton or on play after the last spoke.

The same conclusion holds at odd orders from nine with the [one-center opening](duelodd.md). Answer $xy$ by blue $yt$, pair the $m=n-3$ leaves outside $x,y,t$, use the remaining edges at $x$ as spokes, and count only red moves between those leaves as interruptions. Play touching $y,t$ is unrestricted.

The proof below removes the [exceptional red link](duelflag.md) without a computation. Its main step allows the blue player to choose **which of two plays to continue** each time the two blue turns coincide.

## 1. At the last promised spoke

Use the [spoke and payment strategy](lastmany.md#paying-matched-pairs). In the one-center version separate the pairs $yu,tu$ and apply [its corresponding first phase](duelodd.md#opening-and-payments). A marked pair has its internal edge red. Answer ordinary interruptions by their images and delay payments for marks. Pay groups of two marks with blue orbits, switching if needed, until the first single correction would be required or no payment remains.

Bob is to move. The free graph among leaves is invariant under $p$. With no loose pair the spokes are full and the leaf score vector $c$ satisfies $c+p(c)=0$. Use [signed symmetry](starinterrupt.md#signed-symmetry-and-terminal-exchanges) to obtain a nonpositive maximum plus minimum on the leaves. Otherwise there is a loose marked pair $A$ and one free promised spoke $S$. Counting $S$ provisionally as red gives
```math
 c+p(c)=2\mathbf1_A.
```
Only the red internal edge of $A$ remains uncanceled. No grouped payment involved $A$.

If a red interruption has already joined $A$ to a different nonsingleton pair, then its image is blue and the other orbit is intact. Both edges in that orbit are forbidden in red while $S$ remains free. Reserve one as the blue payment for $A$ and begin the [virtual comparison](doublemany.md#leaf-comparisons) immediately. Specifically, count it blue and $S$ red, answer a real red $S$ by making the reserved move, and otherwise follow a first-player blue strategy on the remaining leaf graph. This is the single-correction case of that comparison. If that graph fills first, the only remaining moves are $S$ and the reserved edge. Alice must choose $S$ if she moves next. If Bob moves next he takes the reserved edge.

Otherwise take any other nonsingleton pair $Z$. All four edges from $A$ to $Z$ are free. We will use the orbit condition just in this block from now on.

## 2. A game on ten moves

Use two copies of the four links from $A$ to $Z$ and of the spoke $S$. The two copies of each link are one type. Play blue first, then alternate colors. Each player can choose either copy of the board on every turn, regardless of earlier choices. In each copy separately the red links must be contained in one orbit until its own $S$ is taken. Blue has no restriction.

**Claim.** Blue can arrange that both spokes are red, three link types split and the fourth is blue twice.

Begin with any blue link. Until the first red spoke or the third red link, maintain one link type with a single blue move, all other types either split or untouched. Answer a red opening by taking its other copy in blue. If Red takes the mate of the outstanding blue, open another untouched type in blue.

* If the first red spoke comes while there have been fewer than three red links, take the remaining copy of the outstanding blue type. All remaining link types are untouched. Play to split each such type and leave the other spoke red. To see the timing, Red moves next. Answer each link by its other copy until the other spoke is red. If moves remain then, open a fresh type in blue. Again maintain one outstanding copy, opening another type when Red completes the current split. The final move is red.
* If the third red link comes first, its type and the two earlier red types are distinct. There are exactly two unplayed links across both copies. One copy has two red links and cannot accept a third while its spoke is free. The other has one red link, so at most one more link is legal there. Take a link in blue leaving a forbidden link. Red must take a spoke. Take the last link in blue, leaving the other spoke red.

This proves the claim. In particular no red player is ever asked to choose from an empty set. When a copy still has moves, either its spoke is available or its remaining links are unrestricted.

## 3. Scheduling two complete plays

Write $F$ for the sum of maximum and minimum on the leaves. Suppose Bob cannot force $F\le0$ in the four-link case of Section 1. By finite determinacy Alice can force $F>0$. Run this strategy twice, using the common labels obtained by applying $p$ to the second play. A link in the second play then has its **common** type. This respects the two orbits. Call the ten moves in Section 2 local. The remaining free leaf edges are exterior. The two exterior sets are identical.

Initially both copies are at a blue turn. Whenever both are at a blue turn and there are local moves, choose a local blue move in the copy prescribed by Section 2. Read the red strategy there.

* On an exterior red move, take the same exterior edge in blue in the other copy. Now read the red strategy in that other copy.
* On a local red move, use it as the next Red choice in Section 2. Both copies are now back at blue turns, except for copies that have filled.

Thus every local red move is legal in the ten-move game and at every red turn the two free exterior sets still coincide. If a copy fills just after red it can be ignored, since it has no local moves left and neither copy has exterior moves. There are two other endings.

**The local game finishes first.** Both sides are at blue turns with identical exterior sets and no restrictions left. If the sets are nonempty, take a spare blue edge in the first copy and read Red there. Answer each red move with the same blue edge in the other copy. If Red takes the spare in the second copy, choose any remaining edge as the new spare in the first. Indeed at each first-copy red turn its free set is the second free set less one spare, and at a second-copy red turn the same holds. When the first copy fills only the spare can remain on the second, so it can be finished in turn order. No exterior edge is red twice.

**One copy fills just after blue.** This includes a blue reply to an exterior move. The exterior sets are empty and the local game expects Red, but the other copy is at a blue turn. All remaining moves are local in that copy, in odd number. Give Red a fictitious move in Section 2, choosing the spoke if free and otherwise any free link. The virtual remainder now has no restrictions. Execute its blue moves on the actual board. Each real red move is fed to the virtual game if possible. If it takes the extra edge already red in the virtual game, give Red any new extra edge still free there. Each virtual blue move is legal in reality, and after the virtual game ends take the final extra edge blue. The actual red set is contained in the virtual red set.

## 4. Comparing scores

Let $u,v$ be the final leaf scores in common labels. Relative to the provisional sum $2\mathbf1_A$, every split contributes zero, exterior edges contribute at most zero, and actual play replacing a fictitious red move by blue can only help. Thus for the type $e$ blue twice in the local comparison,
```math
 u+v\le 2\mathbf1_A-2\mathbf1_e.
```
The right hand side has only one positive entry, a two.
By the [comparison inequality](two_even.md#a-comparison-up-to-one-edge), $F(u)+F(v)\le2$. Each positive comparison is at least two by parity. This contradicts the two winning strategies, proving Bob can force a nonpositive comparison on the leaves.

For even orders the leaves have odd final scores, hence a minimum at most minus one, covering the centers. For odd orders the [terminal exchange](duelodd.md#covering-the-center) suffices to cover a center of score two. In the two-center case blue $S$ gives centers of scores zero and zero, or two and minus two in either order. In the single-center case blue $S$ leaves the center at zero. The two separated vertices in that case always have nonpositive sum. For red $S$ or no remaining promise the centers contribute a total of two, counting the separated vertices as well. A zero vector on the leaves is then possible only if $n\equiv3\pmod4$, with Red last.

Here are the move counts for that exchange. With no loose pair the leaf board cannot be full. Otherwise every pair is marked and between two not grouped together an orbit would still be free. There are at least three nonsingleton pairs. With a loose pair there are at least two free leaf moves. Otherwise at most one pair is unmarked, so another marked pair exists and has a free orbit to the loose pair. The number of remaining moves including any promised spoke is even in the case needing the exchange. Thus at least two moves remain without a loose pair, and at least four with one. As in the cited proof Bob can change the very last moves to exclude the all-zero outcome. The change itself wins whenever made, even without any restriction on the remaining red moves.

## 5. Check

Run `python3 -B tenmoves.py`. The [test](tenmoves.py) follows the rules of Section 2, branching over every permitted red move and the choices left open to Blue. It checks 16,032 terminal histories including 1,232 prefixes that reach a first red spoke early and 576 that reach three red links first. The proof uses no enumeration.

The theorem only restricts play before the last spoke. It is still a conditional result for general orders. Allowing all four links to be used in red while the spoke is free removes the reason why the third red link forces a red spoke next.
