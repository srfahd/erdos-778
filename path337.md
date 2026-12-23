# Bob wins case 337

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Work in [the third star stage](lowstar.md) $R_3$ with center 0, positives 1 through 3, negatives 4 through 8 and fresh leaves 9 and A. There is already a red edge 12. Suppose Alice now plays 39, joining the third positive to a fresh leaf. **Bob wins after blue 9A against all continuations.**

## Seven stages

A row $i$ consists of the two links from $i$ to 9 and A. Row 3 is incomplete because Alice took 39. In each stage Bob can split certain other rows while waiting. On either link of such a row he takes the other link and stays in the same stage. The first column below numbers the stages, and the next two columns give these rows and the red/blue moves leading to the next stage. Every other red choice has an exit to a nine-vertex game as described below.

| Stage | Rows to split | Continue on | Red choices with exits before any splits |
| --- | --- | --- | ---: |
| 0 | 0,1,2 | 13/15 | 36 |
| 1 | 0,1,2,5 | 35/36 | 33 |
| 2 | 0,1 | 16/17 | 35 |
| 3 | 0,1 | 37/38 | 33 |
| 4 | 0,1 | 18/14 | 31 |
| 5 | 0,1 | 34/3A | 29 |
| 6 | 0,1 | 23/24 | 27 |

In stage 0 the red move 23 also continues the path. Exchange 1 and 2 throughout, including any earlier split rows. This preserves the set of allowable prefixes.

## Exits

If Alice opens any other complete row, Bob takes 3A in stages 0 through 5, and 23 in stage 6. On 3A itself or on any edge within 0 through 8 that leaves the path, use the corresponding four-character entry in the array `exits` in the [checker](path337.cpp). The first two characters are the red move and the last two are Bob's blue answer.

On each of these exits withdraw 9 and A. Their internal edge is already blue. Split all remaining complete rows, keeping each lone link as a single move on its surviving endpoint. The current score sum on 9 and A plus the number of lone links is nonpositive. This bounds their final sum even if all the lone links are red. It suffices to win the comparison on the remaining nine vertices, by [interleaving](adaptive.md#1-a-stronger-game).

The checker tests these exits before any earlier splits. Each earlier split had added zero at its row vertex and zero to the sum on 9 and A. It has removed two links that would otherwise be split in the withdrawal. Neither the path nor the exit replies use a link in any complete row. Thus every exit still available has the same reduced game and bound. Some openings of rows 2 or 5 may have become unavailable.

## When the path ends

After the last continuation 23/24, vertex 3 has no free edge and its score is four. Each of 0 and 1 has score two and at most two free edges. Therefore **withdraw 0 and 1**, splitting their double links and retaining each lone link as before. Their internal edge is already occupied. This time their sum need not be nonpositive. Neither can exceed four even if all its remaining edges are red. Vertex 3 ensures that the maximum on the other nine is at least four, so adding 0 and 1 cannot increase that maximum or raise the minimum.

The reduced game may now depend on which rows were split earlier and in which direction. For each of 0, 1, 2 and 5 allow an untouched row or either split, giving 81 possibilities. These earlier moves commute with the path for purposes of computing the current scores and free edges.

## Verification

Run the following with assertions enabled in the repository root.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 path337.cpp -o "$work/check"
"$work/check"
```

The [checker](path337.cpp) verifies coverage at every stage, the two withdrawal criteria and the single moves detected by parity. It uses [the fresh-row recursion](freshrow.md#verification) for the 224 exits. For the 81 endings the same recursion has an extra rejection test. It can abandon a candidate after a red move if Red can protect a floor of minus two everywhere using the fixed-margin check with signs reversed. Vertex 3 is already at four. This test never certifies a win. Positive returns require the same stopping criteria or verified replies to all red moves.

One run recorded 1,471,971 entries on exits and 73,474 on endings, with 9,927,932 calls and 1,480,575 fixed replies in total. The result concerns this class of first red edge in $R_3$.
