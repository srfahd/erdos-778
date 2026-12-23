# The 25 continuation on eleven

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position and conventions of the two negative neighbors](twored213.md). **Bob wins after**
```text
13/9A 14/15 25/16
```
**with or without an earlier split on row 0.** This leaves only the red move 16 in that reduction. All scores in this proof are the actual signed scores in $R_2$.

## How to read the tables

A row $i$ consists of $i9,iA$. A split on it answers either red link by the other. The [reader](fork213.cpp) gives each stage by its history after the displayed opening. Use the second string first. Its entries specify red, blue and an immediate withdrawal. For a four-character entry withdraw 9 and A. For a six-character entry the last two characters name the pair instead. Concede the internal edge of the pair if free, split double links, and retain every lone link as a single on its surviving endpoint. The reader checks the nonpositive upper bound on the pair sum and [the nine-vertex test](freshrow.md#verification).

The first 25 stages use four-character entries. In these stages earlier row splits are omitted from the history. They leave the score at each row vertex and the sum on 9 and A unchanged. They remove double links that would be split in the withdrawal. No ordinary blue answer in these stages touches 9 or A. If a red move is unavailable because of a split, omit it. In the last 36 stages all earlier splits are included in the history.

The third string lists all red moves outside the exits. The following instructions apply to these moves only. On 26 in the first stage take 27. In the remaining four-character stages split rows 0, 1 or 2 when listed. In what follows omit 26/27 and any such splits.

## Playing at 0, 1 and 2

Use the stages with any of these three histories
```text
empty     23/24     28/23
```
followed in the reader by one of the following five strings $P$.
```text
empty     0708     0807     07081718     07081817
```
These record any splits already made between links to 7 and 8 at 0 and 1. Answer 07 by 08 or conversely, and 17 by 18 or conversely, when listed. The order of these splits relative to moves at 2 only affects the history, not the position.

Exchange 0 and 1 as necessary to reach a listed $P$, transporting any earlier splits on rows 0 and 1 as well. Indeed after 26/27 and before splits both vertices score two with free neighbors 7, 8, 9 and A. The pattern 08071817 is never needed. In a stage with 0807, red 18 has an ordinary exit.

* From the empty history take 24 on 23 or 23 on 24, exchanging 3 and 4 for the latter. Both have score zero with identical outside neighbors before that move. On 28 take 23.
* From 23/24 the only further exception outside the splits is 28. From 28/23 the move 24 leads to the same position with Bob next after exchanging 3 and 4. Use the next section in both cases.
* The other moves from 28/23 are 38, 48, 58, 68 and 78. They occur only with empty $P$. Use the last section.

## After 23/24 and red 28

If row 2 has already split, take 45. Use the direct test below on all eleven vertices. It checks both orientations of row 2, all nine possibilities for rows 0 and 1 and all nine statuses of the two pairs of links to 7 and 8, including some unnecessary cases.

If row 2 has not split, take 29. Use the 36 stages with six-character entries. These record 23/24 28/29, then $P$, then exactly the splits made on rows 0 and 1 with their actual orientations. Here $P$ cannot be 0807 since 28 and 24 respectively have ordinary exits at the two preceding stages with that $P$. Split a listed row 0 or 1 and use the new stage. The only other move listed is 2A. Take 45. This gives the same state as the direct test with a prior split 2A/29 on row 2, by exchanging the order of the red moves 28 and 2A.

## The other choices after 28/23

Take 24. Once this edge has been taken, vertices 3 through 6 would all have score minus one and identical free neighborhoods outside that set if the last red move were omitted. Hence the last red move can now be named 38 or 78. Use these stages, again with the row splits on 0, 1 and 2 omitted. The table omits 28/23 as well.

| Further history | Exceptions besides row splits |
| --- | --- |
| 3824 | 08/07 or 78/48 |
| 38240807 | 78/48 |
| 7824 | 08/07 or 38/48 |
| 78240807 | 18/38 or 38/48 |
| 782408071838 | 48/58 |
| 38247848 | 08/07 |
| 382478480807 | 18/58 |
| 3824784808071858 | 45/17 |
| 38247848080718584517 | 68, direct test |

Allow the exchange of 0 and 1 before the first of 08 or 18. At 7824 or 78240807 name any choice from 38, 48, 58 or 68 as 38. At 782408071838 name a choice from 48, 58 or 68 as 48. Commute rounds by comparing the scores and remaining edges. In particular 78/24 38/48 agrees with 38/24 78/48. After 7824080718384858 exchange 3 and 4 to reach 3824784808071858.

On 68 in the last line, if the scores of 9 and A differ by two, take the edge from 7 to the lower one. Otherwise take 47. This is checked with all 27 possibilities for earlier splits on rows 0, 1 and 2.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 fork213.cpp -o "$work/check"
"$work/check"
```
The nine-vertex checks use the same recursion and optional rejection as in [the previous step](twored213.md). Clear the open cache before the direct tests on eleven. There the reader requires threshold four, trying every blue answer for an immediate commitment and up to three candidate moves for recursive play. It checks every red choice. One run gave 741 four-character exits, 1,052 six-character exits and 189 direct tests, with 447,338 open entries, 986,574 calls and 120,909 fixed replies.
