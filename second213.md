# The continuation after three red negative neighbors

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position and conventions of the two negative neighbors](twored213.md). After [the response to 25](fork213.md), continue the other branch with
```text
13/9A 14/15 16/17
```
An earlier split on row 0 is allowed. **Bob has a policy covering every continuation except red 18 immediately or after 07/08**, ignoring possible splits on rows 0 and 1.

## The stages

Use the [reader](second213.cpp) as in [the previous tables](fork213.md#how-to-read-the-tables). Each stage gives its history after the displayed opening. Use the second string first. Four-character entries specify the red move and the blue answer withdrawing 9 and A. They avoid blue links to 9 and A. Earlier splits of rows at 0, 1 or 2 are omitted from the history and contribute zero at the survivor and zero to the sum on 9 and A. Skip a move when unavailable due to a split. Six-character entries include the actual pair to withdraw and require the complete history including splits. As before, concede the internal edge if free, split double links, and retain lone links as single moves on the nine survivors.

For the other moves, listed in the third string, split rows 0, 1 and 2 whenever listed. In the first two stages answer 07 by 08 and 25 by 18. The first reply can occur at most once. Outside the exits, this leaves precisely the two exceptions stated above.

## After 25/18

In these twelve stages omit 25/18 and any splits of rows 0, 1 and 2. A prior 07/08 simply starts at the second line. The symbol T indicates a transfer to the final position just after red 28 in the seventh line.

| Further history | Exceptions besides row splits |
| --- | --- |
| Empty | 07/08, 23/24, 27/28 |
| 0708 | 28/23 |
| 2324 | 07/08, 26/27, 27/28 |
| 23240708 | 28/26 |
| 2728 | 08/07, 23/24 |
| 27280807 | 23/24 |
| 23242627 | 07/08, 28 to T |
| 232426270708 | 28 to T with 07/08 |
| 23242728 | 08/07, 26 to T |
| 232427280807 | 26 to T with 07/08 |
| 07082823 | 24/26 |
| 070828232426 | 27 to T with 07/08 |

Initially the choices to 3, 4 and 6 are interchangeable, as are 7 and 8. Use these symmetries before the first move distinguishing the vertices in each group. They hold at the start after 25/18 because 3, 4, 6 all score zero with spokes and links to 1 already taken, and 7, 8 both score minus one with just their links to 1 taken. Thus 07/08 on the first or third line can also mean 08/07. If 07/08 preceded 25/18, keep the labels as written.

The histories 27282324 and 272808072324 merely commute rounds from the ninth and tenth lines. In the eleventh line, 4, 6 and 7 all score zero and have the same neighbors outside the group, so any of 24, 26, 27 may be called 24. From line four, after 28/26, exchange 3 and 4 and commute the rounds to reach line twelve. To transfer line nine or ten to T, exchange 7 and 8, making 27 the blue move and 28 the red move. From line twelve, after red 27, exchange 3 and 4 and also 6 and 7. Indeed the scores on 3 through 8 in line twelve then become $1,-1,-1,1,-1,-1$ in the new labels. Their edges to 0, 1 and 2 have all been used, and every edge within 3 through 8 and to 9 and A is free. This agrees with T with 07/08. All these equivalences concern scores and free edges at the same turn.

## Final position

Use the history 23/24 26/27 with or without 07/08, followed by red 28. If row 2 is split, take 45 and use the direct threshold-four check on eleven vertices.

Otherwise take 29. The last eighteen stages of the reader give six-character exits. They record 232426272829 after 25/18, then 0708 if present, then the actual splits on 0 and 1. Split a listed row and continue with the corresponding stage. On a listed 2A take 45. Exchanging the red moves 28 and 2A for comparison gives exactly the direct test with a prior split 2A/29 on row 2.

Run with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 second213.cpp -o "$work/check"
"$work/check"
```
The [verification rules](fork213.md#verification) are unchanged. One run gave 438 ordinary exits, 529 exits specifying a pair and 36 direct tests, with 42,174 open entries, 77,044 calls and 74,870 fixed replies.
