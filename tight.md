# Two consecutive attacks from vertices with zero slack

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

This applies to the simultaneous blue degree requirements used in the reductions of [Erdős 778(iii)](https://www.erdosproblems.com/778). The conclusion concerns **only** the specified requirements. The original maximum-degree comparison may permit a different strategy.

## An obstruction on any simple graph

Alice has the move. Let $G$ be the graph of free edges. If vertex $v$ still needs $b(v)$ blue incidences write $s(v)=d_G(v)-2b(v)$ for its slack. Do not truncate a negative demand. A red edge decreases both slacks by one, and a blue edge increases both by one. If any slack is negative Alice can defeat the requirements by taking every next available edge at that vertex. Bob then gets at most half the remaining degree there. Call a vertex with zero slack tight. When Alice touches it Bob must answer there or lose. If there is no reply at all, the demand there already fails.

Let $S$ be any set of tight vertices. For a vertex $a$ outside it put $F_a=N_G(a)\cap S$. Two adjacent tight vertices suffice for Alice to win. Otherwise the following are necessary for Bob.

1. For every $a$ outside $S$, $s(a)\ge |F_a|$.
2. Suppose equality holds at $a$. Let $B$ be the neighbors $b$ of $a$ outside $S$ satisfying $s(b)=|F_b|$. Then it is possible to choose **distinct** representatives $t_b\in F_a\cap F_b$ for all $b\in B$.

**Proof.** Alice attacks $a$ from each member $t$ of $F_a$, taking $ta$. Bob is forced to play another edge at $t$. As $S$ is independent, he cannot block the next such attack. He cannot touch $a$ in these replies either. This proves the first inequality.

In the equality case $a$ becomes tight and the members of $S$ stay tight. Bob has to touch every vertex of $B$ in these replies. Otherwise choose a missed $b$. Alice attacks it from each member of $F_b$. All these edges are still free. No reply at a member of $S$ can now touch $a$, since no such free edge remains. So $a$ and $b$ are tight with $ab$ free. Taking $ab$ wins since a single blue reply cannot restore both. To touch all of $B$ in the first sequence Bob must use edges $t_b b$ with the stated distinct representatives. This proves the second claim.

For instance if $r$ tight vertices have a common free neighborhood containing a star with $r+1$ leaves, and the center and leaves have slack at most $r$, Alice wins. Either the first inequality fails or the center requires $r+1$ representatives from only $r$ choices.

## A sharp distinction on nine and ten

Delete the edges within a set of $k$ corners of a clique on $k+m$ vertices, with $m$ even, $k\ge2$ and $m\ge k+1$. Require $m/2$ blue edges at each ordinary vertex and at each of at least $k-1$ prescribed corners. The ordinary slack is $k-1$. Use $k-1$ tight corners and a star among the ordinary vertices to see that Alice wins.

For $m=6$ and $k=3,4$ this gives an exact threshold. Suppose each corner needs either two or three and each ordinary vertex needs three. Bob wins **if and only if at least two corners need only two**. Necessity follows from the attack. Sufficiency follows from [the nine-vertex test and its extension to ten](weakmark.md#a-small-auxiliary-game), by decreasing demands if necessary.

## The diamond of five holes

On ten delete the five edges of two triangles sharing an edge. Require three blue incidences everywhere. Alice takes the remaining edge among the four corners. All four are now tight. If the blue reply joins two ordinary vertices, all four corners stay tight and each untouched ordinary vertex violates the first inequality. Otherwise three corners stay tight. They are joined to five untouched ordinary vertices of slack three. The star obstruction with $r=3$ decides the game for Alice. In particular one cannot extend the [four-hole theorem](paths18.md#four-holes) to all five-hole graphs of maximum degree three.
