# Two endings in the 24 branch

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the 24 reduction](red24.md), after
```text
13/9A 24/15 25/27
```
allow arbitrary prior splits of rows 0, 1 and 2 at 9 and A, and any one pattern P from
```text
empty   0708   0807   1718   1817   07081718   07081817   08071718
```
at 7 and 8. Bob wins at both of the following endings, with his answer still to be played.
```text
X   23/26 28
Y   26/23 28
```

## Row 2 already split

Use a direct threshold-four check on eleven vertices.

* At X take 56.
* At Y take 35, except when the scores of 9 and A differ by two. Then take the link from 3 to the lower one.

## Row 2 intact

Take 29. Use the [reader](term24.cpp), with the history after the displayed opening written as P, then the actual splits on 0 and 1 in order, then 23262829 or 26232829. These give 144 stages. The second string at each stage lists ordinary exits, each specifying a red move, a blue answer and a withdrawal pair as in [the six-character rule](fork213.md#how-to-read-the-tables). Use those exits first. The third string lists the remaining red moves. Split any listed opening of rows 0 and 1 and use the new stage.

On 2A use the rule for an earlier split of row 2. Interchanging the red moves 28 and 2A gives exactly the earlier split 2A/29 with Bob to move at X or Y.

At X on 16 answer 14. This only occurs with P equal to 1718. The result is [the 25 branch](fork213.md#after-2324-and-red-28) after 23/24 28/29 in the notation there. The scores on 0 through 6 are 2, 2, 3, 1, minus one, minus one and minus one. Their mutual edges are all occupied except those within 3 through 6. The remaining links and scores agree as well. Exchange 0 and 1 to represent 1718 by 0708, transporting their splits.

At Y answer a listed 07 by 08 or conversely, and a listed 17 by 18 or conversely. Commute these rounds for comparison to update P. The only other moves in this group are 14 and 16 when P is 1718. Exchange 0 and 1, 4 and 7, and 6 and 8, transporting splits. Indeed 0 has links to 7 and 8, and 1 to 4 and 6. All four of 4, 6, 7 and 8 have score zero, are free to all of 3 through 8 apart from themselves and have both links to 9 and A. Thus 14 and 16 become 07 and 08, with P still 1718 up to this relabeling. Answer by the other edge of the pair and use the new stage.

On any remaining move take 2A. At X this move is 68. At Y these moves are 37, 38, 57, 58, 79 and 7A. For 57 or 58 exchange 3 and 5, which have score minus one and identical free neighborhoods outside the pair. Use the corresponding one of the sixteen additional stages. At these stages only three choices remain outside ordinary exits, all on red 08. Use the following answers and [strongly withdraw](late213.md#stronger-withdrawal) 0 and 2.

| Stage | Blue |
| --- | --- |
| 181726232829382A | 07 |
| 1817090A262328297A2A | 3A |
| 18170A0926232829792A | 59 |

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 term24.cpp -o "$work/check"
"$work/check"
```
Use [the verification rules](fork213.md#verification), clearing the open cache between the ordinary exits and the threshold-four tests. One run gave 5,066 ordinary exits and 291 further tests, comprising three strong withdrawals and 288 direct checks, with 1,386,674 open entries, 2,800,207 calls and 389,539 fixed replies.
