# The 24 branch at stage two

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the eleven-vertex position](twored213.md) with two positive leaves consider
```text
13/9A 24/15
```
allowing prior splits of rows 0, 1 and 2 at 9 and A.

**Reduction.** Bob wins unless the continuation reaches 25/27 28/26 and red 67, 68 or 78, with the possible prior splits described below.

Use the 41 stages in the [reader](red24.cpp). At each stage use the second string first. Its four-character entries give red and blue followed by an ordinary withdrawal of 9 and A as in [the earlier tables](twored213.md). Omit prior splits on rows 0, 1 and 2 and skip red moves already unavailable. The blue answers avoid all links to 9 and A. The third string lists the remaining red moves.

On 25 take 27. In the rest of the proof omit this first 25/27 from histories. Split any listed opening of rows 0, 1 or 2 and stay at the same stage. Also take the other edge on any listed opening of 07 and 08, or 17 and 18. Denote the history of these last two splits by P in increasing row order. The stages use
```text
empty   0708   0807   1718   1817   07081718   07081817   08071718
```
The omitted 08071817 is never needed. If 0807 was played, 18 has an ordinary exit at any relevant stage, and after 1817 the same holds for 08. The reader records P before the other moves below, by commuting rounds to get identical scores and free edges.

Use these instructions on remaining moves. The middle column gives further moves at the present stage, the last column transfers to another proof.

| History aside from P | Continue | Transfer |
| --- | --- | --- |
| Empty | 14/16, 23/26, 26/23 or 28/26 | 16/14 |
| 1416 | | 26/23 |
| 2326 | | 16/14 or red 28 at X |
| 2623 | | 14/16, 16/14 or red 28 at Y |
| 2826 | | 16/14 or red 23 at X |

The exceptions in the last line consist of 67, 68 or 78 for empty P, and 67 for P equal to 0807 or 1817.

Use [the two endings](term24.md) for X and Y. In the last line interchange red 28 and red 23 to reach X.

For the other transfers use [the 25 branch](fork213.md#playing-at-0-1-and-2) after 26/27, preserving all prior splits. That proof allows the same patterns P, using 0 and 1 interchangeably when necessary.

* For 16/14 from the first line exchange 4 and 6. The result is the initial stage there after 26/27. With prior 28/26 from the last line, also exchange 3 and 4 after the first exchange. This gives the stage there after 28/23.
* For 1416 followed by 26/23, for 2326 followed by 16/14, and for 2623 followed by 14/16 or 16/14, the edges within 3 through 6 are all free and their links to 0, 1 and 2 are all occupied. One of these four vertices has score one, the others minus one. Rename the positive one as 3, giving the stage there after 23/24. Indeed 0 and 1 have scores two before splits and 2 has score three with just its links to 8, 9 and A free, as in the target.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 red24.cpp -o "$work/check"
"$work/check"
```
One run gave 1,334 ordinary exits, 1,624,153 open entries, 3,695,153 calls and 520,548 fixed replies.
