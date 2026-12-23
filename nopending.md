# At most two demanded vertices after two savings

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](thirdsaving.md). Suppose there are $r$ active vertices and $2r$ edges. Assume both strategy hypotheses of [that theorem](thirdsaving.md), so all initial demands on active vertices are nonnegative and all original isolates have score zero. Fix a strict second-player strategy for Bob. After two red moves and one blue move following that strategy, suppose the remaining demands $b'_i$ have sum $r-3$ and admit a Hall assignment. In particular neither red move spent any incidence on a vertex with no demand left. Write $Y'$ for the vertices of positive remaining demand. An eligible edge joins two vertices of $Y'$.

**Lemma.** There are at most two vertices in $Y'$. If there are two, at most one free edge misses both of them.

## Clearing the eligible edges

Choose **any** disjoint assignment of $2b'_i$ incident moves to each $i$ and partition each list into pairs. There are exactly three unassigned moves. Play against Bob's strict strategy, answering each blue opening of an untouched pair with its mate until the first blue move elsewhere.

At a turn of Bob up to and including that first unassigned move, call a vertex live if it still has an untouched pair assigned to it. If Bob opens a pair assigned to $u$ while a different free edge $uv$ has $v$ live, Alice takes $uv$. This meets one more unit of demand at both vertices. Indeed, up to this point use the list demands alone, counting one unit at the head of each split pair and ignoring any other useful incidence. In the untouched lists just before Bob's move delete two positions at $u$ and two at $v$, including his new blue edge and $uv$ if assigned. This is possible, since $uv$ can only have been assigned to one of these two vertices. Pair each remaining list afresh. Now the [pairing and timing argument](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible) meets all demands within $r-2$ red moves in total, a contradiction. Similarly on Bob's first unassigned move, any free edge between live vertices **other than that move** gives the same contradiction.

In particular, while a given eligible edge is free, both its ends stay live. Neither can lose a pair before that edge is played. If Bob opens a pair with the edge itself, it becomes blue. If he opens any other pair at either end the preceding argument applies. The edge cannot occur as the mate of such an opening either.

Consequently up to the first unassigned move eligible edges are cleared by blue moves at heads of degree one in the current graph of eligible edges. At the first unassigned move at most one eligible edge can still be present immediately before it, and if present **it must be the move itself**. Thus the original eligible graph is a forest, since its last edge can also be removed as a leaf edge. More importantly **all its edges are blue**.

## Counting the extra incidences

On the first unassigned blue move Alice takes either of the two remaining unassigned edges. Then she splits all further pairs, leaving the last unassigned edge blue. Explicitly, if Bob takes that last unassigned edge with pairs still untouched, Alice opens a pair, answers every fresh opening by its mate and opens another pair whenever Bob closes the one she started. This splits all pairs exactly.

All demands are met so the outcome is light. Every vertex of $Y'$ has exactly $b'_i$ red edges from its own pairs. It cannot receive a red edge from any other list since such an edge would be eligible. The single red unassigned edge can add one incidence to at most one member of $Y'$. Every member receiving no extra incidence finishes at minus two, and there is only one such vertex in the entire game. Thus $|Y'|\le2$. If there are two, either choice of the red unassigned edge must meet one of them. Every edge missing both is unassigned, so at most one can occur, as claimed.

In the setting of [the second saving](thirdsaving.md#the-second-saving), whenever the two savings and the assignment have been obtained this gives $|Y|\le6$, since each red move can exhaust at most two demands.
