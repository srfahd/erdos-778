# Row allowances matching an arbitrary blue surplus

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

On the [outside board](reserve.md) let $k\ge2$ be even.
Call the exterior vertices labels. Internal edges join two
labels, and each core vertex has a row of links to all labels.
The score at a label counts its red minus blue degree. The
score of a row counts just its red minus blue links. Suppose
it is Alice's turn after equal numbers of red and blue moves,
and the core contains $b\ge0$ more blue edges than red.
Write
```math
     d_i=\text{score at label }i,\qquad
     S=\sum_i d_i,\qquad F_X=\max_i d_i+\min_i d_i
```
and let $P$ sum the **positive** row scores. Bob wants
$P\le2b$ and $F_X\le0$ at the end. He may use arbitrary
replies. We allow two units of row score for every extra
blue in the core.

**Theorem.** With enough fresh rows Bob succeeds exactly
under the following conditions.

1. $S=0$ and all row scores are nonnegative.
2. There is a pairing of labels into opposite scores with
   every pair edge occupied and evenly many free edges
   between any two pairs.
3. For this pairing, in every row its score is at least the
   number of pairs to which it has **one** free link.

The pair in item 3 need not be the same in different rows.
A free link is thus charged whenever the link to its partner
is already occupied. This includes the case $b=0$ of
[the balanced criterion](exactpairs.md). See the [component structure](bonustrees.md) for trees and matching histories.

**Sufficiency.** The total of row scores is $2b-S=2b$.
At each pair of labels the remaining free degree sum is even
since the current score sum is zero and final scores have
common parity. By item 2 this leaves evenly many single
links to the pair across all rows.
Split them in twos,
split each intact pair of links in one row, and split the
other moves by type between pairs. Every pair sum stays zero.
Every row ends nonnegative since its possible losses are
covered by item 3. Thus $P=2b$.

## Explicit budget

A row is fresh if wholly free. Let $t$ count these rows,
$D$ bound the absolute scores of labels. For $L\ge0$ integral we give
the stronger alternative if the conditions fail. Alice can
force $P>2b$, or both $F_X>0$ and some exterior score
greater than $L$. Put
```math
 \begin{aligned}
    J&=k+4b+1,\qquad H=k+2b,\qquad C=D+2k+18b,\\     N&=5C,\qquad B=kC+1.
 \end{aligned}
```
A sufficient budget for this alternative is
```math
    t\ge L+\max\left\{
    H+kN+4B+20b+2,\quad J+k(17(D+J)+10k+4)+4\right\}.
```
In particular $t\ge L+k(17D+27k+173b+25)$ suffices. Here
$H$ is a bound on replies leaving the set of internal edges
in a short opening, independent of how many such edges are free.

