# Residual counts with several incidence boards

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use both strategy assumptions of [the residual problem](incidence.md), following a fixed strict second-player strategy of Bob. Assume Bob is next with $2k+1$ free moves and $k$ red moves left. Count $B$ remaining units of demand. We can ignore incidental extra credits except where indicated. In particular two savings against $B=k$, or three against $B=k+1$, contradict [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible).

Give each of several designated sets every move touching it. Assume they are disjoint, no free edge joins different sets, and all demands off these sets have disjoint pair assignments using moves missing the sets. On each designated set assume no previous red incidence was ignored. The following types are used. A minimal board of deficiency $j$ has deficiency $j$ and all proper subsets have smaller deficiency.

1. A minimal board of deficiency one containing a cycle and with nonnegative slacks.
2. A connected minimal board of deficiency two with positive slacks.
3. A connected minimal board of deficiency three with positive slacks, on which the vertices of slack one induce a pseudoforest.

**Count lemma.** With at least one such board, $B\le k$ is impossible. With at least two such boards, $B=k+1$ is also impossible.

Each board gives at least one saving, in either starting order. This follows from [the cycle criterion](tightpath.md), [the two-unit result](secondboard.md) and [the first blue move lemma](thirdboard.md), using [a good internal opening](lowforest.md#opening-a-connected-board-of-deficiency-three) for Alice on type 3. Thus $B<k$ contradicts timing.

For $B=k$ two boards already contradict timing. A single board of type 1 or 2 is excluded by [the cyclic](cyclicboard.md) and [two-unit](secondzero.md#a-consequence-for-the-residual-game) obstructions. For type 3, answer exterior pair openings by their mates until Bob plays in the board or takes an unassigned exterior move. The former gives two savings. In the latter case Alice initiates. If she does not obtain a second saving, her internal move leaves pair assignments throughout. The board used to have $2b-3$ moves for its $b$ demands, so now all its $2b-4$ moves are assigned. As in [the proof at five missing assignments](fiveforest.md#starting-the-board-of-deficiency-three), all three unassigned moves are outside, and every remaining demand inside receives no extra in the splitting strategy. At least three such vertices exist, impossible.

For $B=k+1$ three boards contradict timing. With two boards split exterior pairs and answer on the board where needed, initiating a board on a free turn. In type 1 a bridge reply without saving leaves only paired moves on the repaired side and a smaller cyclic board, reducing $B,k$ by one. In all types there is eventually an internal red saving. If this leaves a further guaranteed saving in its task, the other pending task makes three savings overall. Otherwise the task is now paired. Indeed type 1 uses the cycle strategy, type 2 the minimal-board lemma, and type 3 either starts internally with a pairing or provides the further saving. We now have $B=k$ with one designated board still untouched by any extra red move. This is the case just proved.

## The single board case with the vertex count

Suppose now that $B=k+1$ with $k=n\ge7$, where $n$ counts the active vertices in the original problem. Assume no red credits were ignored on any positive demand. Then a **single** designated board of any of the three types is also impossible.

This conclusion still holds if the counted position restores some initial splits of its exterior pairs, provided they have their original assignments and answers and no restored opening offered the following opportunity. A blue opening at a list head $u$ offers an opportunity if a different free edge joins $u$ to a live vertex. Here a vertex is live if on the designated board or the head of any list retaining untouched pairs. Restoring is for counting only. All strategic changes in the following proofs then occur after the restored prefix in the actual game.

* For type 1 use [the single cyclic board argument](fourzero.md#a-single-cyclic-board). Its counts start at $n+1$ demands with $2n+1$ moves. If a bridge detaches a single vertex of slack zero, the current demanded set has size at least four, since the cyclic side has at least three. The bound on the detached vertex uses only this size and the original $n$ labels. The proof uses no restriction on the other zero slacks, since the retained cyclic side is handled by [the isolated demand argument](lonelycycle.md). Any initial splits without opportunity are precisely the ones restored in that argument.
* For type 2 use [the proof on a designated board of deficiency two](fourbelow.md#an-earlier-opportunity-for-the-second-saving). For type 3 use [the corresponding argument at five missing assignments](fiveforest.md#one-fewer-vertex-than-rounds). Both start with these same counts and use the same opportunity rule. The words 'second saving' in those proofs correspond here to the first saving after this count. If a pairing remains after that saving, the [restoration argument](fourbelow.md#restoring-the-initial-exterior-pairs) gives $2n-1$ moves and $n-1$ demands as required by [the one unassigned move argument](onefree.md). In this last restoration any previously restored splits are simply part of the initial string of exterior splits without opportunity.

These applications require only the stated board properties and counts. In particular after one saving the relation becomes $B=k$, and a further two savings contradict timing. Live vertices in a restoration can only be lost when the saving is moved earlier for counting, since pairs previously split are retained with their assigned heads.
