# Comparing the three final rounds in both strategies

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the residual signed game](incidence.md) with at least six
moves and both strategy hypotheses. Start Bob with any blue
edge against Alice's second-player strategy preventing a heavy
result. Have Bob play by his strict second-player strategy with
the initial blue as his extra move, renewing as necessary.
As in [the last exchange](noleaves.md) this gives the same
light coloring in both games. Let $w$ finish at minus two.

**Theorem.** If the last three rounds in Alice's game contain
at most one blue incidence at $w$, then in those rounds she
took exactly one red there. In Bob's game the last three rounds
contain that red and two blues at $w$, and exhibit the
[diamond or complete bipartite graph](lastsix.md).

In particular, if $U_w=(l_w+s_w)/2=1$ and even one blue
incidence there was earlier in Alice's game, the two blues
at $w$ in Bob's game are his **only** ones there. Still assuming $U_w=1$, when the
initial extra move was at $w$ and the game has more than six
moves, Bob's simulation cannot request that extra until its
last three rounds.

## Alice's last three rounds

This argument applies to any light outcome of Alice's
second-player strategy. Let $a,b$ count the red and blue
edges respectively incident to $w$ in the last six moves.
Suppose $a\ge2$ and $b\le1$. Freeze the prefix before these
moves and let Bob play differently on the six.

Call edges at $w$ spokes. He takes the original blue spoke
first if one exists, then gives priority to any free spoke,
and when none remain takes an original blue not at $w$.

Let $k$ count the spokes he takes. Then
$k\ge\lceil(a+b)/2\rceil>b$. The remaining $3-k$ choices
of original blues are always possible. If $k=1$ there were
just two spokes, both taken in the first round, and all
three original blues are still free at Bob's second turn.
If $k=2$ he needs one original blue outside the spokes.
When $b=0$ there are three and Alice can take at most two
before his last turn. When $b=1$ there are two and Alice
must take a spoke in her first two moves for Bob to end
with only two spokes.

Thus exactly $k-b$ originally blue edges and as many
original reds change colors. The score at $w$ falls to
$-2-2(k-b)$ and no other score exceeds $2(k-b)$. This is
a heavy outcome, a contradiction.

## The common red moves

The opposition uses the same red moves in the same order
throughout, since Bob's extra stays free in the simulation.
Thus Bob's last six moves counting both colors have at most
one red at $w$. By [the last three rounds](lastsix.md) they
include at least two blues there. But his last three blue
moves are exactly the last two actual blue moves and the
extra that was free in his simulation just before those.
Indeed right after the first actual blue move of Alice's
last three rounds the unplayed moves in Bob's game are the
remaining five in Alice's game and his extra. Hence there
are exactly two such blues and one red, proving the claim.
When $U_w=1$ the final blue degree there equals two,
yielding the stated consequence.

In particular **at least one of the last two actual blue moves
meets $w$**. Otherwise Alice's last three rounds have at most
one blue there, while Bob's also have at most one by the
description of his extra.
