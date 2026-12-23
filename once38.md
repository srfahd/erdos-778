# A single early round on eight vertices after 38

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the position after 38](pressure38.md). It is Bob's turn. A low move is one of the eighteen free edges incident with 3, 5 or 6. The other 23 edges form a board on eight vertices.

**Proposition.** Suppose Bob may play on the eight at most once while any low move remains. Alice can force a strictly positive sum of the extremes, answering each low move at the same low vertex and any early move on the eight on that board. Afterwards play on the eight is unrestricted.

Thus a winning Bob strategy from this position would have to enter the eight at least twice before the low moves run out on some play. The proposition leaves open whether such a strategy exists.

## Testing an opening pair

Temporarily suppose the first round on the eight has already been played, with specified blue move $x$ and red move $y$. It leaves the low moves unchanged. When the three low vertices have each split three moves of each color, their scores are all minus two. Compute the eight other scores ignoring the opening pair. Then apply $x,y$ and test for an Alice win with Bob next on the 21 remaining edges. This order gives the same state as applying the round earlier.

The [reader](once38.cpp) tests immediate commitments and, if necessary, plays at most four further rounds before requiring a commitment. For each blue move it tries all red replies for immediate commitment, then up to ten replies by priority for recursion when allowed. The open cache uses all scores and edges under a common permutation. The number of moves determines the depth.

For $t$ equal to four, six or eight, Alice can choose one vertex to reach $t$ as in [the earlier test](pressure38.md#the-eight-vertex-game), or two vertices to reach a joint score at least $2t-2$. In either case all vertices outside the choice must reach $2-t$. The final scores are even, so at least one of the chosen vertices reaches $t$. If the minimum belongs to the chosen pair its sum with the maximum is at least the pair sum. Otherwise the floor suffices, including at the three low vertices.

The [fixed reader](replay15.cpp) takes margins equal to current scores minus required floors, with Bob decreasing them and Alice increasing them. For the joint test, subtract $2t-2$ from the current sum of the two scores and charge a further two if their internal edge is free, giving that edge to Bob. Merge the two vertices and split any duplicated edge in opposite colors. Use the [usual interleaving](joint.md#3-operations-used-in-the-certificate) with colors reversed. Every simulated red move is real red and additional red moves can only help.

## The order of play

At each low position $P$ with Bob to move, let $V(P)$ be a set of ordered opening pairs for which Alice succeeds if the specified pair is already played and Bob stays on low moves until exhaustion. At an exhausted position use the test above. At each earlier position take the intersection over blue low moves of the union over red replies at the same low vertex of the corresponding sets at the resulting positions. Thus Alice's responses can depend on the pair already played.

Keep one further bit for the game where Bob has yet to open on the eight. Require both conditions.

* For each $x$ there exists $y$ with $(x,y)$ in $V(P)$. This handles opening on the eight immediately.
* For every blue low move there is a red reply at the same low vertex preserving this further bit. This condition is vacuous at exhaustion.

The reader represents a low row by six ternary digits, one per edge for free, blue or red. There are 141 patterns with equal numbers of both colors. It computes all $141^3=2,803,221$ entries. At exhaustion it sorts the scores ignoring the opening round within 12, 78 and 9A. These swaps preserve the free board on eight vertices before the opening round. Both moves of the ordered pair are transported by the same permutation.

The 240 sorted profiles include 233 with replies to every opening on the eight. At the initial position the reader certifies 338 ordered pairs and the further bit. A missing pair or profile has no implication for unrestricted play.

Run with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 once38.cpp -o "$work/check"
"$work/check"
```
One run used 916,759 open entries and 255,612 fixed replies.
