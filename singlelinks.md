# Four necessary neighbors of the negative vertex

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Assume [the same conditions](singlepair.md) on the incidence
game. Call the neighbors of $v$ linked. At least four linked
vertices have positive score.

More generally, choose any set $R\subseteq O$. For each $i\in R$
put $k_i=\max(0,b_i-1,b_i+s_i)$. Suppose one can assign to
each $i$ a list of $2k_i$ distinct edges inside $R$ incident
with $i$, with the lists pairwise disjoint. This condition
permits the empty set and can be tested by Hall. Then at
least three linked vertices of positive score lie outside $R$.
At least four do if $v$ has no demanded neighbor, or one
of its demanded neighbors lies outside $R$.

## Projection

For any permitted pure sweep [as before](singlepair.md#the-interrupted-simulation)
Bob's strict strategy completes the star with one blue and
one red per round, leaving Alice to play on the untouched
exterior. Every such sweep must have **at least two blue
spokes to positive scores outside $R$**. We prove this below.

It implies the claim. Indeed on a linked vertex
positive demand implies positive score by the slack condition.
When allowed, start on one of the indicated spokes, taking
one to a demanded vertex if necessary. Otherwise make any
permitted opening. From then on take one of the indicated
spokes whenever available. This leaves Bob at most one of
them if there were initially at most two, or at most three
and Alice could start with one.

Fix a permitted sweep and pair each list separately.
Omit all these pairs on the exterior. Project Bob's strict
continuation as a second-player strategy on the remaining
even board by the [pair projection](contraction.md#removing-pairs).
The proof is valid also if the projection is empty. In every
simulated terminal coloring the scores in $R$ lie between
minus four and two, since each $i\in R$ receives at least
$k_i$ moves of each color. The minimum is attained outside
$R$, as $v$ is at minus four. Hence Bob's projected strategy
gives strictness on the vertices outside $R$, using all their
scores including the known colors of the spokes.

## Playing first

Suppose at most one indicated spoke was blue in this sweep.
In the real game with Bob first, open in blue on that spoke,
or on any spoke if there is none. Pair all remaining spokes
except one and concede the exception to red. This keeps
$v$ at most minus four.

Pair the same lists in $R$, and play by the projected
second-player strategy on the rest. The
[spare rule](adaptive.md#1-a-stronger-game) permits the
interleaving, with the conceded spoke handled as a pass.
In the simulated terminal coloring $R$ again has maximum
at most two. Every nonpositive linked vertex outside $R$
has $b_i=0$ and has final score between minus two and two
in both games. Every other vertex outside $R$ has a score
at most its projected value. In particular every positive
linked vertex outside $R$ had its spoke charged red in the
projection unless we opened on it in blue.

Consequently the minimum is still at most minus four and
has not increased, and any maximum above two is still
covered strictly by it. This is a heavy win as first player,
a contradiction.
