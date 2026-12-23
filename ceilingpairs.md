# Quadratic delay for a combination of pairs and ceilings

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed game](adaptive.md) on $K_n$. A declaration specifies
disjoint vertex pairs with individual upper bounds $a_X$ on their
final score sums, and a ceiling $b_i$ on the final score of every
vertex outside the pairs. Bob must guarantee all these bounds
simultaneously against every continuation. Choices of pairs,
margins and ceilings may use the entire history up to declaration.
Play before and after the declaration is unrestricted.

The case $a_X=0,\ b_i=3$ models a step in the [marked-game
proof](mark16.md). We allow arbitrary nonnegative initial bonuses.
Discard them in proving necessary conditions, simulating the actual
strategy. We may relax the ceilings to a common integer $C\ge1$.
Replace each pair bound by its largest even integer below or equal
to it, then raise negative bounds to zero. This preserves a necessary
condition because without bonuses every final pair sum is even. Use
$a_X$ for these relaxed margins and write $\mu=\sum_X a_X$.

**Theorem.** For $C=o(\sqrt n)$ and a budget $\mu\le\eta n$ with
fixed $0\le\eta<1$, Alice can prevent a declaration throughout at
least
```math
 (1-o(1))\frac{(1-\eta)^2n^2}{2(C+1)^2}
```
moves. With nonpositive pair sums and ceiling three this gives
$(1-o(1))n^2/32$, and with ceiling four it gives
$(1-o(1))n^2/50$. No bound on the number of unpaired vertices is
required.

## Charging untouched pairs

Consider a declaration at the end of a complete round. Let $P$ of
size $p$ contain all endpoints of all previous red moves. Let $U$
be the set of vertices outside the declared pairs, $i=|U\cap P|$,
$j=|U\setminus P|$ and $u=i+j$. Write $d$ for current ordinary
scores. Let $r$ count declared pairs disjoint from $P$.

We claim
```math
 2r\le Ci+\mu .
```
First count only the $r_0$ pairs disjoint from $P$ with zero margin.
Use the [tree charging argument](treecharge.md). We recall why it
works with the new destinations.

