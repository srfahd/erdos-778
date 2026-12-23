# Three rows after an early 1A in case 317

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider the [third star stage](lowstar.md) on eleven vertices with center 0, positives 1 through 3, negatives 4 through 8, fresh leaves 9 and A, and edge 12 already red. A row is the pair of links to 9 and A. Continue [case 317](path317.md) with
```text
19/9A 13/14
```
allowing the earlier splits on rows 0, 2 and 3.

**Reduction.** Bob has a policy in this branch for which any red win must pass through the following further moves, up to the relabelings and splits below.
```text
15/16 46/23 1A/17
```
At that point Alice must open a row at 7 or 8, or open the second of the rows at 4 and 6. Other moves have winning replies for Bob, apart from splits returning to the same stage. The assertion concerns the 13 branch of 317. The earlier red moves 14 and 1A in place of 13 are separate cases.

## Reading the stages

The [checker](chain317.cpp) gives each stage by its history after 13/14. For every red move in its second string use the four-character entry giving the red move and the blue answer. Withdraw 9 and A immediately as in [the ordinary withdrawal](path317.md#two-withdrawals). Every earlier split contributes zero at its row vertex and zero to the sum on this pair. It removes two links which would otherwise be split in the withdrawal. The ordinary answers never need either link of such a split.

The third string lists the other red choices exactly. Among them split any indicated row at 0, 2, 3 or 4 and stay in the same stage. In particular at the beginning of this branch split all four of those rows when opened. The table below describes the remaining choices, omitting the splits. The three rows marked with a group number lead to the final calculation.

| History | Continue or finish |
| --- | --- |
| Empty | 15/16 or 24/25 up to symmetry |
| 1516 | 46/23 |
| 15164623 | 17/18 up to symmetry, or 1A/17 |
| 151646231718 | 1A, group 0 |
| 151646231A17 | See below |
| 2425 | 15/16 |
| 24251516 | 17/18 up to symmetry, or 26/27 |
| 242515161718 | 68/35 |
| 2425151617186835 | 34/23 |
| 24251516171868353423 | 1A, group 1 |
| 242515162627 | 17/18 |
| 2425151626271718 | 28/23 |
| 24251516262717182823 | 1A, group 2 |

Initially a move from 1 to any of 5 through 8 can be named 15. For 34 exchange 2 and 3 to obtain 24. This exchange preserves the allowed splits. Whenever 17 represents 18 as well, the labels 7 and 8 are still interchangeable. All exchanges act on the earlier moves too.

## After 151646231A17

On red 18, exchange 7 and 8. The red and blue edge sets now coincide with those of group 0 after its last red move. Indeed the last three moves after 46/23 have become red 1A, blue 18, red 17. Use that group.

On red 59 or 5A use group 3 or 4 respectively. Still split the rows of 0, 2, 3 and 4 in the outstanding list. If 4 has already been split, the row at 6 remains open as an exception. Otherwise the first opening of 6 can also be split by exchanging 4 and 6. Both have a negative spoke, a blue edge to 1 and the edge 46 in red. Thus any one earlier split on the two can always be recorded at 4. The only other unresolved moves are the openings of 7 and 8.

## Final calculation

For each group take all 81 combinations on rows 0, 2, 3 and 4. A row is untouched or split with the red link to 9 or A, encoded respectively by 0, 1 or 2. Read this as a ternary number in the order listed, least significant digit first. The corresponding entry in `blue` gives the reply. In particular group 0 always uses 68 in its own labeling.

Remove 0 and 1 in groups 0, 1, 3 and 4, and 0 and 2 in group 2. Neither removed score can exceed four even if all its free edges become red. Split double links and keep lone links as single moves. As in [the earlier final calculation](path317.md#two-withdrawals), require both nonpositive maximum plus minimum and a minimum at most minus four on the nine survivors.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 chain317.cpp -o "$work/check"
"$work/check"
```

The [checker](chain317.cpp) verifies the partition of the legal red moves between the ordinary exits and the outstanding list at each stage. The table and symmetries above treat those lists. The ordinary checks use [the fresh-row recursion](freshrow.md#verification). For the final calculations the reader clears the open cache, uses the stronger bound, and gives priority to moves at low scores. It tests all legal red moves. A quick check of blue choices can certify a target or reuse a verified position. For deeper play it tries the three highest priority moves or all if fewer. This search restriction can miss a win, but every accepted move still has its full continuation checked.

The readers for [this branch](chain317.cpp), [its next group](second317.cpp), [its last row](leaf317.cpp), [the fork](fork314.cpp), [the triangle](triangle314.cpp), [17](pair17.cpp), [27](late27.cpp) and [78](close78.cpp) set `ORDER_19_TIES`. At equal priority they try moves in increasing order of the larger endpoint, then the smaller one. A single move has both endpoints equal. In particular the set of three moves used for deeper play is independent of the sorting library. The same rule fixes the order of the fixed-margin tests for reproducible counts.

One run checked 396 ordinary exits and 405 final calculations. The two open caches had 579,419 and 222,607 entries. There were 4,190,807 calls and 224,157 fixed replies in total.
