# Interruptions involving at least one positive leaf in the third round

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position on thirteen](sixlow.md) denoted by $U_3$. Bob takes a fresh spoke. Use $c$ for the center of score three, leaves 0 through 3 for the four negatives of score minus one, 4 through 8 for the five fresh leaves of score zero and 9,A,B for the positives of score one. Only the spokes to the nonfresh leaves are used. Suppose Alice plays **39** or **9A**, denoted by $f$.

Here we reduce to the following cases. Lower case letters in move descriptions denote variable vertices.

* After 39/01 with red 12, play 03. We leave only a next red incident to 0.
* Otherwise, after relabeling, we leave
  ```text
  f/01 1x/02 0y
  ```
  with $x,y$ in 3 through B. For 9A we need only the cases in which at least one of $x,y$ is 3.

As in [the fourth-round argument](fourPP.md), split a pair of edges to obtain at least one blue, and charge any conceded edge as red. We use [interleaving](adaptive.md#1-a-stronger-game), including for a spare move when restoring a blue edge. Final scores are even. A pair with nonpositive sum covers a maximum there. To cover any other maximum, obtain a pair with sum at most minus six or a single score at most minus four, and bound the other scores by four.

## The two tests

With Alice next, we use two tests.

1. On a clique of nine with two red holes, Bob can obtain three blue edges everywhere except at a designated vertex $q$ where he needs two, provided the holes are disjoint or one meets $q$. The four tests in the [driver](threebase.cpp) put $q=0$. They test 67 and 01, 67 and 06, 67 and 12, then 01 and 07, covering in particular both positions of $q$ on a two-edge path. With just one hole, concede a second, disjoint one.
2. On nine leaves and a center, keep three spokes. Require one blue at one leaf, four at another, two at a third, three at every other leaf and one at the center. All three spokes lead to leaves needing three. There is one red hole between the leaf needing two and one needing three with no spoke. Bob meets the requirements.

For the first test we will split free spokes in pairs and concede the last one if necessary. At most one red spoke has been played before doing this. Thus the center finishes at most four, and all initially fresh leaves can be charged one for their spoke. In particular with one unit of further cost at each of nine leaves outside the edges of their clique, the ceiling four requires only three blues at each, and only two at an initially negative leaf. Indeed the starting score plus the outside cost is at most two, or at most zero for the negative, and the eight incidences in the clique include its red holes.

## The first two rounds

Take **01** and let $g$ be Alice's next red. If $g$ is a spoke, take another fresh spoke. This is precisely [the mixed case](fourmix.md) or [the positive case](fourPP.md) of $U_4$ after 01. Neither new signed leaf belongs to $f$ or 01.

Otherwise name 0 and 1 so that $g$ misses 0. For 39 let 2 be the only remaining negative outside $f$ and 01. For 9A choose 2 from the two remaining negatives off $g$ if possible. For the moment exclude 39 with $g=12$. Take **02** and call the next red $h$. If $g$ touched 2 exchange 1,2 now, so $g$ misses 2. This preserves $f$ and both blue edges.

If $g,h$ both avoid 1,2, take **12** and withdraw 1,2 at sum minus six. Both edges to 0 are blue and every remaining crossing splits by its surviving endpoint. Handle the spokes as in the first test. The ten remaining leaves have at most three holes from $f,g,h$. Apply [the four-hole lemma](paths18.md#four-holes), conceding extra edges on unused vertices to make four. The ceiling follows from $1+9-2\cdot3=4$.

Suppose $h$ misses 0 and there was a contact at 1 or 2. Let $W$ be leaves 3 through B and let $S$ consist of vertices in $W$ reached from 1,2 by $g,h$. Take **$0t$** for $t\in S$, arbitrary in $W$ if $S$ is empty, with one adjustment below. Split the remaining eight edges at 0, keeping 0 at minus four. Withdraw 1,2 with starting sum minus four from the initial negatives and 01,02.

If $|S|\le1$, charge 12 as red, split the two crossings to each common free neighbor and concede any unmatched crossing. The red crossings and unmatched crossings together cost at most two. The total cost at each surviving leaf from 0,1,2 is at most one, since a blue $0t$ offsets the two units at $t$ if $S$ is nonempty. Use the first test on $W$ with $q=3$. The only holes there are $f$ and at most one more.

The adjustment is for holes 9A and another forming a path missing 3. If 3 was untouched by $g,h$, take **03** instead and withdraw 0,3 at sum minus six, splitting 13 with 23 and all other crossings by survivor. The charges at 1,2 cancel the blue incidences from 0. Use the four-hole lemma as before. Otherwise the contact was to 3. Take $t$ to be the center of the path and use the nine-leaf rule with $q=t$. The two extra units charged to 3 now require three blue edges there and the gain of two at $t$ reduces its requirement to two.

If $`S=\{t,z\}`$, both $g,h$ are crossings, one to each. Choose any free $zv$ in $W$ disjoint from $f$ when possible, and otherwise any free $zv$. In case $f$ is 9A and one of the contacts is in 9,A take that contact as $t$. If both are in 9,A choose $v=3$. Thus $f,zv$ are disjoint or one touches 3. Split 12 with the unmatched crossing to $t$, and the unmatched crossing to $z$ with $zv$. The two splits cost the withdrawn pair at most one each, in addition to the two already red crossings. Split all common crossings by their surviving ends. The total charge from 0,1,2 at $t$ is at most one. At $z$ we can also use one and count $zv$ as a red hole, since one of the unmatched crossing and $zv$ is blue. Use the first test with $q=3$.

Return to 39 with $g=12$. Take **03**. If $h$ misses 0 take **02** and split at 0 as before. Withdraw 1,2, at sum minus two including the red 12 but before $h$. A red crossing to $z$ and the remaining crossing to $z$ cost at most two in total. In that case split the latter crossing with any free $zv$ in $W$, so we may count $zv$ as a red hole and again charge at most one at $z$ from 0,1,2. Otherwise $h$ adds at most one hole directly. Split common crossings as before. Use the first test with $q=3$ and 39 among the holes.

## Two successive contacts after 9A

We have
```text
9A/01 1x/02 0y
```
with $x,y$ in 4 through B. Take **03** and let $k$ be the next red. If $x=y$ is in 9,A and $k$ touches that same vertex, use the separate argument below.

If $k$ avoids 2,3, take **23** and withdraw 2,3 at sum minus six. Both edges to 0 are blue. Split all other crossings by survivor and handle the spokes as before. On ten leaves restore 01. A blue instruction there uses a spare real move. The red holes 9A, $1x,0y$ and possibly $k$ have maximum degree at most three by the exclusion. Apply the four-hole lemma.

Otherwise exchange 2,3 if necessary and write $k=2j$. No spoke was taken. Take **$0w$** according to the list below and split the six remaining edges at 0, fixing 0 at minus four. Withdraw a pair from 1,2,3, conceding its internal edge if free, splitting the two crossings to each common free neighbor and conceding any unmatched crossing.

* For $j$ in 4 through B and $j\ne y$, take $w=j$ and withdraw 2,3. Their sum is minus three before conceding 23 and $3j$. At $j$ the total cost is at most one since blue $0j$ offsets the two red crossings.
* If $j=y$ and $x\ne y$, take $w=x$ and withdraw 1,3. Their sum is minus three before conceding 13 and $3x$. Again $0x$ offsets the two red crossings at $x$.
* For $j=1$ or $j=3$, take any available $w$ in 9,A and withdraw 2,3. For $j=1$ their sum is minus three before conceding 23 and 13. At 1 blue 01 offsets red 12 and a possible red 13. For $j=3$ the pair sum is minus two with 23 already red and no unmatched crossing.

In these cases the lone survivor of 1,2,3 has total cost at most one from the three leaves set aside. The other survivors also have cost at most one. Use the first test with $q$ that lone survivor. There are holes 9A and $1x$ or $2y$, with the second hole incident to $q$.

* For $j=x=y$, the common endpoint is outside 9,A. Take $w=9$ and withdraw 1,2. Their sum is minus two before conceding 12, with no unmatched crossing. At $x$ allow three units from 0,1,2. At 3 and 9 the blue edges from 0 give outside cost minus one. Leave three spokes to fresh leaves other than $x$ and split the two others, charging one at each endpoint other than $c$. This is precisely the second test, with one needed at 3, four at $x$ and two at 9. There is one hole 9A.

## The repeated contact on a positive

Rename $x=y$ as 8, its positive neighbor as 9, and the fresh leaves as 4,5,6,7,A. We have
```text
89/01 18/02 08/03
```
and a red meeting 8. Whenever Alice touches 8 reply at 8, choosing the other end in the order 3,2,4,5,6,7,A,B among the free possibilities. There are eight edges left there before the first such red. At her first departure use the [records](threestar.txt) with [the reader](threestar.cpp). After four red-blue rounds at 8 a departure is automatic.

Use exactly [the withdrawal rules for the fourth round](finishPP.md), including the optional further pair and the option of keeping a pair sum live. With the indicated blue move each record obtains a pair at minus six or a leaf at minus four, together with a ceiling of four on the remaining vertices except for pairs of nonpositive sum. The usual recursion checks every red on the final board. The state key for reusing an already checked record retains all leaf scores and free edges, including free spokes. Before a record the center score is eight minus the number of free spokes, since there has been no further blue spoke. The prefix of a record is `e` followed by the moves after 03.

## Reproduction

In addition to the cited dependencies, run with assertions enabled.

```sh
work=$(mktemp -d)
for name in threebase threestar
do
    c++ -O3 -std=c++17 "$name.cpp" -o "$work/$name"
done
"$work/threebase"
"$work/threestar" < threestar.txt
```

The first four checks in `threebase` use 11,332,771 replies and 667,084 cache misses in all. Including the second test the totals are 30,003,733 and 2,867,132. In `threestar` the 36,024 departures use 343 records, with 295 immediate minus-six pairs, two live pair sums and 336 further pairs. Our run gave 12,450,835 replies and 1,382,149 cache misses.
