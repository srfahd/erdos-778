# A further reduction after the fourth red move at 15

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Continue the [opening with 14](close17.md) on seventeen vertices in [Erdős 778(iii)](https://www.erdosproblems.com/778). The fourth red choice 15 follows 01/02 13/14 03/23. Bob responds 45.

**Proposition.** Two sufficient games remain. Starting at the end of 01/02 13/14 03/23 15/45, append one of the following sequences with Bob to play next.

* Red 16, blue 12, red 06.
* Red 46, blue 12, red 67.

The free graph is the complete graph minus the eleven displayed moves. Scores are the red degrees minus blue degrees, with no adjustments. These are sufficient conditions for one policy. The proof does not determine the winner of either position.

## Additional withdrawal rules

Use the [previous conventions](close17.md#withdrawal-rules), with the following options when withdrawing a pair of vertices. Group the two free edges to each common free neighbor as usual. Call each remaining edge to a survivor a single.

* Hold back either zero or two singles for a pending pair, splitting them or using the pending game N13. Each pending edge meets exactly one vertex of the pair being withdrawn. If the two other endpoints are both withdrawn in a later pair, split the pending edges. If exactly one is being withdrawn, split the pending edges and charge one to each of their two other endpoints as an upper bound.
* Charge one at the surviving endpoint of each single that was not held back. If the internal edge is free and there is at least one such single, split one of these singles with the internal edge. This contributes at most one to the withdrawn sum, since the two moves have respective weights one and two there. Concede any remaining singles to Alice. If the internal edge is free with no single available for this split, concede it.

Thus with $s$ singles outside the pending pair the total cost for the withdrawn sum is at most $s$, plus two only if the internal edge is free and $s=0$. Each subsequent score used is an upper bound, which suffices by monotonicity. As before all the splits use disjoint moves, Bob plays in whichever part Alice opens, and passes are implemented by [spare moves](adaptive.md#1-a-stronger-game).

## The strategy

The [tables and checker](after15.py) use labels up to symmetry. The vertices 0 and 3 may be interchanged, and the untouched vertices may be permuted. After 15/45 the initial table answers all 128 possible fifth red moves. A row gives the red move, the blue reply and the successive pairs to withdraw. The script tests the allowed pending choices for each withdrawal, accepting a row only when all withdrawn sums are nonpositive and the final task is recognized. The remaining games are the ordinary thirteen, Q13, N13, Q11 and P11 from [the earlier reductions](q13.md).

| Fifth red | Reply | Subsequent coverage |
| --- | --- | --- |
| 05, 04, 25, 24 | 12 | Withdraw 02, 45 |
| 06, 12, 56, 67 | 04 | Withdraw 23, 14 |
| 26 | 12 | All 126 next choices |
| 16 | 12 | All except 06 and 36 |
| 46 | 12 | All except 67 with 7 fresh |

The first two rows account for 95 of the 128 edges, giving Q13 in 94 cases and the ordinary thirteen in one. Each other row represents eleven moves. The three later tables in the script cover respectively 126, 124 and 116 of the next 126 red moves. In the 16 row, 06 and 36 are equivalent by the exchange of 0 with 3. In the 46 row the ten fresh endpoints are equivalent.

For example, after fifth and sixth rounds 26/12 67/56 withdraw 47, 56 and 12 in that order. The sums before withdrawals are minus one, zero and minus one. For the first pair split 47 and 17, charging one at vertex 1, and split 57 and 46. The second split has no effect on the sum on 56. For 56 split 16 and 25. This gives zero net contribution to 12, which can now be withdrawn with sum at most zero. Only red 03 remains on the eleven, with scores one at 0 and 3 and zero elsewhere. The internal split at 47 used the extra option above.

Run `python3 -B after15.py` from the repository root or `python3 -B -c 'from after15 import cases; cases(True)'` to show the withdrawal choices for the displayed representatives.
