# The 1A reply and the end of case 317

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [case 317](path317.md) on eleven vertices Bob wins after 19/9A against every continuation. The 13 and 14 branches use [the new answer to 46](endchain.md) and [the transfer from 14](second317.md). This note handles the remaining branch 1A, with any earlier splits at rows 0, 2 and 3. As before a row at a vertex consists of its two links to 9 and A.

## The path

Answer 1A by 14 and consider the following continuation. Its six stages start just after 1A/14 and after each of the five subsequent rounds shown.
```text
19/9A 1A/14   24/25 15/16 26/27 17/18 28/23
```
At any stage split a row opened by Alice at 0, 2 or 3 and stay in the same stage. Among red moves on vertices 0 through 8, take the indicated blue answer from `inside` in the [reader](leaf317.cpp) and withdraw 9 and A as in [the earlier calculation](path317.md#two-withdrawals). An earlier split leaves the sum on 9 and A and the score of its row vertex unchanged. Thus it deletes a double link that would be split anyway. All these blue answers stay within 0 through 8.

There is exactly one red move within 0 through 8 at each stage outside `inside`. For the first five stages it is the next red move of the path. Answer as shown and continue. At the sixth it is 13, handled below.

## Opening a row from 4 through 8

At first all five of these rows are untouched. For the other rows use digits zero for untouched, one for red to 9 and two for red to A. Read the digits on rows 0, 2, 3 as a ternary code, least significant digit first. The code ranges from 0 to 26.

While 4 is untouched there is just one exception to immediate withdrawal on opening such a row, up to exchange of 9 and A. In the first stage, with rows 2 and 3 both red to A and row 0 untouched, answer red 49 with 4A and stay in the first stage. Thereafter 4 is split and the only further optional split is at 0. Include a fourth ternary digit for row 4, with weight 27. The possible codes are 51, 52, 53 and their images 66, 68, 67 under exchange of 9 and A. This exchange preserves the occupied edges and scores before any splits since both 19 and 1A are red and 9A blue.

In the table `crossing` use the 33 strings of the relevant stage in increasing order of code. For red to A exchange 9 and A first, including in the code and in the interpretation of the reply. Each string gives four characters per row starting at 4 if untouched and 5 otherwise, through 8 in order. The first two give the blue move. The final two name the pair to withdraw, with 44 reserved for the single exception above.

* For a pair other than 01, set aside its own edge if free, conceding it to red. Split double links to the pair and keep lone links as single moves on their surviving endpoints. The pair's current score sum plus twice the indicator of its free internal edge plus the number of lone links is nonpositive. This bounds the pair's final sum. It suffices to win the comparison on the remaining nine vertices. Concessions and pairings use [ordinary interleaving](adaptive.md#1-a-stronger-game), including a possible pass if the nine-vertex game ends on red.
* For 01 both individual scores have upper bounds of four. Use the same rule for links and require nonpositive maximum plus minimum and a minimum at most minus four on the nine survivors.

## Last red 13

Read the two characters of `lastBlue` for the current code starting at zero. Codes 0 through 26 come first. If row 4 is split, put its red link to 9 by exchanging 9 and A when necessary. Use the last three entries for codes 51, 52 and 53. Withdraw 0 and 2, which have individual upper bounds of four, and use the same stronger test as for 01.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 leaf317.cpp -o "$work/check"
"$work/check"
```

The [reader](leaf317.cpp) verifies the partition of moves at each stage and the legality of all table entries. It checks 120 internal exits and 932 ordinary withdrawals from the crossing table, including 914 with a free internal edge. There are also 21 stronger withdrawals from the table and one exceptional split. Thus all $6(27\cdot5+6\cdot4)=954$ entries are accounted for. The last red 13 gives 30 more stronger withdrawals. The checks use [the fresh-row recursion](freshrow.md#verification) for ordinary exits, then clear the open cache and use [the stricter recursion](chain317.md#verification) for the other calculations. One run recorded 3,524,316 and 53,841 entries in these caches, 32,453,498 calls and 255,141 fixed replies.
