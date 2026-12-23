# The two fresh leaves at the third stage

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the third star stage](lowstar.md) $R_3$ with center 0, positives 1 through 3, negatives 4 through 8 and fresh leaves 9 and A. Edge 12 is already red. This is case 378 when Alice takes 9A. Take 78 in blue.

**Theorem.** Bob wins this position without restrictions. Together with [the first reductions](lowstar.md) and the results for [313](final313.md), [314](final314.md), [317](leaf317.md), [334](tree334.md) and [337](path337.md), this gives a win for Bob in all of $R_3$.

The two endpoints of 12 are interchangeable, as are 4 through 6, the two endpoints of 78 and the two of 9A. The 44 choices for the next red move therefore have these representatives.

| Red | Multiplicity | Blue |
| --- | ---: | --- |
| 09 | 2 | 0A |
| 13 | 2 | 45 |
| 14 | 6 | 58 |
| 17 | 4 | 58 |
| 19 | 4 | 58 |
| 34 | 3 | 58 |
| 37 | 2 | 58 |
| 39 | 2 | 58 |
| 45 | 3 | 67 |
| 47 | 6 | 58 |
| 49 | 6 | 58 |
| 79 | 4 | 58 |

After 09/0A the center is fixed at two. On the ten leaves, before 9A/78 the signs would be positive at 1, 2, 3 and 9 and negative elsewhere, with 12 also red. Now 9A joins a positive to a negative, and 78 joins two untouched negatives. This is a verified first-level position of [K401](pendingstar.md#a-property-of-the-ten-leaf-proof), so Bob wins.

After the other eleven responses, consider the next red move. Use one extra round only if the previous red was 17, 37, 47 or 79 and this new move meets 8. In that case take 68 if available. If the move was 68, take 48 instead, except after 47/58 where we use the separate policy below. On the following red move, answer and commit to threshold four. Without the extra round, answer and commit to four immediately on the new red move. These commitments use all eleven vertices, with no restriction on the timing of the last spokes.

## The remaining sequence

Play
```text
9A/78 47/58 68/89
```
At this position use the first stage of the [reader](cross378.cpp). Each entry of six characters gives the red move, the blue reply and the pair to withdraw. The three other moves are handled as follows.

* Take 28 on red 18 and use the second stage. The exchange of 1 and 2 preserves the position before this round, so use the same policy with exchanged labels on red 28.
* Take 18 on red 8A and use the third stage.

These two stages give a blue reply and a pair to withdraw on every further red move. As in [the earlier withdrawals](pair314.md), split double links, leave lone links as single moves and grant the internal edge of the pair to Alice if still free. The reader checks that the current sum on the pair, plus the number of lone links and twice the possible internal edge, is nonpositive. Thus nonpositive maximum plus minimum on the nine survivors suffices.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 cross378.cpp -o "$work/check"
"$work/check"
```

The [reader](cross378.cpp) tries every red move in each of the eleven positions. There are 434 immediate commitments, one move leading to the separate policy and 27 extra rounds giving 1,080 further commitments. Each commitment tries all blue replies until one meets [the fixed-margin test](freshrow.md#verification) for threshold four. The run used 866,616 fixed replies.

The three stages then give 37, 38 and 38 withdrawals. The [nine-vertex recursion](freshrow.md#verification) required 891,547 open entries and 7,877,637 calls. The final cumulative number of fixed replies was 1,057,274.
