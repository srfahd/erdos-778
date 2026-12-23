# An excess bound in terms of the number of moves

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the moves of [Erdős 778(iii)](https://www.erdosproblems.com/778)
on any finite simple graph on $n\ge3$ vertices. Write $b_i$ for
the blue degree minus the red degree at vertex $i$ so far.

**Theorem.** For any horizon $T\ge1$ Alice, playing first, can
ensure after each of Bob's first $T$ turns that

```math
                  \max_i b_i=O(T^{1/4}\sqrt{\log n}).
```

This improves the [cube root bound](earlypeaks.md) at long
horizons. The essential point is to change the vertex partition
while using the [two types of weights](crosspeaks.md).

## Two accounts

Set $Q=\max(T^{1/4},\sqrt{\log n})$, $R=Q\sqrt{\log n}$ and
$L=Q/\sqrt{\log n}$. Thus $R\ge L\ge1$. If $T<(\log n)^2$
the claimed bound already follows from the elementary
$O(\sqrt T)$ estimate in [the earlier proof](earlypeaks.md),
using cutoff $\lceil\sqrt T\rceil$. We give the construction for
all $T$ and use the theorem for $T\ge(\log n)^2$.

Call all vertices low to start. They can be promoted to high,
permanently. A **blue** move is assigned to account B if both
ends are high, and to account A otherwise. Alice makes the first
move in A. After each blue move she takes her next move in the
same account as that blue move, with a fallback described below.
We count **all** blue moves, but may ignore some red incidences
when giving an upper bound.

In A, on a low vertex track its signed balance $y$ (blue minus
red). When promoted, freeze this value and start a fresh balance
$x=0$ on this now high vertex. In B track a third balance $z$ on
high vertices, initially zero upon promotion.

At every vertex and time the actual $b_i$ is bounded above by
the sum of the balances there, taking absent terms as zero.
We shall verify the following bounds after blue moves through
time $T$. Write $h$ for the number ever promoted by that time,
stopping earlier if the board fills, and $H_n=\sum_{i=1}^n1/i$.

```math
   h\le 4T/(LR),\qquad y_i\le R+1,\qquad
   x_i\le(1+2L)(1+H_n),\qquad z_i=O(R).
```

## Account A

On its red turns choose an edge with at most one high end,
maximizing the sum of endpoint prices. On a high vertex use
$x/L$. On a low vertex use $g'(y)$ for the one-sided function

```math
  g(y)=\begin{cases}
           0 &y\le0,\\            y^2/(2R)&0\le y\le R,\\            y-R/2& y\ge R.
       \end{cases}
```

If there is no such edge, play any edge ignoring both red
incidences. No further A moves are then needed, as the available
graph of A can only shrink. On an ordinary A move update both
endpoints, using the balance for their current status. Promote
all low vertices reaching $y\ge R$ just after a blue A move,
before playing another red. This proves the bound on $y$.

The A moves alternate starting with red, and B moves do not
change any of these balances or statuses. Pair each A blue with
the preceding A red. Consider

```math
            \sum_i g(y_i)+\sum_{i\text{ high}}x_i^2/(2L).
```

Frozen terms stay in the sum. Promotion adds a term initially
zero. By maximality at the red choice, the linear change in
each pair of moves using the prices before the pair is
nonpositive. The blue edge was already available.
All derivatives are $1/L$-Lipschitz. At most four unit changes
remain after canceling any common endpoints. The total increase
is therefore at most $2/L$ per pair, giving a potential at most
$2T/L$ just after each blue A move. Each promotion costs at least
$R/2$ in a frozen term, proving the bound on $h$.

### The row bound with new rows

Between complete pairs in A include in a list all high vertices
still incident with a free A edge. Make the entries their positive
parts $x_i^+$, padding with zeros to length $n$. We claim that
the sum of the $j$ largest entries is at most

```math
          j C_j,\qquad
          C_j=(1+2L)\left(1+\sum_{r=j}^{n-1}1/r\right),\quad 1\le j\le n.
```

Entries newly included are zero. Deletions, including those due
to B turns, only decrease these sums. It suffices to check a
complete A pair on the list **from just before its red move**,
using the scores just after blue but before deletions. This also
bounds the individual scores of exhausted rows.

An increase on a chosen set of $j$ entries needs the single
high endpoint of the blue edge to be in the set. If the starting
maximum $m$ in the list satisfies $m\le 2L$, all entries finish
at most $1+2L\le C_j$. Otherwise the red edge had to touch a high
vertex with $x\ge m-2L>0$. Indeed a free A edge at the maximum
had price at least $m/L$, while low prices lie in $[0,1]$.
As $x$ is integral, an increase requires this red row to be
outside the set.

Write $u$ for the starting mean in the set. Adjoining the red
row gives $(j+1)u-2L\le(j+1)C_{j+1}$. The final mean is at most

```math
      u+1/j\le C_{j+1}+2L/(j+1)+1/j\le C_j .
```

This proves the claim inductively. A pending red A move before
an intervening B turn can only lower individual balances.
Taking $j=1$ gives the bound on $x$.

## Account B

A new vertex can give Blue many new choices between high vertices.
To account for them Alice also considers edges having just **one**
high endpoint, counting only that endpoint on such a red move.

Use
```math
       \lambda=1/L,\qquad
       w_i=\frac{\exp(\lambda z_i)}{(\cosh\lambda)^{j_i}}
```
on each high vertex, where $j_i$ counts all B incidences recorded
there. On promotion $w_i=1$. The first blue B move, if any, has
no preceding B red. After each blue B move play a free edge of
greatest sum of weights of its currently high endpoints, counting
only those endpoints. In particular with no high endpoint
available take any edge and record nothing.

Match each blue B after the first with the preceding red B.
At that red turn the later blue edge was already free. Each
of its endpoints already high then has weight no larger at
the blue turn than before the red move. Each end newly promoted
has weight exactly one. The red decrease in total weight thus
pays for the blue increase except at most $2\tanh\lambda$ per
blue move, including the first. Indeed a red incidence multiplies
a weight by $1-\tanh\lambda$ and a blue one by $1+\tanh\lambda$.
The sum of high weights, retaining even exhausted vertices, is
at most $h+2\binom h2\le n^2$, since blue B edges are distinct
and have both ends among the final high vertices.

At any vertex with $z_i\ge0$ at least half the recorded B
incidences are blue. Hence $j_i\le 2h$, even if there were many
red moves in B with one low endpoint. Using
$\log\cosh\lambda\le\lambda^2/2$ gives

```math
      z_i\le 2L\log n+h/L\le6R ,
```

since $h\le4T/Q^2\le4Q^2$. Also $(1+2L)(1+H_n)\le9R$.
Thus every $b_i$ is at most $17R$, proving the theorem.

## How many vertices can have a large excess?

Suppose $T=\lfloor c n^2/(\log n)^2\rfloor$ with $c>0$ fixed.
For the same strategy we have, uniformly after all blue moves
up to that time,

```math
       \sum_i |b_i|=o(n^{3/2}).
```

Indeed $h=O(n/\log n)$, so high vertices contribute $o(n^{3/2})$
in positive parts by the maximum bound. For vertices still low
we have

```math
    \sum_{i\text{ low}} (y_i^+)^2\le 4RT/L=4T\log n.
```

This follows from the account A bound since each remaining $y_i$
is below $R$. Incomplete A pairs only decrease positive parts.
By Cauchy–Schwarz the sum of positive parts over low vertices is
$o(n^{3/2})$ as well. After each blue move the actual balances
sum to zero. This proves the assertion.

## Delaying a commitment until nearly quadratic time

On $K_n$ take $T=\lfloor 10^{-8} n^2/(\log n)^2\rfloor$.
Then every $b_i$ is at most $0.17\sqrt n$ for large $n$. Thus
the [set of possible maximizers theorem](crosspeaks.md) holds
with this new deadline for any $s=o(n/\log n)$. The same
extension holds for [thresholds certified by arbitrary
weights](earlypeaks.md#even-arbitrary-weights-and-a-variable-threshold).

Indeed these are the two required estimates at declaration,
the maximum bound and $o(n^{3/2})$ on the sum of absolute values.
The remaining graph is missing $o(n^2)$ edges as before. In
particular, under any winning strategy Bob might have, Alice
can require him to keep open the possibility of a blue maximum
outside every proposed set of $s$ vertices up to this time.
This does not prove a win in the unrestricted comparison.

## A bound independent of the order

The estimate can use $\log(4+T)$ instead of $\log n$. In the
construction replace $n$ in the parameters and in the length
of the list by $N=\lceil4\sqrt T\rceil$. The promotion count
depends only on the A potential and is still at most
$4T/Q^2\le N$. Thus lists of this length suffice, and the sum of
weights in B is at most $N^2$. No other use of the number of
vertices is needed in the maximum bound. For
$T<(\log N)^2$ use the elementary estimate as before.

The strategy need not know the horizon to obtain the same
order of magnitude. Restart the construction on the remaining
graph in consecutive intervals of one, two, four, eight and so
on complete rounds. Start each with all balances zero, using
the bound for that interval alone. At time $t$ the current interval
has length at most $t$. The sum of the fourth roots of these
lengths is at most $t^{1/4}/(1-2^{-1/4})$, and all the logarithms
are at most $\log(4+t)$ up to an absolute factor. Thus a single
strategy ensures

```math
                  \max_i b_i=O(t^{1/4}\sqrt{\log(4+t)})
```

after every blue turn $t$. In particular this gives an upper
bound in terms of just the edge count on an arbitrary simple
graph.

[The matching lower bound up to the logarithmic factor](clocklower.md)
holds on complete graphs for every prescribed time $T$. There is
also a [single strategy for all times](allclock.md) with a smaller
absolute constant.

## Either player can delay a declaration

The two declaration results apply with the colors reversed, too.
Bob disregards Alice's first move and plays the controlling strategy
as first player on the remaining graph. Up to and including Alice's
$(T+1)$-st move this costs at most one on the red maximum excess
and two on the sum of absolute values. Both errors fit the strict
slack in the comparisons. The same continuation proofs, now with
Bob to play after red, exclude her declarations. A declaration
against all continuations made before a move of the declaring
player persists after it. Thus the delay applies also to the
unrestricted orders at which no conclusion on [separating
thresholds alone](latepeak.md) is available. The weighted result
asks for weights as well as a threshold.

## Illustrative checks

Run `python3 -B movingpeaks.py`. The [small examples](movingpeaks.py)
use integral parameters and rational multipliers in B for exact
arithmetic. They exhaust the 1,890 paths for the given two
parameter choices on five vertices and check 36 larger sample
games. The proofs do not depend on these tests.
