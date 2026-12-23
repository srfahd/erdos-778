# The two continuations with 67 after 15/16

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the seven prefixes after 17/56](next215.md) in the eleven-vertex game at stage two. Replace two blue replies as follows.
```text
17/56 15/16 67/36 46/13
17/56 15/16 36/46 67/14
```

**Both positions are wins for Bob.** Exchange 3 and 4 in the second and commute the last two red moves for comparison. This gives exactly the scores and free edges of the first, with Alice next.

## The responses

Use the first position. On every red move missing 3 there is a direct reply committing to [threshold four](early213.md). On a move at 3 use the following table, permuting 8, 9 and A.

| Red | Blue | Pairs withdrawn | Initial sums | Links between pairs | Single on the survivors | Remaining moves |
| --- | --- | --- | --- | --- | --- | ---: |
| 23 | 26 | 23, 06 | 0, −1 | None | 07 at 7 | 20 |
| 34 | 25 | 34, 05 | −1, 0 | 35, 45 | 14 at 1 | 18 |
| 37 | 07 | 37, 06 | 0, −1 | None | 26 at 2 | 20 |
| 35 | 24 | 16, 24 | 0, 0 | 14, 26 | None | 18 |
| 38 | 24 | 16, 24 | 0, 0 | 14, 26 | None | 18 |

Both pairs in each row have their internal edges occupied. Whenever there are two links between the pairs, split those links against one another. Each link meets both pairs so their contributions cancel in **both** sums. In particular this works for the disjoint links 14 and 26 in the last two rows.

For each pair and each survivor with two free links to that pair, split those links as well. They cancel in the pair sum and at the survivor. Retain the single indicated in the table as one move at its surviving endpoint. Each pair finishes with nonpositive sum even if the single is red.

The remaining game on seven vertices has even length and Alice moves first. Bob answers each opening of a split by its mate and otherwise uses his verified strategy on the seven. If the final maximum is at a withdrawn vertex, its partner scores at most the negative of that maximum. Otherwise the minimum on the seven suffices.

## Verification

Run the [reader](row67.cpp) in the repository root with assertions enabled.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 row67.cpp -o "$work/check"
"$work/check"
```

The reader verifies the transposition and the 33 direct replies using the [fixed-margin test](freshrow.md#verification). It constructs all five withdrawals, checks both bounds on the pair sums and the surviving scores and invokes [exact minimax on seven](line46.md#verification), treating a single as changing just one score. The full key records the remaining move mask and all seven scores. The cache is cleared between positions.

One run gave 84,393 fixed replies. The seven-vertex visits in table order were 16,949,893, 2,323,591, 15,903,025, 647,223 and 989,973, counting cache misses.

