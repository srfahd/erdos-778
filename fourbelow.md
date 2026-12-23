# Four missing assignments with one fewer vertex than rounds

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence notation](borderhall.md), including the two strategy hypotheses.

**Theorem.** Suppose all initial scores are at least minus one and the maximum deficiency is at most four. Then the game belongs to [the two-center family](twoactive.md#the-family-and-its-application).

Let the number of moves be $2r$. By [the case of at least as many vertices as rounds](fourabove.md) and $d(V)=2r+2-2n\le4$, it suffices to exclude $n=r-1$, with $d(V)=4$. Take $r\ge7$ by [the finite result](twoactive.md). The initial demands sum to $r+2$, so [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible) rules out four savings.

## The first saving and the designated board

Take a good opening as in [the previous case](fourabove.md). Such an opening exists, since otherwise the four separate boards would each give a saving. After this red move the slacks on all still demanded vertices are positive. The maximum deficiency $p$ there is at most two and is at least one, since the total demand is now $r$ with just $2r-1$ moves.

Choose a set $M$ of demanded vertices inclusion-minimal with deficiency $p$. Give it every move meeting it, treating crossings as singles there. Write $b$ for its sum of demands. Its board has $2b-p$ moves. The exterior has a Hall assignment on moves missing $M$ by deficiency subtraction, with $p-1$ unassigned moves.

We use the following facts.

* On a minimal board of deficiency one with positive slacks, Alice's first turn can take an internal edge, leaving either a Hall assignment or maximum deficiency one with at most one zero slack. Indeed this is [the one-unit argument](almosthall.md). In the disjoint case after a blue bridge, choose an internal reply at the endpoint in $X$. It exists since the degree on the minimal board before the bridge was at least the positive slack plus one. The rest of $X$ has a pairing and $Y$ has deficiency one with at most one zero.
* On a **connected** minimal board of deficiency two with positive slacks, Alice's first turn can take an internal edge, leaving either a Hall assignment or maximum one with some minimal set of deficiency one having at most one zero slack. This is [the minimal board argument](secondboard.md). All slacks after her reply are nonnegative.
* If $p=2$ and $M$ is disconnected, it consists of two separate boards of deficiency one. Alice can play one of them by the first rule. If the rule leaves maximum one on that board, Alice saves a further move there and one on the other board. Together with the opening and the initial internal reply this would save four, impossible. Otherwise just the other board has deficiency one.

Fix a strict strategy of Bob as second player. Until a different action is specified below, Alice answers each blue opening of an exterior pair by its mate. On the first blue move elsewhere, namely on the designated board or an unassigned exterior move, take the indicated internal reply in $M$, initiating a component if the blue move was exterior. But we interrupt this procedure earlier in a case described next.

## An earlier opportunity for the second saving

Call a vertex live if it belongs to $M$ or still has an untouched pair in its exterior list. Suppose Bob opens an exterior pair assigned to $u$ while a **different** free edge $uv$ has $v$ live. At the first such opportunity Alice takes $uv$. Count the earlier exterior replies only at their assigned heads.

If $v\in M$, remove the opened pair from the assignment at $u$. On $M$ the red crossing is a single at $v$ meeting one demand. It lowers the maximum there to at most $p-1$, by minimality, and the remaining slacks are positive. The case $p=1$ gives a pairing. If $p=2$ the deficiency on $M$ has become one, and dropping exhausted vertices cannot reduce it. Apply [the board with two unassigned moves outside](smallboard.md) to a minimal set of deficiency one, assigning the remaining moves in $M$ by deficiency subtraction. Indeed the remaining demands sum to one half of the free move count rounded down, and the exterior has a pairing. This is impossible.

If $v$ is exterior, delete two positions at each of $u,v$ including Bob's move and $uv$ if assigned. The exterior still has a pairing. For $p=1$, apply [the same obstruction](smallboard.md) on $M$ itself. For $p=2$ we now have **three** unassigned moves outside $M$. Use [the deficiency-two lemma](secondboard.md) on $M$, splitting the exterior pairs and initiating $M$ if Bob takes an unassigned move first. Two savings within $M$ are impossible, since they would be the third and fourth overall.

So in this last case Alice takes an internal edge on her first turn in $M$ and can pair the rest. The board of $M$ has at most one unassigned move, since its remaining demand is $b-2$ with at most $2b-3$ moves. There are three unassigned moves in all after the third saving, with at least two outside $M$. As in [the final count for deficiency two](secondboard.md#an-obstruction-after-a-good-opening), Alice can split all lists and take her unassigned red outside $M$. At least $|M|-2\ge2$ vertices of $M$ have positive demand after her internal move, and all must finish at minus two, impossible.

## Restoring the initial exterior pairs

In all remaining cases we have one relevant blue move $h$ and one red reply $f$ after some initial splits of exterior pairs. Either these moves are the first earlier opportunity with $v\in M$ and $p=1$, or they are the first blue move elsewhere and the internal reply specified above. The moves $h,f$ meet the accounting for a second saving. No earlier split red gained an extra incidence at a demanded vertex. Indeed a different free edge between live vertices at the head of any such blue opening would already have triggered the earlier opportunity. While such an edge is free, both ends keep all their pairs. The edge cannot be played red as a mate.

If the remaining board in $M$ has maximum one, use the minimal subset with at most one zero slack supplied above. All residual demands outside that subset have an assignment by deficiency subtraction within $M$ and the exterior pairs. The hypotheses of [the small board lemma](smallboard.md) hold, a contradiction.

Thus only a pairing remains. Consider the position counting just the opening, $h$ and $f$ as played, restoring the initial exterior pairs with their original list entries. The untouched and restored lists now form a Hall assignment, with just one move unassigned. In particular every restored pair was assigned exactly as in the actual initial play. No end of $f$ lost a credited demand in those earlier pairs. For $f$ internal this is immediate. For a crossing reply in the earlier opportunity case, the exterior head $u$ still had all its pairs since the crossing remained free.

Apply the proof of [the one unassigned move lemma](onefree.md) to this position, with the restored pairs as the first actual splits. This needs no assumption about Bob's strategy under a reordering. Every restored blue move was a pair opening with **no** opportunity in that proof. Indeed any offered edge in the restored calculation would also have been present between live vertices in the original play before $h,f$, triggering the earlier opportunity. The preassigned split responses are unchanged. From the first opportunity onwards, or from the first unassigned move if earlier, all deviations in that proof occur after $h,f$ in the actual play, when Bob must defend against them. Hence its contradiction applies, completing the proof.

## Scope of the counts

More generally after $j$ red moves each credited at both ends, with $k=r-j$ red moves left and $n=k+1\ge6$ originally active vertices, the free count on Bob's turn is $2k+1=2n-1$, and the remaining demand is $2r+1-n-2j=k=n-1$. Thus [onefree](onefree.md) still excludes a Hall assignment. Likewise maximum deficiency one with nonnegative slacks and a minimal set of deficiency one containing at most one zero slack is excluded by [smallboard](smallboard.md). This second obstruction only needs $2k+1$ free moves and demand $k$ with the stated local hypotheses. In particular these two conclusions apply just after a red opening between demanded vertices when $n=r\ge6$.
