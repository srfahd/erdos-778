# Nine guaranteed rows already suffice for Alice

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [position with a red triangle and a blue star](single17.md) on seventeen vertices. Four exterior vertices have scores $1,1,-3,1$, with all six edges between them occupied. Of the thirteen other vertices, two are joined by the only red edge on those thirteen. All other edges are free and Bob moves next.

**Theorem.** Fix any nine of the thirteen core vertices. If Bob guarantees at least two blue crossing edges at each of these nine, Alice wins strictly. Bob has no constraint on the other four rows. In particular every winning strategy for Bob must, for at least five different core vertices, admit a play in which that vertex has at least three red crossing edges. The plays may be different for different vertices.

This extends the [all-row obstruction](cross17.md) at order seventeen. It leaves unrestricted play open.

## The nine selected rows

A row is the four edges from one core vertex to the exterior. Call the nine selected vertices $S$ and the other four $U$. Alice starts by completing just the nine rows at $S$.

If Bob plays the first edge in a selected row, that row is special and is saved for last. Otherwise there is no special row. On all ordinary selected rows Alice first opens one edge per row. Every time Bob must answer in that row. Otherwise Alice can take another edge and then a third. Alice next completes her choices, each time forcing Bob to take the last edge of that row. The [special row rule](cross17.md#1-controlling-the-order-of-play) applies unchanged. In a special row Alice can choose her first edge and allow Bob to decide which remaining edge is red. If Bob instead plays outside the selected rows, Alice can decide her second edge there herself and force him to take the last edge.

The finite calculation below proves that Alice can ensure exterior maximum at least eight and strictly positive sum of the exterior extremes at this time. The nine rows all split. If Bob has made a move outside these rows, it is now Alice's turn and that is his only such move. Otherwise Bob is next.

## The remaining edges

On a fresh board consisting of all edges outside these nine rows and outside the completed exterior clique, Alice can use the following second-player strategies in parallel. In the actual game count the existing red core edge as an extra move, ignoring it in the simulation. The one possible blue move outside the selected rows counts as Bob's opening. If the simulated reply is already red, take a spare edge, following the [interleaving rule](adaptive.md#1-a-stronger-game) with colors reversed. Alice's actual final scores are at least the simulated scores.

* On the clique on $S$, Alice guarantees red degree at least three by the computation below.
* On the clique on $U$, answer the opening blue edge by the disjoint red edge. Pair the four remaining edges by their endpoint on the opening blue edge. This guarantees at least one red edge at every vertex of $U$.
* For every vertex in $U$, pair eight of its nine edges to $S$ into four pairs. Allow Bob the unused edge. Each such vertex gains at least four red edges.
* For each exterior vertex, pair its four edges to $U$ into two pairs. Its final score in the simulation equals its score after the nine rows.

Each vertex of $S$ gets at least three red edges within $S$ plus two from its row. Each vertex of $U$ gets at least five red edges from the second and third items. Thus the red degree on every core vertex is at least five, giving a signed score at least $-6$. Since the exterior maximum is at least eight, Alice wins the full comparison.

If fewer than five vertices admitted the stated plays, at least nine would satisfy Bob's row guarantee against all continuations. This proves the final assertion.

## Finite checks

```sh
python3 -B cross17.py
work=$(mktemp -d)
c++ -O3 -std=c++17 floor9.cpp -o "$work/floor9"
"$work/floor9"
```

The [row program](cross17.py) stores a set of possible exterior score vectors. Each corresponds to a way Alice could finish the rows she has started, whose first blue responses are known. With first red column $i$ and first blue column $j$, the possible score increments have two plus signs, at $i$ and one of the two unused columns, and two minus signs. Take all sums of the previous vectors and these increments. The recursion needs some choice of $i$ working against every legal $j$. When no ordinary rows remain, Alice may select any vector in the set. In a special row she needs some first red column that works for both possible second red columns. The final test requires a maximum at least eight and strictly positive sum of the extremes. This passes for all four special columns and the case without one.

The [degree check](floor9.cpp) uses the [direct fixed-demand verifier](audit_cases.cpp). Alice, the responding player, needs three incidences at each vertex. With eight free edges per vertex each initial slack is $8-2\cdot3=2$. The [fixed-game rules](fifteen.md#4-checking-the-finite-proof) are invariant under exchanging the names of the colors. The direct calculation visited 298,184 stored states and counted 5,747,125 blue moves with a successful red response in one run. Keep assertions enabled.
