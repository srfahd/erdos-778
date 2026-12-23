# An adaptive last reply in case 317

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the third star stage](lowstar.md) $R_3$ on eleven vertices with center 0, positives 1 through 3, negatives 4 through 8 and fresh leaves 9 and A. Edge 12 is already red. Suppose Alice plays 19. Take 9A blue. A row is the two links of a vertex to 9 and A.

**Reduction.** Split any openings of rows 0, 2 and 3. On the first other red move Bob can win against arbitrary subsequent play except for the following moves, left open here.
```text
13 14 15 16 17 18 1A
```
The five moves 14 through 18 are equivalent. In particular 31 of the 44 immediate moves have an unconditional win, six continue the splitting rule, and seven are open.

## First choices

* On 23 take 25. Relabel $1,2,3$ as $3,1,2$ respectively. This is precisely [case 337 after 39/9A 13/15](path337.md). The earlier splits are allowed since their rows now have labels 0, 1 and 2.
* On a move between vertices 3 through 8 take 13. On any opening of rows 4 through 8 take 1A. Use the ordinary withdrawal below.
* On a move from 2 to a negative, label that negative 4. Follow the path beginning with 24 below.

## The path

The first five stages of the path are
```text
24/25 15/16 26/27 17/18 28/23
```
Call the position after 28/23 the fork. While following this path and at the fork continue splitting rows 0 and 2 on demand, staying at the same stage. Row 3 is now treated just like rows 4 through 8.

On a move between vertices 3 through 8 take 13. On the opening of a row from 3 through 8 take 1A. For any other deviation before the fork use the corresponding four-character red/blue item of `special` in the [checker](path317.cpp), at index the number of completed stages starting with 24/25. All of these deviations use the ordinary withdrawal.

## At the fork

Three additional red choices are now possible, 13, 14 and 1A. The following rules neglect no earlier split.

**On 13 or 14** take the other. Continue splitting rows 0 and 2. On any move between vertices 3 through 8 or opening of a row from 3 through 8, take 1A and use the ordinary withdrawal. On red 1A use the final calculation below.

**On 1A** examine the earlier splits. Call the pattern exceptional when row 3 and exactly one of rows 0 and 2 have split, both with the red link to the same endpoint of 9A. In this pattern take 13. Otherwise take 14.

* On any move between vertices 3 through 8 take the remaining one of 13 and 14, with the ordinary withdrawal.
* If Bob took 14, keep splitting rows 0, 2 and 3 whenever the resulting pattern still would not be exceptional. No further split is prescribed if Bob took 13.
* Use the final calculation on any other move. This includes an opening for which splitting would give the exceptional pattern, and a red move on the remaining one of 13 and 14.

## Two withdrawals

For an **ordinary withdrawal**, remove 9 and A. Their internal edge is already played. For each survivor with two free links to this pair split them by [interleaving](adaptive.md#1-a-stronger-game), and keep a lone link as a single move on its surviving endpoint. The current score sum on 9 and A plus the number of singles is nonpositive. An earlier split adds zero to that sum and zero at its row vertex. It removes links which would otherwise be split in the withdrawal, and no ordinary blue reply uses a link of an earlier split. Thus any ordinary exit still available has the same reduced game as with no earlier splits. It suffices to win on those nine survivors.

For the **final calculation**, instead seek a blue reply after which to remove **0 and 2**. Their mutual edge is already played. Use the same rule for free links. Each of these two vertices can finish at most four, even giving all its remaining edges to red. On the other nine vertices require that the sum of maximum and minimum be nonpositive and that the minimum be at most minus four. This covers both removed vertices.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 path317.cpp -o "$work/check"
"$work/check"
```

The [checker](path317.cpp) verifies coverage at the initial position, the five stages through the fork, and the four positions following 13/14, 14/13, 1A/14 and 1A/13. It checks the ordinary withdrawals using [the fresh-row recursion](freshrow.md#verification). The initial reduction to 337 uses the [separate proof](path337.md#verification).

For the final calculation it includes all 27 possible statuses of the three rows 0, 2 and 3, each untouched or split in either direction. A split can be inserted earlier for score and legality calculations since its links are disjoint from all moves of the path and the three fork choices. In particular the 1A/14 case is only used with a nonexceptional pattern. The code checks the transitions to the final calculation when a further split would become exceptional. Such a red link may then require an immediate blue move elsewhere.

The final search uses a separate open cache, accepting only a bound using the worst remaining red moves with the maximum increased to at least four, or threshold four with a low witness, or verified replies to all red moves. A rejection test checks for a red strategy with a floor of minus two, as in the 337 calculation.

One run checked 272 ordinary exits and 367 final calculations, trying 2,302 blue moves for the latter. The two open caches had 587,635 and 2,296,995 entries. Totals were 8,886,317 calls and 5,622,066 fixed replies.
