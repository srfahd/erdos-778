# Two pending edges suffice against the diamond

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game](win18.md#1-scores) for [Erdős 778(iii)](https://www.erdosproblems.com/778). The result below closes the remaining [78 branch after 24](holes19.md#the-move-24-on-nineteen). For the rest of the proof see [order nineteen](win19.md).

## A game on fourteen

Start with fourteen vertices and three red edges of maximum degree at most two, counting their contributions. Add a unit at every vertex except two **distinct vertices incident to the red graph**. Give each of these two a link to a common exterior vertex. A link is a separate move, contributing one or minus one at each end as usual. Alice plays next.

**Theorem.** Bob can obtain at least one of the two links in blue and ensure that each of the fourteen vertices finishes at most at four, apart from disjoint pairs whose individual sums are nonpositive.

Until instructed otherwise, split the two links. In particular if Alice opens one, take the other. We can charge one at every vertex for the initial unit or its link. A link already taken in blue saves two at its vertex. When a pair is withdrawn split its crossings to every common free neighbor. Always use [interleaving](win18.md#1-scores).

After a fourth red clique edge, take two untouched vertices, join them in blue and withdraw them. Their sum is zero. This leaves twelve vertices with four red edges of maximum degree at most three. Apply [the four-hole argument](holes19.md), with the following extension.

* With maximum degree at most two take a fresh pair after the next red clique edge unless the five red edges form a diamond.
* With maximum degree three use the spoke rule there. Even if the fourth edge gave a triangle with a pendant edge, all cases with $k\ge1$ spoke splits still apply. In fact the fourth edge $e$ in the star notation now meets none of the eight free spokes, so the clean-pair argument holds. In the $k=1$ five-hole reduction the unused vertex of the path still excludes a diamond. For $k=0$ again take a fresh pair unless the five edges form a diamond.

## On ten vertices

When the fifth red edge gives a diamond, take a fresh pair anyway, again withdrawing it with sum zero. Relabel the diamond edges as 01, 02, 03, 12, 13. Both links are at corners since every originally occupied vertex is still in the diamond. Bob needs at least three blue incidences at each vertex on the ten, counting a blue link among them, as this gives the bound
```math
 1+9-2\cdot3=4.
```
Alice moves next. Write $W,W'$ for 2,3 in either order. The following earlier [test on ten](early18.md#the-last-choice-in-r) will be useful. With the six edges within 0123 unavailable and one more edge from a corner to an outside vertex unavailable, two blue incidences at that corner and at one other specified corner, and three elsewhere, can be guaranteed with Alice next.

If the links have already split, call the blue endpoint on the ten $C$. Choose $W\ne C$. Split $WW'$ with $W4$. This gives one incidence at $W$. Apply the earlier test with the two reduced corners $C,W$. The same rule works if Alice opens a link now and Bob takes the other.

If the links remain free and Alice takes 23, take one of the links in blue and split the other with an edge from its corner to vertex 4. Again use the earlier test, now with both link corners reduced. The first link guarantees the exterior requirement even if Alice takes the other.

For any other first red edge keep splitting the links, disregarding their possible benefit on the ten. There are three cases up to renaming within the two corner classes and outside the diamond.

* On 04 take 05. The red neighbors of 0 are 1,2,3,4. The red path 12,13 lies in this set. Exchange 1 and 2 to write it as 12,23. This is the first ten-vertex input in [the seven tests](holes19.cpp), counting 05 blue.
* On 24 take 23. The two reduced corners in the earlier test are 2 and 3.
* On 45 take 23. Apply the [new test](diamond19.cpp) below.

This proves the theorem.

## On fifteen vertices

Suppose a clique on fifteen has preplayed red edges and Alice next. Bob can guarantee the bound of four outside disjoint pairs of nonpositive sum in each of these cases.

* At most four red edges.
* Five red edges of maximum degree two, three or four.
* Six red edges of maximum degree exactly four.

Remove a vertex $v$ of maximum red degree $d$. In each case at most three red edges remain among the fourteen. If there are fewer than three, concede disjoint edges on untouched vertices with free spokes to $v$ to make up three. There are enough since at most four vertices have preplayed spokes and at most four are on the remaining original edges. The three edges have maximum degree at most two.

At least two of their endpoints have free spokes to $v$. This holds by construction if edges were added. Otherwise either the original four edges are disjoint, or we started with five edges and $d=2$. In the latter case if the three remaining edges occupy just three vertices, they form a triangle and none is adjacent in red to $v$. Otherwise at least four vertices are occupied.

Reserve two such spokes as the links. Split the other free spokes in pairs, conceding one if necessary. Thus $v$ finishes at most at $d+((14-d)\bmod 2)\le4$. On the fourteen charge one everywhere except at the two reserved links. Apply the theorem.

## Closing 78 on nineteen

After [78/24 and the first two withdrawals](holes19.md#the-move-24-on-nineteen), retain **36 and 37**. Of the eleven other free edges at 3 split ten in pairs and concede the last one. The two retained edges are the links of the theorem, since 6 and 7 are incident to 06 and 07. The third red edge on the fourteen is 78. Vertex 3 still finishes at most at four, starting at most at three and getting at least one of the two links blue. The other fourteen satisfy the hypotheses as before, now without a unit at 6 or 7. The earlier pair 24 supplies a score at most minus four. Thus Bob wins against all continuations after 78 as well as after 89.

## Verification

Run the checks for [four holes with an added unit](holes19.md#verification), including [five holes](fiveholes.md#reproduction), and these two direct recursions with assertions enabled.
```sh
work=$(mktemp -d)
python3 -B diamond19.py
c++ -O3 -std=c++17 early18.cpp -o "$work/early"
"$work/early"
c++ -O3 -std=c++17 diamond19.cpp -o "$work/new"
"$work/new"
```
The [enumeration](diamond19.py) checks 66 prefixes for the two replies on nineteen and 21,824 histories through the fifth clique edge from the four initial shapes on fourteen. It finds 72 diamonds, testing every pair of eligible link vertices in these cases. There are 3,744 reductions to the earlier test, 2,808 to the first ten-vertex input and 3,510 to the new input.

The new input has red edges 01, 02, 03, 12, 13 and 45, and blue edge 23. It uses the same [fixed-demand check](tenof12.md#direct-verification). From an empty cache it gave `1 84499817 3953421`, counting one test, verified red choices and cache misses.
