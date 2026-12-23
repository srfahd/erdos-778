# Red joins opposite signs in the fourth spoke round

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use position $U_4$ of [the thirteen-vertex game](sixlow.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778). After Bob takes a fresh spoke, the center $c$ scores three. Leaves 0 through 4 score minus one, leaves 5,6,7 are fresh and leaves 8,9,A,B score one. Only the spokes to the nonfresh leaves are used. Suppose Alice plays **48**.

Take **01**. Call the next red edge $g$. If this is a spoke, take another spoke. This is [the mixed interruption in the fifth round](third07.md) immediately after Bob takes 01. Indeed the new negative and positive leaves are both outside 0,1,4,8. There is one fresh leaf and the center scores three. The leaf 4 now plays the role of 5 there and 8 plays the role of 7.

Otherwise name 0 and 1 so that $g$ misses 0. Choose 2 from the remaining two untouched negatives off $g$ if possible, with $g=23$ the sole obstruction. Take **02** and call the next red edge $h$.

**Bob wins unless $h=0y$ and $g$ touches 1 or 2.** In that event $g=1x$ or $g=23$. The latter can be relabeled as $g=13$ by exchanging 1 and 2 at this point. In either case $x,y$ belong to 3 through B. If either is 3 use [the separate argument](finishmix.md) that also handles the repeated contact below. Otherwise take **03**. Bob then wins unless $x=y=8$ and the next red meets 8.

Use [interleaving](adaptive.md#1-a-stronger-game) for split pairs and concessions. As in [the positive interruption](fourPP.md), each final score is even. A pair with nonpositive sum covers a maximum there. To cover any other maximum we keep it at most four and obtain either a pair with sum at most minus six or a single score at most minus four.

## The first two rounds

If $g,h$ both avoid 1,2 take 12 and withdraw 1,2 at sum minus six. The edges to 0 are blue and every other crossing splits by its surviving endpoint. We retain at least two free spokes. Split two of them and concede any last one, keeping $c$ at most four. The ten remaining leaves have at most three holes from 48 and the two reds. Apply [the four-hole lemma](paths18.md#four-holes) as in the positive interruption.

Now suppose $h$ avoids 0 and at least one of $g,h$ meets 1,2. Use [the single low leaf rule](mixedstart.md#when-at-least-one-move-meets-1-or-2), keeping all surviving spokes playable. Write $W$ for leaves 3 through B. Let $S$ consist of vertices in $W$ reached from 1,2 by $g,h$. Take $0t$ with $t$ in $S$, prioritizing 8, or any $t$ in $W$ if $S$ is empty. This fixes 0 at minus four by splitting its eight remaining edges.

Withdraw 1,2. Concede 12 if free. Split the two crossings to every common free neighbor, split unmatched crossings in pairs and concede a possible leftover. The starting sum on 1,2 after 01,02 was minus four. Their internal edge costs at most two and the crossings cost at most two since there are at most two red crossings and the number of unmatched crossings has the same parity.

Charge each unmatched crossing as red at its surviving endpoint. The contribution at $i\in W$ from 0,1,2 is at most
```math
 1+2\mathbf1_{i\in S}-2\mathbf1_{i=t}.
```
Thus it is at most one except possibly at one vertex other than 8, where we allow three. Only 48 and at most one other edge are red on $W$ and the spokes. In case of an excess only 48 is red. These are exactly the requirements in the [verification](#verification).

## Two successive contacts

The prefix here is
```text
48/01 1x/02 0y/03
```
with $x,y$ outside 0 through 3. Let $k$ be the next red, excluding the stated repeated contact.

If $k$ avoids 2,3, take 23 and withdraw 2,3 at sum minus six. Both edges to 0 are blue and all other crossings split by their surviving endpoint. Use the same rule for the spokes as in the first two rounds. Of the apparent holes 48, 01, $1x,0y$ and possibly $k$ restore 01 for [the four-hole lemma](paths18.md#four-holes). A spare move covers a blue instruction on a restored edge. If the remaining four holes have degree four somewhere then $x=y=4$ and $k$ touches 4. In that case restore 04 instead, leaving four holes of maximum degree at most three. Even if a simulated blue on 04 is lost, leaves 0 and 4 need only two blue incidences since both started negative. This gives a ceiling of four.

Otherwise exchange 2,3 if necessary to write $k=2j$. No spoke has been used. Take $0t$ and split the six remaining edges at 0, fixing it at minus four. Withdraw a pair from 1,2,3, conceding its internal edge if free, splitting the two crossings at each common free neighbor and conceding any unmatched crossing.

* For $j$ in 4 through B with $j\ne y$, take $t=j$ and withdraw 2,3. Their sum is minus three before conceding 23 and $3j$. At $j$ the total cost is at most one since blue $0j$ offsets the two red crossings.
* If $j=y$ and $x\ne y$, take $t=x$ and withdraw 1,3. The same calculation applies with 13 and $3x$.
* For $j=1$ or $j=3$, take any available $t$ and withdraw 2,3. For $j=1$ their sum is minus three before conceding 23 and 13. At 1 blue 01 offsets the two red crossings. For $j=3$ the pair sum is minus two with 23 already red and no unmatched crossing.
* For $j=x=y$, take any available $t$ and withdraw 1,2. Their sum is minus two before conceding 12 and there is no unmatched crossing. Here $x\ne8$. At $x$ allow three units for the two red crossings and red $0x$.

Renaming the survivor from 1,2,3 as 3, we again have $W$ and the center. Outside costs and holes are within the same allowances as above.

## Verification

On $W$ and $c$ retain the three spokes $c5,c6,c7$ as part of the board. Alice goes first. Require one blue incidence at $c$, two each at 3 and 4 and three at each other leaf. This suffices for a ceiling of four with one unit of outside cost at each leaf, since the fresh leaves have degree nine counting their spoke, and all previously played interior edges count as red holes. If one leaf incurs three units increase its requirement by one.

Run [the checker](fourmix.cpp) with assertions enabled.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 fourmix.cpp -o "$work/read"
"$work/read"
```

There are twelve possible additional holes up to permutation of 5,6,7 and of 9,A,B, including the spoke $c5$. We can concede one extra edge if needed. With only 48 red there are four possible increases outside 8, represented by 3,4,5,9. The [fixed recursion](replay15.cpp) verifies all sixteen tasks, checking 77,645,246 replies with 5,288,765 cache misses.