Treat each pair or individual as one group $Y$, with bound $b_Y$
given respectively by $a_Y$ or $C$. Its slack is
$b_Y-d(Y)-l_Y$, where $d(Y)$ is its current score sum and $l_Y$ is
one for a pair with free internal edge and zero otherwise. Slack
must be nonnegative on every Alice turn by choosing edges in order
of greatest incidence with that group, starting with its internal
edge if free. The [induced tree lemma](treecharge.md#an-induced-tree-obstruction)
still holds with these slacks. Its proof uses only that a crossing
to a tight leaf forces a reply there, that another crossing changes
both slacks by one, and that a leaf can be discarded after an
internal reply. This includes singleton groups, which have no
internal move.

Make a multigraph on the $r_0$ pairs with one edge for each
previously played edge between them, including internal edges as
loops. In a component of size $t$ with $e$ edges and $b$ outgoing
played edges, the total deficit $-\sum d(Y)$ is $2e+b$ since all
these moves were blue. It pays $2t$ except possibly for a simple
tree with at most one outgoing edge. The case $b=0$ would have
every slack equal to the tree degree minus one, impossible by
the induced tree lemma or by negative slack on an isolated node.
Indeed each internal paired edge is free and two nodes are adjacent
in the tree precisely when their remaining crossing count is odd.

When $b=1$ charge the one missing unit to the destination of that
outgoing edge. If $a$ such trees go to a group $Y$ meeting $P$,
then its slack is at least $a$. Otherwise for $a>0$ the trees
together with $Y$ violate the induced tree lemma. Their original
crossing counts to $Y$ were even, including for a singleton.
The other possible destinations are groups disjoint from $P$
outside the $r_0$ pairs. These can pay the charge out of their blue
degrees, which equal their deficits.

Summing gives
```math
 2r_0\le -\sum_v d_v+Ci+\sum_{X\cap P\ne\varnothing}a_X
        = Ci+\sum_{X\cap P\ne\varnothing}a_X ,
```
where $X$ in the sums ranges over declared pairs. Each of the
other $r-r_0$ pairs has margin at least two. This proves the claim.
As at most $p-i$ pairs meet $P$,
```math
 n\le 2p+j+(C-1)i+\mu\le (C+1)p+j+\mu.
```

## Counting the remaining edges

The current score sum on $U$ is at least $-\mu$. In $U\setminus P$
only blue edges have been played. Thus at most $(Ci+\mu)/2$ edges
have been played inside that set, since all its blue incidences
must fit within $Ci+\mu$. On all of $U$ the total slack $L$ for
the ceilings is at most $Cu+\mu$. By the
[ceiling lemma](lasting.md#necessary-slack), for any positive
integer $D$ the free edges in $U$ satisfy
```math
 \binom j2-\frac{Ci+\mu}{2}\le M
 \le \left(2D+\frac{n-1}{D}\right)(Cn+\mu).
```
The inequality is immediate if $U$ is empty. In particular with
$D=\lceil\sqrt{n/2}\rceil$,
```math
 j\le 1+\sqrt{(Cn+\mu)\left(1+4D+2(n-1)/D\right)}=o(n).
```

## Alice's opening

Choose a positive integer $p$ such that
```math
 (C+1)p+\eta n+1+\sqrt{(Cn+\eta n)\left(1+4D+2(n-1)/D\right)}<n.
```
Alice takes any free edge within a fixed set of $p$ vertices on
every red turn while possible. The preceding bounds forbid a
declaration at any complete round while her red edges stay there.
They also forbid it with Bob next since the same guarantees would
hold after his prescribed reply. For the first $\binom p2$ moves
the strategy is available. If this count ends with a red move Bob
still has a reply since $p<n/2$. Taking the largest such integer
$p$ proves the theorem.

The result includes choosing separate positive margins for a small
fraction of the pairs. The budget restriction matters. At even
orders one can assign two to every pair immediately, by splitting
each block of four between two pairs equally and charging both
incidences of the internal edge as red. Our theorem needs the
bounds attached to the groups at declaration time. Moving the
margin to a different pair after seeing future play is a different
rule. The [simultaneous peaks](quartic.md)
still apply even if the entire list of pairs can be chosen at the
end.

## Margins assigned at the end

Suppose now that Bob declares the partition but can let the margins
move freely until the very end. He still guarantees the individual
ceilings off the pairs. On the pairs he need only ensure that the
sum of the positive parts of their **final** scores is at most
$\mu$. Here a pair score is its sum, and bonuses can again be
discarded. We show that
```math
 2r\le Ci+3\mu .
```
The theorem therefore applies with $1-3\eta$ in place of $1-\eta$
for $\eta<1/3$. In particular the leading coefficient is unchanged
for $\mu=o(n)$.

The ceiling count still applies. Indeed the current sum on the
union of all pairs is at most $\mu$. Alice can preserve it by
always choosing an edge of greatest incidence with that union.
For the new claim let $Y$ be the union of all groups meeting $P$,
that is, the $i$ individual vertices there and both members of
each pair meeting $P$. Write $d(Y)$ for its **current** score sum.

Form the multigraph of previously played blue edges on **all**
$r$ pairs disjoint from $P$. A component of size $t$ again pays
$2t$ out of its deficit except for simple trees with zero or one
outgoing edge. A shortfall of one on a tree with a single edge to
an individual outside $P$ can be paid by that individual's deficit.
Select all trees with no outgoing edge and all trees with a single
outgoing edge to $Y$. Let their respective counts be $r_0,r_1$.
By total score zero,
```math
 2r\le d(Y)+2r_0+r_1.
```

Alice pairs the remaining crossing moves involving any selected
tree, separately for each two groups of the declaration. Leave one
free crossing unpaired for each tree adjacency, and one to $Y$
for each tree of the second kind. These are precisely the odd
crossing counts. Keep each internal edge of a tree node unpaired.
Whenever Bob opens a paired set of moves, take its mate immediately.
Thus the paired moves can be left out of the following play. They
will contribute nonnegatively to every group. If Alice eventually
has to open a paired set herself this is still true.

In the resulting game each tree has one internal move per node,
called its loop, one move on each tree edge, and for the second
kind one link to $Y$. Select a tree still untouched in this game.
In the second kind take its link. This gains one at $Y$. If Bob
replies inside this tree, put the tree aside and continue with
another untouched tree. Otherwise attack this tree as follows.
On a tree of the first kind go directly to the attack.

At the start of the attack every node has score minus its tree
degree. The link, when present, canceled the unit lost on the
old outgoing edge. Take the crossing at a leaf. Unless Bob replies
with that leaf's loop, take the loop and secure a final score of
at least two on that node, with no more unpaired moves there. If
Bob does reply with the loop, delete the leaf. The same scores
relative to the smaller tree hold and Alice moves next. On a
one-node tree take its loop for the same gain. Thus each attack
secures a positive pair, and at most two blue replies in the
attack can be outside the tree, one when Bob fails to take a
required loop and one after the final red loop.

Continue until no untouched tree remains. Let $q_0,q_1$ count the
attacks of the two kinds, excluding trees put aside after Bob
answered a link inside. Let $B$ count unpaired blue replies outside the
tree being processed throughout this procedure, including the
replies to links. Then $B\le 2q_0+3q_1$. Let $x_0,x_1$ count the
trees first touched by Bob, hence skipped, and $a$ the incidences
in $Y$ of these $B$ replies. We have
```math
 a+2x_0+x_1\le 2B.
```
Indeed an unpaired move can touch at most one selected tree.
A move first touching a tree of the first kind has no end in $Y$,
and for the second kind has at most one end there.

Alice now sweeps the remaining unpaired moves in order of greatest
incidence with $Y$ while continuing to answer paired openings.
As she plays first in this sweep, its contribution is nonnegative.
If the board has already ended the sweep is empty. Hence the final
sum $d'(Y)$ satisfies
```math
 d'(Y)\ge d(Y)+r_1-x_1-a .
```
Writing $q=q_0+q_1$ gives $2q\le\mu$ and
$d'(Y)\le Ci+\mu-2q$ since the $q$ positive pairs are outside $Y$.
Using $r_0=q_0+x_0$,
```math
 2r\le d'(Y)+2q_0+2B\le d'(Y)+6q
     \le Ci+\mu+4q\le Ci+3\mu .
```
This proves the claim. It allows a terminal choice of all the pair
margins subject to the budget. A rule allowing every pair to choose
independently between a nonpositive sum and two small individual
scores might use a larger budget.

## A conditional test on each pair

Consider the following more permissive rule on specified pairs.
Bob guarantees that **either** their final sum is nonpositive
**or** both members finish at most $C$, separately on each pair.
There need be no budget on the number of exceptions. The following
restriction applies at every Alice turn on a play with such a
guarantee, including at the first opportunity to declare the pairs.
It does not impose a deadline for a declaration.

Choose any $p\ge1$ of the pairs whose current sums are positive.
Let $S$ be the sum of their $2p$ current scores and $H$ the number
of already played edges with both ends among these vertices.
For every positive integer $D$ we have
```math
 \binom{\lceil S/C\rceil}2
 \le H+\left(2D+\frac{2p-1}{D}\right)(2pC-S).
```
In particular for fixed $C$, throughout any prefix of $o(n^2)$
moves only $o(n)$ pairs can currently be positive. Indeed
$S\ge p$ and one can choose $D=\lceil\sqrt p\rceil$.
The set of such pairs can change during play.

At any Alice turn a currently positive pair has both members at
most $C$. Otherwise Alice can preserve both the higher score and
the sum, choosing moves greedily by incidence with the pair and
breaking ties in favor of the higher member fixed at that turn.
In this order the free internal edge comes first, then all other
free moves there, then the remaining moves meeting the partner.

Start with these $2p$ vertices active and use the potential of
[the ceiling lemma](lasting.md#necessary-slack) with common ceiling
$C$. Each red choice is within the active set. After each full
round retire all pairs now of nonpositive sum, freezing their
slacks in the potential and the total slack. Keep their unplayed
edges available in the real game, giving retired ends zero weight
on all future moves. The same rule works after a final unopposed
red move.

Every active or newly retired member is at most $C$ at the end of
each round. In fact to finish the round above $C$ it would have
to receive a red incidence and no blue incidence. Its pair would
then have gained at least one red incidence and lost at most one
blue incidence, hence would still be positive. This contradicts
the preceding necessary condition or the final guarantee.

The active sum never falls below $S$, since every red move hits
two active vertices and retirement only increases this sum or
leaves it unchanged. Thus at least $\lceil S/C\rceil$ vertices
remain active when the maximizing rule stops. The initial total
slack is $2pC-S$. The proof of the ceiling lemma bounds both the
number of moves up to this stop and the free edges among the final
active vertices, since each step always uses the same fixed
potential with frozen terms kept unchanged. Apart from the $H$
initially unavailable edges this accounts for all edges among
those vertices. This gives the inequality.
