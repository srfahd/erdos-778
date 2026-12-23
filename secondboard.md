# The minimal board of deficiency two

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](almosthall.md) with **positive** slacks. Let $M$ be inclusion-minimal with deficiency two, assuming maximum deficiency two. Give this board all moves meeting $M$, treating crossings as singles.

**Lemma.** On this board Alice can meet every demand in at most $B-1$ moves where $B$ is the sum of its demands. More precisely, either she saves two moves, or in her first turn on the board she takes an internal edge and the remaining demands admit a pairing. This works in either starting order.

Each vertex of $M$ has internal degree at least $t_i+1\ge2$ by minimality, and $|M|\ge4$. If $M$ is disconnected, every component has positive deficiency by minimality and they must be two components of deficiency one. Apply [the one-unit lemma](almosthall.md) to each, saving two moves in total.

Assume $M$ is connected. If Alice can initiate, she takes any internal edge. The deficiency of $M$ drops by three, and every proper subset had deficiency at most one. If maximum one remains, the one-unit lemma gives the second saving. Otherwise she can pair.

Now suppose Bob starts here with $h$. Alice wants to take an internal edge meeting every proper set of deficiency one touched by $h$. This brings the maximum down to at most one. Indeed $M$ gains one and loses three, and any raised proper set of deficiency two loses at least one. As usual, after this reply vertices of zero remaining demand are dropped, converting their remaining crossings to singles.

If $h$ is a single, take any internal edge at its vertex. If $h=xy$ and no proper set of deficiency one contains $x$ while missing $y$, take any other internal edge at $y$. Use the symmetric choice if possible. In all these cases at most one slack is now zero, so maximum one again gives the second saving.

Otherwise, as in [the one-unit argument](almosthall.md#the-first-reply-on-the-minimal-board), let $X$ be the smallest set of deficiency one containing $x$ but not $y$, and $Y$ the reverse. These exist by supermodularity since unions in either family stay proper. The identity
```math
 d(X\cap Y)+d(X\cup Y)=d(X)+d(Y)+e(X\setminus Y,Y\setminus X)
```
gives $X\cup Y=M$, $d(X\cap Y)=1$ and $h$ as the unique edge joining the differences. Take an edge from the nonempty intersection to its complement. It meets both $X,Y$. For a proper set $Z$ of deficiency one containing both $x,y$, either it contains the intersection or it misses a vertex there. In the latter case $X\cap Z$ has deficiency at most zero by minimality of $X$, forcing $X\cup Z=M$. Similarly $Y\cup Z=M$. So $Z$ contains the complement of the intersection, as needed.

Both ends of $h$ might now have zero slack. But if the chosen edge goes to $X\setminus Y$, then $Y$ has gained one unit of deficiency and lost exactly one, retaining deficiency one. Dropping vertices of zero remaining demand cannot lower it. Use a minimal subset of the remaining part of $Y$ of deficiency one. This omits $x$, so at most one slack there is zero. Apply the one-unit lemma on this smaller board and pair outside it by the same deficiency subtraction. The other direction of the chosen edge is symmetric.

## An obstruction after a good opening

Consider the [residual game](borderhall.md), under both strategy assumptions, with $2r$ edges and $n\ge r$ active vertices. Assume all initial slacks are positive. Fix a strict strategy of Bob as second player. **After a first red edge meeting two positive demands, the new maximum deficiency cannot be two.**

Suppose otherwise. Give $M$ its board as above. The exterior has a Hall assignment since the deficiency there on $X$ is $d(X\cup M)-d(M)\le0$. Answer any initial blue openings of exterior pairs with their mates. On the first blue move elsewhere, use the lemma on $M$, initiating it if that blue edge was exterior and unassigned. As usual one may play separate tasks on disjoint boards, answering the one where a move is needed or initiating another live task on a free turn.

The first red edge and the saving in $M$ already save two moves against the original demand $2r+1-n\le r+1$. Thus [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible) forces $n=r$ and excludes any second saving in $M$.

Immediately after Alice's first move in $M$ all remaining demands have pair assignments. In counting remaining demands use just the assigned red incidences, ignoring any unplanned benefits. Since earlier red replies all lay completely outside $M$, all vertices of $M$ except possibly two still have positive demand. After $k$ red moves so far, the assigned remaining demand totals $r-1-k$ and $2(r-k)+1$ moves are free. The argument of [the three unassigned moves lemma](nopending.md#clearing-the-eligible-edges) applies without change. Indeed there are exactly three unassigned free moves, and any saving while splitting the pairs would meet all demands in at most $r-2$ moves. Every edge between still demanded vertices must therefore be blue in that splitting strategy.

Originally $M$ had $2B-2$ moves on its board. Its remaining demand is $B-2$, so all but at most one of its free moves are assigned there, depending on whether Bob first played in it. Of the three unassigned moves at least two consequently miss $M$. After Bob's first unassigned move Alice chooses another such move missing $M$ and splits the remaining pairs. Each still demanded vertex of $M$ receives exactly its assigned demand and no extra incidence, so all of them finish at minus two. There are at least $|M|-2\ge2$ of them. Every demand is met, contradicting strictness.
