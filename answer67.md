# The move 24 after 46/12 and 67 on nineteen

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game](win18.md#1-scores) for [Erdős 778(iii)](https://www.erdosproblems.com/778). On nineteen vertices with no earlier reservations, **Bob wins after**
```text
01/02 13/14 03/23 15/45 46/12 67/24
```
This closes the [remaining 67 branch](linked19.md) at this order.

## The four links

The scores from 0 to 7 are $1,1,-4,1,-2,0,2,1$. Withdraw 24, writing $X$ for its sum. Split the two free crossings to every common neighbor. This leaves 04, 34, 25 and 26 as links. Keep $X$ at most minus six by getting at least two links in blue. Since final scores are even, at least one of the pair scores at most minus four. Thus we require the bound of four at the other vertices except for disjoint pairs with nonpositive sum. Such a pair covers its own maximum. Use [interleaving and spare moves](win18.md#1-scores) throughout.

The remaining seventeen have occupied edges
```text
01 03 13 15 67
```
Write $H$ for this set. We use holes counting as red, including all their contributions. With at most five such holes of maximum degree at most three on seventeen and Alice next, Bob attains the required bound. After the next red move take a fresh pair, meaning that Bob joins two untouched vertices in blue, withdraws them and splits all their crossings. Their sum is minus two. Apply [the six-edge theorem](three15.md) on fifteen.

We also use games with one initial unit at each vertex in addition to the holes. Here a fresh pair has sum zero. With two holes on fourteen and Alice next, take a fresh pair after the next red. On the twelve concede a fourth edge disjoint from all three and use [the four-hole theorem](holes19.md). The maximum degree is at most three and the extra component excludes both forbidden shapes.

## If Alice plays 26 first

Answer **25**. Withdraw 15 with sum zero, splitting all double crossings, including 16 with 56. This leaves 05 and 35. Vertex 6 has score three. Keep 06, 36 and 68 with 8 fresh. Split its ten remaining free spokes in pairs. Set aside these seven moves together,
```text
04 34 05 35 06 36 68
```
On the fourteen left after removing 24, 15 and 6 only 03 is occupied. Consider the first move on these fourteen or in the seven moves.

* If Alice takes a clique edge, take 04 and finish the other six set-aside moves separately.
* If she takes a set-aside move, let $i$ be its endpoint in 0,3 or use 0 on 68. Write $j$ for the other of 0,3. Answer $j5$ if her move met 5 and $j4$ otherwise. Add the still free $i8$ to the five remaining set-aside moves.

In both cases Bob can ensure one blue incidence at each of 0,3,4,5,6 among the set-aside moves including the reply and the possible extra edge. This is the eight-case check below. It preserves the two pair sums and bounds 6 by four. At 0 and 3 the three moves each cost at most one, plus one at $i$ if the extra edge was added. Vertex 7 has one point from 67 and the others have at most one from their spoke to 6. Thus there are two holes on fourteen, 03 and either the first red or the extra edge, with one unit everywhere. Apply the result above.

## On every other first move take 26

The other three links have clique endpoints 0,3,5. We need one of them blue. Charging one point each for those links, all scores on the seventeen equal the red degrees in $H$ and any further red clique edges, less two at 1. Whenever we simply charge the three links, split two and concede the third.

If the first red was one of these links, split the remaining two. The result on seventeen applies immediately.

If the first red was a clique edge meeting 1, remove 1 with score two, splitting its twelve free spokes. On the sixteen there are two disjoint holes 03 and 67. Charge a unit at every vertex, using the spoke to 1 where available and the actual red contribution otherwise. At 0 and 3 keep the links 04 and 34 **in place** of the unit and concede 25. On the next red inside the sixteen take a fresh pair. Apply [the two-link theorem](diamond19.md) to the fourteen, as the three holes have maximum degree two and both link endpoints are incident. If the links open before the clique move split them and use the same theorem with that split already made.

Otherwise call the first clique edge $f$. After the next clique edge $g$ take a fresh pair, leaving fifteen. Stop this rule as soon as either of the following happens.

1. Alice opens a link before $g$ or after its reply but before another clique edge. Take another link with endpoint $t$ in 0,3,5 and concede the third. We have saved two at $t$ and already had two saved at 1. We can now treat the red edge $1t$ as preplayed blue, including its contributions. Restore it to the free graph for a simulation, using a spare if the simulated strategy plays it. A blue edge held in advance can only improve the comparison. This leaves five red edges on seventeen before $g$ or six on fifteen after it. Maximum degrees are at most three and four respectively, since $f$ missed 1. Apply the corresponding theorem.
2. Alice plays a further clique edge $h$ on the fifteen while all three links are intact. There are now eight red edges, namely $H,f,g,h$. Bob moves next. Use the strategy below.

## Eight red edges on fifteen

Continue charging the three links unless otherwise indicated. Vertex 1 still has the reduction of two. The [reader](answer67.py) checks existence of the choices below.

### Maximum degree four or five

If vertex 1 has degree five, take a fresh pair, then remove 1. Its score is three and there are seven free spokes left, so split six and concede one. On the twelve this gives three holes with a unit everywhere. Concede a disjoint fourth and apply the four-hole theorem.

If a different vertex has degree five it is a link endpoint. Take that link, concede both others and remove this vertex directly. Its score is three and nine spokes are free. Split eight and concede one. The fourteen have three holes of maximum degree two occupying at least five vertices, and a unit each. After the next red take a fresh pair. The two forbidden shapes on twelve have only four vertices, so the four-hole theorem applies.

For maximum degree four choose a vertex of that degree, take a fresh pair and remove the chosen vertex. Split all eight remaining spokes. The twelve have four holes of maximum degree at most three and one unit everywhere. If a forbidden shape occurs, choose the center so that a corner has a free spoke. Reserve that spoke and one to an ordinary vertex as links in place of their units. Split the other six. Use the [corner and ordinary link extension](three15.md#a-center-of-degree-three-or-four) to obtain the bound and at least one of the two links in blue.

### Maximum degree three

Choose three centers in order 1, another vertex $i$ and an untouched vertex. Use the [three-center game](three15.md#three-centers-for-maximum-degree-at-most-two) with Bob first. The twelve remaining vertices are rows. Put every free edge at the centers on the separate board, together with the indicated optional extra edge between two rows. A mask uses bits 1,2,4 for the centers. For an internal edge it records its endpoints, and for a row its free contacts. In the table $7^k$ denotes $k$ copies of mask 7.

| Test | Center scores | Free internal edges | Ordinary rows | Rows joined by extra edge |
| --- | --- | --- | --- | --- |
| 1 | 1,1,0 | 3,5,6 | 5,6,6,6 and $7^8$ | None |
| 2 | 1,2,0 | 3,5,6 | 5,6,6 and $7^7$ | 4,7 |
| 3 | 1,2,0 | 3,5,6 | 5,5,6,6 and $7^6$ | 6,7 |
| 4 | 1,3,0 | 5,6 | 6 and $7^9$ | 4,5 |
| 5 | 1,2,0 | 5,6 | 5,6,6 and $7^9$ | None |

Bob bounds all three centers by four and gets one blue at every row. Thus the three contacts at each row cost at most one, allowing one more at each end of the extra edge. This accounts also for the contacts already red. On the twelve there are four holes counting the extra edge, all charged red, with a unit everywhere. Apply the four-hole theorem.

In the one exception to this last application use test 1 with 0,3,5 all incident to the holes and all outside the centers. Keep 04 and 34 as two links, conceding 25. Charging the links even when red was already included in the calculation. Thus the two link endpoints have the required unit from the three centers but save one on their starting scores until the links are actually played. Apply [the two-link strategy from the twelve-vertex stage](diamond19.md#a-game-on-fourteen) to cover the four-cycle or triangle with a pendant edge and get at least one of the links in blue.

This proves the claim.

## Reproduction

Run with assertions enabled in addition to the checks in [the six-edge theorem](three15.md#verification).
```sh
python3 -B answer67.py
```
The [enumeration](answer67.py) checks the prefix, the eight six-move games after 26/25 by direct alternating recursion, and the reductions after the other first moves. Each choice can use the next two unused labels since all fresh vertices are interchangeable. The fresh withdrawal after $g$ can always avoid all occupied vertices and the three link endpoints. There are 135 initial moves after removing equal crossings. The reader checks 16,413 histories of $f,g,h$ allowing redundant representatives, including 24 uses of test 1 with links. The five tests use the same verified recursion as the three-center game. With separate caches they gave 108,705, 1,410,528, 3,177,447, 270,083 and 55,209 states.
