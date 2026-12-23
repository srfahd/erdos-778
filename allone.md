# Classification with one missing assignment and no score bound

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence notation](borderhall.md), with $2r$ moves on $n$ active vertices. Assume Bob can force a strict win as second player but cannot force a heavy win as first player.

**Theorem.** If the maximum Hall deficiency is at most one, the game belongs to [the two-center family](twoactive.md#the-family-and-its-application). This requires no further restriction on the scores or degrees.

By [the pairing classification](hallactive.md) and [the zero-slack case](zeroslack.md), it suffices to exclude a maximum of one with a negative slack. Take $r\ge7$ by [the finite classification](twoactive.md). Since $d(V)=2r+2-2n\le1$, we have $n\ge r+1$. The sum of the positive demands on $Y$ is $2r+1-n$.

There is exactly one vertex $z$ with negative slack. Indeed $`d(\{z\})=-t_z=1`$ and two such vertices would give deficiency at least two. Thus $s_z=-3$ and $l_z=2b_z-1\ge3$ by the [light coloring bounds](twoactive.md#reducing-to-a-finite-list). Every set of deficiency one inside $Y$ contains $z$ by supermodularity. On opening any edge at $z$ in red, all remaining demands admit a pairing.

## A neighbor with positive demand

Suppose first that $z$ has a neighbor in $Y$. Alice opens on that edge. The saving of one red move forces $n=r+1$ by [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible). As in [the argument with one opening](zeroslack.md#an-opening-and-three-moves-left-unassigned), there are $r-2$ remaining units of demand, with $2r-1$ moves still free and Bob next. Thus exactly two vertices still have positive demand, each at least two, and they meet at least $2r-2$ free edges. This count uses only the pairing after the opening. It holds for every opening at $z$ within $Y$.

One of these two vertices is $z$, since $b_z\ge2$ originally. Call the other $w$. Together they must have met $2r-1$ edges originally and both are universal. Open instead with $zw$. Both survive by the lower bound on their demands and no other positive demand can remain. Thus these were the only two positive demands originally. They sum to $r$, and both degrees are $r$, so the initial scores of the pair sum to minus four. As in [the universal pair argument](zeroslack.md#playing-first-in-blue), Bob can start with $zw$ in blue and split all links to the other vertices, leaving the single outside edge red. This forces a heavy win, a contradiction.

## Isolating the negative slack

Hence $z$ has no neighbor in $Y$. Put $`P=Y\setminus\{z\}`$, $Z=V\setminus Y$ and $q=|Y|$. Alice opens any edge at $z$, saving no move. The pairing meets all demands, so $n\le r+2$ by timing. The slack at $z$ is now zero. All its remaining edges must therefore be assigned to it.

Every vertex in $P$ has positive slack. Indeed a second zero would also have all its edges assigned to it. Pair up all unassigned moves except one. Alice can ensure every pair splits exactly. She answers each new opening with its mate. If Bob takes the singleton early, she opens a pair and renews her opening whenever Bob completes it. Both vertices of zero slack would then finish at minus two. As all demands would be met, Bob's strict strategy would have to yield a light outcome, impossible.

Every vertex in $Z$ has $W_i=1$ and hence receives at most one red edge in any light coloring. At least $r-|Z|$ red edges must therefore be internal to $P$. If $P$ spans any edge, it spans at least $r-|Z|+1$ since [any edge can be blue in a light coloring](twoactive.md#reducing-to-a-finite-list).

We claim $P$ spans at least two edges. For $q\ge3$, we have $r-|Z|\ge q-2\ge1$, proving this. With $q\le2$, no edge is internal to $Y$. Thus $|Z|\ge r$. For $q=1$, the degree of $z$ is at least $2(r-1)-1>n-1$, impossible. For $q=2$ we have $n=r+2$ and $|Z|=r$. No edge can lie inside $Z$, as it could be red and violate the count. Both vertices of $Y$ are therefore joined to all $r$ vertices of $Z$. In every light outcome all of $Z$ receive exactly one red edge each. By [the two-defect theorem](twodefect.md) this forces the classified scores, excluding $s_z=-3$.

## Saving once away from the zero

Pair all remaining edges at $z$ and answer any blue opening there by its mate until Bob's first move elsewhere. On the board away from $z$ the demands on $P$ satisfy Hall's condition. In fact their incident edges were disjoint from the edges at $z$. All their slacks are positive and at least two eligible edges exist. Thus on this first blue move elsewhere, Alice can answer with an eligible edge and restore Hall's condition by [the tight intersection argument](onefailure.md#making-a-second-saving). She has saved one move. This excludes $n=r+2$ by timing.

It remains that $n=r+1$. Here $P$ spans at least $q$ edges by the light coloring count, so $q\ge4$ by simplicity. Write $k=r-b_z$. At the start of play away from $z$ there are $2k+1$ edges and $k$ units of demand away from $z$. After the blue move and the red saving these counts become $2k-1$ and $k-2$. Also
```math
 2b_z-1\le |Z|=r+1-q,\qquad 2k\ge r+q-2\ge r+2.
```
In particular there is still positive demand away from $z$.

Use the Hall assignment on these $2k-1$ moves, leaving three unassigned. Keep any outstanding pairs at $z$ as well. As in [the three unassigned moves lemma](nopending.md), every edge between still demanded vertices away from $z$ must be blue in the split play. Indeed any additional saving would contradict timing, even if Bob mixed the boards. Alice can choose either of two unassigned edges after Bob takes the first of the three. She can then finish splitting all pairs.

The vertex $z$ finishes at minus two regardless of the choice. This remains true even if all its pairs were already played before the first blue move elsewhere. Hence every other vertex must finish at zero. Each still demanded vertex away from $z$ must receive an extra red incidence beyond its own pairs. It cannot get one from any pair at $z$, or from another demand list since edges between demanded vertices are blue. Thus the sole red unassigned edge must meet every such vertex, and it can meet at most one. There is exactly one, say $w$.

Both unassigned edges available for Alice's choice must meet $w$. Together with the assigned moves this requires at least $2k-2\ge r$ edges at $w$ away from $z$. There are only $r-1$ other vertices besides $w,z$. This contradiction proves the theorem.
