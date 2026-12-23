# Changing the answer to 34 after 49

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the eleven-vertex game after 38](after49.md), play
```text
9A/56 57/36 46/35 38/49 34/69
```
**Bob wins.** This handles the whole 34 row without needing the later analyses of the 34/59 answers [45 and 58](double49.md) and [5A](nines49.md).

## The replies

Every red move missing 6 allows an immediate reply committing to [threshold four](leaves256.md#verification). Use these instructions on the five remaining moves. Each withdrawal [splits the links](double49.md) to each common free neighbor, retaining any unmatched link as a single on its surviving endpoint. A split is made by answering either move with the other.

| Red | Blue | Pairs withdrawn in order | Unmatched links retained |
| --- | --- | --- | --- |
| 16 | 15 | 46, 9A | 14, 45 |
| 26 | 25 | 46, 9A | 24, 45 |
| 67 | 15 | 46, 9A | 45, 47 |
| 68 | 6A | 9A | 4A |
| 6A | 4A | 9A | None |

Every withdrawn pair has its internal edge occupied. In the first three rows the scores on 4 and 6 are zero and minus two, so their final sum is nonpositive even with both unmatched links red. After that withdrawal both 9 and A have free neighbors 0, 1, 2, 3, 5, 7 and 8. Their scores ignoring the splits are minus one and one. They finish with sum zero. The game on seven vertices has 14 moves including the two singles.

In the last two rows the same seven common neighbors occur for 9 and A. In the fourth row they have scores minus one and zero with one unmatched link. In the last row they have scores minus one and one with no unmatched link. Their final sum is again nonpositive. There are 22 moves on the remaining nine vertices, including the single when present.

Thus it suffices to win each remaining game with Alice next. Bob answers each move there in that game and answers each opening of a split by its mate. Any maximum at a withdrawn vertex has a partner scoring at most its negative.

## Verification

Run the [reader](line34.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 line34.cpp -o "$work/check"
"$work/check"
```

The reader covers every red move. For each withdrawal it checks the upper bound on the pair sum, keeps earlier singles and checks that every new single has a distinct endpoint. It uses [the open recursion](nines49.md#verification) on the seven or nine survivors. All scores and edges are in the key with a leading bit, so the two board sizes are distinguishable. The two highest surviving labels always represent 9 and A before the last withdrawal.

One run gave 33 immediate commitments, three double withdrawals and two single withdrawals, with 399,246 open entries, 871,496 calls and 34,218 fixed replies.
