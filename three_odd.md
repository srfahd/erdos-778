# Three interruptions in odd order

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Theorem for [Erdős 778(iii)](https://www.erdosproblems.com/778).** For every odd n at least seven, Bob can select an endpoint x of the first red edge and win against all play in which at most three red edges avoid x while a spoke at x is available. Play after the star fills is unrestricted.

Use the signed scores and the [comparison up to one edge](two_even.md#a-comparison-up-to-one-edge). Bob answers the first red spoke with another spoke. At each subsequent Alice turn until the last spoke, let d be the number of red interruptions minus the number of blue edges played between leaves. The center has score -d. The strategy permits d equal to minus one, zero or one. Thus Bob can play a blue leaf edge in advance of the next red interruption, or delay an answer to a red interruption until a later turn.

## Comparing two games

Write F for maximum plus minimum on the specified vertices. We use a comparison between two games A and B on the same leaves with the same free graph. All final scores are even. Let c be the starting vector in A. In B use either the same vector or c with two added at a single leaf u. Write H for the occupied graph. We require a permutation f satisfying one of these tests.

1. With no added mark, f preserves H and reverses c.
2. With the mark, f preserves H and the entries
   $c_i+c_{f(i)}+2\mathbf1_{f(i)=u}$
   are zero apart from a single two.
3. With the mark, the graph f(H) replaces one edge ab of H by ae, keeping all other edges unchanged. The displayed entry at i is one for f(i) in the set {b,e} and zero elsewhere.

Each certificate provides a bijection of free moves from A to B. In the first two use f directly. In the third case redirect the edge mapped to ab so its image is ae. Couple any full plays by reversing colors along the bijection. The sum of the final score vectors after relabeling then vanishes or is two at one coordinate and zero elsewhere, since the correction in case 3 transfers one unit between b and e. In particular
$F(A)+F(B)\le2$
by the comparison inequality. **This bound still holds if the extra two points in B are discarded.** The same coupled edge sets give the bound by monotonicity.

We need two consequences.

* If the mark can be freely chosen, or no mark is used, Bob moving first in the unmarked game can force F at most zero. Otherwise Alice moving second could force F at least two. She could also force it moving first by [strategy stealing](starinterrupt.md#signed-symmetry-and-terminal-exchanges), since each extra red move can only help her. Run the red-first strategy in A against the red-second strategy in B with the mark discarded. Each strategy supplies the opposing moves on the other board. This contradicts the bound.
* Suppose B has the specified mark at u. If Alice can win A moving first, Bob can force F at most zero moving first in B. Follow her winning strategy on A using the color-reversing bijection. Every real red move in B supplies its blue counterpart in A. Since the final value in A is at least two, the comparison proves the assertion.

## Ending the spokes

The finite verification uses two endings. In each, before applying the comparison Bob may withdraw pairs whose internal edges have been taken, whose scores sum to zero and whose occupied neighborhoods outside the pair agree. Split the two crossing edges to each common free neighbor. Earlier withdrawals leave all surviving scores unchanged. In the second ending the leaf u of the last spoke must survive.

* **Alice takes the last spoke.** Require d equal to minus one just before her move. The center ends at two and the sum of leaf scores is zero. Bob moves first on the remaining leaf game. Use the first consequence, permitting an auxiliary mark anywhere among the survivors.
* **Bob has the choice of the last spoke.** He is to move with d equal to zero and only xu remaining among the spokes. Use the scores after a hypothetical blue xu in A. These sum to zero on the leaves. In B treat xu as red instead, adding two at u. Use the second consequence with precisely this mark. If Bob can win A moving second, take xu and use that strategy. The center ends at zero. Otherwise Bob starts B now and concedes xu to red. The center is bounded by two. This strategy in B is valid even if Alice continues playing between leaves before she takes xu.

In either first-player application Bob can also exclude a zero final vector on the surviving game by the [last exchange](starinterrupt.md#signed-symmetry-and-terminal-exchanges). There are at least five surviving leaves and at most seven occupied leaf edges, hence at least three remaining moves. The final scores are even, so F at most zero and a nonzero vector ensure a score at most minus two. This covers the center. In the second-player application F at most zero already covers a center of zero. Use the [spare move simulation](adaptive.md#1-a-stronger-game) for split pairs, concessions and ends of independent games. Every required upper bound is preserved on decreasing scores.

## Checking all orders

The [verifier](three_odd.cpp) uses the [same compression as in even order](three_even.md#a-finite-check-valid-without-an-upper-bound-on-order) with two changes. A leaf is active if it meets an occupied edge between leaves. Outside the active set keep at most two pairs of opposite signs, retaining any excess signs. Keep every fresh leaf through three, then keep four or five according to parity. Thus neither ending can hide a fresh pair. Any still omitted opposite pairs are just transposed in the terminal comparison. The lower bound on the actual number of leaves is six. As in the even proof, only types with neither count hiding additional pairs can be discarded for having fewer leaves than this.

After each full round the program checks all possible clipped outcomes of the same blue reply, allowing any number of previously hidden pairs in either category that was saturated. A recurrence to the exact parent type follows by induction on the number of real unplayed moves. The initial possibilities for the retained number of opposite pairs and fresh leaves are (1,4), (2,2), (2,4). The first star response always starts in one of these types. The state key records the occupied graph, active scores and spoke statuses, the outside score counts, d and the remaining number of red interruptions allowed. The separate table for withdrawals records the prescribed mark by its index within the active order or its score among the isolated leaves.

At a red turn at most seven edges have been played between leaves. If r leaves are active, then r is at most fourteen and the difference between the outside counts of the two signs is at most r+1. Indeed the center has score of absolute value at most one, and at most r spokes to active leaves have been taken. Thus at most 2r+10 leaves are represented, including at most four balanced leaves and five fresh leaves. This explains the array bound of 38.

Compile [three_odd.cpp](three_odd.cpp) with C++17 and assertions enabled.
```sh
c++ -std=c++17 -O3 -Wall -Wextra three_odd.cpp -o /tmp/three_odd
/tmp/three_odd
```

The computation checked 10,409,808 calls, 20,306,162 symmetry tests and 3,380,403 stored positions. Degree histograms only prune candidate permutations. Acceptance checks the full score conditions and all adjacencies, with a separate comparison of the isolated score counts.
