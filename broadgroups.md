# Reducing any bounded group size to four active vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the signed game and commitments](rectangles.md). At an Alice turn
suppose $M$ disjoint groups, each on $g$ vertices, have no incident edge
played. Here $g$ is a fixed multiple of four with $g\ge8$. Bob guarantees
nonpositive final sum on each group against every continuation. Write
$B$ for the greatest present deficit on any vertex, or zero if none.
No assumptions on the other groups or unplayed edges are needed.

**Lemma.** Put
```math
  R=24(g+4),\qquad C=R+2g,\qquad Z=4g+4C(1+\lceil\log_2 g\rceil),
  \qquad P=4Z+2C+4,\qquad D=P+2Z.
```
For all sufficiently large $n$, if
```math
  h=\lfloor M/2^{D+1}\rfloor\ge B+gD+n^{3/4},
```
Alice can force a strictly positive sum of the maximum and minimum
scores under these promises.

In particular the number of untouched groups needed as a fraction of
$n$ can be arbitrarily small at the cost of making $B/n$ sufficiently
small. The constants above are intended only to give an explicit
finite construction.

## Playing individual blocks

Each promised sum must be nonpositive at every Alice turn, since
Alice could preserve a positive sum by always taking a free edge of
greatest incidence at that group. Thus when playing on these untouched
groups, each red move forces the blue reply in the same crossing block
or the same internal block. After each such round the group sums are
again zero. Alice chooses the order of whole blocks.

We use scores in **units of two** until the internal blocks. Every
complete crossing adds an even signed score at each vertex. To set
aside a pair of vertices for a block, pair its two links to each
remaining vertex of the opposite group. Between two such pairs on
opposite sides split the four links into two pairs of moves. Splitting
these move pairs preserves the sum at each set-aside vertex pair and
gives zero from these links at all other vertices.

Alice can play first on the remaining even board while splitting all
move pairs. Answer a blue interruption in a pair by its mate. If the
board finishes first, open an untouched pair, answer each other pair
opened by Bob and open another untouched pair on capture of the
outstanding mate. This also applies if the board is empty.

## A contest between two groups

In each group, set aside any previously specified vertex pairs.
The two remaining lists can be of different even sizes, each at least
four. Designate one vertex of each remaining list as its candidate.
On this rectangle of active vertices start at the link between the
candidates. Bob's first move in the rectangle misses at least one
candidate. Select one such candidate and keep its group. The other
group leaves the competition.

