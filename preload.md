# Two free red moves on nine vertices

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the signed maximum-degree comparison of [Erdős 778(iii)](https://www.erdosproblems.com/778). Each red edge adds one to the scores of its endpoints and each blue edge subtracts one. Bob wins if the maximum plus the minimum is nonpositive.

**Theorem.** On nine vertices Bob wins if Alice is allowed two arbitrary red edges before starting play as usual, with Alice again to move. He also wins with one preplayed red edge and a bonus of two for Alice at a fixed vertex off that edge.

Thus even if Alice claims her first three edges consecutively, Bob can recover on the nine. The second assertion concerns a fixed disjoint bonus. A bonus at an endpoint is outside this assertion.

## Five roots

Every unspecified score starts at zero. Alice moves next on all edges of the complete graph except those listed. These are computations using the [order-fifteen proof format](fifteen.md#4-checking-the-finite-proof).

| Root | Missing edges | Scores starting at vertex 0 | Bytes | Open replies |
| --- | --- | --- | ---: | ---: |
| W | 01, 02 | 2, 1, 1 | 19,146,868 | 14,043,014 |
| M | 01, 23 | 1, 1, 1, 1 | 20,296,561 | 14,834,062 |
| L | all six edges on 0, 1, 2, 3 | 1, 1, 1, 1 | 962,641 | 664,668 |
| J | 01, 12, 23 | 1, 0, 2, 1 | 23,548,707 | 17,424,979 |
| D | 01 | 1, 1, 2 | 34,251,805 | 25,730,941 |

W and M exhaust the possibilities for two preplayed red edges. D is the second assertion. L and J are used below. In each root the final scores are even. The [generator](make_preload.cpp) builds an adaptive strategy and audits its choices. The [reader](replay_preload.cpp) checks those choices against every legal continuation using the standalone order-fifteen verifier. All five proofs allow commitments to a single vertex or a pair with threshold two or four. Counts can depend on the ordering of the search.

The two-edge theorem reproves the marked game on nine, denoted P9. If the first edge hits the mark, reply at the mark. The remaining graph is W, and the blue leaf has score minus one in place of one. If it misses, answer from the mark to a fresh vertex. The graph is M, again with a lower score at the fresh vertex. Decreasing scores preserves the comparison.

## A further withdrawal on eleven

Apply the two-round opening with the [modified triangle reply](win16.md#3-changing-the-reply-to-bc) to the marked game P13, using eleven survivors in place of ten. On the eleven let Q, S, P, R, F and H have the same edges and scores as in the even-order proof, adding one untouched vertex of score zero. Here the outcomes below only concern the indicated subgames.

**Bob wins Q, S, P, R, H12 and H23** on eleven. Additionally he wins H01 and F whenever the next red edge avoids 0, and H02 unless the next red edge is 01. This leaves 9, 7 and 1 of the respective red choices outside the proof. This covers 461 of 478 possible next red moves across these nine labeled roots, counting the moves at each root once. A failed search for a particular reduction gives no conclusion about the unrestricted winner. The four C subgames with three red edges are also outside this result. On eleven vertices their earlier withdrawn sum of minus four only guarantees a score at most minus two, since the final scores are even. The proof on ten vertices relied on odd parity.

For each next red choice the [enumerator](preload.py) exhibits a legal reply and two vertices to withdraw, except for the two special continuations below. Every withdrawn pair has identical free neighborhoods outside the pair. Its current sum is nonpositive even after charging two if its internal edge remains free. Split the two crossing edges to each common neighbor. This leaves all surviving scores unchanged and protects the removed sum. Pass on the free internal edge if necessary, with [spare moves](adaptive.md#1-a-stronger-game) as before.

The survivor test checks the graph and scores up to relabeling and coordinatewise decrease. It recognizes W, M, D, L, J, P9 and T9. Here T9 is a missing triangle with scores two on two of its vertices and zero elsewhere, proved in the [AB branches for order fifteen](fifteen.md#2-responding-to-an-interruption). All roots leave Alice to move.

The exceptional continuation in R illustrates the need to wait before choosing a pair. After 23/03 the missing edges are 01, 02, 03, 13, 23. Only vertices 0 and 3 have score one and the other scores are zero. Against red 12 Bob takes 45 and withdraws 4, 5, leaving L. Against any other edge he takes 12 and a withdrawal to W or M is possible. The enumerator checks all 50 choices.

## Two pending edges

The other special continuation occurs in H02 when Alice takes 0x with x distinct from 1. Bob takes 01. The scores are now three on 0, minus three on 1, one each on 2 and x, and zero elsewhere. The only occupied edges are 01, 02, 0x. Split each pair of edges from a common free neighbor to 0 and 1. Write p and q for 2 and x in either order. The unassigned moves consist of a fresh nine and the pending edges 1p and 1q. Both pending edges cannot be conceded to Alice, since the current sum on 0 and 1 is zero.

* If the next red edge outside the splits is 1p, take 1q. The residual game is P9 marked at p.
* If the next red edge in the nine avoids q, take 1p and charge 1q as red. The residual game is D with bonus at q, disjoint from the preplayed red edge.
* Otherwise the next red edge is pq. Take 1p. If Alice takes 1q next, reply qz for a third vertex z. The residual game is bounded by W centered at q. If she takes a second edge in the nine instead, take 1q. Both original leaf bonuses are canceled and either W or M remains.

In every case the pending edges together contribute at most zero to the sum on 0 and 1. The proof works for arbitrary order whenever P, W, M and D hold at the corresponding survivor size. In fact P follows from W and M. The point of waiting is that Bob can direct the bonus away from a red edge before conceding the unclaimed move.

## Two residual star positions

The 17 remaining first moves in H01, F and H02 lead to only two games. Bob moves next. The center 0 has score four. For some k there are k leaves of score one and k of score minus one. The occupied edges are precisely the spokes to these leaves. All other scores are zero. Here k is one for H01 and H02, and two for F. If Bob simply takes a fresh spoke and Alice does likewise, the same description holds with k increased by one. This reduces the remaining mixed interruptions to a new star analysis. It gives no strategy for the C games.

## Reproduction

Run `sh check_preload.sh` for the reductions and five new proofs, and `sh check15.sh` for T9. The first command builds temporary certificates with a C++17 compiler and assertions enabled. Use Python 3 and a compiler with unsigned 128-bit integer support. The searches can take several minutes. To run the faster check using [stored proofs](certificates/preload), use `sh check_preload.sh stored`.
