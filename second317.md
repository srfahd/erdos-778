# The second continuation in case 317

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the 317 opening](path317.md), with the ordinary row at a vertex consisting of its two links to 9 and A. Allow all earlier splits of rows 0, 2 and 3. After
```text
19/9A 14/15
```
Bob can win or transfer to a stage of [the 13 continuation](chain317.md), with no further exceptions. Here 14 stands for any edge from 1 to an original negative leaf, labeled 4, and 5 is a different negative leaf.

## Play

The [checker](second317.cpp) gives each stage by its history after 14/15. On a red move from the second string use the indicated blue reply and withdraw 9 and A as in [the ordinary withdrawal](path317.md#two-withdrawals). An earlier split on 0, 2 or 3 merely deletes two links which the withdrawal would split, leaving the sum at 9 and A and the remaining core scores unchanged. No blue answer in that string needs either of those links.

For the other moves, listed in the third string, split any opening of a row at 0 or 2 and return to the same stage. Use the following table for the rest. The two rounds 18/13 and 27/28 can occur in either order. The position is identical.

| History | Continue or finish |
| --- | --- |
| Empty | 13/16 to the first transfer, or 25/26 |
| 2526 | 16/17 |
| 25261617 | 13/18, 18/13 or 27/28 |
| 252616171318 | 78/36 to the second transfer |
| 252616171813 | 1A, group 0, or 27/28 |
| 252616172728 | 18/13 |
| 2526161727281813 | 1A, group 1, or 23/24 or 24/23 |
| 25261617272818132324 | 1A, group 2 |
| 25261617272818132423 | 1A, group 3 |

The first transfer matches stage 1516 after 13/14 by exchanging 4 and 5. The second matches stage 2425151617186835 after 13/14 by sending its labels 4, 5, 6, 7 to 5, 6, 7, 4 respectively. Both maps fix 0, 2, 3, 9 and A, preserving all earlier row splits. The scores and remaining edges agree. In particular only the first transfer can lead to the unresolved moves of the 13 continuation.

## Final calculations

For each group take all 27 combinations of earlier splits on rows 0, 2 and 3, with 0 for untouched, 1 for red to 9 and 2 for red to A. Read these digits in ternary order starting at the least significant digit. Answer red 1A with the corresponding two characters of `blue`. Withdraw 0 and 1 in groups 0 and 1, and 0 and 2 in groups 2 and 3. Both removed scores have upper bounds of four. On the nine survivors split double links to the withdrawn pair and retain lone links as single moves. Require both a minimum at most minus four and nonpositive maximum plus minimum there.

Run in the repository root with assertions enabled.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 second317.cpp -o "$work/check"
"$work/check"
```

The [reader](second317.cpp) checks the transfers, the partition of red moves and the two types of withdrawals with the [same recursion](chain317.md#verification) as for 13. One run checked 277 ordinary exits and 108 final calculations. The two caches had 551,845 and 267,803 entries, with 4,253,150 calls and 453,286 fixed replies in total.
