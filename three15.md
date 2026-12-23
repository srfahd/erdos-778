# Six red edges on fifteen

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game](win18.md#1-scores) for [Erdős 778(iii)](https://www.erdosproblems.com/778). Start with a clique on fifteen and at most six edges already red, counting their contributions. Alice moves next.

**Theorem.** If the preplayed red graph has maximum degree at most four, Bob can ensure a final score at most four at every vertex outside disjoint pairs of nonpositive sum.

The [two-link argument](diamond19.md#on-fifteen-vertices) handles maximum degree four. Otherwise concede enough edges to bring the count to six, using disjoint edges on untouched vertices. There are enough since each preplayed edge touches only two vertices. These concessions can use the [spare move argument](adaptive.md#1-a-stronger-game), since all the guarantees are monotone under decreasing scores. In the simulated game Alice plays a seventh red edge. Bob now moves first on the remaining graph. Its seven red edges have maximum degree at most four.

## A center of degree three or four

Let $v$ have maximum red degree $`d\in\{3,4\}`$. The seven red edges touch at most $1+d+2(7-d)\le12$ vertices. Join two untouched vertices in blue and withdraw them with sum minus two, splitting their crossings to all other vertices. This leaves thirteen vertices with Alice next.

Remove $v$ and charge at most one at each of the twelve for its spoke to $v$. There are $12-d$ free spokes. Split them in pairs, conceding one if necessary. This bounds $v$ by four. Among the twelve there are $7-d$ red edges. For three edges add a fourth by conceding a disjoint edge. This rules out the two connected exceptions below. Then apply [the four-hole theorem](holes19.md), except when the four edges form a cycle or a triangle with a pendant edge.

In either exception $d=3$ and there are nine free spokes. Reserve two as links before splitting six of the other seven and conceding the last. Require at least one of the links in blue, still giving the bound of four at $v$. At least one of the four corners has a free spoke to $v$. Put one link there and the other at an ordinary vertex.

Use the [two-link strategy](diamond19.md) starting at the twelve-vertex stage, with the following changes. The analysis for a three-edge star with one or more spoke splits is unchanged. If a fifth red edge inside the twelve gives a diamond, join two untouched vertices in blue and withdraw them, avoiding the ordinary link endpoint. There are eight vertices outside this diamond, so this is possible.

* If the links already split, Bob has a reduction at one of their endpoints on the ten. This suffices by [the single-reduction lemma](reduced10.md), even at the ordinary vertex. Do the same if Alice first opens a link here.
* If both links remain and Alice takes any clique edge except the missing edge between corners, use the same replies as in [the two-link strategy](diamond19.md#on-ten-vertices), splitting the links independently.
* If Alice takes the missing edge between corners with both links still free, all six corner edges are now red. Call the corners 0 through 3 with link at 0. Call the ordinary link endpoint 4. Take 15 in blue. The [eleven-vertex test](links15.cpp) verifies the continuation. On the ten get three blue incidences at each vertex, counting 15 and the links. Also get at least one blue at $v$. These requirements give exactly the needed bounds.

## Three centers for maximum degree at most two

Now every nontrivial component of the seven red edges is a path or a cycle. Select three centers with no red edge between them. The other twelve vertices are rows. Put all edges meeting the centers on a separate board. In some cases, also put one extra free edge between two rows on this board.

The [enumerator](three15.py) checks that a choice exists with the following properties. On the twelve there are four holes, namely the original red edges there and the possible extra edge. They have maximum degree at most three and do not form either excluded graph of [the four-hole theorem](holes19.md). The separate board has one of the following three forms. The initial scores are the three center degrees in red. A row is described by the mask of centers to which it still has a free edge, using bits 1, 2 and 4 respectively.

| Center scores | Ordinary row masks | Masks joined by the extra edge |
| --- | --- | --- |
| 1, 1, 1 | 3, 5, 6 and nine 7s | None |
| 0, 1, 2 | 3, 3, 5 and nine 7s | None |
| 0, 2, 2 | 3, 5 and eight 7s | 3, 5 |

For example in a seven-cycle in cyclic order 0 through 6 choose an isolated vertex and vertices 0 and 3 as centers, and use 14 as the extra edge. The holes are 12, 14, 45, 56. This gives the third line. To check exhaustiveness, generate components by increasing number of edges, taking paths first for ties. A cycle needs at least three edges. Add isolated vertices to reach fifteen. For each shape try every set of three centers, with an extra edge only when the center scores sum to four. One valid choice suffices.

On the separate board Bob starts and ensures both of these conditions.

1. Each center finishes at most at four.
2. Every row receives at least one blue edge on this board.

At each row the three edges to centers therefore cost at most one unless this row uses the extra edge for its blue. Even then the three edges together with that extra edge cost at most two, precisely the upper bound obtained by adding one unit at this row and counting the extra edge as red. Thus give each of the twelve a unit, count all four holes as red and apply the four-hole theorem.

The separate board has 36 free moves, and the twelve have 62. Open on the separate board and reply where Alice plays. If she takes its last move while the twelve are unfinished, Bob has an extra move there. Use the same spare move argument.

## Verification

The [recursion](three15.py) tries every red move and requires one successful choice at each blue turn. The three internal edges are recorded by their two-bit masks. Ordinary rows still needing blue are interchangeable when their masks agree. If the extra edge is available, track its endpoints separately. On playing it, both become ordinary rows, both covered if it was blue.

As soon as a row has blue, release its remaining moves to centers as singles there. Split identical singles in pairs as they arise, retaining only their parity at each center. A released pair contributes zero. If Alice opens such a pair answer at once. If only these pairs remain and Bob has to start, open any one. Answer each new pair opened by Alice, renewing the opening when Alice closes the current pair. The extra edge stays playable even after an endpoint receives blue, with the covered endpoint recorded by mask 8.

The reader can reject if an ordinary row runs out of moves without blue, if Alice can immediately complete one in red, or if two such threats coexist on Bob's turn. It also rejects if the largest center score exceeds four on a red turn or five on a blue turn. These cuts only reject states, so successful results suffice.

Use the verification instructions for [the two-link strategy](diamond19.md#verification) and [the single reduction](reduced10.md#reproduction), and run the following with assertions enabled.

```sh
work=$(mktemp -d)
python3 -B three15.py
c++ -O3 -std=c++17 links15.cpp -o "$work/check"
"$work/check"
```

The eleven-vertex reader uses the [fixed-demand recursion](tenof12.md#direct-verification) with fixed storage and no Hall shortcut. It starts with the clique on ten minus the edges within 0123 and minus 15, with links to 0 and 4 from vertex ten. The remaining requirements are one at ten, two at 1 and 5, and three elsewhere.

One run gave `1 379351872 16696170`, counting one verified test, checked red choices and cache misses. The three lines of the table account respectively for 17, 10 and 2 of the 29 path and cycle decompositions. Their games use 74,004, 108,744 and 966,518 distinct recursion states.

