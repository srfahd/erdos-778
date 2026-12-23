# Changing the answer to 37 after 49

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the eleven-vertex game after 38](after49.md), play
```text
9A/56 57/36 46/35 38/49 37/16
```
**Bob wins.** This avoids the remaining 37/59 45 line.

Withdraw 0 and 6. Their scores are two and minus three and their common edge has been used. Split the links to each of 7, 8, 9 and A, answering either link with the other. The only other move involving this pair is 26. Keep it as a single at 2 in the remaining game. The final sum on 0 and 6 is at most zero.

Now withdraw 5 and 7. Their scores apart from the first splits are minus two and two. Edge 57 was red. Their remaining free neighbors coincide, namely 1, 2, 4, 8, 9 and A. Split the two links to each. In particular any earlier split on 07 and 67 has zero net effect on 7. The second pair finishes with sum zero.

As in [the other double withdrawals](double49.md) this leaves Alice to play on seven vertices, with 18 moves including the single. Winning on the seven suffices because either withdrawn pair contains a witness against a positive sum of the extremes whenever it contains a maximum.

## Verification

Run the [reader](line37.cpp) with assertions enabled.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 line37.cpp -o "$work/check"
"$work/check"
```

The reader constructs the board and checks the withdrawals. The remaining vertices in order are 1, 2, 3, 4, 8, 9 and A with scores $1,2,-1,-1,1,0,1$. Use ordinary minimax through the last move. Alice plays at even free counts and every choice needs to pass. At odd free counts one blue move suffices. The single changes the score of 2 once. The cache uses 18 bits for the free moves and five bits for each score after adding 16, checking the range. Priorities order the moves without excluding any. One run gave 2,491,635 entries.
