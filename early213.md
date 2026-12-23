# The positive leaf at stage two

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the second stage](lowstar.md) $R_2$ with 0 the center, 1 and 2 positive, 3 through 6 negative, and 7 through A fresh. Edge 12 is red. On either 13 or 17 take 56. This covers the two initial moves of types 213 and 215 up to relabeling.

[The final policy for 17](stage215.md) replaces the 13/45 transfer below with 13/16. For 13 use [a different opening](split19.md).

**Reduction.** In each type the following policy leaves 36 positions to study, before using symmetries among the last red moves. A direct reply means playing a blue edge and committing to threshold four on all eleven vertices as in [the third stage](cross378.md). It covers arbitrary subsequent play.

## Responses after 13/56

The 46 red moves have fifteen representatives, allowing permutations within 5 and 6 and within 7 through A.

| Red | Blue | Exceptions to direct reply on the next red |
| --- | --- | --- |
| 07, 23, 27, 37 | 45 | None |
| 14, 24, 34, 47 | 45 | Every move meeting 5 |
| 17 | 45 | 15 only |
| 45 | 46 | Every move meeting 6 |
| 15, 25, 35, 57 | 46 | Use the cycle below |
| 78 | 45 | None, by the fresh-leaf transfer |

For the cycle row, take the line for 14, 24, 34 or 47 respectively and send 4 to 5, 5 to 6 and 6 to 4. This permutes the blue edge pair 56,45 to 46,56, so exchange the order of those blue moves. The resulting scores and free edges are the same, which gives the indicated continuation with the same change of labels.

## Responses after 17/56

Allow permutations within each of 3 and 4, 5 and 6, and 8 through A. There are seventeen representatives of the 46 red moves.

| Red | Blue | Exceptions to direct reply on the next red |
| --- | --- | --- |
| 07, 08, 23, 27, 28, 37, 38 | 45 | None |
| 13 | 45 | Use 13/56 17/45 |
| 15 | 16 | Every move meeting 6 |
| 18 | 45 | 15 only |
| 25, 57, 58 | 36 | Every move meeting 6 |
| 34 | 45 | Every move meeting 5 |
| 35 | 46 | Use the cycle on 34/45 |
| 78, 89 | 35 | None, by the fresh-leaf transfer |

The exchange of 13 and 17 around the same 56 gives identical positions. On 35 the same cycle as above fixes 7 and 3. In either table, for a red move joining two initially fresh leaves exchange the order of the first two red moves around 56 and use [the two fresh leaves](leaves256.md). The three resulting representatives there are 13, 19 and 17 respectively, taking 45, 35 and 35. These are all direct lines.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 early213.cpp -o "$work/check"
"$work/check" 13
"$work/check" 17
```

The [reader](early213.cpp) checks the ten and thirteen representative lines that remain after the transfers. It tries every one of the 44 further red moves for each line. On the nonexceptional moves it verifies a response with [the fixed-margin test](freshrow.md#verification) for threshold four. Recorded counts were 404 and 536 direct replies and 2,797,949 and 7,689,592 fixed replies respectively. Each of the two remaining lists consists of five groups of seven moves at one specified vertex and a single move 15.
