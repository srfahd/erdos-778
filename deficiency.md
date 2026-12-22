# A reduction for the remaining blue demands

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

It is Alice's turn. The moves are the edges of a finite simple graph $G$ on $V$ and possibly some singles at each vertex. A single is a move incident only to its named vertex. Bob needs at least $b_i$ further blue incidences at each vertex $i$, where each $b_i$ is an **integer**. Nonpositive demands are allowed. Write $f_i$ for the number of remaining moves incident to $i$, including singles, and put

```math
 s_i=f_i-2b_i.
```

A red move lowers the slack $s_i$ by one at each endpoint. A blue move raises it by one there. If any slack is negative, Alice can prevent that demand by always playing at the vertex while possible. Bob gets at most $\lfloor f_i/2\rfloor$ of its moves.

For $T\subseteq V$, let $e(T)$ count the graph edges internal to $T$, excluding all singles. Define

```math
 s(T)=\sum_{i\in T}s_i,\qquad
 \delta(T)=e(T)-s(T),\qquad
 d=\max_{T\subseteq V}\delta(T).
```

The empty set gives $d\ge0$. Let $S$ be an inclusion-minimal set attaining $d$.

**Reduction.** Bob wins if $d=0$. In general it suffices to win on $G[S]$, retaining the original demands and singles at $S$ and treating each crossing edge as one additional single at its endpoint in $S$. This keeps $f_i$ and $s_i$ unchanged on $S$. When $d=1$ and the slacks are nonnegative, Bob wins precisely when $G[S]$ contains a cycle.

### The Hall assignment

If a slack is negative its vertex belongs to every maximizing set, since adding it would strictly increase deficiency. This case already fails in the reduced game. Henceforth assume all slacks are nonnegative. Assign each graph edge outside $G[S]$, including every crossing edge, to one of its endpoints outside $S$, using at most $s_i$ assignments at $i$. To see that this is possible, give $i$ that many slots. For any collection of the edges to be assigned let $T$ be the set of all their endpoints outside $S$. Their number is at most

```math
 e(S\cup T)-e(S)\le s(T)
```

by maximality of $\delta(S)$. Hall's marriage theorem gives the assignment.

At an outside vertex $i$, at least $f_i-s_i=2b_i$ incident moves remain after excluding the edges assigned to $i$. These moves are its singles and edges with both endpoints outside $S$ assigned to the other endpoint. The lists are disjoint and avoid every move of the game on $S$. Reserve $b_i$ disjoint pairs from the list at $i$. Answering the first move in each pair with its mate supplies the demand. If $b_i\le0$ no reservation is needed. When $d=0$ we take $S=\varnothing$, so this proves the first assertion.

All these strategies can be interleaved. Bob answers within the part in which Alice played. He may pass in the simulation on an unused move or when the part ends without a reply. To implement a pass, take any free real move in blue and leave it free in the simulation. If a simulated blue reply was taken earlier in real play, again take a spare if possible. Real red moves remain available in the simulation. When the real game ends, finish the simulation hypothetically. Every simulated blue move is blue in real play, which suffices for lower bounds on blue incidences.

The reduction also works in the reverse direction. Against red play confined to moves meeting $S$, a winning strategy on the original board would supply the demands in $S$ even if its replies away from $S$ were counted as passes. Once all moves meeting $S$ have been taken, no continuation can alter these incidences. Such passes can be implemented in the smaller game by the same spare-move argument.

### Finding the smallest maximizing set

Orient all graph edges and put $a_i=\deg^+(i)-s_i$. Whenever a directed path leads from a vertex with $a_i>0$ to one with $a_j<0$, reverse that path. The sum of the positive $a_i$ decreases by one. At termination take all vertices reachable from positive vertices, including those starting vertices themselves, as $S$. No vertex in $S$ has negative $a_i$, and no arc leaves $S$. Writing $o(T)$ for the number of arcs leaving $T$, we have

```math
 \delta(T)=\sum_{i\in T}a_i-o(T)
 \le \sum_{i\in V}\max(a_i,0).
```

Equality holds for $S$. Every set attaining equality must contain all positive vertices and have no outgoing arc, hence must contain $S$. This also proves uniqueness of the inclusion-minimal maximizer.

