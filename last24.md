# Completing the 24 branch

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Bob wins in [the 24 reduction](red24.md), including the earlier splits allowed there. The outstanding paths after
```text
13/9A 24/15 25/27 28/26
```
are 67, 68 and 78. They allow earlier splits of rows 0, 1 and 2 at 9 and A. In the 67 case one of 08/07 or 18/17 may also have been played.

Answer each of the three moves by 23. Use the twenty stages in the [reader](last24.cpp). At each stage use the second string first, giving red and blue followed by an ordinary withdrawal of 9 and A. The answers avoid 9 and A. Omit earlier splits on rows 0, 1 and 2 and skip unavailable red moves. The third string lists the remaining red moves. Split any indicated opening of rows 0 or 2 and use the following instructions for the other moves.

In each case take 07 on 08. In 67 take 17 on 18. Enter the indicated stage with either of these rounds already included if played earlier. The order of these two rounds is immaterial.

## Remaining paths

Use the following three paths from the displayed opening. Each ends just after red 48.
```text
A  67/23 08/07 18/17 78/38 58/68 16/14 48
B  68/23 08/07 78/38 18/58 35/16 17/14 48
C  68/23 08/07 18/17 78/38 37/58 16/14 48
```
In C on 58 instead of 37 use the answer in `table` and [strongly withdraw](late213.md#stronger-withdrawal) 0 and 2. Read two characters per ternary code starting at zero. Use the digits for rows 0, 1 and 2, row 0 least significant. Zero means intact, one red to 9 and two red to A.

For the 78 case, on 68 immediately after 08/07 take 38 and continue at B after 78/38. The red edges have merely changed order. On 18 after 08/07 take 16. On 68 take 38 and continue at C after 78/38, exchanging 6 and 7. Indeed under this exchange the two red edges 78 and 68 become 68 and 78 in a different order, and the blue 16 becomes 17. The spoke 07 is blue in this history, as is 06. All other earlier contacts at 6 and 7 are likewise symmetric since 26 and 27 are both blue.

## Red 48

Use [the merged ending](pair17.md#later-play-at-7) just after red 37. In all three paths 0, 1, 2 and 8 have scores 2, 2, 2 and 4 and only links to 9 and A may remain at these vertices. Among 3 through 7 just one edge is occupied. Its two endpoints have score minus one. The other three scores are zero, zero and minus two.

| Path | Occupied edge | Vertex at minus two |
| --- | --- | --- |
| A | 67 | 3 |
| B | 35 | 6 |
| C | 37 | 5 |

Send 8 to 7, the occupied edge to 48 and the vertex at minus two to 5. Name the two zero vertices 3 and 6. This preserves all permitted earlier splits.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 last24.cpp -o "$work/check"
"$work/check"
```
Use the [verification rules](late213.md#verification) for the ordinary and stronger withdrawals. One run gave 629 ordinary exits and 27 strong withdrawals with 89,775 open entries, 142,112 calls and 78,096 fixed replies.
