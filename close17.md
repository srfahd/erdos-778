# Changing Bob's answer to the second red move on seventeen vertices

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778), follow the [opening 01/02](q13.md#4-two-openings-on-seventeen) on seventeen vertices. We write red moves before blue replies. The only remaining type of second red move in that opening is 13. Here Bob answers 14.

**Proposition.** This strategy gives a win against all third red moves except possibly 03. After 03 Bob answers 23. Of the 130 possible fourth red moves after this sequence, the proof covers all but twelve, all equivalent to 15. Thus **one sufficient game** for the order-seventeen win is the following, with Bob to move.

```text
Red   01 13 03 15
Blue  02 14 23
```

This is a sufficient condition for one opening strategy. A loss at this position would not decide the original game.

## Withdrawal rules

Use the [signed scores and interleaving](q13.md). The tables list vertex pairs to withdraw in order. With each pair split its two edges to every common free neighbor. Concede any free internal edge by treating it as red. If exactly one remaining neighbor has just one free edge to the pair, concede that edge. If two neighbors each have just one free edge to the pair, keep these two moves as a pending pair. In every case the removed pair's score sum including its concessions is nonpositive. Both moves in a pending pair contribute one incidence each to the withdrawn sum. They can be split, or one taken by Bob and the other conceded.

If both pending moves reach vertices forming the next withdrawn pair, split them. This contributes zero to both withdrawn sums. Otherwise neither of their other endpoints is withdrawn in the table. These two endpoints have scores one and minus one on an untouched thirteen, with all other survivors at zero. Denote this game by N13. It is precisely the pending game in [the proof of M15](q13.md#3-m15). In particular Bob may choose which pending move to take if Alice joins the two special endpoints before opening either pending move. All other tasks below are also proved in [that note](q13.md) or its references. Every task has Alice to move.

## 1. After 01/02 13/14

Fresh vertices can be permuted. Except for the first two rows, apply the withdrawal rules directly.

| Red | Blue | Withdraw | Remaining game |
| --- | --- | --- | --- |
| 03 | 23 | wait | Section 3 |
| 15 | 35 | 35 | Section 2 |
| 35, 56 | 03 | 01, 24 | Q13 |
| 12 | 34 | 02, 14 | ordinary thirteen |
| 23 | 03 | 03 | M15 |
| 34 | 04 | 14 | M15 |
| 05 | 03 | 03, 14 | N13 |
| 04 | 24 | 04, 25 | Q13 |
| 25 | 12 | 01, 25 | N13 |
| 45 | 04 | 01, 45 | N13 |
| 24 | 03 | 01, 24 | ordinary thirteen |

For instance after 35/03 the two exceptional moves at the pair 01 are 12 and 04. Split them since they both lead to the next pair 24. Its sum of minus two pays for its unplayed internal edge. The red edge 35 remains on the thirteen.

## 2. After 15/35 in Section 1

Withdraw 35. Both vertices have played at 1 and their sum is zero. On the fifteen vertices remaining the missing edges are 01, 02 and 14. The scores are two at 1, minus one at 2 and 4, and zero elsewhere. The table covers all 102 possible next red moves on this board.

| Red | Blue | Withdraw | Remaining game |
| --- | --- | --- | --- |
| 16 | 12 | 12 | N13 |
| 12 | 16 | 02, 46 | P11 |
| 06, 26 | 12 | 02, 14 | P11 |
| 67 | 12 | 02, 14 | Q11 |
| 04, 24 | 12 | 02 | Q13 |
| 46 | 12 | 12 | Q13 |

## 3. After 03/23 in Section 1

The missing edges and scores are now preserved by swapping 0 and 3. The four edges 01, 13, 03 and 14 are occupied, as are 02 and 23. The scores are one at 0, 1 and 3, minus two at 2 and minus one at 4. Fresh vertices can be permuted.

| Red | Blue | Withdraw | Remaining game |
| --- | --- | --- | --- |
| 05, 56 | 04 | 23, 14 | Q13 |
| 15 | open |  |  |
| 04 | 34 | 02, 14 | ordinary thirteen |
| 12, 24 | 04 | 23, 14 | ordinary thirteen |
| 45 | 24 | 12, 45 | Q13 |
| 25 | 15 | 02, 15 | N13 |

In the last row, the first two exceptional moves are 12 and 05. Split them as both connect the two withdrawn pairs. The next two are 35 and 45, reaching vertices 3 and 4 of scores one and minus one. This is N13.

Run `python3 -B close17.py` for the [enumeration](close17.py). The first table has 79 transitions to Q13, 36 to N13, two each to the ordinary thirteen and M15, twelve to Section 2 and one to Section 3. The last table gives 102 transitions to Q13, twelve to N13 and four to the ordinary thirteen. The twelve remaining choices are indexed by the fresh endpoint of 15.
