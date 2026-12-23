# Answering 13 after 17/56

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the 17/56 table](early213.md#responses-after-1756) in the eleven-vertex game at stage two. **On red 13 take 16.** This avoids transferring to 13/56. A direct reply means taking a blue edge and committing to threshold four on all eleven vertices.

* If the next red move misses 6, use a direct reply.
* On 36 take 46. Then every red move admits a direct reply.
* On 26, 46, 67, 68, 69 or 6A take 36. Exchange 3 and 5. The red 13 becomes 15, and the blue edges 56 and 36 exchange roles. Thus for the red move $g$ at 6 the scores and free edges are exactly those after 17/56 15/16 followed by $g$ and blue 36. For $g=46$ additionally exchange 3 and 4 to get 17/56 15/16 36/46.

All six transfers are covered by [the 15/16 row](next215.md#moves-meeting-6) with the changes for [26](two215.md), [67](row67.md) and [68](row68.md), allowing exchange of 8, 9 and A.

## Verification

Run the [reader](row13.cpp) in the repository root with assertions enabled.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 row13.cpp -o "$work/check"
"$work/check"
```

The reader verifies the six transfers by comparing all scores and free moves. It checks all 37 initial direct replies and 42 after 36/46 using the [fixed-margin test](freshrow.md#verification). One run gave 2,278,326 fixed replies.
