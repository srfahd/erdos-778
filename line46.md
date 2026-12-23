# Completing the two fresh leaves case

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position and table for 9A](leaves256.md) at the second star stage. In the eleven-vertex game with red 12, **Bob wins after 9A by taking 56**.

Keep the earlier table, with two changes covering the outstanding path and its transposition. The following lines include the new replies.
```text
9A/56 57/36 46/16
9A/56 35/46 67/78 or 68/78
```

Indeed the first line replaces the answer 35 before the exceptional red 38 can arise. In the 35/46 row, four of the six earlier transpositions still use blue 45. On 16 or 26 they lead to 15/36 46/35 and on 69 or 6A to 59/36 46/35, up to the exchanges in the table. These two positions are covered by the earlier adaptive calculation. Only 67 and 68 would lead to the old 57/36 46/35 path. Use the second line for them. The 36/26 withdrawal in that row is unchanged.

## The first line

Withdraw 0 and 6. Their scores are two and minus three and their common edge has been used. Split the links to each of 7, 8, 9 and A, answering either link with the other. The only other move involving this pair is 26. Keep it as a single at 2 in the remaining game. The final sum on 0 and 6 is at most zero.

Now withdraw 5 and 7. Their scores apart from the first splits are minus one and one. Edge 57 was red. Both have all seven survivors as free neighbors. Split the two links to each. In particular the earlier split on 07 and 67 has zero net effect on 7. The second pair finishes with sum zero.

The seven remaining vertices in order are 1, 2, 3, 4, 8, 9 and A with scores $1,2,-2,0,0,1,1$. There are 20 moves, namely every edge except 12 and 9A, and the single at 2.

## The second line

Name the red move 67 by exchanging 7 and 8 if needed. Withdraw 3 and 5, whose scores are zero and minus one. Their common edge is red. Split their two links to each common free neighbor, leaving just 36 unmatched. Next withdraw 7 and 8. Their scores apart from the previous splits are zero and minus one and their common edge is blue. Split their links to all common remaining neighbors, leaving just 68 unmatched.

Split 36 with 68. These cancel at 6 and each withdrawn pair finishes with sum at most zero even if its own unmatched edge is red.

The survivors in order are 0, 1, 2, 4, 6, 9 and A with scores $2,2,2,-2,-2,1,1$. The 14 remaining moves are all edges except 01, 02, 04, 06, 12, 46 and 9A.

## Verification

In either line Alice has the turn. Bob answers each opening of a split by its mate and otherwise uses his winning strategy on seven vertices. The seven-vertex game has even length and starts with red. Each split has zero effect at its common endpoint. If the final maximum is at a withdrawn vertex, its partner scores at most the negative of that maximum. If the maximum is on the seven survivors, use their minimum.

Run the [independent minimax reader](line46.cpp) with assertions enabled.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 line46.cpp -o "$work/check"
"$work/check"
```

The reader constructs each position and checks the withdrawals and surviving scores. On the seven vertices Alice moves at even free counts and every choice needs to pass. At odd free counts one blue move suffices. The reader tests the sum of the extremes at exhaustion. A single changes one score once. The cache uses up to 20 bits for free moves and five bits for each score after adding 16, checking the range. One extra bit records the result. A hash collision can replace an entry and reuse requires equality of the full key. The cache is cleared between positions. One run gave 7,840,996 visits on the first line and 112,879 for each orientation of the second, counting cache misses.
