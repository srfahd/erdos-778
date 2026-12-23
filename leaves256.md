# Two fresh leaves at the second stage

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the second star stage](lowstar.md) $R_2$, label the center 0, the positive leaves 1 and 2, the negative leaves 3 through 6 and the fresh ones 7 through A. Edge 12 is red. On red 9A take 56. This is case 256 with relabeled fresh leaves.

[Changing the reply to 46 and two transposed replies](line46.md) now proves the full 9A case. The original reduction follows.

**Reduction.** For Bob's policy only the following position, up to relabeling, needs a further strategy.
```text
9A/56 57/36 46/35 38
```
The first red choice after 9A/56 has fourteen representatives. Indeed one may independently exchange the two members of each of 12, 34, 56, 78 and 9A. Use the following replies.

| Red | Blue | Next rule |
| --- | --- | --- |
| 07, 09, 17, 19, 78, 79 | 35 | Immediate |
| 13, 37, 39 | 45 | Immediate |
| 34 | 26 | Withdraw 34 |
| 15, 57, 59 | 36 | Watch 6 |
| 35 | 46 | Transpose |

**Immediate** means that for every next red edge Bob has a reply committing to threshold four on all eleven vertices as in [the third stage](cross378.md). A withdrawal uses [the same reduction](cross378.md#the-remaining-sequence) to nine vertices, giving away any free internal edge and keeping single links. All these continuations allow arbitrary play by Alice.

## Watching 6

After 15/36, 57/36 or 59/36, use the immediate rule on the next red move if it misses 6. If it meets 6 but is not 46, play 46 and then use the immediate rule. On 46 take 35.

* After 15 or 59 in the table use the adaptive calculation below.
* After 57 in the table use the immediate rule on moves missing 3. On a move at 3 other than 38 play 38 and use the adaptive calculation. This leaves precisely 38.

## Transposition

After 35/46 use the immediate rule if the next red misses 6. On 36 play 26 and withdraw 35. The remaining six choices are 16, 26, 67, 68, 69 and 6A. Take 45. Exchange 3 with 4 and 5 with 6 simultaneously. The two rounds 35/46 and the new round become 46/35 and one of 15/36, 57/36 or 59/36 up to the other permitted exchanges. Reversing the order of the rounds gives the same scores and free edges, so use the policy at that position.

## Verification

Run the [reader](leaves256.cpp) with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 leaves256.cpp -o "$work/check"
"$work/check"
```

The reader checks the two withdrawals using [the nine-vertex recursion](freshrow.md#verification). For the thirteen other rows of the table it tests every red move. The seven moves under the transposition rule give six transpositions and one withdrawal. There are 544 immediate commitments at the first opportunity and 791 later on, eight adaptive calls and one unclassified move.

The adaptive calculation reuses the threshold-four test. It can stop if even giving all remaining moves red suffices. Otherwise it checks a reply on every red edge, first looking for an immediate commitment and then recursively trying up to two blue edges chosen by priority. Rejection filters on high scores can only discard possible strategies. The open cache uses all eleven scores and all 55 adjacency bits, separately from the nine-vertex cache. One run gave 15,046 adaptive calls and 9,466,155 fixed replies in total.
