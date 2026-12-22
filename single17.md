# One sufficient position for order seventeen

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778) let Alice color edges red and Bob color them blue. Use red degree minus blue degree for every score. Bob wins ties, so on the full board his condition is that the maximum score plus the minimum is nonpositive.

**Reduction.** A winning strategy for Bob in the following single position would prove a win for Bob on order seventeen. Its winner is still open here.

* Four vertices form a fully played clique. Three have score one and the fourth has score minus three.
* In the other thirteen vertices a single edge has been played in red, so its endpoints have score one. All other scores there are zero. All 52 edges between the groups are free.
* Bob plays next. After this turn the players alternate on any free edge until none remain. The comparison is on all seventeen vertices together.

This is an alternative to the [five sufficient games on eleven vertices](seventeen.md). This reduction needs fewer types of positions but leaves 129 free edges in its single case. A red win in this case would refute a particular strategy.

## Opening

Name the first red edge 01 and take 02 in blue. By [the two auxiliary wins](q13.md#4-two-openings-on-seventeen) Bob wins after 120 of the 134 red choices. The remaining choices join 1 to a fresh vertex. By symmetry name the red edge 13. Respond 12. Do not set aside any vertices yet.

The following table covers all next red choices after `01/02 13/12`. Fresh vertices can be permuted. Withdrawals are taken in order, splitting both free edges to each common neighbor. At every step the withdrawn sum is nonpositive after charging each specified concession to red. The [spare move rule](adaptive.md#1-a-stronger-game) permits passing on these edges. A concession shown for a pair is applied before withdrawing that pair.

| Red | Count | Blue | Withdraw | Concede | Result |
| --- | ---: | --- | --- | --- | --- |
| 14 | 13 | 34 | 34, 12 | none | ordinary thirteen |
| 34 | 13 | 03 | 01, 25 | 25 at second pair | Q13, red 34 |
| 04 | 13 | 35 | 12, 35 | 23 at first pair | Q13, red 04 |
| 45 | 78 | 03 | 01, 23 | 23 at second pair | Q13, red 45 |
| 23 | 1 | 03 | 01 | none | M15, mark 3, blue 23 |
| 24 | 13 | 03 | 01 | none | M15, mark 4, blue 24 |
| 03 | 1 | 23 | none | none | Continue below |

In the two M15 rows, a real red edge with endpoint scores minus one and one gives the same position on the survivors as a blue edge and a bonus of two at its second endpoint. The [Q13 and M15 proof](q13.md) allows Alice the next move in every covered row.

## The fourth red choice

After `01/02 13/12 03/23` there is a red triangle on 0,1,3 and a blue star from 2 to its three vertices. All six edges of this four-vertex clique have been taken. The three triangle vertices are interchangeable. For any fourth red edge joining the clique to a fresh vertex 4, choose a further fresh vertex 5 and take 45.

* For red 04, concede 24. Withdraw 02, then 45. The two sums are zero. The surviving board is Q13 with red 13.
* For red 24, concede 04. The same withdrawals have the same sums and leave the same board.

Indeed in either case the pair 02 initially has scores one and minus three before the fourth round. The two red incidences bring the sum to zero. Vertex 4 ends the withdrawal at score one and vertex 5 at minus one. The two sums and every surviving score are preserved by the splits.

This covers 52 of the 130 choices. The other 78 choices join two fresh vertices and are all equivalent. They give exactly the position in the reduction, with no pending restriction on Bob. This proves the implication.

## Reproduction

Run `python3 -B single17.py` for the [labeled transitions](single17.py), `python3 -B q13.py` for the earlier reductions, and `sh check15.sh` and `sh check_preload.sh stored` for the finite proofs. The transition checks use only Python 3. The scripts count moves at each position separately. These counts do not estimate the probability of winning.
