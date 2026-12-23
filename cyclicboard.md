# A cyclic deficient board with arbitrary nonnegative slacks

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the situation with two unassigned moves outside](smallboard.md). Bob has the turn, with $2B+1$ free moves and total remaining demand $B$. The set $S$ of demanded vertices has deficiency one and every proper subset has deficiency at most zero. No earlier red incidence in $S$ was ignored. The demands outside $S$ admit a disjoint pair assignment using only moves missing $S$. We retain the strategy hypotheses there.

**Lemma.** This situation is impossible whenever $S$ contains a cycle. The number of zero slacks in $S$ is unrestricted.

The singleton test gives nonnegative slacks throughout $S$. Follow [the small board proof](smallboard.md). If Bob initiates $S$, use the [cycle criterion](tightpath.md) instead of the earlier one-unit lemma. The ordinary reply is again an internal red edge restoring Hall. There remain two unassigned moves outside $S$ and one inside, so Alice can choose her only unassigned red outside. At most one demand in $S$ can then remain positive after the internal reply, since no edge between two remaining list heads can be red. Thus $|S|\le3$. The only cyclic case of size three is a triangle, with slacks zero, one and one in some order by removal of each vertex and summation. The [triangle argument](smallboard.md#starting-with-a-blue-move-in-the-board) applies.

In the bridge case keep a side containing a cycle. If a red internal edge is available at the endpoint in the other side, taking it and using the cycle criterion on the retained side gives two savings, contradicting [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible). Otherwise take a single there and pair the repaired part. As in [the bridge induction](tightpath.md#alice-when-there-is-a-cycle), the retained side is itself a minimal board of deficiency one. The total counts decrease by one demand and two moves. This gives the lemma by induction on the size of $S$.

If Bob takes an unassigned exterior move first, [the other part of the proof](smallboard.md#starting-with-an-unassigned-blue-move-outside) applies unchanged. For clarity, after an internal red opening at most two demands on $S$ can survive the three-move test. For $|S|=4$, touching a demand of at least two would leave at least three. Otherwise the board has seven moves, so an incident single exists. Opening an internal edge at its vertex leaves this single and an exterior unassigned move both missing the two surviving vertices, impossible. Vertices have internal neighbors by minimality. At $|S|=3$ we again have the same triangle and slacks, so all its cases in that proof apply.

## Application at two missing assignments

Suppose now that $n=r$ in the [residual game](borderhall.md), and the maximum deficiency is two. Let $K$ be the smallest set attaining it inside the demanded vertices $Y$. By [the finite classification](twoactive.md) we may take $r\ge8$.

**Theorem.** Either $K$ is a singleton of slack minus two or it has two components, each of deficiency one. If a component contains a cycle, the other is a singleton of slack minus one with no neighbor in $Y$. In particular when all slacks are nonnegative, the only possibility is two disjoint trees as in [the case of more vertices](twotrees.md).

Indeed there is no [good edge](twotrees.md) in $K$. Opening on one would leave a pairing with $r-1$ remaining demands and $2r-1$ free moves. This is impossible by [the one unassigned move argument](fourbelow.md#scope-of-the-counts). The same separation into components as in [the previous case](twotrees.md#separating-the-parts) therefore applies.

Suppose one component $S$ contains a cycle. If the other component contains an edge, open with that edge. If it is a singleton with a neighbor in $Y$, open on that link. In both cases the opening meets two demands and misses $S$. On the moves missing $S$, the deficiency of any original set $X$ of demands outside $S$ was $d(X\cup S)-d(S)\le1$. Equality requires $K\subseteq X\cup S$, so $X$ contained the entire other component. The opening therefore restores Hall on those moves. Now apply the lemma with $B=r-1$ and the original $S$ unchanged. This excludes both openings and completes the proof.
