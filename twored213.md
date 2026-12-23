# Two negative neighbors at stage two

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the second stage](lowstar.md) $R_2$ with 0 the center, 1 and 2 positive, 3 through 6 negative, and 7 through A fresh. Edge 12 is already red. Consider the alternative to [the early 56](early213.md) starting with
```text
13/9A 14/15
```
An earlier split on row 0 is allowed. A row is the pair of links from a vertex to 9 and A. To split it, answer either link by the other.

**Reduction.** In this branch Bob has a policy covering every continuation except red 16 or 25 immediately after these two rounds, ignoring a possible split on row 0. Red 19 and 1A are interchanged by swapping 9 and A, provided any earlier split on row 0 is also relabeled.

## Seventeen stages

Use the [reader](twored213.cpp). Each stage gives its history after 13/9A 14/15, omitting earlier splits. For a red move from the second string use the four-character entry giving the red move and the blue answer. Withdraw 9 and A. Their internal edge is blue. Split all remaining double links and keep each lone link as a single move on its other endpoint. The sum on 9 and A plus the number of lone links is nonpositive. This suffices by [interleaving](adaptive.md#1-a-stronger-game) and the nine-vertex test. Prior splits remove double links that this withdrawal would split, contribute zero on each surviving vertex and zero to the sum on 9 and A. No ordinary blue answer uses any edge of a previous split.

The third string lists the remaining red moves exactly. If a link is unavailable because of a prior split, omit it. In the first stage split row 0 when opened. On 07 or 08 take the other. The new positive is the red endpoint among 7 and 8. Give it label 3 and send the old 3, 4, 5 and 6 to 4, 5, 6 and 7. Give the new negative label 8. This is precisely [the third-stage fork](fork314.md) after 14/9A 15/16, including an earlier split on row 0.

For 17 or 18 name the fresh endpoint 7 and answer 16. Continue as follows.

| Further history | Split rows if opened | Other responses |
| --- | --- | --- |
| 1716 | None | 56/18, 58/18 or 68/18 |
| 17165618 or 17165818 | 1 | 07/08 |
| 171656180708 or 171658180708 | 0, 1 | 27/28 |
| 1716561807082728 | None | 78/57 |
| 1716581807082728 | None | 78/67 |
| 17165618070827287857 | None | 25/58 |
| 17165818070827287867 | None | 26/68 |

In the first row 68 goes to 58 by exchanging 5 and 6, which also exchanges two previous blue edges. After the last two lines use the direct calculation on all eleven vertices. For each of rows 0 and 1 allow no split or either orientation of a split, giving nine tests per line.

For 56 or 57 in the first stage answer 17. On 08 take 07, splitting row 0 if opened afterwards. The only other move outside the ordinary exits is 18, either before or after 08/07. Answer 16. Exchange 7 and 8 and reorder the rounds for comparison. The red 18 becomes 17, the blue 17 becomes 18, and 56 or 57 becomes 56 or 58. Thus the resulting position agrees with the second line of the table, or the third line if 08/07 has been played.

On 19 or 1A call the endpoint other than 1 vertex 9 and take 16. In this branch split row 0 when listed. The only other red move outside the ordinary exits is 56. Take 1A. At this stage the table has exceptions 07, 08, 09, 0A, 17 and 18. Name the first fresh endpoint used among 7 and 8 as 7. On 07 take 08, then the only further exception outside the split on row 0 is 17. On 17, either immediately or after 07/08, take 18. Reorder for comparison. The occupied edges agree with 17/16 56/18 in the second line of the table, or with that history followed by 07/08 in the third line. Row 1 has already split by 19/1A. This identification keeps the earlier split of row 0 whenever it occurred.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 twored213.cpp -o "$work/check"
"$work/check"
```
The reader uses [the open recursion](freshrow.md#verification) with optional rejection of positions where Alice can commit to high scores. The rejection only discards candidate moves. Every acceptance still requires the maximum plus minimum bound or thresholds two or four, or a legal response to every red move. As in [the third-stage tree](tree334.md), the keys distinguish nine and eleven vertices. One run gave 609 ordinary exits and 18 direct tests, with 1,077,394 open entries, 2,423,429 calls and 421,803 fixed replies.