Alice now takes a second link at the selected candidate, still within
the rectangle. On that side of the rectangle, pair the remaining
links within each row. This leaves just one single in the row hit
by Bob's first move. Bob plays next. Answer each new pair with its
mate. When he takes the single, split the remaining pairs as first
player. Thus in the kept group the candidate gains one unit and
one other active vertex loses one unit. All other active scores
are unchanged. This is the [contest on eight](fouractive.md#initial-leaders)
with the numbers of rows and columns allowed to vary.

## Building the four active vertices

Fix a vertex $a$ per group. The following instructions for a group
only concern contests it wins. A losing group leaves the process.
Retire $(g-4)/2$ disjoint pairs, setting each aside permanently
once retired, with sum at retirement either two or three. There
may also be one temporary pair.

At the start of a stage let $T$ be the sum of all already retired
pairs, so $0\le T\le 3g/2$. The remaining $s+2$ scores sum to $-T$,
with $s\ge4$. While no temporary pair has been set aside, all these
scores except at $a$ are nonpositive. Write $b$ for a lowest of
the remaining vertices other than $a$ and put $S=d_a+d_b$.
Our invariants before setting a temporary pair aside are
$0\le S\le R$ and $0\le d_a\le P$. They hold at the start.

**Raising the leader.** Unless a temporary pair is already set aside,
use $a$ as candidate until $S=R$ or $d_a=P$. Each win increases
$d_a$ by one, and $S$ by zero or one, reselecting $b$ if needed.
If $S<R$ upon stopping, set aside $a,b$ together as a temporary
pair for this and all later contests. In this case keep the same
$b$ and sum $S$ thereafter. Otherwise leave $a,b$ active for this
stage.

**The remaining pool.** The $s$ vertices besides $a,b$ and the
retired pairs form a pool. At the start of each retirement step
they have sum $-E$ with $E=S+T\le C$. Designate a highest pool
vertex $c$ as candidate. Use it until **some two** pool scores
sum to at least two. Retire that pair. While more than two pool
vertices remain and two of them have sum at least two, retire
another such pair immediately, repeating as necessary. This ends
the stage. Continue with a new stage if more than four vertices
remain besides the retired pairs.

Before there is a temporary pair this uses the ordinary contest.
Only the candidate can increase and only by one, so exactly one
pair is retired per stage and its sum at retirement is exactly two.
When there is a temporary pair use the following modified contest.

**Contests with temporary pairs.** Match a group with a temporary
pair only against another such group. In a block of two links by two
between a temporary pair and a retired pair, pair moves at the
individual temporary vertices, giving zero at each while preserving
the retired sum. Between the two temporary pairs split the four
links into two move pairs. From each temporary pair to the opposite
pool, split the two links to the candidate, and do the same at
one other pool vertex. Pair the remaining links separately at
each of the two temporary vertices. All of these prescriptions are
on disjoint move sets and leave exactly the rectangle of pool
vertices for the contest.

This keeps the sum of each temporary pair, with each member changing
by at most two units. In the winning pool the candidate still gains
one. Each other pool vertex changes by at most one unit from links
to the opposite temporary pair, in addition to its possible one
unit loss in the ordinary contest. The total on this pool is
unchanged. No two pool scores could sum to more than one immediately
before the contest. Thus after the contest any pair has sum at most
three. This also applies to every pair retired immediately without
additional play.

**Bounding the duration.** The number $r$ of wins for the retirement
part of a stage satisfies
```math
    r\le\left\lceil\frac{2(s-1)+E(s-1)/s+E}{s-2}\right\rceil
       \le 4+4C/s.
```
Indeed after $j$ wins $d_c\ge j-E/s$, and the total of the pool
is at least $-E$. Thus some other pool score is at least
$(-E-d_c)/(s-1)$. Their sum is at least
$(s-2)(j-E/s)/(s-1)-E/(s-1)$, giving the bound.
We also obtain $r\le\lceil 7E/8+3\rceil$ by using $s\ge4$.
Since each $s$ occurs at most once, all retirements together take
at most $Z$ wins by $\sum_{s=1}^g1/s\le1+\log g$.

If $a,b$ remain active during the retirement, $S=R$ at its start.
Then $r\le7(R+2g)/8+4\le R-g-4$. The sum of $a$ with any surviving
vertex is therefore at least $g+4$, since each win costs at most
one on this sum. The previous $b$ survives, and neither its score
nor that of $a$ increases, so the new $S$ is at most $R$. These
are the invariants needed at the next stage. If no temporary pair
is ever needed then after the last stage $a$ is highest and each
of the three margins $d_a+d_i$ is at least $g+4$.

Otherwise at the time the temporary pair is set aside $d_a=P$.
The pool then has nonpositive scores of total at least $-C$.
Since each of its vertices loses at most two at each later contest,
its two survivors have scores at least $-C-2Z$ and at most $Z$.
Release the temporary pair at the end. We have
$d_a\ge P-2Z$, $d_b=S-d_a$ and $0\le S<R$. Thus $a$ is highest,
all three margins $d_a+d_i$ are nonnegative, and at most one is
below two.

**Scheduling.** All steps raising $a$ account for at most $P+Z$
wins, since each raises its score by one, that score stays at most
$P$ before the temporary restriction, and only the retirement
steps can lower it before that restriction. Therefore $D$ wins
suffice for any program.

In each batch of $2^{D+1}$ untouched groups obtain one prepared
group by matching two competitors whenever they have the same
number $j$ of previous wins and agree on whether a temporary pair
is set aside. They need not be at the same stage. Stop as soon
as one program finishes. Each competitor with $j$ wins accounts
for $2^j$ original groups, since the two matched families merge.
Two competitors still in the process have never met. If no program
finished but no match were possible, there would be at most two
competitors at each $j=0,\ldots,D-1$. They could account for fewer
than $2^{D+1}$ original groups in total. Thus a prepared group is
obtained, with no vertex participating in more than $D$ contests.

## Completing crossings and internal blocks

Let $Q$ consist of all vertices outside the $h$ prepared groups,
with $q=|Q|$. All deficits on $Q$ are at most $B+gD$ in ordinary
scores. Among prepared groups every crossing is intact, as are all
internal blocks. The links of a prepared group to $Q$ are missing
only complete columns, in multiples of $g$.

In every crossing of prepared groups set aside all retired pairs as
before, leaving a four-by-four game. Use exactly the [three tests
on the four retained vertices](fouractive.md)
of [fouractive.cpp](fouractive.cpp). In each active four, with
$p$ the highest score, the other three scores plus $p$, in increasing
order, dominate $(0,2,2)$ or $(1,1,2)$. This holds initially by the
program. The tests give nonnegative gains at the two original highs
with sum at least one and preserve the two alternative margin bounds.
The tests are monotone in the input margins. If another active vertex
overtakes the original high, using it as high can only help, and
the old high itself has margin at least two. This use of the tests
does not require the four active scores to sum to zero.
Thus in ordinary units the greatest score $H$ among active vertices
after these crossings is at least $h-1$, by summing the gains.

Return to ordinary scores. In each internal block split links from
every retired pair to other vertices as before. Between two retired
pairs use two pairs of moves. Pair the internal edges of the retired
pairs arbitrarily with one another, possible since $(g-4)/2$ is even.
Each retired pair can lose at most two points from its own internal
edge, so its sum remains at least two. The remaining board in this
block is a four-clique played first by Alice.

Use [the internal finish for a good four](fourblocks.md#finishing)
in a group reaching $H$, and the ordinary finish there in all others.
Indeed the three lowest scores in each active four are at least
$-H,2-H,4-H$ respectively. In the chosen group the second is at
least $4-H$ if the first is $-H$. The finish gives at least $H+1$
on a designated vertex and at least $1-H$ on every active vertex.
In each ordinary group mark the two originally lowest active vertices.
Each unmarked active vertex has at least $-(H+3g)/3-3$ after the
internal block, because the active sum was $-2T\ge-3g$ before it,
the highest score at most $H$, and internal play costs at most three.

## Links and comparison

All remaining links from a prepared group go to $Q$. Bob must
answer in the same rectangle to avoid a positive group sum. In
each available column split the two entries of each retired pair,
preserving its sum and contributing zero to the column. This leaves
the four active rows against all available columns. Use the
[protected-column strategy](topcolumns.md#the-groups-and-the-rectangles)
on these rows. The number of available columns has the parity
$\epsilon=q\bmod2$ throughout, since all missing columns come in
multiples of $g$. Thus the designated vertex reaches at least
$H+1+\epsilon$ and each active vertex at least $1-H-\epsilon$.
For the unmarked vertices the loss bound $2\lceil\sqrt n\rceil+\epsilon$
suffices by the preceding estimate and $H\ge h-1$.

If $Q$ is nonempty, use the [weighted bound and residual play](topcolumns.md#weighted-bound-in-the-columns)
on $Q$. Missing columns
have zero change and positive weight, so the inequality on available
columns implies the same one over all of $Q$. The designated rectangle
costs each column at most four. The final minimum on $Q$ is at least
```math
 -B-gD-4-\tfrac{21}{2}\sqrt{n\log n}-\sqrt n\ge1-H
```
for all sufficiently large $n$. Thus if the final minimum is in $Q$
or among active vertices the designated vertex gives the strict
comparison. If the minimum is in a retired pair, its partner gives
the strict comparison instead. This proves the lemma.

## Finite illustrations

For the three crossing tests use [the four-by-four verifier](fouractive.md)
with [fouractive.cpp](fouractive.cpp). The remaining argument is
analytic. Run `python3 -B broadgroups.py` with assertions enabled for
[examples](broadgroups.py). The program checks 46,746 contest openings
in both even dimensions from four through sixteen, including all
choices of Alice's second move at the selected candidate, and the
pair multiplicities outside those rectangles in a crossing on sixteen.
It checks internal multiplicities through sixty-four and samples 180
sequences of wins. Sixty of these set a temporary pair aside, testing
the maximal allowed decline in every remaining contest.
There were 129 retirements of pairs of sum three.
