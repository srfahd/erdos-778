# Early rounds on eight vertices after 38

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position after 38](pressure38.md). Bob plays next. A low move is one of the eighteen free edges incident with 3, 5 or 6. The other 23 edges form a board on eight vertices. A round on the eight consists of a blue move on this board and a red reply there.

Call a blue move on the eight early if any low move remains at the time. The six edges on the eight at vertex 4 are 14, 24, 47, 48, 49 and 4A.

**Proposition.** Alice has one strategy forcing a strictly positive sum of the extremes whenever Bob makes at most two early moves or all his early moves meet 4. He need not choose between these conditions in advance. Alice answers each blue low move at the same low vertex and each early move on the eight on that board. Afterwards play on the eight is unrestricted.

In particular, a winning Bob strategy from this position would have to enter the eight at least three times before the low moves run out on some play, with at least one of these early moves missing 4. The proposition leaves open whether such a strategy exists.

## The first round on the eight

Before the first round on the eight, describe a low position by the colors and free moves in three rows of six edges each, at vertices 3, 5 and 6. Each row has equally many moves of the two colors. The following moves on the eight are candidates for the first round, written blue then red. Allow all images under the three independent permutations
```math
 (1\ 2),\qquad (7\ 8)(3\ 5),\qquad (9\ A).
```
They preserve both scores and free edges at the start. In particular swapping 7 and 8 also exchanges the two low rows at 3 and 5.

| Blue | Red | Profiles | Second rounds |
| --- | --- | ---: | ---: |
| 79 | 7A | 480 | 251 |
| 14 | 24 | 314 | 338 |
| 07 | 17 | 610 | 320 |
| 17 | 14 | 610 | 266 |
| 47 | 14 | 610 | 258 |
| 78 | 14 | 398 | 220 |
| 09 | 19 | 660 | 323 |
| 19 | 29 | 518 | 316 |
| 49 | 4A | 314 | 260 |
| 14 | 47 | 610 | 257 |
| 19 | 1A | 518 | 288 |

The choice of line and image may depend on the low position as well as the blue move. To justify a choice at that position, apply the first round now and require a win allowing a second early round and, where applicable, a third. Since low moves use disjoint edges from those in the first round, we can compute the required information for **all** low positions by applying the indicated round at the beginning.

## The second round on the eight

For each line the [reader](early38.cpp) applies [the single-round recursion](once38.md#the-order-of-play) with 21 edges left on the eight. At each of the $141^3$ low positions it keeps both a set of certified second rounds and a bit for when the second round is pending.

* With a specified second round already played, first check every blue low move. Take the union of the sets of second rounds over red responses in the same row. Intersect these unions over blue choices. If both blue moves on the eight met 4 and low moves remain, apply the additional test below before using this set in any earlier position.
* At exhaustion each low vertex scores minus two. Compute the eight other scores including the first round and the completed low rows. To share work, sort within 12, 78 and 9A only when the corresponding transposition preserves the **remaining** graph on the eight. The number of resulting profiles is in the table. Transport the ordered moves of the second round under the same permutation, apply them and test for an Alice win with Bob next on the last 19 edges.
* For the pending bit require every blue opening of the second round to have at least one certified red answer. Also require a red reply preserving the bit in the same low row for every blue low move. This latter requirement is vacuous at exhaustion.

The open test on 19 edges is [the same commitment calculation](once38.md#testing-an-opening-pair) with the recursion restricted to seven candidate red replies by priority. It still tries all responses for immediate commitment and covers every blue move. With Bob next, Alice can commit to reaching $t$ at one vertex or $2t-2$ in sum on two vertices, requiring all others to reach $2-t$, for $t$ equal to four, six or eight. The reader can play up to four further rounds before commitment. The cache uses every score and edge, with one bit to distinguish tests starting on 19 or 17 edges. The starting size and number of remaining moves determine the depth. The last column of the table counts certified ordered second rounds when no low move has yet been played. In every line the pending bit there is true.

## An optional third round at 4

If the first blue on the eight meets 4, every permitted reply in the table meets 4 too. This leaves four of the six edges. At each low position keep six more bits, one per coloring of these four edges with two blue and two red. A bit certifies that Alice wins with those colors already assigned and Bob confined to low moves until exhaustion. For each bit use the same union over same-row red responses and intersection over blue low moves. At exhaustion apply that coloring in the original labels without sorting, then check the remaining 17 edges by the same commitment calculation, allowing ten recursive candidates in place of seven.

Here is the additional test, implemented by `protect`. While low moves remain, if the second blue on the eight also meets 4, retain only second rounds in which the reply meets 4. Two edges at 4 would then remain. Require both bits for completing these edges with opposite colors, keeping the proposed second round fixed. Thus on a third early move at 4 Alice can take the last edge there and use the corresponding bit. No fourth early move at 4 is possible. If Bob plays a low move instead, the intersection already uses sets that have passed the additional test wherever required. Induction therefore works without knowing the time of the third round. At low exhaustion there is no restriction on any subsequent blue move and the 19-edge test suffices.

## Before the first round

Whenever the pending bit holds at a low position for a given line, mark the blue opening of that line at that position. Do this also for each image, transforming **both** the low position and the opening. The corresponding red response is the image of the response on that line. The reader transforms every ternary digit of the three rows, preserving colors and sending its two endpoints to their images.

There are 1,285,052 low positions where all 23 blue openings are marked. Use a last recursion on the low moves. Require that every opening be marked now, and that for every blue low move some red reply in its row preserves the recursive condition. At exhaustion only the marks are needed. This handles the first round whenever Bob chooses to play it, including after all low moves. The initial position passes.

Run with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 early38.cpp -o "$work/check"
"$work/check"
```
One run used 548,734 fixed replies and visited 166,975 positions in the last recursion.
