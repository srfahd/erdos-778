# Bob wins case 313

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the triangle reduction](triangle314.md) in the eleven-vertex third star stage and [the win in 314](final314.md). It remains to play after 13/9A and red 23, allowing the earlier split of row 0. Take 45 in blue.

## The red triangle

Use the ten stages of the [reader](final313.cpp). Each stage gives its history after 13/9A. Against a red move from the second string use the associated blue answer and withdraw 9 and A. In the first stage any earlier split on row 0 leaves this procedure valid, since it removes a double link, contributes zero to vertex 0 and to the sum on 9 and A, and the prescribed blue answers avoid those links. Use the third string for the remaining red moves as follows.

At the first stage vertices 1, 2 and 3 are interchangeable by the red triangle, as are 4 and 5 by their blue edge, and 6 through 8 by their occupied spokes. This gives just 14 and 46 as representatives.

* If row 0 has already split, name the red and blue links 09 and 0A respectively. Play 14/5A and withdraw 7 and 8, or 46/18 and withdraw 4 and 6.
* Otherwise play 46/25 and withdraw 4 and 6, or 14/56 and continue below.

## No earlier split

Use this table for the outstanding moves in the other nine stages. Omit 13/9A 23/45 14/56 in the history. The final column gives the pair to withdraw after the indicated answer.

| Further history | Answer and continue | Answer and withdraw |
| --- | --- | --- |
| Empty | 15/16 or 57/16 | |
| 1516 | 46/17 or 67/68 | |
| 15164617 | | 57/67 withdraw 45, or 67/57 withdraw 46 |
| 15166768 | 18/17 | 46/18 withdraw 45 |
| 151667681817 | 46/57 | 19/1A withdraw 78 |
| 1516676818174657 | | 19/1A withdraw 47, or 58/1A withdraw 01 |
| 5716 | 68/26 | |
| 57166826 | 36/46 | |
| 571668263646 | | 67/34 or 69/6A, both withdraw 57 |

In the first two rows, exchange 7 and 8 to handle 58 and 68 respectively. Exchange 9 and A to handle 1A in place of 19 or 6A in place of 69. These two vertices have only their own blue edge occupied until such a move.

Split all double links to the withdrawn pair and keep lone links as single moves. If the internal edge is free, grant it to Alice and count it twice in the upper bound. In all cases except pair 01, the present sum plus that possible two and the number of lone links is nonpositive. Require nonpositive maximum plus minimum on the nine survivors. For pair 01 each individual upper bound is at most four, and additionally require a minimum at most minus four on the survivors. See [the projection rule](path317.md#two-withdrawals) and [the internal-edge convention](pair314.md).

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 final313.cpp -o "$work/check"
"$work/check"
```

The [reader](final313.cpp) checks the partition of red moves at each stage. It verifies 333 ordinary withdrawals of 9 and A and ten further ordinary withdrawals, clears its open cache and checks the one stronger withdrawal, using [the recursions for 317](chain317.md#verification). One run gave 1,095,721 and 11,560 open entries, 9,317,614 calls and 24,902 fixed replies.
