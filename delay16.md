# In the triangle game ten rounds are too early to choose the target

**Update.** The [three openings](triangle.md) extend this obstruction through round eleven by specifying the first red move. They also determine the optimal deadline for a different opening.

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use game T from [the reduction for order sixteen](sixteen.md). Alice opens the 42 edges of $K_{10}$ outside one triangle. Two triangle vertices start at score two, all other vertices at zero. Red and blue add one and subtract one respectively at the two endpoints. Final scores are odd. Bob wins the comparison if the maximum plus the minimum is nonpositive.

**Theorem.** Bob cannot guarantee the following commitment by the end of his tenth reply. He may commit at the start or after any of his replies up to that time. He can choose any positive odd threshold $t$ and one of the following promises for the final scores.

* At a named vertex $D_i\le -t$, and elsewhere $D_v\le t$.
* At a named pair $D_i+D_j\le 2-2t$, and elsewhere $D_v\le t$.
* At $t=1$ we even allow just the ceiling one throughout.

There is no bound on intermediate scores. The decision can depend on all moves so far. Each promise implies the comparison. In the pair case at least one member has score at most $-t$, since two odd scores greater than $-t$ sum to at least $4-2t$. If the maximum is in the pair its partner covers it. The ceiling one alone also suffices in T, since ten odd scores summing to four include a negative one. The theorem concerns the ten-vertex game, with no restriction on the moves Bob may use to honor a commitment. It allows a later choice or an entirely different strategy to win.

## 1. Necessary conditions

Write $d_i$ for the current scores at Alice's turn. She can keep taking free edges incident to one vertex, so she can force a final score there at least its current value. For a selected pair $i,j$ she can force a final sum at least

```math
 d_i+d_j+[ij\ \mathrm{free}].
```

If the internal edge is gone she takes crossing edges first. Otherwise she first takes the internal edge, gaining two, and then takes crossings. Bob can gain at most one more crossing than she does.

On a candidate outside set with ceiling $t$, all current scores must therefore be at most $t$. Two outside vertices scoring $t$ cannot have a free edge between them. Alice would take it, then sweep the star at an endpoint Bob failed to cover.

Suppose every score is at least minus two. This excludes every $t\ge5$ and excludes a single witness at three. For $t=3$ a pair must have scores minus two at both vertices with no remaining internal edge. There is one more obstruction. If some outside vertex scoring three has just one free crossing to the pair, Alice takes that crossing. Before her move each member of the pair had odd free degree since its score was minus two and its final score is odd. With the internal edge already gone, the number of free crossings was the sum of those two odd degrees and hence even. Bob must take a crossing too, since otherwise Alice can keep taking crossings to gain a strictly positive increment to the sum. But such a reply misses the outside vertex, so Alice can instead sweep it from four. Both requirements cannot be guaranteed.

For $t=1$, if any score exceeds one a pair is essential. There can be just one such score, and the pair must include it and a negative partner satisfying the pair inequality. If no score exceeds one and two ones are adjacent in the free graph, the pair must contain one of those ones and a negative partner. No free edge can remain between outside ones. These tests are only necessary. Passing a test is treated as immediate success for Bob by the search.

## 2. Handling a score of four

The red strategy keeps every score between minus two and three at the start of each turn until the first time a blue response leaves a four. In this range the preceding necessary conditions exclude every commitment along the chosen play. At the first breach, all other scores are at least minus three. If this happens on reply ten, no target works. At one or three the four must be in a pair and even its sum with minus three is positive. At five or more neither a single score nor a pair sum can be low enough.

On every earlier breach the verifier finds an actual winning continuation for Alice. She can force a score at least five at a vertex $h$ currently on four and at least minus three everywhere. With $f_i$ free incident edges the remaining demand in **red** edges for that floor is

```math
 r_i=(f_i-d_i-3)/2.
```

Add four to $r_h$. Alice takes an incident edge, reducing both endpoint demands by one, and then plays as second player in the fixed-demand game with colors exchanged. The verifier requires a positive solution for these demands. This rules out every subsequent target, even one chosen adaptively during this continuation. It also rules out a global ceiling one. No assumption is made that Bob must keep scores below four.

## 3. Finite verification

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 -Wall -Wextra delay16.cpp -o "$work/delay16"
"$work/delay16"
```

Use a 64-bit build with assertions enabled. Both traversals run in the same process, requiring several gigabytes of memory.

The [search](delay16.cpp) looks for a counterstrategy. On an Alice turn it grants success to Bob if the relaxed conditions permit any target or a score has reached minus three. If the deadline has been reached with no such success, Bob has failed. Otherwise Bob must have a successful reply to every red move. Replies leaving a four are handled by Section 2. At a failure the program saves Alice's move together with the vertex permutation used for the search key.

The [second traversal](walk16.h) starts again with the two scores of two and an explicit matrix of all 42 available edges. It uses those recorded red moves, checks their legality, and visits **every** blue reply to each selected edge, including all those leaving a four. It independently checks the necessary conditions and the deadline. In the default build the two traversals share the [fixed-demand solver](make_joint.cpp) for positive red continuations. Its [deficiency reduction](deficiency.md) and [fixed-phase rules](joint.md#3-operations-used-in-the-certificate) apply with colors exchanged. The four-bit fixed-demand fields are sufficient. After deleting vertices with covered demands and pairing duplicate singles, every retained demand is positive and at most four. Negative slack is rejected before caching and at most nine free incidences remain at any vertex. One single flag and the demand thus fit in four bits. Each fixed key includes all remaining ordinary edges and single flags.

For open states in the verified range, three bits per shifted score and all 45 adjacency bits under one permutation identify the position. The number of free edges fixes the round count. Both words are checked for reuse. Before printing success the second traversal must finish from the root, recording a position as checked only after all of its children pass. Thus the counterstrategy follows by backward induction. This is a lower bound on commitment time, not an unrestricted victory for Alice.

Our run checked 11,984,250 open nonterminal states and 279,768,688 blue replies, including 20,114,533 replies leaving a four before the deadline. Counts may vary with red move ordering. To use a different fixed-game implementation in the second traversal, compile with `-DALTERNATE16`. This uses the [standalone slack solver](replay15.cpp) on scores shifted by three, subtracting eight at the intended high vertex. It uses no deficiency-one shortcut and shares no fixed results with the search.
