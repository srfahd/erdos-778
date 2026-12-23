# Two positive leaves in the fourth spoke round

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use position $U_4$ of [the thirteen-vertex game](sixlow.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). Bob takes a fresh spoke. Now the center $c$ scores three, leaves 0 through 4 score minus one, leaves 5,6,7 are fresh and leaves 8,9,A,B score one. Only the spokes to the nonfresh leaves are used. Suppose Alice plays **89**.

Take **01**. If the next red move $g$ takes a spoke, take another spoke in blue. Concede the last spoke to Alice. Ignoring the center, we now have [the six-negative game with an extra red between positives](sixplus.md#an-extra-red-edge-between-positives) after its first move 01, as may also be seen from [the first record](sixplus.txt). This wins, since the center finishes at most four.

Otherwise exchange 0 and 1 if necessary so $g$ misses 0. Choose 2 from the three other negatives avoiding $g$. Take **02** and call the next red move $h$.

**Bob wins unless $g=1x$ and $h=0y$ with both $x,y$ in 3 through B.** Choose 3 avoiding $x,y$ among the two remaining negatives if possible. Otherwise label them so $x=3,y=4$. Use the [separate strategy](finishPP.md) in this latter case and for the repeated contact below. In all other cases **take 03** and let $k$ be the next red. Bob then wins except possibly when $x=y$ is one of 8,9 and $k$ touches that same vertex.

Here and throughout use [interleaving](adaptive.md#1-a-stronger-game) for split pairs and concessions. Splitting two edges guarantees at least one blue. We charge a concession as red. Final scores are even. We require every unwithdrawn score at most four, including at the center. A pair with nonpositive sum covers a maximum there. A pair with sum at most minus six also provides a score at most minus four to cover all remaining maxima. In place of this last condition we sometimes set aside one leaf scoring at most minus four.

## The first two rounds

If $g,h$ avoid both 1 and 2, take **12** and withdraw 1,2 at sum minus six. Both edges to 0 are blue and every other crossing splits by its surviving endpoint. If $h$ avoids 0 and either 3 or 4 is untouched, call the untouched one 4. Take **04** and withdraw 0,4 at sum minus six, splitting 14 with 24 and all other free crossings by their surviving endpoint. Charge one to each of 1,2 for these unmatched crossings, canceling the blue incidence from 0.

In either case at most one spoke has already been taken in these rounds. Split two free spokes and concede a third if necessary. Thus the center finishes at most four, and each previously fresh leaf counts at most one before the leaf moves. The ten remaining leaves have at most three holes from 89 and $g,h$. With Alice next get three blue incidences at each by [the four-hole lemma](paths18.md#four-holes), adding disjoint holes on unused vertices to reach four. Every leaf outside the pair finishes at most $1+9-2\cdot3=4$.

Suppose $h$ misses 0 and neither rule applied. Then $g,h$ together touch both 3 and 4 and at least one of 1,2. Up to exchanging 1,2 and 3,4 separately and reordering $g,h$, the possibilities are
```text
13 with 14 24 34 45 48 4A
34 with 12 15 18 1A
```
using the symmetries of 5,6,7 and of the two kinds of positives. In particular neither red is a spoke. Use $w=4$ for 24 and $w=\mathrm B$ otherwise, with B untouched. Take **$0w$** and withdraw $2,w$ except in 12 where we withdraw 1,2. Both edges to 0 are blue. In 24 and 12 the sum is minus two with the internal edge already red. Otherwise the sum is minus two before conceding $2w$. Split all crossings by their surviving endpoints.

Leaf 0 now scores minus four. Split its remaining eight edges, charging one at each of their other endpoints. This leaves nine leaves and the center, with Alice next. At each surviving leaf $i$ the score before the surviving red edges is bounded by the initial score plus one, except at 1 where the change is minus one from 01, or at B in place of 1 after 12. The [fixed tests below](#verification) verify the ceiling four with the three spokes still free.

## Two successive contacts

We now have
```text
89/01 1x/02 0y/03
```
where 3 was untouched by the red moves. Exclude the repeated contact case in the statement.

If $k$ misses 2 and 3, take **23** and withdraw 2,3 at sum minus six. Their edges to 0 were both blue. Split all other crossings by their surviving ends. Handle the three spokes as before. On the ten remaining leaves treat 01 as free. A simulated blue 01 can use a spare move in reality. The red holes 89, $1x,0y$ and possibly $k$ have maximum degree at most three by the exclusion. Apply the four-hole lemma again.

Otherwise, exchanging 2 and 3 if necessary, write $k=2j$. No spoke has been used in these rounds. With $w$ and the pair chosen below, take **$0w$** and split the six remaining edges at 0. This keeps 0 at minus four. At other vertices charge every remaining edge from 0 as red. Withdraw the selected pair, conceding its internal edge if free, splitting the two crossings to each common free neighbor, and conceding any unmatched crossing. At most one is unmatched. In every case the pair sum is nonpositive as detailed below.

For the surviving nine leaves and the center require enough blue incidences for a ceiling of four. The edges of this board form a clique on the leaves and the three spokes to 5,6,7, with the indicated red holes. Use labels 1,4,5,6,7,8,9,A,B on the nine, renaming a surviving 2 or 3 to 1 if necessary. The basic requirements, accounting for the holes as red, are **one at 1, two at 4, three at all other leaves and one at the center**. Indeed a blue edge from 0 at an initial negative gives a requirement of one on the eight other leaves, a red there gives two, and a red at each positive gives three. Fresh leaves have one more free edge and also need three.

* If $j$ lies in 4 through B and $j\ne y$, take $w=j$ and withdraw 2,3. Their sum is minus three before conceding 23 and $3j$. At $j$ the two red crossings are offset by blue $0j$, for a total charge of one. Use the basic requirements with holes 89 and $1x$.
* If $j=y$ and $x\ne y$, take $w=x$ and withdraw 1,3. Their sum is minus three before conceding 13 and $3x$. Again the basic requirements apply, with 2 taking the role of 1 and holes 89 and $2y$.
* If $j=3$, withdraw 2,3. They have sum minus two with 23 red and no unmatched crossing. Take $w$ in 8,9 avoiding $y$. The basic requirements with 89 and $1x$ suffice, even ignoring the gain at $w$.
* If $j=1$, take $w$ in 8,9 avoiding $y$ and withdraw 2,3. Their sum is minus three before conceding 23 and 13. At 1 charge two extra units for 12 and 13. At $w$ subtract two for $0w$. With holes 89 and $1x$, raise the requirement by one at 1 and lower it by one at $w$.
* If $j=x=y$, this common vertex is outside 8,9. Take $w=8$ and withdraw 1,2. They have sum minus two before conceding 12 and no unmatched crossing since both edges to $x$ are red. With only 89 missing, raise the requirement by one at $x$ for these two reds and lower it by one at 8.

## Verification

Run the [fixed checker](fourPP.cpp) with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 fourPP.cpp -o "$work/check"
"$work/check"
```

The first loop verifies the last section. The endpoint $x$ of the additional hole or of the increased requirement uses representatives 4,5,8,A. In the case $j=1$, both choices at 8,9 are tested when $x=8$ and otherwise they are equivalent. In the last case exclude 8. This gives twelve tests. The second loop checks the ten positions from the first two rounds. All tests use [the fixed recursion](replay15.cpp) with Alice next, preserving the three spokes in the boards. Our run gave 47,215,838 replies and 4,399,770 cache misses in the first loop and 62,792,683 replies and 6,142,316 cache misses in total.
