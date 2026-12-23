# The 26 continuation after 29

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position for 213](split19.md) after
```text
13/9A 29/14 24/25 26/23
```
allowing earlier splits of rows 0 and 1 on 9,A. Bob wins.

The [reader](after29.cpp) gives five stages, recording the history after the displayed opening and omitting prior splits of 0 and 1. Use the second string first. Each six-character entry gives red, blue and an ordinary withdrawal of 9 and A as in [the earlier rules](fork213.md#how-to-read-the-tables). No such blue move uses either link of an earlier split. The earlier split removes a double link, preserving both the sum at 9 and A and the other scores. Skip unavailable red moves.

## The remaining moves

The third string lists the remaining red moves. Split any opening of rows 0 and 1 on 9,A and stay at the same stage. Use these instructions for the rest.

* At the first stage use 07/08, 57/28 or 2A/27 to go to the corresponding stage. For 08 or 58 exchange 7 and 8 first.
* At the first two stages answer 15 by 16 and use [the symmetric position](box29.md), carrying any previous splits. On 27 or 28 answer 2A, exchanging 7 and 8 if needed so that 27 is red. Rearrange for comparison. This is [the 26 continuation after 27](corner26.md) with the split 29/2A and possibly 07/08 or 08/07. In that proof the first stage permits splitting row 2 before either orientation of the split at 0 to 7,8.
* After 57/28, on 27 take 2A. Rearrange in the same way. This gives [the 57 continuation](last26.md) just after 57/28 with row 2 split by 29/2A. For 79 and 7A see below.
* After 2A/27, on 07 take 08 and use the last stage. On 15 take 16, reaching [the symmetric position](box29.md) just after 2A/27 by commuting rounds. In the last stage, answer 28 with 35 and apply the threshold-four test directly to all eleven vertices.
* In the last two stages, on a move from 3 through 8 to 9 or A, take 28. Withdraw 78 for a red link from 3 through 6, or 34 for a red link from 7 or 8.

The 26 continuation after 27 is completed by [the two other replies](other26.md) and [the last one](last26.md).

## After 57/28

For red 79 and 7A use the two entries of the corresponding row of `table` in the reader, recording the previous splits in full. Index from zero by the status of 0 plus three times the status of 1, using zero for untouched, one for red to 9 and two for red to A. Each six-character entry gives red, blue and the pair for ordinary withdrawal.

## Verification

Run the [reader](after29.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 after29.cpp -o "$work/check"
"$work/check"
```
Use [the same recursions](box29.md#verification), clearing the open cache before the nine direct tests. One run gave 363 ordinary withdrawals, 735,750 and 20,801 open entries, 1,578,625 calls and 485,574 fixed replies.
