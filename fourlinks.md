# Four links after 17/57 28/12

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed comparison and interleaving](win16.md#1-a-marked-game-on-twelve-vertices-suffices) for [Erdős 778(iii)](https://www.erdosproblems.com/778). Consider the prefix

```text
01/02 13/14 03/23 15/45 46/16 17/57 28/12
```

**Proposition.** This entire branch on eighteen is won by Bob. Withdraw 46 and 57 as in the [original table](reply46.txt). If Alice plays 89 or 9A, with 9 and A fresh, take 2B with B fresh. After the splits below, Bob wins against **65 of the 66** first moves on each reduced board. After 8B/0B a further table covers all 64 next moves for 9A and 53 of the 64 for 89. A second table covers another seven for 89, a direct test handles one more and [the first corner](reply03.md) covers another. The [last two corners](reply13.md) finish the strategy. This result uses neither W10 nor D10.

## Arriving at four links

Use the withdrawals in [the original table](reply46.md#the-strategy-table) after 17572812. Each pair starts at minus one. Between the two pairs concede 47 and split 56 with 67. Split both edges from each pair to every common free neighbor. No unmatched edge remains. The surviving fourteen have the complete graph on 0123 occupied, together with 28. Their scores are one at 0,1,3,8 and minus two at 2. Thus the triangle $`T=\{0,1,3\}`$ can be permuted. Against 08, 09 and 29 up to symmetry, use the original replies 18, 89 and 89 and the printed withdrawals. They give Z12, Q10 and Q10 respectively, all [known wins](even14.md). The last two types are 89 and 9A.

Let $e$ be this last red edge. After 2B blue, use $X$ for the sum at 2 and B. Split their two crossings to every common free neighbor. The four unmatched edges are exactly the links from $X$ to $T$ and 8. The sum at $X$ is minus four, and our goal is to keep it at most minus four. Then one of the two odd scores is at most minus three, enough to cover any maximum of three outside the withdrawn pairs. Every withdrawn pair covers its own maximum.

Inside the twelve there are 62 free edges. The holes are the three edges of $T$ and $e$, which is disjoint from $T$. Each vertex has score equal to its hole degree, less one on $T$ and plus one at 8. The 66 moves are the 62 edges and the four links. Every time Alice plays in the clique one can add that edge to the holes and retain the same description.

## The reply 8B

On every first move except 8B, take 8B. This removes the extra point at 8 and lowers $X$ to minus five, before accounting for any red link.

* If the first move was a link at $T$, split the other two links. The sum at $X$ stays at minus four. Now all twelve scores are bounded by the hole degrees. On Alice's next clique move take two untouched vertices, join them in blue and split their crossings. Their sum is at most minus two. The remaining ten have the triangle and two further holes, one of the latter disjoint from the triangle. Use the first table below.
* If the first move was a clique edge touching $T$, this is exactly one of the two [three-link games](mixed18.md#the-64-moves). The outside endpoint either meets $e$ or misses it. Both cases are [proved](corner18.md).
* Otherwise the holes are the triangle and two edges disjoint from $T$. They may meet each other. Wait for the next move on the reduced board. If Alice plays a link, split the other two and withdraw two untouched vertices as above, taking their edge in blue immediately in answer to the link. If she takes a clique edge touching $T$, view this as a three-link game after one further red move. Use her new edge and $e$ to specify the three-link game, and the previous outside edge as the further red move. All unavailable edges, scores and the turn agree. For a further edge missing $T$, use the second table below.

## Two tables on ten

For the first table the hole graph is a triangle 01,03,13 and two more edges. All ten need three blue incidences. Use the [verified tests](first18.md) with seven holes 01,03,13,14,16,45 and the test label. The split in each row supplies one blue incidence at 1, reducing its remaining requirement to two.

| Two more holes after labeling | Split | Test |
| --- | --- | --- |
| 14 45 | 12 16 | 12 |
| 16 45 | 12 14 | 12 |
| 24 45 | 14 16 | 24 |
| 26 45 | 14 16 | 26 |

In the remaining case the twelve have a triangle and **three** other holes all disjoint from the triangle. Three links to $X$ are free and its score is minus five. Use the [corner withdrawal](corner18.md#the-new-withdrawal). Take the edge from one corner to an untouched vertex in blue, calling their sum $P$. It starts at minus one. Split their common crossings. Label the other two corners 0 and 1. The five further edges are $0P,1P,PX,0X,1X$. Each of $P,X$ needs one blue edge among these. Each of 0,1 needs four blue incidences in total, since its score is one and it has eight moves in the ten and two links. The other eight need three each.

Use the [small auxiliary game](corner18.md#a-small-auxiliary-game) with $r=1$, adding the indicated sixth edge. This provides one blue at each of $0,1,P,X$. The ten now need three blue incidences each, with holes 01, the three listed holes and the sixth edge. The table gives a relabeling to the same tests using a final split at 1 in test labels. The image column lists the new labels in order from zero through the last supported vertex. Extend these injections arbitrarily on the isolated vertices.

| Three other holes | Sixth edge | Image | Split in test labels | Test |
| --- | --- | --- | --- | --- |
| 23 45 67 | 02 | 16302745 | 01 14 | 27 |
| 23 24 56 | 02 | 3012645 | 01 14 | 12 |
| 23 24 25 | 03 | 304125 | 01 16 | 24 |
| 23 34 45 | 02 | 301452 | 01 16 | 25 |
| 23 24 34 | 02 | 45103 | 12 16 | 12 |

These are all shapes on three edges. At least three untouched vertices remain among the twelve before the corner withdrawal. All the moves can be interleaved by answering in the relevant component and using the spare move rule for the concession.

Run `python3 -B fourlinks.py` for the [checks](fourlinks.py). The earlier Z12 and Q10 reductions use [the original table](reply46.txt), and the numerical tests are those of [first18](first18.md#verification) and [corner18](corner18.md#verification).


## After 8B

Answer **8B by 0B**. Write A for the branch starting with 89 and B for that starting with 9A, as in the other three-link games. Use new labels on the twelve. The corners 0,1,3 become 0,1,2. Original 8 becomes 3. In A the extra hole is 34 and in B it is 45. The sum at $X$ is minus four, with two free links to 1,2. The scores on the clique are zero except for one each at 1 and 2, two at 3 and the two incidences of the extra hole. Alice now moves on 64 edges including the two links.

The [table at the end of the checker](fourlinks.py) gives a blue reply and a withdrawal for each covered red representative. Permute 1,2 freely, as well as 4,5 in B and the unused vertices in either case. In a row read the branch, red, blue, pair to withdraw, test number, images of test labels zero through six (through seven for test 407), and the remaining splits in four-character blocks. $P$ denotes the sum of the newly withdrawn pair. Extend the images arbitrarily on the other vertices. Reserve the 38 free edges of the indicated [first-move test](first18.md), or the 40 free edges of [0407](corner18.md) for test 407. Among all other free edges split equal unordered endpoint types using the two sum coordinates. This leaves one edge of each odd type. The indicated splits consume exactly these. The checker adds to each score bound the absolute difference in the two incidence counts for every split, an upper bound in both orientations. It verifies the limits zero at $P$ and minus four at $X$, and three at the ten after applying the test.

For example B after red 03 uses 46 blue, withdrawing 46. The row uses test 24 with images 1072385. Split 05 with $5P$, the two links to $X$ together, and 37 with 38. The last split gets one blue incidence at 3. The first gets one at 5, where the crossing from 4 is unavailable. The two score bounds on the withdrawn pairs hold even in the worse orientation.

The eleven moves in A still outside this first table are all ten remaining clique edges at 3 and the edge 04 in the new labels. In original labels these are 08, 18, 38, the seven edges from 8 to the remaining ordinary vertices and 09.

## Seven continuations

In A answer **35 by 13** in the new labels, letting 5 be any of the seven ordinary vertices. Apply the C rows of the checker. The vertices 4 and 5 are now interchangeable. Corners 1 and 2 have different roles. Permute the other six ordinary vertices freely. All 62 further moves are covered by fourteen rows. This step keeps both free links until the next red move. For instance on 23 take 03 and withdraw 01. Use test 407 after splitting 24 with 26 and the link from 2 with the link from 1, now joining $X$ to $P$. Both links at $X$ are used in a split, so the sum there stays at minus four.

## The move 04

Take 56 blue and withdraw 56 with sum minus two. Split the two crossings to each other vertex. Split the links from 1 and 2 to $X$, keeping its score at minus four. The ten remaining vertices, closing the gaps in the labels, have the following bounds before the remaining game.

| Vertex | 0 | 1 | 2 | 3 | 4 | Each other |
| --- | --- | --- | --- | --- | --- | --- |
| Score at most | 1 | 2 | 2 | 3 | 2 | 0 |
| Free degree | 6 | 7 | 7 | 8 | 7 | 9 |
| Required blue degree | 2 | 3 | 3 | 4 | 3 | 3 |

The holes are 01, 02, 12, 04 and 34. Bob can obtain the indicated degrees as second player on the 40 remaining moves, giving score at most three throughout the ten. The [driver](last04.cpp) uses the [direct verification](tenof12.md#direct-verification) with [fixed storage](first18.md#verification). Run with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 last04.cpp -o "$work/last04"
"$work/last04"
```

The run beginning with an empty cache verified 280,711,386 replies with 13,099,990 cache misses.

The three remaining moves are 03, 13 and 23 in the new labels, or **08, 18 and 38** in the original labels. The [additional table for 03](reply03.md) handles the first. The last two are interchangeable and covered by [a further table](reply13.md).
