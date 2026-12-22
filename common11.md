# A single marked edge on eleven vertices would suffice

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

**Proposition.** The following game is sufficient for Bob to win [Erdős 778(iii)](https://www.erdosproblems.com/778) on seventeen vertices. On eleven vertices preplay a red edge and give one of its endpoints a bonus of two. Thus the endpoints start at scores three and one, the other nine vertices at zero. Alice moves next on the 54 remaining edges. Bob needs a nonpositive final sum of the maximum and minimum signed scores.

Equivalently this is the marked eleven after an opening at the mark, **with Alice allowed a second consecutive move**. The ordinary [marked eleven](fifteen.md) gives the next move to Bob at this point. Its proof alone does not establish this hypothesis. This is a sufficient condition for one particular strategy.

## Simultaneous withdrawals

The [earlier reduction](after15.md) leaves two positions after the prefix `01/02 13/14 03/23 15/45`, with red followed by blue in each round. The table gives a legal blue reply to the sixth red edge in each position. The last row is an alternative in the second position. Labels from 6 onwards are fresh before the fifth round.

| Last two rounds | Withdrawn vertex pairs | Mixed split of moves | Remaining red edge | Mark |
| --- | --- | --- | --- | --- |
| 16/12 06/67 | 02, 45, 67 | 17, 26 | 13 | 1 |
| 46/12 68/05 | 04, 15, 23 | 04, 06 | 68 | 6 |
| 46/12 68/67 | 02, 45, 67 | 56, 78 | 13 | 8 |

Use one coordinate for each withdrawn pair, counting the **sum** of its scores, and one coordinate per surviving vertex. The type of a move is the unordered pair of its endpoint coordinates, allowing repeats. Set aside the two indicated free edges as one mixed split. Among all other free edges meeting withdrawn vertices every type occurs an even number of times. Split edges of each type in pairs. A split means Bob takes the mate of whichever edge Alice chooses. Every equal-type split contributes zero to every coordinate. As usual the splits and the game on the survivors can be [interleaved](adaptive.md#1-a-stronger-game).

* In the first row the three withdrawn sums before splitting are minus one, minus two and zero. The only nonzero surviving scores are two at 1 and one at 3. The mixed split contributes zero at the last pair 67. It adds at most one to each of the sum on 02 and the score at 1.
* In the second row the three sums are minus one, zero and minus two. The nonzero surviving scores are two at 6 and one at 8. The mixed split uses the internal edge of 04 and one crossing edge. It adds at most one to each of the sum on 04 and the score at 6.
* In the alternative last row the sums are minus two, minus one and zero. The nonzero surviving scores are one at each of 1, 3 and 8. The mixed split adds at most one to each of the sum on 45 and the score at 8, preserving the sum on 67.

Thus in all cases each pair has nonpositive final sum. The survivors have the specified red edge, Alice next and scores bounded above by the red edge scores with a bonus of two at the indicated mark. These bounds work in either orientation, even if the mixed split is the very last part of the strategy to be played. By monotonicity and the comparison on each part, the first two rows prove the proposition. The third reduces the second case instead to a bonus disjoint from the red edge.

Run `python3 -B common11.py` for the [checks](common11.py). These verify both exchanges of 0 with 3 and all assignments to the fresh labels used in each main row, plus all ordered assignments to the three fresh labels in the alternative. They check the pending edge types directly. The script does not check the remaining eleven-vertex game.
