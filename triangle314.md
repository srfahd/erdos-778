# Four prefixes in cases 313 and 314

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the third star stage](lowstar.md) on eleven vertices with center 0, positive leaves 1, 2 and 3, negatives 4 through 8 and fresh leaves 9 and A. Edge 12 is already red. Let Alice take 13 or 14 and answer 9A. A row is the pair of links to 9 and A. If Alice opens row 0 split it and continue.

**Reduction.** Up to relabeling Bob wins unless the first two red moves after 12, ignoring such a split, are one of the following pairs.
```text
13 14      13 23      14 15      14 25
```
The order of 13 and 14 may be reversed. There are no earlier splits except possibly row 0 in any remaining prefix.

## Reduction to one triangle

Use [the fresh-row proof](freshrow.md) on an opening of a row at 4 through 8 in 313, or a row at 3 through 8 in 314. That proof also handles red moves within 3 through 8 in 314. For any other row opening at a positive leaf, exchange the order of the two red moves around 9A. The resulting position is precisely a continuation of [317](leaf317.md) or [337](path337.md), allowing the earlier split of row 0. For a link to A exchange 9 and A throughout, and for a link from 2 exchange 1 and 2 as well.

Consider the other moves within 1 through 8.

* In 313 the second red move to a negative from 2 or 3 may be called 24 since 12 and 13 are both red. The red path $3,1,2,4$ relabels as $2,1,3,4$ by exchanging 2 and 3. This gives [334](tree334.md) after 34/9A and red 13. In 314, red 23 gives the same position by sending 1, 2, 3 to 3, 1, 2 respectively. The 334 proof covers both possibilities for an earlier split at 0.
* In 313 a second red move between negatives may be called 45. Take 17 and withdraw 4 and 5, splitting all double links to them. Both have score zero and identical free neighborhoods. The reader below checks the nine survivors with all three possible statuses of row 0.
* The remaining choices are the four displayed pairs and the triangle 12, 14, 24 treated below. In 314 any red move to a different negative may name it 5.

All transfers here compare scores and unplayed edges at the same turn. In particular 13/9A followed by red 14 gives the same position as 14/9A followed by red 13.

## Triangle 12, 14, 24

Use the following path after 14/9A.
```text
24/15 25/26 16/17 27/28 18/13
```
After each of the five rounds use the corresponding stage in the [checker](triangle314.cpp). For red moves in the second string use the indicated blue answer and withdraw 9 and A as in [the ordinary withdrawal](path317.md#two-withdrawals). An earlier split on row 0 removes two links which the withdrawal would split, leaving every relevant score unchanged. The ordinary answers avoid both links. For the first four stages the only other red move is the next one on the path.

At the last stage continue splitting rows 0, 1 and 2 if opened. The only other red move outside the ordinary exits is 23. Encode rows 0, 1 and 2 by ternary digits, least significant first, with zero for untouched, one for red to 9 and two for red to A. Read the corresponding two characters of `lastBlue` as the answer to 23, numbering from zero.

Except at codes 0, 5 and 7 withdraw 0 and 2. Each has an individual upper bound of four. Split double links and keep lone links as single moves. Require both a minimum at most minus four and nonpositive maximum plus minimum on the nine survivors.

## Codes 0, 5 and 7

The answer to 23 in all three cases is 29. On any red move within 3 through A take 2A and use a threshold of two or four on all eleven vertices. On the other moves use the following table and withdraw 0 and 1 under the same stronger test as above.

| Code | Red and blue |
| --- | --- |
| 0 | 09/78, 19/56, 0A/19, 1A/19 or 2A/19 |
| 5 or 7 | 2A/89 |

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 triangle314.cpp -o "$work/check"
"$work/check"
```

The [reader](triangle314.cpp) checks the partition of red moves at the five stages and verifies 179 ordinary exits and the three extra exits on 45 using [the fresh-row recursion](freshrow.md#verification). It clears the open cache before checking 31 withdrawals with the [stronger comparison](chain317.md#verification). The 81 direct tests use the fixed-margin reader after a threshold commitment. One run recorded 951,828 and 26,261 open cache entries, 7,707,325 calls and 344,846 fixed replies.
