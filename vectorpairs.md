# A deadline for committing to pairs of vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

An exact vector-sum game gives a necessary and sufficient test even
for adaptive play. One consequence is an obstruction to covering high
scores by a fixed partition into vertex pairs early in the degree game.
There is no requirement that edge replies be paired in advance.

## Exact vector sums

Let a finite multiset of vectors over the reals be the moves. Successive
players take one remaining move at a time until none remain. Player $P$
adds the chosen vector and $Q$ subtracts it. Let $O$ be the set of vector
values occurring an odd number of times. Player $P$ wants the final sum
to equal a specified vector $t$. Start at zero.

**Lemma.** The following table gives all attainable targets against
arbitrary play by $Q$. An unlisted multiplicity pattern has no attainable
target.

| Number of moves | First player | Odd values | Attainable targets |
|---|---|---|---|
| even | either | none | $0$ |
| even | $P$ | $a,b$ | $a-b$ or $b-a$ |
| odd | $P$ | $a$ | $a$ |
| odd | $Q$ | $a$ | $-a$ |

**Proof.** First suppose $Q$ starts. Induct on the number of moves.
The empty case and a single move are immediate. For each opening $x$
there must be a reply $y$ after which the remaining game admits the
target $t+x-y$. Deleting the two values toggles their multiplicity
parities, with no change if they coincide.

In the even case, induction requires all remaining multiplicities even
and $t=y-x$. If there are two odd values initially, $Q$ can start on
either of them and force the response on the other. The two targets
differ. More than two odd values cannot be removed, and when there are
none one must have $x=y$ and $t=0$.

In the odd case induction requires exactly one remaining odd value $z$
and $t=y-x-z$. More than three odd values cannot be reduced to one.
With exactly three, let $Q$ start on any one of them. Then $y$ must be a
different one of the three, and $z$ is the third. Consequently
```math
t=2y-\sum_{a\in O}a .
```
The required $y$ is independent of the opening. But $Q$ can start on
that value itself, a contradiction. Finally if the sole odd value is $a$,
an opening on $a$ leaves all multiplicities even until $P$ plays $y$,
so $z=y$ and $t=-a$.

The attainable cases for $Q$ first follow by pairing identical moves.
With a lone surplus $a$, answer every pair in which $Q$ opens. If $Q$
takes the surplus, open any untouched pair with value $y$ if one exists.
Its remaining member is the new surplus, and induction gives net sum
$-a+y-y=-a$.

For $P$ first, delete its chosen opening and apply the cases already
proved. At odd size $P$ must remove the unique odd value. At positive
even size the opening must leave exactly one odd value. This gives
precisely the table.

## The degree game

Consider $n=4h+2$, $h\ge1$, with the first red edge $xy$ removed
from further play. The remaining board $H$ has even size, and Bob
moves next. Call the other $m=4h$ vertices leaves. Write $d_v$ for
the final red degree minus blue degree on the full board.

Suppose Bob wishes to fix a partition of the leaves into pairs and
guarantee
```math
d_x,d_y\le1,\qquad d_u+d_v\le0\quad\text{for each fixed pair }uv.
```
This suffices for Bob. Indeed $\sum d_v=2$ forces equality throughout.
Each leaf score is odd, so some leaf score is at most $-1$. The other
leaf of each pair covers its partner's positive score.

**Theorem.** Even if Bob selects the partition after observing an
arbitrary prefix of the play on $H$, such a commitment is impossible
before $m-2$ moves of $H$ have been taken. If it is Alice's turn, at
least $m-1$ moves must have been taken. These bounds are sharp as
constraints on possible positions, without asserting Bob can force
arrival at one of them.

For the proof use one coordinate for each leaf pair and one for each of
the singletons $x,y$. The value of an edge is the vector of its endpoint
counts in these parts. Its sign is positive for Bob and negative for Alice.
The desired sum on $H$ is exactly zero in all coordinates.

By the lemma, any prefix admitting the commitment can be extended by
at most two more edges to a partial coloring with zero vector sum and
even multiplicities of all remaining values. For zero odd values this
holds already. For one odd value use the appropriate mover to take one
copy of it. For two odd values Bob must move first. Give him one of
the odd values and Alice the other in the order attaining the required
residual target. If Alice is next, at most one extra edge suffices.

In this extended prefix every internal edge of a leaf pair has been
taken, since its vector is unique in $H$. Each such edge contributes
two units in its coordinate, so at least two other chosen edges touch
that pair to give sum zero. Thus in addition to the $m/2$ internal
edges at least $m/2$ other edges are required. This gives the bound
$m-2$ for the original prefix, or $m-1$ if Alice moves next.

For sharpness group the leaves into fours, pairing $a,b$ and $c,d$
within each four. Give Alice the edges $ab,cd$ and Bob the edges
$ac,bd$. This gives the desired zero partial vector and leaves all
remaining values even. Omit one $ab$ and one $ac$ in the same four.
The remaining $m-2$ edges can appear in alternating order, Bob first.
Now Bob takes $ac$, forcing the remaining target by the odd case of
the lemma. The position just after this move also attains $m-1$ with
Alice next.

## Delaying the commitment against active resistance

In fact consider a Bob policy that guarantees such a commitment on every
play by a given deadline. Let
```math
s=\left\lceil\frac{\sqrt{m-4}}{2}\right\rceil,
\qquad m\ge8 .
```
**Alice can require at least**
```math
2m+(s-1)m-\binom{s}{2}+1
```
**moves of $H$ before the commitment.** In particular no linear deadline
works. This conclusion only concerns the specified class of commitments.

While any of the $2m$ column edges $xj,yj$ remain, Alice plays there.
She answers a fresh column opened by Bob by taking its mate. If Bob
plays elsewhere or takes the mate of an outstanding red edge in the
columns, Alice opens a new column when needed. Bob can play outside
at most once before these edges are exhausted. Indeed just before a
second such departure, he has claimed one fewer column edge than Alice
and an odd number of them remain. Alice then moves first on this odd
set and gets a strict majority overall, impossible under a guarantee
of $d_x=d_y=1$. With at most one departure there is at most one
outstanding red edge. It is harmless for Bob to take its mate on
the last column move. Thus all columns split, with at most one extra
blue edge in the clique. Commitment cannot precede their completion
since the necessary extension in the proof above would have to color
all $m/2>3$ internal edges of the pairs using at most one previous
edge and two extra edges.

Thus the columns contribute zero to each leaf score. In the remaining
clique Alice takes edges incident to a single vertex until none are
left there. She then chooses any vertex still having an available edge
and repeats the rule. Let $U$ be the set of vertices she has used as
centres in this rule by the time of commitment. Every red edge chosen
in the clique so far meets $U$.

Take the extension by at most two edges above. At most one extra red
edge was added. Let $J$ be the union of the $a$ committed pairs meeting
$U$ and $K$ the union of the remaining pairs. Count blue minus red edges
entirely in $J$ as $b_J$ and similarly define $b_K$. Each pair now has
zero signed sum, so $2b_J$ and $2b_K$ are both equal to the negative
of the signed count across the cut. In particular
```math
\binom{2a}{2}\ge b_J=b_K\ge m/2-a-2.
```
Indeed $K$ contains at least its $m/2-a$ internal pair edges and at most
one red edge. Hence $2a^2\ge m/2-2$, giving $|U|\ge a\ge s$.

To have used a centre for the $s$-th time with a new vertex, Alice
must have seen every edge incident to the previous $s-1$ distinct
centres taken already. These account for $(s-1)m-\binom{s}{2}$
distinct edges, and her first move at the new centre adds one more.
This proves the bound.
