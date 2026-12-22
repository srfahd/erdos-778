# How long can Alice delay a choice of target at threshold four?

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Write $H=12$. Use the [modified game and scores](strategy15.md) before any choice of Bob's strategy.

In the marked game on eleven vertices Alice can keep every score at least minus three and the sum of any two distinct scores at least minus five immediately after each of Bob's first $H$ moves. Thus even a strategy that switches the target pair arbitrarily cannot guarantee a final commitment by round $H$ to the joint target with threshold four, or to the simpler target of a single vertex at minus four. Indeed after a commitment Alice can always take an edge of largest remaining incidence on the indicated vertex or pair. Every one of her moves then contributes at least as much as Bob's next move costs. The same argument prevents any prescribed convex average of scores from being forced down to minus four. This is a strategy specific to delaying threshold four. Alice need not simultaneously prevent a commitment to threshold two.

**Invariant.** Alice takes the edge between 1 and 2, with mark 0. Put $s_i=D_i+2$, using the current modified scores. At the start of each of the first $H$ blue turns she ensures that all slacks are nonnegative and no free edge joins two zero slacks. Thus when Bob moves at most one vertex has slack minus one and none has less. Note that slack has the parity of the current number of free incident edges.

**Short horizons.** With one blue move left the invariant suffices. With two left the following extra conditions suffice. Each vertex of slack one has at most one neighbor of slack zero. If two adjacent vertices of slack one each have such a neighbor, it is the same neighbor.

Indeed if Bob hits a zero, its positive even number of free incident edges lets Alice reply there. Any new zero at the other endpoint cannot be adjacent to an old zero, since its only previous zero neighbor was the one just used. If Bob hits no zero, he creates at most two new zeros, nonadjacent. Any edges joining them to old zeros all share one old endpoint by the extra conditions. Alice plays there if necessary. Otherwise any reply works.

With three left, strictly positive slacks suffice. The next blue move creates at most two zeros, nonadjacent. Alice hits one of the new zeros if any has a free incident edge. This leaves at most one nonisolated zero, enough for the two-move conditions.

**Finite search.** Before each blue turn check the invariant. At larger horizons the search demands additional slack tests and then tries every available blue move, seeking one red reply preserving the strategy down to the short horizons. Filters on red moves can only discard possible strategies. The move generator's required endpoint restriction never applies on Bob's turn because the invariant has already been checked. The search stores the depth, all slacks and all free adjacencies under a common ordering of vertices, with separate bits for every field. Slot collisions can result in recomputation. Equality of both key words is required before reusing a result.

**Reductions used in the check.** With $d$ blue turns left including the impending one, a vertex with $s_i\ge d$ can be dropped. It will retain nonnegative slack even after every subsequent blue move up to the deadline. The same applies if its slack covers the number of unreserved incident moves. Edges to a dropped vertex become single moves at the remaining endpoint. Eagerly reserve pairs of singles at a vertex to be split, leaving at most one. This preserves current slack in the abstract residual game and its parity. Thus the number of singles is determined by the slack and the residual graph degree. In particular slack at least the graph degree suffices for dropping the vertex, because if a single is present equality with that degree is impossible.

For reserved moves Alice answers the first blue move with its mate. They cancel at the common vertex. At the intermediate blue step only the common vertex can become negative, since the other endpoint is already protected. Both endpoints of any ignored blue move are protected. A vertex dropped with older reserved pairs has slack at least zero between each of those pairs, so a first blue move on such a pair can lower it at most to minus one. The dropped endpoint on that move was removed before this reservation and still has slack at least zero afterwards. If a simulated pass is needed, Alice takes a spare real edge but keeps it available in the simulation. Any real blue move stays legal and all real scores dominate the simulated scores.

At a vertex with a single and a graph edge, cover only the graph edge for Bob by exchanging the two names if he takes the single. Until the other move is taken the second graph endpoint has one more unit of actual slack. Afterwards the difference is either zero or two. The comparison of scores thus holds at all intervening turns. This argument uses only the protected status of the dropped endpoint, whose individual guarantee allows arbitrary colors on the unreserved moves incident at its removal.

In the prescribed fifteen-vertex opening played exterior first this gives another conditional restriction. Each exterior score is at least minus two. After every one of the first $H$ blue moves on the remaining core, the lower bounds therefore hold on the entire board, and no such commitment in these rounds can be guaranteed. This restriction and the forced 9–9 tie against a different red strategy must not be interpreted as simultaneous claims.

Here the initial move is already one of [Bob's winning branches](strategy15.md#1-which-plays-are-covered). Thus the obstruction concerns a commitment to four, even when Bob can guarantee the comparison by other means.

Run the [checker](delay15.cpp) independently using GCC or Clang. It uses about 1 GiB for its table and can take several minutes. A zero exit status and `result 1` confirm the strategy.

```sh
work=$(mktemp -d)
c++ -O3 -std=c++17 delay15.cpp -o "$work/delay"
"$work/delay" 12
```
