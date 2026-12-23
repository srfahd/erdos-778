# The 35/46 row after 17/56

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the 17/56 table](early213.md#responses-after-1756) in the eleven-vertex game at stage two. After 35/46 Bob can win without transferring any position to [the seven further prefixes](next215.md). This also covers 34/45 by the same cycle of 4, 5 and 6 as in the table.

On any red move missing 6 use the direct reply from the table. Otherwise use the following responses, permuting 8, 9 and A.

| Red | Blue |
| --- | --- |
| 16 | 14 |
| 36 | 26 |
| 26, 67, 68 | 16 |

In every case withdraw 3 and 5. Their internal edge is red. At each survivor with two free links to this pair, split those links. After red 36 there is no further link and the withdrawn scores sum to zero. In all other cases their sum is minus one and the only remaining link is 36. Keep this as a single at 6. The final sum on the pair is at most zero in either case.

This leaves 28 moves on nine vertices, with Alice next. Bob answers each opening of a split by its mate and otherwise uses [the verified comparison on nine](freshrow.md#verification). Thus if a withdrawn vertex attains the maximum, its partner is a witness for Bob. If a survivor does, the comparison on nine suffices.

## Verification

Run the [reader](row35.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 row35.cpp -o "$work/check"
"$work/check"
```

The reader builds all five positions, checks the upper bound on the pair sum, the single and the move count, then invokes `solve` from [the nine-vertex reader](freshrow.cpp). One run gave 4,340,351 open entries, 44,262,148 calls and 84,547 fixed replies in total.
