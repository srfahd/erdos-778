# Four missing edges with a unit added at each vertex

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game and interleaving](win18.md#1-scores) for [Erdős 778(iii)](https://www.erdosproblems.com/778). At each vertex of a twelve-vertex clique give Alice an initial unit. Four edges are already red, including their usual contributions, and Alice plays next.

**Claim.** Suppose the maximum red degree is at most three, and the four red edges form neither a four-cycle nor a triangle with a pendant edge. Then Bob can finish with every score at most four outside pairs whose individual sums are nonpositive.

A withdrawn pair always has nonpositive score sum, including the initial units. Split its two free edges to each common free neighbor. No unmatched crossing is charged without explanation. A split means answering a red move on either edge with its mate. Any edge considered red ahead of time can be handled by the [spare move argument](adaptive.md#1-a-stronger-game).

## When a fresh pair suffices

The fifth red edge cannot produce a diamond. Indeed deleting any edge of a diamond leaves one of the two excluded shapes. Consider the fifth red edge. If the five red edges have maximum degree at most three and do not form a diamond, join two untouched vertices in blue and withdraw them. Their sum is zero. On the ten others Bob can get three blue incidences at each vertex by [the five-hole theorem](fiveholes.md), giving the bound $1+9-2\cdot3=4$.

## A vertex with three initial red edges

Call the vertex 0. Denote the fourth red edge by $e$. There are eight free spokes at 0. Pair them, putting the two going to the endpoints of $e$ together if both are free. Split these pairs until Alice plays an edge $f$ avoiding 0. Let $k$ count the completed splits then. Any further split of spokes will be specified anew. For $k=0$ use the fresh pair rule.

Let $D$ be the endpoints of $e,f$ together. There are four vertices in $D$ for disjoint edges and three for a path. Among the four spoke pairs at least one avoids $D$, since $e$ meets at most one pair. This refers to the original pairing, including completed splits.

### Removing a pair and completing the spokes

Withdraw the endpoints of a split avoiding $D$ by taking their common edge in blue. The split may already have been played or may be a newly reserved pair of spokes. Finish all other unplayed spokes at 0 in pairs. This gives score four at 0, including the three initial red spokes. Each remaining vertex now has contribution at most two before counting edges inside the nine, namely its initial unit and at most one from its spoke. A vertex whose spoke is already blue has contribution zero. All crossings from the withdrawn pair cancel. The only occupied edges within the nine are $e,f$.

It thus suffices to obtain three blue edges at every vertex of the nine, reduced to two at any with known blue spoke. The [enumeration](holes19.py) checks the initial splits, the labeled exceptions and 8,748 cases with a three-edge star and a fourth edge incident with one leaf or disjoint. A further 4,374 cases with the fourth edge joining two leaves check the extension, separating the initial diamonds. The [reader](holes19.cpp) checks these sufficient cases.

* For disjoint edges one reduced vertex suffices, on or off the edges.
* For adjacent edges one reduced vertex on the path or two reduced vertices outside it suffice.

Up to symmetry these are five tests. Here is how to retain the reductions.

* For $k\ge3$ use any of the original four pairs missing $D$. This retains at least two reductions.
* For $k=2$ and disjoint edges use the same rule, retaining at least one reduction. For adjacent edges use it too if a blue spoke ends in $D$, as that spoke is retained. Otherwise use two of the four unplayed spokes avoiding $D$ if possible, keeping both reductions.
* For $k=1$ there are six unplayed spokes, so two unplayed ones avoid $D$. This works unless $e,f$ are adjacent and the blue spoke misses $D$.

### Using ten vertices instead

For $k=2$ the exception has all three members of $D$ on unplayed spokes, since there were fewer than two clean choices among four. Withdraw the two endpoints off 0 of one completed split by joining them in blue. This leaves ten vertices, with four red spokes, one blue spoke and a red two-edge path disjoint from all spokes at their outer ends.

For $k=1$ the exception has four red spokes, one blue spoke missing $D$, and the red path $e,f$. If some member of $D$ has a free spoke, there is a red spoke outside $D$. Take the edge joining its outer end to that of the blue spoke and withdraw these two vertices. This leaves five red edges on ten vertices with maximum degree at most three. They cannot form a diamond because at least one path vertex has no spoke among these five edges. Apply the five-hole theorem. If instead all three members of $D$ have red spokes, take a fresh pair as in the first rule. This leaves the four red spokes, blue spoke and path on ten vertices.

In the two remaining ten-vertex tests the reader checks that Bob can get three blue incidences at every vertex, counting the one blue edge already played. This proves the claimed bound for those cases.

## The move 24 on nineteen

Follow [the prefix leading to 78 or 89](paths18.md), this time on nineteen vertices.
```text
01/02 13/14 03/23 15/45 16/12 06/56 07/05
```
Against either 78 or 89 play **24**. No earlier reservations are made. This wins after 89. After 78 the only exceptions left by this proof are 08, 67 and 68 as the next edge inside the fourteen described below, even allowing all exterior moves.

Withdraw 15 and 24. They have score sums zero and minus seven. Split 25 with 35, and 04 with 34. This keeps the first sum at zero and the second at most minus six. Indeed the only unmatched contribution at 24 is from 25. Split all other free crossings from each withdrawn pair to each survivor. The two even final scores on 24 include one at most minus four.

Vertex 3 now has score at most three including the two possible extra points from 35 and 34. Its thirteen remaining edges are those to the other survivors except 0. Pair twelve and concede the last one. This keeps 3 at most four. The remaining fourteen have holes 06, 07 and the last red edge, with their contributions. Add a unit at every vertex for the edge to 3. At 0 this unit covers the possible point from 04 instead.

On the first red inside the fourteen join two untouched vertices in blue and withdraw them with sum zero, splitting all crossings. The twelve remaining vertices now have a unit each and four red holes of maximum degree at most three. With 89 the two forbidden shapes are impossible. With 78 they require 08, 67 or 68. Once the units are added, exchanging 0 with 7 and 6 with 8 simultaneously preserves this path and exchanges 08 with 67. Apply the claim. Any maximum within a withdrawn pair is covered by its partner, and any maximum elsewhere is at most four and covered by the minimum on 24.

[The two-link extension](diamond19.md) also settles 78, including the three previously exceptional moves.

## Verification

Run the following with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
python3 -B holes19.py
c++ -O3 -std=c++17 holes19.cpp -o "$work/check"
"$work/check"
```
The [reader](holes19.cpp) uses the [fixed-demand recursion](tenof12.md#direct-verification) with fixed storage and no Hall shortcut. It plays second on every remaining free graph. At a vertex of free degree $l$ needing $r$ additional blue edges the initial slack is $l-2r$. On nine vertices the string of bonus labels names the vertices needing just two. On ten vertices the one blue edge reduces both endpoint demands. The first ten-vertex input puts the path within the red neighbors of 0. The second keeps the path entirely outside the five occupied spokes. One run gave the following cumulative counts of inputs, checked red choices and cache misses.
```text
5 16720056 881092
6 102581613 4840543
7 167852877 7829466
```
For the five-hole cases use the [separate checks](fiveholes.md#reproduction).
