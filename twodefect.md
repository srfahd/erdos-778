# Classification with two possible positions of the negative score

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [residual game and notation](twoactive.md) with any positive even number $g$ of free edges. Write $D$ for the set of vertices which can have score $-2$ in a light outcome. Consider all colorings with $g/2$ edges of each color, without imposing either strategy.

**Theorem.** Suppose Bob can force a strict win playing second but cannot force a heavy win playing first. If $|D|\le2$, then $D$ has size two and the free graph and scores are exactly [the two-center family](twoactive.md#the-family-and-its-application). Conversely, the family has both properties and $|D|=2$.

## Exchanges

By [the argument with a prescribed edge](twoactive.md#reducing-to-a-finite-list), every free edge occurs in each color in some light outcome. In particular $D$ is nonempty. Every active vertex, meaning a vertex of positive free degree, has $U_i\ge0$ and $W_i\ge1$. In a light outcome with negative vertex $a$ the red degrees equal $W_i$ except at $a$, where the red degree is $W_a-1$.

If the negative vertex is isolated, it has score $-2$ throughout and is the only member of $D$. Then Bob's strict second-player strategy cannot give any light outcome. Indeed exchange the colors of the last red and blue edges in such a play. This alternative play follows the same strategy since Alice can choose either of the last two edges and Bob must take the other. The edges are distinct, so the exchange produces maximum two and minimum minus two. This contradicts strictness. Thus the strategy would force a heavy win, also as first player by the same prescribed-edge argument, a contradiction.

For an active negative vertex $a$ there is a blue edge $au$, since $U_a+1\ge1$. There is a red edge $uv$ since $W_u\ge1$. Exchanging these colors gives another light outcome with negative vertex $v$. Thus $D$ has at least two elements. Take $`D=\{a,b\}`$. Every red edge at $u$ must then go to $b$, so $W_u=1$. In particular $ab$ cannot be blue in any light outcome, since the argument would require a loop. Hence $ab$ is absent.

For any neighbor $u$ of $a$, take a light outcome with $au$ blue. If the negative vertex is $b$, choose a blue $bz$ and exchange it with the required red $za$. This keeps $au$ blue since $z\ne u$. Thus the preceding conclusion holds for every neighbor of $a$, and symmetrically for every neighbor of $b$. They have the same neighbors, each with $W_u=1$.

In every light outcome exactly one of $au,bu$ is red. Both red would violate $W_u=1$, and both blue would violate the exchange rule applied at the negative center. Thus any other edge at $u$ would be blue in every light outcome, impossible. These vertices form a component $K_{2,r}$ for some $r\ge1$. Every noncenter in it has score zero initially. The two initial center scores sum to $-2$, since each light outcome splits the two links at every noncenter. All isolates have score zero.

## Separating the component

Let $C$ be the rest of the graph, including any isolates. It has an even number of free edges and initial score sum zero. Define
```math
 h=\max(s_a,s_b)+(r\bmod 2).
```
This is even and nonnegative. Pair the edges of the component separately at each center, leaving one at each if $r$ is odd. Pair the two leftovers together. In any coloring splitting these pairs the centers finish with sum minus two and both are at least $-h-2$. Every noncenter in the component scores at least minus two.

Bob as second player on $C$ alone can guarantee
```math
 \max z_C\le h\quad\text{or}\quad \max z_C+\min z_C\le-2.
```
The condition is vacuous for empty $C$. Simulate his strict second-player strategy on the entire game. When it plays in the component, give Alice the mate and continue the simulation until it plays in $C$. Every red move in $C$ gets a blue reply there, since the component consists of pairs and $C$ has even size. After $C$ fills, complete the component by having Alice open a pair, answer any blue opening with its mate and renew her own opening when Bob takes its mate. Thus the simulated game is strict with all the indicated pairs split. If the maximum in $C$ exceeds $h$, it is at least $h+2$. Only a minimum in $C$ can then give strictness. This proves the guarantee.

Now Bob as first player can keep this same guarantee in $C$ and also force the two centers to finish at $h,-h-2$. For odd $r$, start by taking the leftover at the initially lower center, breaking a tie arbitrarily. For even $r$, open any pair. Answer every new pair opened by Alice with its mate. If she takes the mate of Bob's outstanding opening, Bob opens a new pair while any remain. In particular the leftover pair, if present, is split in the prescribed direction. Whenever Alice plays in $C$, Bob answers there according to the guarantee. Before the component fills there is exactly one outstanding opening after each blue turn, with the remaining part of $C$ of even size.

If the component fills while there are still edges in $C$, it is Bob's turn there. He can continue the simulated second-player strategy with an extra blue edge as in [the prescribed red edge argument](criticaltime.md#a-prescribed-red-edge), exchanging the colors in that argument. The remaining even size ensures exact agreement at completion. This proves the simultaneous guarantee for every interleaving.

If $h\ge2$, the component's maximum is $h$ and its minimum is $-h-2$, since its noncenters finish between minus two and two. Thus the simultaneous guarantee is a heavy win, impossible. We have $h=0$. This gives center scores $(-1,-1)$ initially for odd $r$ and $(-2,0)$ in either order for even $r$.

If $C$ still has any edges, its second-player guarantee now means either all zeros or a strict win on $C$, by the zero sum. All zeros are impossible under this strategy. Exchanging the colors of the last two edges as before would give maximum two and minimum minus two, contradicting the guarantee. A strict win on $C$ gives a maximum at least two and a minimum at most minus four by the zero sum and even scores. Thus Bob's simultaneous strategy as first player gives a heavy win on the whole board, again impossible. This leaves only isolates in $C$.

Conversely, the two strategies for the family are given in [the finite classification](twoactive.md#the-family-and-its-application). In any light outcome the center scores sum to $-2$, since exactly $r$ edges are red in this component. Therefore all noncenters score zero. Both choices of negative center can be realized by splitting the two edges at each noncenter and giving $W_a-1$ or $W_a$ red edges to $a$.