As in [the reserve argument](reserve.md), work on the outside
board. Alice can simulate a departure by Bob by a blue move
there, renewing any fictitious blue that he later takes
and filling any remaining real links at the end. This
preserves her alternative by monotonicity. Bob's splitting
strategy works with the usual [interleaving rule](adaptive.md#1-a-stronger-game).

At each Alice turn write $I$ for the red excess on internal
edges. Then $S=b+I$, and the row total is $b-I=2b-S$.
If $P>2b$ already, Alice can preserve it by playing
unfinished positive rows until none remains. Thus we assume
$P\le2b$ and $S\ge0$.

## A positive sum suffices for Alice

Suppose $S>0$. Take internal edges until exhausted or until
$S\ge H$. Each reply on a link increases $S$ by one over
the round. Other replies preserve $S$. Thus there are at
most $H$ link replies and at least $t-H$ fresh rows remain.
We work exclusively in these fresh rows until a final pairing
of moves.

Up to that final step we always play red in rows currently
at zero. Thus $P$ cannot decrease. Every internal blue,
and every reply to a row other than the one just played
and not already positive, increases $P$ by one. There are
at most $2b$ such replies in total. Therefore $S$ remains
positive up to the final step. If unplayed internal edges
remained after the opening, then $S\ge H-2b=k$ because only
internal blues can lower it over a round.
There are at most $4b$ blue replies altogether in rows
nonfresh at the start of this phase, since they receive
no reds and can use at most $2b$ units of initial positive
score. We call these the old rows. In the final step pair
the remaining old links separately at each label, leaving
at most one loose link per label. This costs at most one
additional unit there. Thus for estimates on individual
label scores, charge the initial position, old rows and all
internal edges together by at most
$D+H+(k-1)+4b+1$ per label. This allows for the link replies
in the opening and all possible internal incidences.

If $k=2$, always take the first label in a still untouched
fresh row, until none remains untouched. At most $2b$ rows
are spoiled by blue moves before Alice can use them. Thus
the first score exceeds $L$ after the indicated final step.
The sum stays positive, since if an internal move
remains the sum is at least two before the final step,
there is only one possible internal move, and a final
red move can only help. Henceforth $k\ge4$.

### The opening and the choice of a leader

Open $N$ rows at each label, without further red moves in
these rows for now. At most $2b$ opened rows received no
blue, since they still contribute to $P$. Therefore at
most $2b$ opened rows received multiple blues. Keep only
clean openings, meaning rows with one red and one blue,
and all still untouched fresh rows. At most $6b$ rows were
discarded, allowing $2b$ spoiled unopened rows.
Call the number kept $W\ge t-H-6b$. Thus we can charge
```math
                 M=D+H+k+10b=C-6b
```
per label for everything outside the kept rows.

Write $m_{il}$ for clean openings at $i$ with the blue at $l$
and $C_l=\sum_i m_{il}$. For a chosen leader $y$, claim
its link in every kept row where free and still untouched
since the choice. At most $2b$ of the kept rows can be
spoiled by a blue move before this claim, by the observation
on $P$. The final leader score is therefore at least
```math
                      W-2C_y-4b-M .
```
Each $l\ne y$ already has $N-4b$ or more clean red openings.
If we secure a further $r_l$ reds at $l$ in kept rows,
then the final score sum on $y,l$ is at least
```math
                2(N-C_y+r_l-C).
```
If some $C_y<N-C$, choose that $y$. Otherwise
$C_y\le N+(k-1)C$ for all $y$ by summation.
In either case our leader will finish above $L$ by the
budget and $k\ge4$. In the first case we already win.
In the second case it suffices to obtain
```math
              r_l=R_y=C_y-N+C+1\le B
```
additional reds at every $l\ne y$.

### Either many choices or a pairing

Suppose some $y$ has, for every $l\ne y$, at least
$R_y+4b$ clean openings in which $y$ is already occupied
and $l$ is free. Choose this $y$ and make the claims above.
Among the previously untouched rows opened in this phase,
at least $4B+4b$ now have just a red at $y$ and one blue.
Indeed we started with at least $t-H-kN-2b$ untouched
rows. At most $2b$ were spoiled before opening, at most
$2b$ received no blue, and at most $2b$ received a second
or later blue. A second blue in a row opened during this
phase hits a nonpositive row and counts against the
bound of $2b$.

All but at most one label $l\ne y$ are free in at least
$2B+2b$ of these new rows, since at most one label can
have received more than half the blue links there. For
the possible exception, take the needed $R_y$ reds in the
original clean openings with $y$ occupied and $l$ free.
Use only ones untouched since the leader choice.
At most $2b$ were spoiled during the leader claims and
at most $2b$ more can be spoiled during these exceptional
moves. The latter bound also allows for spoiling new rows.

For each nonexceptional $l$ there are still at least $2B$
free links in the new rows. Pair these at that label in the
final step, getting at least $B$ additional reds. Indeed
any family of disjoint move pairs can be played to ensure at
least one red in each by answering every blue opening of an
intact pair with its mate, playing freely otherwise. This
settles this case.

Consequently, if this attack is unavailable, for each $y$
there is an $l\ne y$ with
```math
      N-4b+C_y-m_{yl}-m_{ly}<R_y+4b,
      \qquad m_{yl}+m_{ly}\ge2N-C-8b .
```
Here the left expression bounds from below the number of
eligible clean openings. Since each count is at most $N$,
both counts exceed $N/2$. This gives a pairing by uniqueness
and mutuality.

### A positive pair

At the choice of leader some such pair $y,z$ has positive
sum since $S>0$. If any internal edges are free at this
point choose a pair with sum at least two, possible since
$S\ge k$. Use $y$ as leader. Because the scores at
the time of this choice were at most $M+N-C_i$ at label
$i$, we have
```math
       C_y+C_z<2M+2N,\qquad C_y<N+3C,\qquad R_y\le4C.
```
Each leader claim preserves or increases this positive pair
sum except for a possible loss of one when Bob takes
the internal edge joining the two labels. Thus the sum
stays positive.

At least $2N-C-10b\ge8C$ clean openings using $y,z$
are still untouched since the choice. For every other
label $l$ pair its links in these rows to get at least
$4C$ further reds in the final step. Protect the sum on
$y,z$ as well. After pairing the remaining old links at
each label, take all still unpaired moves incident to
exactly one of $y,z$ in a single list, including any such
internal edges. Pair the list, leaving at most one loose move.
If $yz$ itself is free, take it first, gaining two against
a possible loss of one on the loose move. Otherwise take
the loose move first if present. Use the same reply rule. All these pairs are disjoint, the
individual old-row estimate still holds, and the sum on
$y,z$ stays positive. Thus $y$ finishes above $L$ with
positive sum with every other label, as required.

## Closing positive rows

Suppose now that Bob prevents the alternative. We may assume
$S=0$. Every row is nonnegative since the row total is $2b$
and $P\le2b$. In any play confined to rows a blue reply
must stay in the same row or use a previously positive row,
since a reply on an internal edge would give row total
$2b+1$, and no negative row is allowed. Thus $S=0$ persists.
We will use lines touching at most $J$ rows altogether, up
to the following test. They cost at most $J$ fresh rows
and increase $D$ by at most $J$.

At any such point when **every positive row is closed**,
there must be a pairing of labels into opposites satisfying
the internal edge conditions and respecting each zero row,
meaning that its free links are unions of pairs. Indeed the
closed rows already account for all $2b$ units of allowance.
So ignore them, leaving the label scores unchanged, and
apply the [sharper threshold for forced pairs](forcedpairs.md#a-threshold-independent-of-the-number-of-unplayed-residual-links)
with excess parameter zero and absolute score bound $D+J$.

For precision, that argument needs only that the score
sum over labels and remaining rows is zero, every label
pair has even final sum, each row has even size, and these
facts persist on deleting whole rows initially at score zero.
Here the first assertion uses $S=0$ and all remaining rows
at zero. The later count with internal excess in that proof
is unchanged by taking an effective initial internal excess of
zero and updating by the red and blue internal moves. Indeed
the label sum and remaining row sum start at zero and are
always opposite at Alice turns. All parity and score arguments
therefore apply. The conclusion gives opposite pairs respecting
the rows and the exact balanced test on the internal edges.
Alternatively on the resulting graph after canceling equal
edge types in twos, all scores are zero so any remaining edge
is fatal, as in the [same test](forcedpairs.md#bounding-the-remaining-game-in-terms-of-the-excess-alone).

## Fixing pairs by fresh rows

A zero row with just two occupied links **fixes** their
labels as partners at closure if left untouched. Leave such
witnesses alone. All fixed pairs are mutually compatible,
since Alice can play only in currently positive rows until
all positive rows are closed. No other row can become positive
in this process. Moreover **each fixed sum is already zero**
at every such Alice turn. Otherwise play only within the set
of currently positive rows, maximizing the number of endpoints
in the fixed pair, or minimizing it for a negative sum. Allow
play also in rows of that set that have since returned to zero.
Every blue reply stays within this set. Play to exhaustion,
preserving the sign of the fixed sum, contradicting closure.

The total number of free links to any fixed pair within the
currently positive rows is even. Alice could play just these
links until they are exhausted, forcing a reply at this same
pair within these rows. Each row of score zero has an even
count there as well, by closure without touching it.
In any row the number of fixed pairs with a single free link
is at most its score. Indeed for any such pair Alice can
play its links in other positive rows, whose total count
there is odd, until Bob has to take this single link. Repeating
this at distinct fixed pairs would otherwise produce a row
of zero score still having a single link at a fixed pair,
impossible.

Call labels outside all fixed pairs available. To probe an
available $x$, open successive fresh rows at $x$ until one
of the probe rows returns to zero. This uses at most $2b+1$
openings. That row has one red link at $x$ and one blue at
$y$, so it fixes $`Q=\{x,y\}`$, disjoint from all earlier
fixed pairs. Write $u$ for the number of blue replies in
rows already positive before the probe, $c$ for the number
of those at $Q$. Exactly $u$ new rows have just a red at $x$.
Thus for the pre-probe scores
```math
                      d_x+d_y+u-c=0,\qquad 0\le c\le u.       \tag{1}
```
In any further play confined to available labels, replies
cannot touch $Q$ by its sum constraint. They also cannot use
any of these $u$ new rows. Each has score one with a single
link to $Q$, so spending a blue elsewhere in it would leave
a zero row still with that single link.

If the available scores are symmetric as a multiset under
negation, take $x$ of greatest score. Then (1) requires
$d_x+d_y=0$ and $u=c$. All changes are confined to $Q$.
Repeat until all pairs are fixed. The conditions on internal
edges follow by closure, and the bound on single links in
every row was proved above. These conditions restore to the
start of the probes. Indeed erasing any blue in an old row
raises its score by one and increases its single-link count
by at most one. Remove the probe rows, restoring fresh rows.
This proves the theorem when the original scores are symmetric.

More generally, in asymmetric scores the largest absolute
value having unequal multiplicities of its signs must occur
more often with negative sign. Otherwise the same procedure
removes balanced levels and then opposite pairs at this
level, eventually giving a positive sum of the available
extremes. This contradicts (1).

## Compressing the positive rows

It remains to exclude asymmetric scores. Begin again at the
original position. Among the free links in all the originally
positive rows together, pair off links at each label arbitrarily.
Call the pairs of moves so obtained hidden. Let $U$ record
the labels of the remaining single moves, at most one per label.
Ignore the hidden pairs, using the following rule. When Bob
opens one, Alice immediately takes the mate. This restores
all label scores and the turn. Continue until Bob plays a
nonhidden reply. We do not require the two rows of a hidden
pair to be the same. Their individual scores can change,
but our argument uses their links only as a common pool.
Any negative row would itself contradict Bob's guarantees.

Use only the moves recorded by $U$ and fresh probes. We keep
witnesses from the probes, and restrict play to available
labels. Thus a blue reply cannot use a hidden link at a fixed
pair, nor an outstanding positive probe row from a completed
probe. In particular every required nonhidden blue reply must
come from $U$ at an available label or from the current probe.
This uses the fact that unopened rows of score zero cannot
be charged. The untouched fresh reserve ensures the existence
of a reply. All counts including (1) apply to the nonhidden
moves since the hidden interruptions cancel. Once a pair
has been fixed, discard both labels from $U$.

We justify the budget for these and the earlier lines.
At most $2b$ rows were initially positive. Each completed
probe accounts for one witness row, at most $k/2$ in all.
Every other fresh opening in the probes leaves a row of
score one with a single link at its fixed pair, unavailable
for further probes or single moves. There can be at most
$2b$ such rows in total, counting also positive rows from a
probe still in progress. One probe in the last case below
can instead use a single fresh row without fixing a pair.
Tests by exhaustion within currently positive rows introduce
no new rows. Thus $J$ suffices up to any invocation of the
closure result.

At any stage between probes, if the available scores are
symmetric we can fix all remaining pairs by probing a largest
score each time. The resulting pairing of available labels
respects $U$, meaning that $U$ is a union of pairs.
In fact when $Q$ is fixed, all $u=c$ blue moves spent
in the original rows were at $Q$. The old rows now have
$|U\cap Q|-u$ free single moves there, and an even number
of hidden links. The $u$ new rows have one link each to
$Q$. Earlier and unopened probe rows have complete sets
of links to $Q$. All other zero rows respect $Q$ by closure.
Since the total free count at $Q$ is even across rows, so is
$|U\cap Q|$. Here $U$ is taken just before that probe.
No moves at later pairs had yet been consumed.

## Induction on the remaining single moves

We prove at every such stage that the available scores are
symmetric, by induction on $|U|$. When $U$ is empty,
every probe fixes an opposite pair by (1), proving the claim.
Suppose the scores are asymmetric. Their leading excess must
again be negative by (1), using the compressed play.

Alice can choose any $i\in U$. Bob must reply at some other
$j\in U$, after any hidden interruptions. By induction the
new scores are symmetric. Thus, for $s$ real, writing
$C_r(s)=\cosh((r+1/2)s)$ for integral $r$,
```math
       \sum_{l\ {\rm available}}\sinh(sd_l)
             =2\sinh(s/2)\big(C_{d_j-1}(s)-C_{d_i}(s)\big).
```
The sum is not identically zero. Since $C_r=C_{-1-r}$, and
$C_r$ for nonnegative indices are linearly independent by
growth at positive infinity, there are fixed $\alpha>\beta\ge0$
giving $C_\beta-C_\alpha$ for every choice of $i$. The order
of the indices follows from the negative leading excess.

Every score in $U$ is therefore in $`\{\alpha,-1-\alpha\}`$.
Every possible blue reply has score also in $`\{\beta+1,-\beta\}`$.
This forces $\beta=\alpha-1$ and $d_j=\alpha$. Up to balanced
opposite pairs, the available scores thus have the excesses
```math
                   \alpha,\ \alpha,\ 1-\alpha,\ -1-\alpha .
```
For $\alpha=1$ the zero means there are oddly many zeros by
even cardinality.

In fact $U$ contains **just two** labels, both at $\alpha$.
After the above red and blue the remaining singles must pair
among themselves by the symmetry obtained by induction.
Yet no two of their original, unchanged scores in
$`\{\alpha,-1-\alpha\}`$ sum to zero. Thus $|U|=2$, and each
must be the blue reply when Alice plays at the other.

Return to the position before playing either move. Probe
available labels at $1-\alpha$. While $u=0$ each probe
fixes an opposite pair, touching neither single move,
since neither $1-\alpha$ nor $\alpha-1$ equals $\alpha$.
Thus some probe must have $u>0$.
Here $c=0$. Otherwise $y$ had score $\alpha$, impossible
by (1). If $u=1$ the new row has just one link to $Q$,
while the original rows have an even total of free links
there. This contradicts the required even total over all
rows.

If $u=2$ both single moves were used, so the scores now form
a symmetric multiset by induction. We may ignore the final
witness row's changes $+1,-1$ at $x,y$ since their sum is zero.
The other changes are a rise of two at $x$ and a loss of one
at each of the two singles. Comparing hyperbolic sine sums
as above gives
```math
 C_{\alpha-1}-C_\alpha+C_{1-\alpha}+C_{2-\alpha}
                      =2C_{\alpha-1}.
```
For $\alpha\ge2$ the coefficient of $C_\alpha$ on the left
is negative, a contradiction.

## The last case

Let $\alpha=1$. At the first expenditure of a single move
in the decisive probe, change strategy. There is now a
freshly opened row $G$ with a red link to $x$ of original
score zero. The blue was at $i$ and the remaining single
move is at $j$, where both originally scored one. Use the
available labels just before this probe. As always answer
hidden openings by their mates, so we describe only the
other moves.

Alice takes $i$ in $G$, then repeatedly takes free links
there of current score zero. Suppose inductively all earlier
blue replies there were at score zero too. After each such
red Bob cannot use the single move at $j$. Otherwise only
$G$ remains playable among available labels apart from hidden
interruptions. Its occupied labels score $1,-1$ with two
excess ones. Its free available labels have symmetric scores
except for an extra minus two, ignoring zeros.

To see the contradiction, finish the available part of $G$
in decreasing priority of weights
$\sinh(s)\cosh(sd_l)$, using the score $d_l$ before this
finishing step. The free count there is even. Bob must stay
there, and at the end the available scores must be symmetric.
Indeed no single move remains and no available link in $G$
can be used, so further probes fix only opposite pairs.
Hence, by the hyperbolic sine addition formula and the
nonnegative difference of red and blue weights, we require
```math
      0\ge 2\sinh(s)-\cosh(s)\sinh(2s)=-2\sinh^3(s).
```
Take $s<0$ for a contradiction.

Bob must therefore reply in $G$. Alice could then take
the single move at $j$, forcing a further reply in $G$.
This would leave $G$ at zero with no single moves left in
the original rows. Further probes can now fix all remaining
pairs as opposites. The occupied labels in $G$ must pair
among themselves by the zero-row condition at closure.
The two blue replies therefore both have to give scores
minus one to match the two excess ones. Neither can be
at $j$, which would finish at one after the single red
there. Hence both require links at score zero, proving the
inductive claim for Bob's actual reply.

Alice can keep taking zeros in $G$, since after each such
red the argument requires at least two more zeros before
the blue answer. This is impossible on a finite board.
The induction and the theorem follow.
