# A uniform reduction by eight vertices

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [the signed comparison, withdrawals and interleaving](win17.md#1-scores-and-interleaving) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The following reduction is conditional. In each auxiliary game on a clique Alice moves next in red, Bob replies in blue, and Bob needs maximum plus minimum at most zero.

**Theorem.** For $m\ge9$ put $n=m+8$. Bob wins on $K_n$ if he wins all the games in these two groups.

1. On $m$ vertices, W and M have two preplayed red edges, adjacent and disjoint respectively. D has one preplayed red edge and a mark of two at a vertex off that edge.
2. On $m+2$ vertices, P has an initial mark of two. Bob must have a P strategy that replies to a first red edge incident to the mark by another edge there. In Z exactly two edges are unavailable. They have a common endpoint of score zero and leaves of score one. All other scores are zero.

The mark is added to the signed score. In particular, **W, M and D on ten suffice for order eighteen**. The second group for this order follows from [the marked twelve](win16.md) and [the two-leaf game on twelve](even14.md#2-two-leaves-on-twelve). The [order-seventeen proof](win17.md) establishes the hypotheses at $m=9$.

## Auxiliary steps

On $m$, Q with one red edge follows by conceding a second. P and its continuation after one red and one blue spoke follow by playing a blue edge from the mark to a fresh vertex. The resulting scores are bounded by those in W or M. On $m+2$, Q follows by withdrawing two fresh vertices joined by Bob after Alice's next red move, leaving W or M.

On $m+4$, the ordinary game follows by [adding two vertices to P](adaptive.md#2-two-and-four-extra-vertices). For Q, use [the five rows for Q13](q13.md#2-q13), increasing each order by $m-9$. They use only P on $m+2$, its continuation after a spoke round, Z on $m+2$ and Q on $m$. Whenever two red edges meet, join the two leaves and withdraw them to reach P on $m+2$.

The [M15 proof](q13.md#3-m15) now gives the game with any one blue edge and a mark on $m+6$, and the pending game N on $m+4$. It uses only the ordinary game and Q on $m+4$ and P and Q on $m+2$. Here M15 refers to the marked game with a blue edge, distinct from M in the theorem. All fresh vertices requested in these arguments are available already at $m=9$.

## Lifting the strategy

Use [the strategy from the first move on seventeen](win17.md#3-strategy-from-the-first-move) with the two replacements there. Regard the $m-9$ new vertices as extra fresh vertices until a terminal game. At any red choice in a table, permute the fresh vertices to put both endpoints of the chosen edge in the original board. Follow the representative row, transporting the strategy back by the inverse permutation.

To justify this inductively, the original table must have at least **two** fresh vertices at each decision and the surviving scores and used edges must be preserved. In the first two rounds this is immediate. The readers [close17.py](close17.py), [after15.py](after15.py), [after16.py](after16.py) and [reply46.py](reply46.py) check the condition on every later table. At any withdrawal the two edges from a removed pair to each extra vertex are both free. Split them to preserve both the removed sum and that vertex's score. Thus none of the extra vertices creates an exception or needs to be removed. Earlier splits have already been accounted for by their contribution bounds and require no symmetry of the earlier history. All terminals therefore increase by $m-9$ in order and have precisely the same exceptional scores, pending moves and missing edges. The auxiliary steps and the hypotheses cover every such terminal.

For the last row 78/19, choose $t$ fresh and use the [two mixed splits](final17.md). Each added vertex contributes four further splits. This leads to W on $m$. If the number of moves in the larger W is odd, use the general pass rule upon the last red move there. Neither the score bounds nor the earlier withdrawals require any parity assumption.

## One more change on the ten

After `01/02 13/14 03/23 15/45 16/12 06/56 07/05` replace the reply to **89** with $1x$, for $x$ fresh, using labels 8 and 9 for two fresh vertices. Withdraw $02,1x,34,56$. Split 27 with 78 and 34 with 35. Split all remaining free exterior edges by equal type as after 78. Indeed only the location of the last red edge inside the core has changed, up to renaming fresh vertices, so the exterior types are the same. The previous positive point at 7 is now covered by the unavailable edge 78 and the mixed split gives at most one extra point at 8. This yields W with center 8. Thus the whole branch after 16/12 needs only W of the three hypotheses on ten, using the established P10 and Q10 as well. In the 46/16 branch the table still uses all three hypotheses.

On eighteen, the 145 fifth moves produce 109 immediate withdrawals and twelve each of types 26, 46 and 16. The 46/16 table checks 1,610 legal red moves at 15 nodes. Among 227 terminal lines, 20 use W, three M and 28 D. After 16/12 there are 143 sixth moves. Only 06 and 36 require a further table. At 06/56, 128 of 141 moves give immediate withdrawals. Answer the other thirteen with 05. After 35/05 and 36/05 all 139 next moves are covered. After 07/05, ten choices equivalent to 78 and 45 equivalent to 89 go to W. The other 84 choices are covered by known games.

Run `python3 -B pad18.py` for the [checks](pad18.py). An optional numerical argument replaces eighteen by any test order at least seventeen. The first tables check the representatives at seventeen and sufficient fresh labels. The 46/16 reader also replays the withdrawals directly on the requested order. Both final splits are checked by counting incidences, and the last lines give the counting formulas along the critical path. For the auxiliary wins use `sh check_even14.sh` and [its references](even14.md#5-reproduction). None of these commands assumes an empirical distribution of Alice's moves. The W, M and D hypotheses at order ten remain unproved here.
