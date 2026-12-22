# Two more branches after 17/57

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [order-eighteen reduction](pad18.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778).

**Proposition.** After `01/02 13/14 03/23 15/45 46/16 17/57` Bob can win on 48 by taking 68, and on 58 by taking 78. The same holds with any fresh vertex in place of 8. This avoids the [marked triangle](linkmark.md).

## Five types of move

Withdraw 46 and 57. Each sum is minus one. Concede 47 and split 56 with 67. Split both edges from each withdrawn pair to each common free neighbor. No unmatched edge remains. The free graph is a clique on fourteen minus 01, 02, 03, 13 and 23. The only nonzero scores on it are 1, 2, −2 and 1 at 0,1,2,3 respectively. In particular 8 is fresh again. Interchange 0 and 3 and permute the ten fresh vertices. The 86 free edges fall into the following five types.

* On 12 take 18 and withdraw 02, splitting the crossings. This leaves 13 and 18 occupied and scores 2, 1, −1 at 1, 3, 8. Use the [marked twelve after a split spoke round](win16.md#2-stopping-at-the-interrupted-star).
* On 18 take 2B. This is [position O](early18.md), since the withdrawals of 46 and 57 have the same effect.
* On 28 take 12. This is the fourteen-vertex position of [the four-link strategy](fourlinks.md#arriving-at-four-links).
* On 89 take 2B. Withdraw 2B with sum minus four. Split its crossings to common free neighbors and split the two links to 0 and 3. This leaves twelve with a triangle and one disjoint hole, and scores bounded by the hole degrees. On Alice's next clique move take two untouched vertices, join them in blue and withdraw them with their crossing splits. The [first table on ten](fourlinks.md#two-tables-on-ten) applies to the triangle and two further holes.
* On 08 take 2B and use the next section.

## Changing the corner

Use the labeling of [the 18 branch](early18.md#the-64-available-moves), sending 1,0,3,8 to 0,1,2,3. Write $X$ for the sum at 2B and split all its crossings to common free neighbors. The clique on twelve lacks 01, 02, 12 and 13. The remaining links are $1X,2X$. The score at $X$ is minus four, with 2, 2, 1, 1 on 0,1,2,3 and zero elsewhere. Call this U.

Use [the 35 terminal rows](reply48.py) with the same tests and conventions as in [the earlier checker](early18.py), including the exact auxiliary game, now on at most six moves. Permute the untouched vertices. In U use these five exceptions to the terminal rows.

| Alice | Bob | Continuation |
| --- | --- | --- |
| 03 | $2X$ | R of the 18 branch |
| $1X$ | $2X$ | L of that branch after interchanging 0 and 1 |
| 14 | 15 | V |
| $2X$ | $1X$ | W |
| 23 | $2X$ | T |

V and W cover all 62 moves. In T only 03 lies outside the table. On that move the entire state equals [the last choice in R](early18.md#the-last-choice-in-r) after Alice's 23 and before Bob replies. Therefore answer 45 and use the same test. In all cases use [interleaving](win16.md#1-a-marked-game-on-twelve-vertices-suffices). Run `python3 -B reply48.py`, plus the tests referenced in the earlier notes.

Together with [the 18 branch](early18.md) and [the 28 branch](reply13.md#consequence), this removes every use of W10 or D10 below 17/57. The only remaining uses of W10 in [the 46 table](reply46two.txt) are 19 and 49 after 27/78.
