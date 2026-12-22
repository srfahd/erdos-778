# The two linked corners in the four-link game

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use [the four-link strategy](fourlinks.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778), in its **new labels** after 8B/0B.

**Proposition.** Bob wins against **13 and 23** in branch A. These are 18 and 38 in the original labels.

Here the twelve-clique has holes 01, 02, 12, 34. Two links $1X,2X$ are free. The sum $X$ is minus four, and vertices 1,2,3,4 have scores 1,1,3,1. The others have score zero. The permutation exchanging 1 and 2 preserves this entire position, so it suffices to handle 13.

## Answer 13 by 23

In the resulting position on 62 moves permute the seven untouched vertices 5 through 11. Use the following replies, consulting the dash rows of [the table](reply13.py) on the seven remaining types.

| Red | Blue | Continuation |
| --- | --- | --- |
| $2X$ | $1X$ | L from [the first corner](reply03.md), exchanging 0 and 2 |
| 03 | 35 | S from the first corner, exchanging 1 and 2 |
| 04 | 56 | E1 |
| 24 | 56 | E2 |
| 05 | $1X$ | R rows of the table |

For the first two rows the checker compares the full positions after the exchanges, including the score at every vertex, the sum $X$, all holes and the remaining links. In particular S still has both links free. For the last row use the R rows on all 60 remaining moves, permuting only the six untouched vertices 6 through 11.

The 23 terminal rows use the [same format and checker](reply03.py) as for 03. After their specified blue reply withdraw the listed pair. Reserve the test edges on the remaining ten according to the given images. Split the indicated types, conceding a single edge when the block has only two characters. For example XPPP splits a link between the two sum coordinates with the internal edge of the newly withdrawn pair. Split the remaining edges by equal type. The resulting bounds are zero on the new sum, minus four on $X$ and three on every test vertex. The [interleaving rule](win16.md#1-a-marked-game-on-twelve-vertices-suffices) permits a concession or the end of an odd component.

## E1 and E2

In each case withdraw 5 and 6 after the blue reply. Their sum is minus two and both crossings to every other vertex are free. Split each such pair. Split $1X$ with $2X$, preserving the sum at $X$. The remaining ten have holes 01, 02, 12, 13, 23, 34 and one more edge, 04 in E1 or 24 in E2. Alice plays next.

After the splits each vertex has score bounded by its number of holes except 0 and 2 where two can be subtracted. Thus the current bound plus free degree in the ten is nine except at 0 and 2 where it is seven. To bound all final scores by three Bob needs two blue incidences at 0 and 2 and three at the other eight vertices. This suffices by [the withdrawn-pair argument](fourlinks.md#arriving-at-four-links).

The [driver](elinks.cpp) uses the [direct recursion](tenof12.md#direct-verification) with [fixed storage](first18.md#verification). Relabel the five unused vertices of the ten as 5 through 9. There are 38 free moves. Run with assertions enabled.

```sh
python3 -B reply03.py
python3 -B reply13.py
work=$(mktemp -d)
c++ -O3 -std=c++17 elinks.cpp -o "$work/check"
"$work/check"
```

Both tests must report verified. One run checked 83,683,393 replies with 3,920,094 cache misses through E2, then 96,812,131 replies with 4,521,688 misses cumulatively through E1.

## Consequence

Together with [the first corner](reply03.md) and [the other four-link cases](fourlinks.md), this proves a win for Bob in the entire **17/57 28/12** branch after 46/16, independently of W10 and D10. The other branches of the 46 table require separate arguments.
