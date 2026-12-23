# A necessary condition for fixing individual ceilings

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game](adaptive.md) on $n$ vertices. Alice adds one
at each endpoint of her red edge, Bob subtracts one at each endpoint
of his blue edge. The game ends when the graph is full. We study
ceilings on individual signed scores, allowing the other vertices
to finish at any score.

## Necessary slack

Consider any position with Alice next. Bob must guarantee final
upper bounds $b_i$ at vertices $i$ in a set $U$ of size $u\ge1$.
Write $s_i=b_i-d_i$ for the current slack where $d_i$ is the
current score. We use integer scores and bounds. Put $L=\sum_U s_i$
and let $M$ be the number of free edges induced by $U$. Edges not
in this subgraph remain playable.

**Lemma.** Every slack is nonnegative. For every integer $D>0$,
```math
 M \le uD^2-\sum_{i\in U}(D-s_i)_+^2+\frac{(u-1)L}{D}
   \le \left(2D+\frac{u-1}{D}\right)L,
```
where $x_+=\max(x,0)$. In particular, a clique still almost
completely free with bounded initial scores cannot have a fixed
common ceiling independent of the order.

Indeed Alice can keep taking free edges at any chosen vertex so
its current score at an Alice turn is a lower bound she can force
there. Thus every slack must be nonnegative after each full round.
Use
```math
 V=\sum_{i\in U}(D-s_i)_+^2,\qquad
 g(s)=\big(2(D-s)+1\big)_+.
```
The increase on a red edge in $U$ is the sum of $g(s_i)$ over its
two ends. Choose such an edge maximizing this sum, say $A$, for as
long as $A>2D+2$. Each blue endpoint outside $U$ costs nothing.
An endpoint in $U$ already used by the red edge costs $g(s_i)$,
using the slack just before the red move. At any other endpoint
in $U$ the cost is $g(s_i+1)$.

The loss to a blue reply is at most $A-2$. In fact $A$ is even
since both terms must be positive, so $A\ge 2D+4$. If at most one
blue end contributes a positive cost, the loss is at most $2D+1$.
Otherwise both ends lie in $U$. Their original $g$ values sum to at
most $A$. At least one of the ends was off the red edge, by simplicity,
and its cost is smaller by two. This argument also allows no reply.

Each round therefore increases $V$ by at least two at its end, as
long as Bob avoids a violation. It costs at most two edges of the
induced graph. Also $V\le uD^2$ and the total slack does not
increase since each red uses both ends in $U$. At the stopping time
every free edge $ij$ in $U$ satisfies $s_i+s_j\ge D$, since otherwise
the red gain would be at least $2D+4$. Their number is thus at most
$(u-1)L/D$ by summing over edges. This gives the first inequality.
Use $(D-s)_+^2\ge D^2-2Ds$ for the second.
