# Three possible positions of the negative score

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Assume the hypotheses of [the defect cover theorem](defectcover.md). Thus on an even number of free edges Bob can force a strict win as second player but cannot force a heavy win as first player. The possible locations of the negative vertex in all light colorings form a set $D$ covering its free component $H$.

**Proposition.** If $|D|=3$, then $H$ is bipartite with one part exactly $D$. Every vertex in the other part has degree two or three. Its initial score is zero in degree two and either minus one or one in degree three.

## Internal exchanges

In a light coloring the number of red edges internal to $D$ is constant. Indeed the red degrees in $D$ sum to $\sum_{i\in D}W_i-1$, and the number of red edges leaving $D$ equals $\sum_{i\in H\setminus D}W_i$ by the vertex cover property. Subtract and divide by two.

If there is any internal edge, it occurs in a direct exchange by [the cover theorem](defectcover.md). Both edges of this exchange must be internal since the exchange moves the negative vertex between two vertices of $D$. Write them as blue $ab$ and red $bc$, with $a$ the initial negative vertex. Every red edge at $b$ ends in $D$, since otherwise a further exchange with $ab$ would place the negative vertex outside $D$. Hence $W_b=1$.

If the only two internal edges are $ab,bc$, precisely one is red in every light coloring. This prevents $b$ from being the negative vertex, a contradiction.

Suppose the three internal edges form a triangle. If two are red, $ac$ remains red both before and after the indicated exchange. Thus $W_a,W_c\ge2$ since both can be negative while incident with this red edge. But an internal exchange using $ac$ must have its middle vertex in $`\{a,c\}`$, which would give $W_a=1$ or $W_c=1$.

If just one is red, say $ab$, the negative vertex must be $c$. Indeed if $a$ were negative then the blue $ac$ would require every red edge at $c$ to be internal, whereas $W_c\ge1$ and neither internal edge at $c$ is red. The same applies to $b$. With $c$ negative, the two blue edges from $c$ show that $W_a=W_b=1$. Each edge can be the sole internal red in some light coloring, so all three vertices have $W_i=1$. No red edge can leave $D$ in a light coloring, since the one internal red accounts for the two required incidences. Every edge occurs in red in some light coloring. Thus the triangle is a whole component and its three initial scores are zero.

## Excluding a separate triangle

All scores on this triangle are always between minus two and two. Therefore the heavy-win test depends only on the rest $C$ of the board. A heavy minimum must be in $C$, and when there is such a minimum the triangle cannot violate the strict comparison with it.

Alice can prevent a heavy win playing second on $C$ alone. Simulate her second-player strategy on the entire board against the actual blue moves on $C$. If the simulation calls for a triangle edge or an edge already taken in red in reality, take any available edge of $C$ in red instead. Every actual blue is available in the simulation. If the board of $C$ fills first, finish the simulation hypothetically. Every simulated red in $C$ is actually red. More red edges can only help Alice avoid a heavy win.

Now let Alice play first on the full board. Start on the triangle and answer blue moves there by another triangle edge when possible. Respond to blue moves in $C$ by the strategy just obtained. The triangle and $C$ both have odd size. If $C$ fills on a blue move with the triangle still unfinished, take another triangle edge. In all cases Alice gets at least two triangle edges. They meet at a vertex of score two, making a light win impossible. Since the play on $C$ also excludes a heavy win, this contradicts Bob's strict win as second player.

Hence $D$ is independent. The characterization of the two parts follows from [the cover theorem](defectcover.md). If $u$ lies in the other part then $1\le W_u\le l_u-1$ there, giving the stated scores.
