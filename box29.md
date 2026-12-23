# A symmetric position after 29

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position for 213](split19.md) after
```text
13/9A 29/14 24/25 15/16 26/23
```
allowing prior splits of 0 or 1 to 7,8 or to 9,A. Bob wins. The last two rounds may equally well have been made in the opposite order.

Before the splits the scores are
```text
2 2 3 -1 -1 -1 -1 0 0 0 -1
```
Vertices 0 and 1 have just the links to 7,8,9,A and vertex 2 just those to 7,8,A. All edges on 3 through A are free except 9A. Thus 0 and 1 are interchangeable, as are 7 and 8. Transport the earlier splits when relabeling.

## The policy up to red 2A

Split links from each of 0 and 1 to 7,8 and to 9,A, and from 2 to 7,8. This means answering either edge of a pair by its mate. On the first move within 3 through A use the first ten stages of the [reader](box29.cpp). The history records the splits to 7,8 in increasing order of the row. Exchange 7 and 8 to make the first recorded red endpoint 7. If just one of 0,1 has such a split name it 1. In case 070818172827 exchange 0 and 1 and also 7 and 8 to obtain 070818172728.

The second string gives ordinary exits by six-character entries as in [the withdrawal rules](fork213.md#how-to-read-the-tables), always withdrawing 9 and A. Prior splits to 9,A remove double links that this withdrawal would split. They do not change the sum at 9 and A or any other score, and the blue answers avoid those links. This is why the reader can omit those splits in the first ten stages.

### Five exceptions at 2728

The third string gives the remaining red moves. These are 37, 47, 57, 67 and 78 at history 2728. The vertices 3 through 6 are interchangeable, so take 37 and 78 as representatives. The table gives blue and the pair for ordinary withdrawal. Record both earlier splits to 9,A if present, interchanging 0 and 1 as needed.

| Earlier splits to 9,A | Red 37 | Red 78 |
| --- | --- | --- |
| None | 2A 56 | 2A 35 |
| 090A or 090A191A | 2A 45 | 2A 34 |
| 090A1A19 | 2A 46 | 2A 45 |
| 0A091A19 | 79 45 | 79 34 |
| 0A09 | 2A and continue | 2A and continue |

In the last line use the final three stages of the reader, recording every split. On 07 at 27280A09372A take 08 and use the stage with no exceptions. At 27280A09782A use [strong withdrawal](late213.md#stronger-withdrawal) of 0 and 2, after taking 36 on 07 or 35 on 17.

## Red 2A

If 27 and 28 have split, name their red endpoint 7. Take 34. Use the threshold-four test directly on eleven vertices.

Otherwise take 27 and continue splitting the rows at 0 and 1. On red 28 exchange the order of the red moves 28 and 2A. This gives the preceding case with split 28/27 before normalizing the labels. On every other move outside the splits, necessarily within 3 through A, take 28 and use ordinary withdrawal as follows.

| Red | Pair |
| --- | --- |
| Within 3 through 8 | 9A |
| From 3 through 6 to 9 or A | 78 |
| From 7 or 8 to 9 or A | 34 |

## Verification

Run the [reader](box29.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 box29.cpp -o "$work/check"
"$work/check"
```
For red 2A the reader checks all 81 combinations of the four possible splits at 0 and 1. This includes all 27 moves on 3 through A in the last table. Use [the two earlier recursions](late213.md#verification), clearing the open cache before the strong withdrawals and direct tests. Their keys have 91 bits and 122 bits respectively, with a leading one. One run gave 2,553 ordinary withdrawals, two strong withdrawals and 81 direct tests. The two open caches had 55,572 and 163,815 entries, with 404,540 calls and 59,365 fixed replies in total.