### Deficiency one

By the reduction, work on $G[S]$ with the specified singles. We have $e(S)=s(S)+1$ and $e(T)\le s(T)$ for every proper subset $T$ of $S$. The graph on $S$ is connected, since otherwise the deficiencies of its components would sum to at most zero. Nonnegative slack excludes a singleton $S$.

**Tree case.** Removing a vertex $i$ from $S$ gives $\deg_{G[S]}(i)-s_i\ge1$. If $G[S]$ is a tree, these differences sum to $2e(S)-s(S)=|S|$, so each is one. Alice takes the edge from a leaf $i$ to its neighbor $j$. The zero slack at $i$ forces Bob to reply there, since otherwise Alice can attack that vertex alone. The reply cannot meet another vertex of the remaining tree. Deleting the leaf now preserves $s_k=\deg(k)-1$ on that tree, since only $j$ lost one unit of slack. Repeat until the last vertex has slack $-1$. Thus Bob cannot meet all the demands.

**Cyclic case.** We argue by induction on $|S|$. It suffices to handle a first red graph edge. Indeed, for a first red single at $u$ simulate a red graph edge at $u$, which exists by connectedness. Exchange these two move names for the rest of play. A blue single in the simulation becomes a real blue graph edge incident to the same vertex. All other blue moves are unchanged, so the simulated guarantees still hold.

Let Alice take $uv$. Write $H=G[S]-uv$, still using the slacks from **before** her move. Every subset $T$ spans at most $s(T)$ edges in $H$, with equality on $S$. By the slot assignment above, orient the edges of $H$ so that every vertex has outdegree exactly $s_i$, directing each edge away from its assigned endpoint. For $T\subseteq S$ let $o(T)$ count arcs leaving $T$ in $H$. Immediately after the red move the deficiency on $T$ is

```math
 -o(T)+[u\in T]+[v\in T].
```

Here brackets denote indicators. A blue graph edge lowers this quantity by one per endpoint in $T$ and by one more if internal to $T$. A blue single lowers it by one if incident to $T$.

Let $U,V'$ be the vertices reachable in $H$ from $u,v$ respectively, including the starting vertices. Their union has no outgoing arc and contains both starting vertices. It must equal $S$, since a proper such set would already have had deficiency one before the red move.

*Suppose the two reachable sets intersect.* Choose a common vertex $z$ minimizing the sum of the two directed distances to it. Shortest paths from $u$ and $v$ to $z$ have no other common vertex, since an earlier meeting would have smaller distance sum. One path may be empty. Take any edge of $H$ incident to $z$ in blue. At least one path is nonempty, so such an edge exists.

If $z\notin T$, each of $u,v$ in $T$ gives a distinct outgoing arc on its path to $z$. Hence the deficiency on $T$ is already nonpositive after the red move. If $z\in T$ and at most one starting vertex belongs to $T$, the blue incidence at $z$ suffices. If $T$ is proper and contains both starting vertices, then $o(T)\ge1$ because their reachable sets cover $S$. Again the blue incidence at $z$ suffices. On $S$ itself the red move leaves deficiency two, and the blue edge lowers it by three. Thus all deficiencies are now nonpositive and the Hall assignment finishes the game.

*Suppose the reachable sets are disjoint.* No edge of $H$ joins them, since both are closed under outgoing arcs. Each is connected and $uv$ was a bridge. Interchange the names if needed so that $V'$ contains a cycle. Bob takes an edge at $u$ in $U$. If $`U=\{u\}`$, then $s_u=0$ by the orientation. Its original $f_u$ was positive and even, so at least one single remains there for the reply.

For $T\subseteq U$, the blue incidence at $u$ cancels the only possible increase in the displayed deficiency, so the Hall assignment suffices on $U$. On $V'$ the deficiency is one. Each proper $T\subset V'$ has deficiency at most zero, since a set containing $v$ and omitting any vertex reachable from it has an outgoing arc. All slacks there are consequently nonnegative. The induction hypothesis applies to the smaller cyclic graph on $V'$. Interleaving the two strategies completes the proof.
