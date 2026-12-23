# The 24 branch after a fresh neighbor

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position and conventions on eleven](fresh17.md). Bob wins after
```text
13/9A 17/14 24/25
```
allowing prior splits of rows 0 and 1 on 9 and A.

The [reader](pair17.cpp) specifies each stage by the history after the displayed opening. Use the second string first. The first 36 stages use four-character entries, giving a red move and a blue reply followed by the ordinary withdrawal of 9 and A. They omit prior splits, and none of their blue answers use 9 or A. Omit a red move if already unavailable. The remaining stages use [six-character entries](late213.md), giving the withdrawal pair as well and recording all prior splits.

The third string lists all red moves outside these exits. For the first 36 stages split any listed rows 0, 1 or 2 and continue. Row 2 only occurs after 26/18. The remaining instructions apply to the other listed moves. A **strong withdrawal** uses [the threshold-four test](late213.md#stronger-withdrawal), always on removing 0 and 1 unless another pair is specified.

On 15 take 16. In the rest of the proof omit this first 15/16 from histories. To encode splits, use a ternary digit per row, with the digit for row 0 least significant, then row 1 and then row 2. Use zero for intact, one for red to 9, two for red to A. Read the corresponding two-character answer in the indicated string in the reader, indexing from zero.

## Choices at 0, 1 and 2

Take 08 on 07 and 07 on 08. This can happen before the following choices or later when listed.

* On 18 use the next section.
* On 26 take 18. On 27 take 18, then the only further listed move is 26. Take 28, giving the same position as 26/18 27/28.
* On 67, 68 or 78 take 18. If 07/08 already occurred move it after this round for comparison. Otherwise the only remaining move outside row splits is 07/08. Once this split has been played, 78/18 agrees with 67/18 up to exchanging 6 and 8. Both 6 and 8 have a blue link to 1 and a negative spoke, with only the red edge distinguishing them. Use the last section.

## Red 18

A prior 08/07 is equivalent to 07/08 upon exchanging 7 and 8 since both links to 1 are now red.

With any earlier split on row 0 or 1 take 46. Use the stage with 1846 and, on 56, take the indicated answer in the table for the actual status of 07/08 and the actual split code. Make a strong withdrawal. A listed split after 1846 is included in that code.

Without either earlier split take 19. Use the six-character stages beginning with 1819 or 07081819. On 09 take 0A, then on a listed 1A take 26 and use a strong withdrawal. On all other listed moves after 19 take 1A. Without 07/08, exchange 7 and 8 to represent 68 by 67, and exchange 9 and A after 1A to represent 6A by 69.

## After 26/18

In the table omit 2618. The letters T and U denote positions with Bob next after the stated red move. As above, apply the instructions only when an ordinary exit has not been specified.

| Further history | Replies |
| --- | --- |
| Empty | 07/08, 08/07, 23/27, 27/28 or 28/27 |
| 0708 | 27/28 to the last section, or 28/27 |
| 0807 | 23/27, 27/28 or 28/27 |
| 2327 | 07/08, 08/07 or 28 to U |
| 2728 | 08/07 |
| 2827 | 07/08, 08/07 or 23 to U |
| 23270708 or 23270807 | 28 to T |
| 27280807, 28270708 or 28270807 | 23 to T |

Commute the indicated rounds to use the stages as written. In both T and U the scores of 0, 1 and 2 are 2, 2 and 4, and 2 has used all its edges within 0 through 8. The edges among 3 through 8 are all free. Rows 0, 1 and 2 may have split.

In T, all three of 0, 1 and 2 have used every edge within 0 through 8. Among 3 through 8, vertex 3 and one of 7 and 8 have score one and the other four have score minus one. Relabel the two positives 3 and 4. This is precisely [the triangle case](triangle314.md#triangle-12-14-24) just after red 23, allowing all three earlier splits.

In U, 07 and 08 remain free. The scores of 3 through 8 are $1,-1,-1,-1,0,0$. Thus both histories give the same position. Represent it by 26182327 followed by red 28.

* At split codes 1 or 2 take the answer in `table` following `string t` and use a strong withdrawal. At 4, 8 and all codes from 9 on use that table with a strong withdrawal of 1 and 2.
* The remaining codes are 0, 3, 5, 6 and 7. Exchange 9 with A if necessary to use 0, 6 or 7. Take 29 and use the six-character stages beginning with 26182327. These record any splits just before 28/29. On 09, 0A or 19 take 45 and strongly withdraw 1 and 2. On 2A interchange red 28 and red 2A for comparison. This reaches U with an additional prior split 2A/29 on row 2, so the preceding instruction gives the answer.

## Later play at 7

Starting at 261807082728, 671807082728 or 681807082728 take 47 on 78. When these longer histories occur after exchanging rounds, only scores and free edges are compared.

| Start | Further replies after 78/47 |
| --- | --- |
| 2618 | 48/57 then red 67 |
| 6718 | 48/57 then red 26, or red 57 directly |
| 6818 | 57/67 then red 26 |

On the direct 57 in the middle line take the answer from `797937373779377937` and strongly withdraw. At the ends of the three longer paths take 23. The first and second paths agree by interchanging red 26 and red 67. For the third send 4, 5 and 6 to 5, 6 and 4 respectively. Indeed just before 23 the first path has score vector
```text
2 2 3 0 -1 -2 0 3 -1
```
on 0 through 8. The edges still free there are 23, 37 and all edges among 3, 4, 5, 6 and 8 except 48. The third gives the same data after this permutation. Use the stage ending in 6723. On 37 take the answer in `merged` and strongly withdraw, including any earlier split on row 2.

There is one other choice after 67180708. On 78 take 27. Use 37/47 or 47/57, exchanging 4 and 5 for 57. On the remaining red 57 or 37 respectively take the answer in `464646462646464626` and strongly withdraw. Indeed after 47/57 and red 37 exchanging 4 and 5 gives the same position as after 37/47 and red 57. Only the first two rows could have split on this path and on the direct 57 above.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 pair17.cpp -o "$work/check"
"$work/check"
```
Use [the verification rules for late 18](late213.md#verification). One run gave 1,558 ordinary exits including 435 specifying a pair, and 88 stronger withdrawals, with 1,332,839 open entries, 2,873,994 calls and 279,982 fixed replies.
