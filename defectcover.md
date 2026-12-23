# The possible negative vertices cover their free component

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In the [residual game](twoactive.md), assume Bob can force a strict win as second player but cannot force a heavy win as first player. As in [the two-defect theorem](twodefect.md), let $D$ consist of all vertices that can score minus two in a light coloring. A light coloring has equal numbers of red and blue edges, one vertex of score minus two and all others zero. Neither strategy is imposed on the colorings in this definition.

**Theorem.** All of $D$ belongs to one component $H$ of the free graph. It is a vertex cover of $H$. In fact each edge of $H$ belongs to a path of length two on which swapping red and blue in some light coloring gives another light coloring, moving the negative score from one end of the path to the other. The graph on $D$ joining the two possible ends of each such exchange is connected.

Consequently $H$ is bipartite if and only if $D$ is independent. In the bipartite case $D$ is exactly one part. Every vertex of $H$ outside $D$ has at least two neighbors in $D$.

## Moving the negative score

Every free edge occurs in each color in some light coloring by [the prescribed-edge argument](twoactive.md#reducing-to-a-finite-list). We will use the notation there. The blue degrees have values $U_i$ except at the negative vertex, where the value is $U_i+1$. The red degrees are $W_i$, except for $W_i-1$ at the negative vertex. In particular $W_i\ge1$ at every active vertex. The negative vertex cannot be isolated by [the last exchange](twodefect.md#exchanges).

Take two light colorings $F,G$ with distinct negative vertices $x,a$. In their symmetric difference of blue sets, label edges by their color in $F$. The degrees in the two colors are equal at every vertex except for one surplus blue at $x$ and one surplus red at $a$. Pair incident edges of opposite colors at each vertex, leaving just the two surplus incidences unpaired. Following the pairings from the surplus blue produces an alternating trail ending with the surplus red. Edges are never repeated, though vertices may be.

Reversing the colors on any even-length prefix gives another light coloring. Its negative vertex is the current end of the prefix. This follows by cancellation at every internal visit, including when a vertex is visited more than once. Two consecutive steps from an even position along the trail exchange the negative vertex by a path of length two, since the free graph is simple. In particular the exchange graph on $D$ is connected, and all its vertices are in one free component.

Now fix an edge $au$ with $a\in D$. Take $F$ with $au$ blue and take $G$ with negative vertex $a$. If the negative vertex in $F$ is already $a$, nothing more is needed. Otherwise take the trail just constructed. If the trail avoids $au$, reverse its colors. If it uses $au$, stop just before that edge and reverse only the prefix up to that point. This prefix has even length since $au$ is blue in $F$. Either way we have a light coloring with $au$ still blue and its negative vertex at one end of $au$.

Therefore $au$ belongs to a direct exchange. At its other endpoint there is a red edge since that endpoint has red degree at least one. Exchange this red with the blue $au$. Only the old and new negative vertices change score.

## No edge leaves the neighborhood

Suppose now that $u\notin D$ has a neighbor $a\in D$. The preceding construction places the negative vertex at $a$ with $au$ blue. Every one of the $W_u$ red edges at $u$ then goes to $D$, since each can complete a direct exchange. Therefore
```math
 |N(u)\cap D|\ge W_u+1.
```

If there were an edge $uv$ with $v\notin D$, take a light coloring with $uv$ red. By the inequality, some $au$ with $a\in D$ is blue in this coloring. Move the negative vertex to $a$ while keeping $au$ blue as above. The red $uv$ is also preserved. Indeed any red edge of the alternating trail ends an even prefix, so one of its endpoints is in $D$. Now exchange $au$ and $uv$ to place the negative vertex at $v$, a contradiction.

Thus every vertex outside $D$ adjacent to it has all its neighbors in $D$. This proves the cover assertion and extends the direct exchange property to every edge of $H$. If $D$ is independent, its complement in $H$ gives the other independent part. Conversely in a bipartite $H$, an exchange of length two keeps both ends in the same part. Connectivity of the exchange graph puts all of $D$ on one side, and the cover assertion ensures that it fills that side.
