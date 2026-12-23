# Iterated projection in the residual game

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the residual game](twoactive.md) with any positive even number of free edges. Suppose Bob can force a strict win as second player but cannot force a heavy win as first player. Here is a reduction using only the free graph and the initial scores $s_i$.

Start with all vertices and all free edges. A move is represented by the set of its still retained endpoints. Its effect on them is the usual unit increase or decrease. In particular a move may have no effect. Write $d_i$ for the current number of moves containing $i$.

1. Delete a vertex $i$ with $d_i+|s_i|\le2$, removing its name from all moves.
2. Omit pairs of moves having identical sets of endpoints until no set is repeated. Include the empty set in this rule.
3. Repeat until no more vertices can be deleted.

**Theorem.** If the procedure leaves at most five vertices, the free graph and initial scores are exactly [the two-center family](twoactive.md#the-family-and-its-application). This applies in particular if at most five vertices initially have $l_i+|s_i|>2$. Any deletion order giving the stated bound suffices.

The proof also gives a test at any stage of the reduction. On the vertices still present write $e(X)$ for the number of ordinary edges with both ends in $X$. If
```math
 e(X)\le\sum_{i\in X}(s_i+2)
```
for every subset $X$ of those vertices, the same conclusion follows without a computation. This includes the case of no vertices left.

## What the projection preserves

Require the omitted pairs of original moves to split, one red and one blue in each. For any completion subject to these splits, the scores of the retained vertices are exactly those of the reduced game. Earlier pairs made zero contribution at each of their vertices still present when they were omitted. The parity of $d_i$ agrees with that of $s_i$. At the time a vertex is deleted it is certain to finish between minus two and two, whatever the remaining colors. This continues to hold under all further splits.

Write $z$ for the vector on the retained vertices only. Consider two tests.
```math
 H:\quad\min z\le-4,\qquad \max z+\min z\le-2,
```
```math
 L:\quad z\text{ is all zero except for at most one entry }-2.
```
On an empty vertex set take $H$ false and $L$ true. A heavy win on the full board is equivalent to $H$ for completions satisfying the splits. Indeed if the retained minimum is at most minus four, no deleted vertex can spoil a strict comparison with that minimum. A light outcome implies $L$.

By [projecting the two second-player strategies](contraction.md#removing-pairs), Bob as second player in the reduced game can force $H$ or $L$, and Alice as second player can prevent $H$. For clarity, in either simulation whenever the strategy chooses a member of an omitted pair, give its mate to the simulated opponent and keep reading replies. After any actual opening in the reduced game a reply there is available by even size. When the reduced board fills, the simulated opponent can split all remaining pairs by opening one, answering every fresh choice by its mate and renewing on a capture. This proof works also if there are no moves left in the reduced game.

In particular $L$ is possible. On a nonempty reduced board, let either strategy go first with any prescribed first move and then simulate its second-player strategy by [the exact spare move rule](criticaltime.md#a-prescribed-red-edge). Against the other strategy the result must satisfy $L$. Thus every remaining move occurs in both colors in such outcomes. When there are no moves, both conclusions about $H$ refer to the same fixed vector and give $L$ directly.

For $d_i>0$, prescribe one incident move red, then in a separate play prescribe it blue. Since the score must be zero or minus two, even giving all the other moves at $i$ the favorable color requires
```math
 -d_i\le s_i\le d_i-2.
```
For $d_i=0$ we have $`s_i\in\{-2,0\}`$. Hence each vertex at the moment it is deleted has nonpositive initial score. The sum of the initial scores on the retained vertices is always at least minus two.

## Retaining every failure of Hall's condition

The ordinary edges still present form the original induced graph on the retained vertices. Two distinct original edges cannot have the same two retained endpoints. For a deleted vertex $i$ we had $d_i\le s_i+2$ at deletion. Thus removing it from any set containing it cannot decrease
```math
 e(X)-\sum_{j\in X}(s_j+2).
```
Every positive value persists on some subset of the retained vertices. By [the pairing classification](hallactive.md) this proves the test without computation.

For example, put $`M=\{i:l_i+|s_i|>2\}`$ in the original graph. If the induced graph on $M$ has maximum degree at most one, delete its complement. At the end of those deletions each remaining vertex has at most one ordinary edge and at most one single move. Thus $s_i\le0$ by the bounds above. All original scores are now known to be nonpositive, with sum minus two. Singletons satisfy the test, and every set of size $k\ge2$ in $M$ has at most $k/2\le2k-2$ edges. The family follows for arbitrarily large $M$.

## Checking at most five retained vertices

A nonempty final board has $d_i\ge2$ everywhere by the bounds above. For $d_i=2$ the only score still possible is $-2$. On at most five vertices there are at most ten ordinary edges, five single moves and one move with no endpoints. Include the last move exactly when needed for even size.

The [reader](projective.cpp) checks all these boards. A nonempty endpoint set is a vertex mask $m$ of one or two bits, stored as bit $m-1$ of the board. The highest such mask is 24. Retain the smallest board integer among all permutations of the labels. For a fixed board use the bounds and parity above on each initial score and the lower bound of minus two on their sum. Require nondecreasing scores among vertices that can be interchanged individually without changing the board. Sorting such vertices is valid because their transpositions are automorphisms.

For a score array that fails the Hall test, evaluate $H,L$ on every coloring with equally many edges of each color. Since the final scores are even, $L$ is equivalent to maximum at most zero and sum at least minus two. Require both colors on every move among the colorings passing $L$. Test whether Bob can force $H$ or $L$ as second player, then whether he fails to force $H$ as first player. Both tests use ordinary alternating recursion with all moves available. The table stores one bit for each objective. A ternary state records every free, red or blue move, with a new cache identifier for each search.

Run with assertions enabled in the repository root.
```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 projective.cpp -o "$work/check"
"$work/check"
```

The columns count the boards and then the arrays retained by successive tests. Equivalent arrays can still occur.

| Vertices | Boards | Arrays | Fail Hall | Both colors | Bob second | Both strategies |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| 2 | 1 | 0 | 0 | 0 | 0 | 0 |
| 3 | 6 | 6 | 1 | 0 | 0 | 0 |
| 4 | 32 | 197 | 71 | 11 | 0 | 0 |
| 5 | 236 | 8,579 | 4,769 | 1,102 | 51 | 0 |

No array failing Hall admits both required strategies, proving the theorem.
