# The 14 and 15 prefix in case 314

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the four-prefix reduction](triangle314.md) on eleven vertices. Bob wins after 14/9A and red 15, with or without the earlier split of row 0. Take 16.

## Stages

The [reader](fork314.cpp) names each stage by its history after 14/9A, with splits omitted. For red moves in the second string use the four-character entry giving the red move and the blue answer. Withdraw 9 and A. The third string lists the remaining red moves. Split any indicated opening of the rows in the middle column of the following table and stay in the same stage. When the second string includes a link, use its answer if the link is still available. Prior splits remove double links that this withdrawal would split and do not change the sum at 9 and A or any other score. No such blue answer needs a link to this pair.

| History | Split rows | Remaining choices |
| --- | --- | --- |
| 1516 | 0 | 13/17 or 26/27 |
| 15161317 | None | 67/18 up to symmetry |
| 151613176718 | 0, 1 | Red 23 as below |
| 15162627 | None | 17/18 |
| 151626271718 | 0, 1 | Early red 13 or 28/23 |
| 1516262717182823 | 0, 1, 2 | Late red 13 or 24/25 or 25/24 |
| 1516262717181319891A | 0 | Red 23 as below |
| 15162627171813198A1A | 0 | Red 23 as below |

In the second row answer **each** of 67, 68 and 78 with 18. Now 6, 7 and 8 all have a negative spoke and a blue link to 1. Permute them to make Alice's edge 67. Earlier splits can only have used row 0. For the sixth row, after 24/25 or 25/24 exchange 1 with 2, and also 4 with 5 in the second case. The position agrees with the last stage of [the triangle proof](triangle314.md#triangle-12-14-24), which allows arbitrary earlier splits at 0, 1 and 2. The checker verifies both identifications with the triangle.

For ordinary withdrawals, split double links to the withdrawn pair and keep lone links as single moves on the survivors. Concede the internal edge of the pair to red if still free. Its score sum is bounded by the current sum plus two for a free internal edge and one per lone link. This is nonpositive. Use [interleaving](adaptive.md#1-a-stronger-game), with a pass available if the nine-vertex test ends on red. A **strong withdrawal** instead removes 0 and 1, each with individual upper bound four, and requires a minimum at most minus four as well as a nonpositive maximum plus minimum on the nine survivors.

In the third row, on 23 take 68 unless exactly one of rows 0 and 1 is split. In that case take the edge from 8 to the lower of 9 and A by current score. Use a strong withdrawal.

## When Alice plays 13

Encode the earlier splits on rows 0, 1 and 2 as ternary digits, least significant first. Use zero for untouched, one for red to 9 and two for red to A. In the early case row 2 is untouched.

* In the early case set aside codes 0, 1 and 2. In the late case also set aside 9, 11, 18 and 19.
* For every code still included take the two-character blue entry for that code in `early` or `late`, indexing from zero. Use a strong withdrawal.
* For the codes set aside ignore their entries. Exchange 9 with A throughout if the code is 1, 9 or 19, changing it to 2, 18 or 11 respectively. Both labels had exactly the same role before the splits. Answer 13 with 19.

### Early 13 followed by 19

The code is now 0 or 2. For all red moves in the corresponding string of `withdrawEarly`, take 1A. The first two characters of each item give the red move, the last two the pair to withdraw by the ordinary rule.

On red 1A use 09 at code 0 or 23 at code 2 and a strong withdrawal. All remaining moves require code 0. On 09 take 28 and on 0A take 09, again with strong withdrawals. On 89 or 8A take 1A and use the last two rows of the stages table.

In either of these last two rows, on red 23 take 24. If row 0 is still untouched withdraw the endpoints of Alice's earlier 89 or 8A. Otherwise withdraw 8 together with the vertex of 9 and A whose link to 0 was red. These are ordinary withdrawals.

### Late 13 followed by 19

On red within 3 through A take 1A and use threshold two or four on all eleven vertices. For code 0 also take 1A against 09 and 29, continuing adaptively on eleven. On all other red moves take the answer below and use a strong withdrawal.

| Code | Answer |
| --- | --- |
| 0 or 11 | 89 |
| 2 | 89 on 29, otherwise 29 |
| 18 | 89 on 09, otherwise 09 |

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 fork314.cpp -o "$work/check"
"$work/check"
```

The [reader](fork314.cpp) checks the stage partitions, the subsequent replies and the triangle transfers. It verifies 338 ordinary and 57 strong withdrawals. The ordinary and strong tests and the eleven-vertex recursion are as in [the final 13 proof in case 317](endchain.md#verification), with disjoint keys of 91 and 122 bits for the latter two. One run recorded 688,965 and 271,939 open cache entries, 6,503,714 calls and 421,815 fixed replies.
