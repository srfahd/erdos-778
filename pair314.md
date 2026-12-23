# The 14 and 25 prefix in case 314

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the four-prefix reduction](triangle314.md) on eleven vertices. Bob wins after 14/9A and red 25, allowing the earlier split of row 0. Take 16. Together with [the 15 proof](fork314.md), this leaves only the red prefixes 13 plus 14 and 13 plus 23, allowing either order for the former.

## Stages

The [reader](pair314.cpp) names each stage by its history after 14/9A and omits splits. For red moves in the second string use the four-character entry giving the red move and the blue answer. Withdraw 9 and A. Prior splits remove double links that this withdrawal would split, leaving the sum on this pair and all other scores unchanged. No blue answer of this kind needs an earlier link.

The third string lists the remaining red moves. Split any indicated opening of the rows in the middle column of the following table and stay in the same stage. An earlier split may make a listed move unavailable.

| History | Split rows | Remaining choices |
| --- | --- | --- |
| 2516 | None | 26/27 |
| 25162627 | 0 | 17/18, 23/28 or 28/23 |
| 251626271718 | None | 28/23 to the transfer |
| 251626272823 | 0, 2 | 17/18 to the transfer or red 24 |
| 251626272328 | None | 78/24 |
| 2516262723287824 | 0, 2 | 13/34 |
| 25162627232878241334 | None | 36/35 |
| 251626272328782413343635 | None | 15/17 |
| 2516262723287824133436351517 | None | Red 37 |

Both transfers reach 2516262717182823 up to ordering of the last two rounds. Exchange 1 and 2, and also 3 and 4. This gives exactly stage 1516262717182823 of [the 15 proof](fork314.md#stages), allowing earlier splits of 0 and 1 there. The scores and remaining edges agree although the colors of individual occupied edges may differ.

For an ordinary withdrawal split double links to the pair and keep lone links as single moves. Concede the internal edge of the pair to red if still free. The current score sum on the pair, plus twice the indicator of its free internal edge and one per lone link, is nonpositive. This suffices if Bob wins on the nine survivors, by [interleaving](adaptive.md#1-a-stronger-game), allowing a pass if the nine-vertex test ends on red. A strong withdrawal removes 0 and 2, each with individual upper bound four, and requires a minimum at most minus four as well as a nonpositive maximum plus minimum on the nine survivors.

## Red 24 after 251626272823

First suppose row 2 is untouched. Answer 24 with 29. Split row 0 if still available and opened by Alice. On all other red moves use the following rules.

| Red move | Blue move | Pair for ordinary withdrawal |
| --- | --- | --- |
| 19 or 1A | 17 | 9A |
| 13 or 15 | 2A | 78 |
| 17 or 18 | 2A | 67 |
| Within 3 through A | 2A | 9A |

On red 2A use a strong withdrawal. First take 17 if row 0 is untouched, 37 if 09 is red and 13 if 0A is red.

If row 2 was already split when Alice took 24, exchange 9 and A throughout if necessary to put its red link at A. The position requiring a blue reply now agrees with that after 24/29 and red 2A, with precisely the current split status of 0. Use the same strong withdrawal after the same answer.

## Red 37 on the last line

Encode rows 0 and 2 by ternary digits, least significant first, with zero for untouched, one for red to 9 and two for red to A. From code zero to eight take the corresponding blue move below, then use a strong withdrawal.
```text
45 2A 29 0A 18 45 09 45 18
```

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 pair314.cpp -o "$work/check"
"$work/check"
```

The [reader](pair314.cpp) checks the partition of moves at each stage, the transfer to the 15 proof and the reorderings involving 24 and 2A. It verifies 405 ordinary withdrawals, including 99 after 24/29. It then verifies twelve strong withdrawals with the [same two recursions](fork314.md#verification) as for 15. One run recorded 1,354,356 and 26,825 open cache entries, 11,887,962 calls and 310,824 fixed replies.
