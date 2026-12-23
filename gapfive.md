# Five extra vertices for every odd starting order

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [Erdős 778(iii)](https://www.erdosproblems.com/778). The
signed score of a vertex is its red degree minus its blue degree.
Write $A$ for the orders at which Alice, moving first in red, can
force her maximum degree to exceed Bob's.

**Theorem.** If $m\in A$ is odd and $m\ge3$, then
$m+5\notin A$.

This gives an additional forbidden gap between Alice wins.
It does not improve the [density bound](degree.md) by itself.
The [obstruction for odd gaps](gapodd.md) explains the importance
of the parity condition in this proof. For $m=3$ this follows
from the [known win on eight vertices](adaptive.md). Suppose
henceforth that $m\ge5$ is odd.

## What suffices

Bob will play first in blue on a core of $m$ vertices, using
Alice's assumed winning strategy with colors reversed. By symmetry
he can prescribe the opening edge. In the core the sum of the
largest and smallest signed scores is at most $-2$. Some score
is at most $-4$. For $m\equiv1\pmod4$ all scores are even and sum to zero
because the core has an even number of edges. If the minimum were
at least $-2$ the maximum would be at most zero, forcing all scores
to vanish, contrary to strict victory.

For $m\equiv3\pmod4$ we use Alejandro Perez-Valseca's
[`star_strong_iff`](https://github.com/alejandroperezvalseca/erdos-778/blob/3edcb23958b9b50d3ae2adbf68756c5ac776e170/intervals/Star/Sharp.lean#L36-L40),
whose [proof overview](https://github.com/alejandroperezvalseca/erdos-778/blob/3edcb23958b9b50d3ae2adbf68756c5ac776e170/intervals/README.md)
explains the strengthening. It gives a strict winning strategy
that simultaneously forces the winner's maximum degree $D$
to satisfy $2D\ge m+2$. Use that strategy with colors reversed.
Then $2D-(m-1)\ge3$ is even, hence at least four. Thus Bob can
use a prescribed first edge by relabeling and achieve both
required inequalities. This step cites the Lean result. The
[original argument](https://github.com/srfahd/erdos-778/blob/1840dab6aced76821bec1d0834d8815a5fa9679b/gapfive.md)
for $m\equiv1\pmod4$ is independent of it.

Thus it suffices to do all of the following.

* Give each core vertex a signed adjustment at most one from outside.
* Cover four exterior vertices by two pairs of nonpositive final sum.
* Keep the fifth exterior vertex $v$ at score at most three.

The core comparison remains nonpositive and a core score at most
$-3$ covers $v$. Each pair covers both its members. Use the usual
[spare move rule](adaptive.md#1-a-stronger-game) for interleaving
and concede singletons to red. Actual play can only decrease the
scores from the simulation.

## Opening

Answer $xy$ by $yz$ with $z$ fresh. Split $yu,zu$ for each
$u$ outside $x,y,z$. Leave the special move $T=xz$ free.
Then $y,z$ have sum at most zero even if $T$ is red. At every
other vertex except $x$ these splits contribute zero. On the
remaining clique of order $m+3$, count $+1$ at $x$ from $xy$,
and treat $T$ as a move affecting only $x$.

Ignore the splits at $y,z$ from now on. Freshness refers to the
remaining game, regardless of earlier moves in those splits. After the first red move
in the remaining game (possibly $T$), play $pq$ with $p,q$ fresh
and different from $x$. Wait for the second red move. Now choose
$v$ and another exterior pair $P$, using the cases below. If
$`P=\{p,q\}`$, open the core in blue now. Otherwise $p,q$ are in
the core, so $pq$ already serves as its blue opening and Bob
takes the internal edge of $P$ in blue now. In either case
Alice moves next. A fresh vertex $w$ below avoids all named
vertices and exists since $m+3\ge8$.

For a core vertex $a$ call its two edges to $P$ its pair of
crossings. Always split these if both are free, and split the
two edges from $v$ to $P$ if both are free. In each case below
split any remaining free moves at $v$ in arbitrary pairs, leaving
at most one singleton. If $v=x$ this includes $T$ when still free
and not already assigned. We give all additional rules explicitly.

## One red move is the special move

Take $v=x$, now with score two from $xy,T$. If the other red
edge touches $v$ or $p,q$, take $`P=\{p,q\}`$. Otherwise take one
of its endpoints and $w$ for $P$. The red edge is of one of
these forms.

* From $v$ to a core vertex. The initial score three at $v$ is
  sufficient since $m-1$ spokes to the core remain.
* From $v$ to $P$. The one remaining edge between $v$ and $P$
  and the $m$ spokes from $v$ to the core give an even number
  to split. The pair sum is at most $-2+1+1=0$.
* From $P$ to a core vertex $b$. Split the other crossing at $b$
  with $vb$. The row contribution at $b$ is one, the pair sum
  at most zero and $v$ gains at most one with $m-1$ spokes left.

## The two red edges meet

Let $v$ be their common endpoint.

* If $v=x$, take $`P=\{p,q\}`$. The first red edge misses $P$.
  If the second does too, $v$ has score three with $m-2$ spokes
  and $T$ left. If the second touches $P$, the remaining edge
  to $P$, the $m-1$ spokes and $T$ give an even number as well.
  The sum at $P$ is at most zero.
* If $v\ne x$, take $`P=\{x,w\}`$. The pair starts with $-2$
  from its internal edge and $+1$ at $x$. If one red edge is
  $vx$, split $vw$ with $T$. Then $P$ has sum zero and $v$
  starts at two, gains at most one on this split and has
  $m-1$ spokes left. Otherwise concede $T$. The pair sum is
  at most zero and $v$ starts at two with $m-2$ spokes left.

## The two red edges are disjoint

Choose $v=x$ if either edge touches $x$, otherwise choose an
endpoint of the first edge. If the edge missing $v$ meets $p,q$,
use $`P=\{p,q\}`$. Otherwise take one endpoint of that edge and
$w$ for $P$. In particular the red edges run from $v$ to a core
vertex $a$ and from $P$ to a different core vertex $b$.

Split the second crossing at $b$ with $vb$. Thus $P$ has sum at
most zero. If $v=x$, its initial score two gains at most one
on this split. The $m-2$ remaining spokes and $T$ are even in
number. If $v\ne x$, then $x$ is a core vertex distinct from
$a,b$. Split $vx$ with $T$, leaving adjustment one at $x$.
Now $v$ starts at one, gains at most two on the special splits
and has $m-3$ spokes left.

In all cases the only possible adjustment of more than one from
an unpaired red crossing or from $xy$ is prevented by the stated
special splits. This proves the theorem.

## Check

Run `python3 -B gapfive.py` to check every ordered pair of active red
moves for one canonical fresh blue response in between. The program
constructs all the splits. For each required bound it charges a split
by the absolute difference in its two incidences and treats every
singleton as red. For $m=5,7,9,11,13,15$ it checks respectively 783, 2,024, 4,355,
8,280, 14,399 and 23,408 cases. The proof for all orders above is independent of the check.
