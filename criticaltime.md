# More time after the last ordinary spoke

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [the critical-row argument](criticalrows.md) let $g$ be the even number of core moves still free. Keep all notation from there. In particular $b=(m-3)/2\ge2$ and $T$ is the nonnegative shift in the two scores at $p,q$.

**Theorem.** Bob wins this continuation if $g\le b+T$. In particular up to $(m-3)/2$ free core edges are allowed.

## A prescribed red edge

Bob moving second on the remaining core can force a strict win. If he can force a heavy win by moving first instead, start in the core and split the exterior as before. Otherwise Alice moving second on the remaining core can prevent a heavy win.

She can also do this moving first with **any prescribed red opening**. Keep this opening available to her simulated second-player strategy. When the strategy asks for the extra edge already taken in red, play any remaining edge in red and make it the new extra edge. All actual blue moves are legal in the simulation. The remaining board had even size. After the last actual blue, the simulation ends by playing its only remaining edge in red. Thus its colors agree exactly with the actual colors, even though the property being simulated need not be monotone.

Play this against the strict second-player win for Bob. The result must be light. In particular every free edge occurs in red in some light coloring.

## Active vertices

Call a vertex active if it has positive free degree. Write $W_i=(l_i-s_i)/2$ as before, so that its final score with $r_i$ red edges among the $l_i$ remaining edges is
```math
 2(r_i-W_i).
```
Every active vertex has $W_i\ge1$ by the prescribed red edge. Every inactive vertex has $`W_i\in\{0,1\}`$ by existence of a light coloring. Their sum over all vertices is $g+1$.

If all $W_i\le1$, no heavy outcome is possible. Allow all positive rows to contribute three, using the [exterior criterion](criticalrows.md#an-exterior-criterion) since $b+T>0$. If there are no positive rows use [the earlier test](lastfight.md).

Otherwise there are at most $g$ active vertices. All possible heavy maxima and minima are active, since the inactive vertices have fixed scores in $`\{-2,0\}`$. If there are fewer than $b+T$ active vertices, protect their open positive rows and conclude as before. It remains to consider equality
```math
 g=b+T=|\{i:l_i>0\}|.
```
One vertex $y$ has $W_y=2$, all other active vertices have $W_i=1$ and inactive vertices have $W_i=0$. In particular $y$ is active. The size $g=2$ is impossible on two active vertices in a simple graph.

## The equality case

Alice can start on the remaining core with any red $yx$. Once played, no score can finish below minus two. Therefore Bob's strict strategy must now force a light outcome. After his answer, $x$ must be isolated since another red edge there would give a positive score. Every vertex still incident with a free edge has at most one more red edge possible in a light outcome. Each free edge is adjacent to at most one other free edge. Otherwise Alice takes the edge and, after Bob's answer, any remaining adjacent edge, contradicting the forced light outcome.

Thus the $g-2$ free edges form single edges and two-edge paths, using at least $3(g-2)/2$ vertices. At most $g-1$ are available since $x$ was isolated. Hence $g\le4$.

For $g=4$ the degree of $y$ before this red opening was at least two. Otherwise both $x,y$ would be isolated after the first two moves, leaving only two vertices for two edges. In a heavy outcome $y$ must receive no red edge since no other vertex can fall below minus two. Only two blue edges are available, so $y$ must have degree exactly two if any heavy outcome is possible. Each neighbor $x$ of $y$ had degree at most two, by the required isolation of $x$ after a red $yx$ and one blue reply. In the heavy outcome each such neighbor gets a blue and hence has score at most zero. Consequently it suffices to protect $y$ and the only other active vertex outside $y$ and its two neighbors. This uses at most two rows, less than $b+T=4$ as required.
