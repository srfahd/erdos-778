# Bob wins when Alice completes the marked star

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In the [marked game on eleven vertices](limits15.md), Alice opens in red and Bob answers in blue. Each claims one free edge per move. The score is red degree minus blue degree with a bonus of two at the center. To win, Bob needs the maximum score plus the minimum to be nonpositive. Suppose both players have taken five edges at the center and no other edge. **Bob wins from here against every continuation.** This is a branch of the [reduction from order fifteen](joint.md#2-transfer-to-fourteen-vertices).

## The exact deadline in the split star

Take the ten-vertex game remaining after five split rounds at the marked vertex. The center is fixed at score two. Label the ten other vertices so the first five start at plus one and the other five at minus one. Alice moves first on all 45 free edges.

**Theorem.** Five is the least number of full rounds of this game by which Bob can guarantee a commitment of one of these two forms. He may choose the form, the vertices and the positive even threshold $t$ after seeing the history. The guarantees concern the final scores on the ten vertices.

* Choose a vertex whose score will be at most $-t$, keeping all other scores at most $t$.
* Choose a pair whose scores will sum to at most $2-2t$, keeping all other scores at most $t$.

Either form gives Bob the comparison including the center. Indeed with offset $c_i=\pm1$ the final score on a leaf is $9+c_i-2B_i$, where $B_i$ counts its blue edges in the remaining game. This score is even. A pair with sum at most $2-2t$ has a member at most $-t$, since otherwise both are at least $2-t$. The sum also covers either member if it is the maximum. All scores outside the pair, including the center, are at most $t$. The deadline concerns these forms of proof only. No restriction is imposed on the strategy once the form and parameters have been chosen.

Both finite checks store remaining blue demands for the ceiling four, initially three at the positive vertices and two at the others. If $b_i$ is such a demand and $f_i$ the current free degree then $D_i=4-f_i+2b_i$. On selecting threshold two increment every demand by one. For a single witness add $t$ to its demand. For a pair combine the two demands and add $2t-1$. The upper check tries only some commitments and blue moves but covers every red move. As in the previous joint proof it can give a free internal edge of the pair to Alice.

The [upper check](split_win.cpp) runs the search from scratch. In an open state it accepts if a sufficient target can be met, or if for each red edge there is a blue reply leading to acceptance in time. After commitment the [demand reduction](deficiency.md) and [contraction rules](joint.md#3-operations-used-in-the-certificate) apply. In the fixed phase all red graph moves and all remaining singles are tested whenever the deficiency lemma does not finish the position. The filters for choosing a target or trying a blue move need not be exhaustive in this direction.

The [second check](audit_split.cpp) uses the upper search to suggest replies. It recomputes the reachable strategy using actual scores, matching by augmenting paths and explicit replies even at deficiency one. Compile with assertions enabled and support for 128-bit integers. In our run it checked 1,572 opening replies and 5,254,809 fixed-phase replies. Among the 552 stopping states it used 40 pairs with threshold two, 113 single targets with threshold four and 399 pairs with threshold four. These are counts of states after reuse, not probabilities.

### Why the lower check does not omit any blue possibility

The [lower check](test_four.cpp) uses the [deficiency reduction](deficiency.md) in both directions. Two identical moves in any fixed demand game can be deleted if Bob is credited with one of them. Sufficiency follows by pairing. For necessity simulate the larger game against Alice playing the other moves. Whenever Bob uses one of the two additional moves, Alice immediately takes the other and Bob is again to play. If the smaller board fills with both moves still available, split them one each. Thus the credit accounts for exactly the simulated blue gain. This also applies to the parallel edges after contraction and to identical singles. A vertex whose demand is met may be forgotten. Moves left with no tracked incidence are passes, which add no power by the spare-move simulation.

With negative slack Alice can attack that vertex alone. If two zero-slack vertices are joined by a free edge, she takes the edge and Bob cannot restore both slacks. Thus every negative-slack vertex just after a red move must be covered by the blue reply. These are the only extra exclusions in the fixed phase. Both graphical moves and remaining singles are tested.

At the end of at most four rounds the lowest possible score is minus five. Two scores sum to at least minus seven, since only one blue move can touch both, and their starting sum is at least minus two. Neither a score nor a pair sum can be forced below its current value against Alice always taking an edge of maximum incidence in the specified set. Thus the only thresholds to consider are two and four. The center cannot be a witness or a member of an attainable pair by this deadline except perhaps as the higher member at threshold two. In that case the other member must be at most minus four and all remaining scores at most two, implying the single-witness commitment at threshold two.

The lower check retains the pair's unclaimed internal edge as a special move with two incidences, called a loop. After cancellation of parallel moves the ordinary moves form a simple graph with no singles. Giving Bob the loop for free and deleting it is a necessary test for success. Indeed he can simulate his original strategy and replace a proposed loop move by a pass. Conversely, success even after deletion with no credit is enough to pass this test. Otherwise require a winning blue reply when Alice takes the loop immediately. With a positive remaining lookahead, also inspect every ordinary red first move, allowing Bob the loop or any ordinary reply. If neither player takes the loop recurse with the lookahead reduced by one. At zero lookahead grant success after the immediate loop test. We start with lookahead two, so this procedure can only overestimate Bob's opportunities.

At open nodes every ordinary move is tested for both players. The first pass through blue replies checks immediate commitments and may reuse an already proved continuation. The second checks further continuations unless at the deadline. The free graph determines the remaining depth. The ordered demand vectors and full upper triangle fit in two words and equality of both is required for reuse. The lower program rejects all policies committing by round four even under its relaxation. Together with the upper program this proves optimality.

Compile both programs with GCC or Clang in C++17 mode.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 split_win.cpp -o "$work/win"
c++ -O3 -std=c++17 test_four.cpp -o "$work/four"
"$work/win" 5
"$work/four"
c++ -O3 -std=c++17 audit_split.cpp -o "$work/audit"
"$work/audit"
```
