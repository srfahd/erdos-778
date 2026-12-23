# Seven further prefixes after 17/56

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the first reduction](early213.md) at the second stage, starting with 17/56. A direct reply again means choosing a blue edge and committing to threshold four on all eleven vertices.

[The final strategy](stage215.md) closes all of the following prefixes and replaces the transfer of 13 with [13/16](row13.md).

**Reduction.** Apart from the transfer of 13 to the 213 analysis, all continuations are covered unless the following history occurs, up to relabeling and commuting the indicated moves.
```text
17/56   P   46/35
```
Here $P$ is one of
```text
15/36       25/36       57/36       58/36
15/16 26/36       15/16 67/36       15/16 68/36
```
and Alice then takes an edge at 3. There are exactly seven such edges, namely 13, 23, 34, 37, 38, 39 and 3A. Whenever a listed prefix is reached and Alice misses 3, use a direct reply.

We give the policy on the 36 exceptional choices in the first reduction. All later histories below omit 17/56.

[Two changes of answer](two215.md) now cover the prefix with 26 after 15/16, including its transposition, and the direct 58 line. [Withdrawal of 46](row46.md) handles direct 25 and 57. [Withdrawal of 35](row35.md) removes every indirect case from 34/45 and 35/46. The last two types [67](row67.md) and [68](row68.md) after 15/16 also have solutions, including the transpositions through 36/46.

## After 18/45 and red 15

Answer 13. After this round use the table, replying directly to every unlisted red move. Each string in the history column omits 18/45 15/13. Concatenate a red edge and its blue response for each further round.

| History | Additional responses |
| --- | --- |
| Empty | 14/16, 16/14, 19/1A, 1A/19, 34/36, 36/34 |
| 191A | 14/16, 16/14, 34/36, 36/34 |
| 1416 | 19/1A, 1A/19, 36/34 |
| 1416191A | 36/34 |
| 3436 | 16/14 |
| 191A3436 | 16/14 |
| 34361614 | 19/1A, 1A/19 |
| 34361614191A | None |

Exchange 4 and 6 before the first move touching either of them in the table, and exchange 9 and A before the first move touching that pair, if needed to use a listed history. The opening blue edges 56 and 45 go into one another under the first exchange. The rounds on 19 and 1A may be commuted past the other displayed rounds, comparing the resulting positions only. The history 14163634 goes to 34361614 by exchanging 4 and 6 and commuting the two rounds. This works also after including 191A.

## Moves meeting 6

After 25/36, 57/36 or 58/36 the remaining choices from the first reduction meet 6. Answer 46 and then use a direct reply, except on 46 itself where 35 takes us to a listed prefix.

After 15/16 the remaining red moves also meet 6. Use the following procedure.

* On 26, 67, 68, 69 or 6A take 36. Name any fresh endpoint from 8 through A as 8. Reply directly to any next red move missing 6. On another move meeting 6 take 46, then give a direct reply, except on 46 itself where 35 gives a listed prefix.
* The other moves are 36 and 46, equivalent by exchanging 3 and 4. On 36 take 46. Again use a direct reply if the next red misses 6. Otherwise it is 26, 67, 68, 69 or 6A. Take 45. By exchanging 3 and 4 and commuting rounds this gives exactly one of the preceding prefixes. Indeed the red 36 becomes 46, the blue 46 becomes 36 and the last blue 45 becomes 35 under this exchange.

## The line 34/45

[Withdrawing 35](row35.md) now solves this line outright. The original transfers follow.

Use [the cycle](early213.md#responses-after-1756) to view this as 35/46. The remaining red choices now meet 6. On 36 take 26 and withdraw 3 and 5, splitting double links and retaining lone links as single moves. The reader verifies the nonpositive upper bound on the pair sum and [the comparison on the survivors](cross378.md#the-remaining-sequence).

On any other move at 6 take 45. Exchange 3 with 4 and 5 with 6 simultaneously. The paired rounds become 46/35 and one of 15/36, 25/36, 57/36 and 58/36, allowing relabeling within 8 through A. Commuting them yields a listed prefix.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 next215.cpp -o "$work/check"
"$work/check"
```

The [reader](next215.cpp) tests the direct responses and the [nine-vertex reduction](freshrow.md#verification). There are 1,917 direct commitments. One run gave 289,196 open entries, 2,781,183 calls and 1,641,500 fixed replies in total.
