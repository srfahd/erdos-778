# Three moves using 8 after a fresh neighbor

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider [the 17 reduction](fresh17.md) after
```text
13/9A 17/14
```
allowing prior splits of rows 0 and 1 on 9 and A. On 28, 48 or 78 take 15.

**Reduction.** Up to relabeling and order of earlier moves Bob wins unless the two red moves are 28 and 48, or 48 and 78.

The [reader](among17.cpp) specifies 25 stages by their history after the displayed opening. Use the second string first, giving red and blue followed by the ordinary withdrawal of 9 and A as in [the 24 proof](pair17.md). None of these answers use 9 or A, so omit earlier splits from the history and skip unavailable red moves. The third string lists the remaining red moves. Split any listed opening of rows 0, 1 or 8 and use the following rules for other choices. Row 8 can occur only in the two terminal stages concluding with 38 or 78 below.

* In 2815 take 27 on 45. On 48 the stated exception occurs.
* In 7815 take 27 on 45. On 48 or 58 use the second exception. Here 4 and 5 are interchangeable since each has the negative spoke and a blue link to 1. Interchanging red 78 and 48 gives 4815 followed by red 78.
* In 4815 take 28 on 58, 18 on 16, and 08 on 07. On 78 the second exception occurs.

## Transfers after 4815

After 16/18 use the corresponding stage. On 07 take 08. This gives [position T](spoke213.md#three-transfers) by sending 5, 6, 8 to 6, 8, 5 respectively. Indeed the four positive links at 1 are 12, 13, 16, 17 before this change and its three negative links are 14, 15, 18. The other red edge is 48, now 45.

For 07/08 directly after 4815 use the same permutation. If row 1 was split, name its orientation 19/1A. Use the stages with 07084516 in [the split-row proof](spoke213.md) with the actual prior split on row 0. Otherwise give 7 the positive label 3 and send the resulting labels 3 through 6 to 4 through 7. This gives stage 13155617 of [the 314 reduction](narrow314.md), with row 0 allowed to have split.

## Common stages

Write
```text
P = 28154527     Q = 78154527     R = 48155828
```
In each take 07 on 08 and 16 on 18 when listed. In P and Q both orders of the two rounds lead to the same position. In the rest of the proof append 08071816 to each of P, Q and R.

In R take 38 on 68. On 78 use the [triangle ending](triangle314.md#triangle-12-14-24) just after red 23. Indeed 0, 1 and 8 have no more free links within 0 through 8 and have scores 2, 2 and 4. The other six there are mutually free with scores one at 2 and 7 and minus one elsewhere. Rename 8 as 2, the positive labels as 3 and 4, and the negative labels as 5 through 8, carrying any earlier splits along.

In Q on 68 take 48 and on 58 take 28. On the remaining red 38 take the answer in `table` and [strongly withdraw](late213.md#stronger-withdrawal) 0 and 1. Read two characters per code starting at zero, using ternary digits for rows 0, 1 and 8 from least significant to most significant. Zero means intact, one red to 9, two red to A.

The remaining cases are
```text
P   26/68 78    or   78/68 26    or   68/78 26
Q   28/68 26
```
All four agree up to exchanging 6 and 7 in the third case. The first, second and fourth use identical red and blue sets. In the third case 6 and 7 have the same free neighbors outside the pair, with scores zero and minus two in reversed order.

Use the stages for the first case, taking 23 and then 38/48 and 24/25. On 58 use [the merged ending](pair17.md#later-play-at-7) just after red 37. In fact 0, 1, 2 and 8 now have scores 2, 2, 2 and 4, with only links to 9 and A possibly free. On 3 through 7 only 45 is occupied and the scores are 0, minus one, minus one, minus two and zero. Send 5, 6, 7 and 8 to 8, 5, 6 and 7 respectively. The target allows both prior splits.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 among17.cpp -o "$work/check"
"$work/check"
```
Use the [verification rules](late213.md#verification) for the ordinary and stronger withdrawals. One run gave 846 ordinary withdrawals and 27 strong withdrawals with 1,080,908 open entries, 2,375,485 calls and 365,562 fixed replies.
