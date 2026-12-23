# Two replies after 34 on the 49 line

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position after 49](after49.md) in the eleven-vertex game. Play
```text
9A/56 57/36 46/35 38/49 34/59
```
Bob wins on red 45 by taking 16 and on red 58 by taking 08. This leaves 15 and 5A up to symmetry in the 34/59 row of the earlier reduction.

## Two withdrawals

Withdraw the two pairs in each row in the indicated order.

| Last round | First pair | Scores | Unmatched links | Second pair | Scores |
| --- | --- | --- | --- | --- | --- |
| 45/16 | 45 | 1, −2 | 47 | 9A | −1, 1 |
| 58/08 | 46 | 0, −2 | 45, 69 | 38 | −1, 1 |

Every withdrawn pair has its internal edge occupied. For each common free neighbor, split the two links by answering either with the other. Keep each unmatched link as a single move on its surviving endpoint. The first pair finishes with sum at most zero even if every unmatched link is red. After the first withdrawal the second pair has identical free links to all other remaining vertices, with no singles at its members. It therefore finishes with sum zero.

The board of seven has 14 or 16 moves including the singles, with Alice next. Bob can play this board independently, answering each opening of a split by its mate. Any score changes at a surviving vertex from such a split cancel. If the seven finish with the sum of their extremes at most zero, the same holds on eleven. Indeed a maximum in a withdrawn pair has a partner whose score is at most the negative of that maximum. Otherwise use the minimum among the seven.

## Verification

Run `python3 -B double49.py` with assertions enabled. The [reader](double49.py) starts with the scores and moves in [the two fresh leaves reduction](leaves256.md). It checks the withdrawals and solves each remaining board by minimax. A state consists of the free move mask and the seven scores, with red next exactly when the number of remaining moves is even. Each move changes the score at each of its listed endpoints once. Bob must succeed on all red choices and can choose one blue reply. Only the final scores are tested. The two calculations visit 22,205 and 372,843 distinct states.
