# Delaying the choice of almost linearly many candidates

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [Erdős 778(iii)](https://www.erdosproblems.com/778) and the
[early excess bound](earlypeaks.md). Write $b_i$ for the current
blue degree minus red degree at vertex $i$.

**Theorem.** For any integer function $s=s(n)=o(n/\log n)$,
Alice can prevent a commitment by Bob to any set of at most
$s$ vertices containing even one final maximizer of the blue
degree, up to and including

```math
                  T=\left\lfloor n^{3/2}/(10000\log n)\right\rfloor
```

blue moves for all sufficiently large $n$. More precisely, after
each prefix against her delaying strategy ending at one of these
blue moves, and for **each** set $S$ of size at most $s$, she
has a continuation that forces every blue maximizer outside $S$.
The continuation may depend on $S$. No assumption about who wins
the comparison is needed.

## A bipartite game

On any simple bipartite graph with $a\ge1$ rows and $q\ge1$
columns, the players take the edges one by one, in either starting
order. Use $x_i,y_j$ for blue minus red degrees on the rows and
columns respectively, starting at zero. Fix $L,M>0$. Alice
can ensure simultaneously

```math
 \begin{aligned}
 \max_i x_i &\le 1+(1+2L)H_a,\\  \sum_j |y_j| &\le 2+\frac{qM}{2}+\frac{aq}{2}
                            \left(\frac1L+\frac1M\right),
 \quad H_a=\sum_{i=1}^a \frac1i .
 \end{aligned}
```

For the proof ignore an initial unmatched blue and a final
unanswered red if present, counting only complete rounds with
red first. The omissions cost at most one on the row maximum
and two on the column sum. On a counted red turn choose a
free edge $ij$ maximizing

```math
           x_i/L + g'(y_j),\qquad
 g(y)=\begin{cases}
           y^2/(2M)& |y|\le M,\\            |y|-M/2 & |y|> M .
       \end{cases}
```

The derivative is bounded by one in absolute value and is
$1/M$-Lipschitz. Consider the potential

```math
              \sum_i x_i^2/(2L)+\sum_j g(y_j).
```

Its linear change at the start of each round is nonpositive.
Indeed the blue edge was one of Alice's choices. The two
coordinates in each part change by opposite units, or that part
is unchanged if the two edges meet there. The remainder is at
most $1/L+1/M$ per round, by integrating the derivative bounds.
There are at most $aq/2$ rounds. Now $g(y)\ge |y|-M/2$ gives the
second assertion.

For the first assertion the chosen row has score within $2L$
of the largest among rows with free moves. Trace back from
any row's score at any round boundary, maintaining a set $A$
initially consisting just of that row. We need only start at a
round when the row last increased, if ever. Each row of $A$ has
a free move just before the round now traced, by this starting
rule and the rule for adding rows below.

For $i=|A|$, the mean on $A$ increases by at most $1/i$ in that
round. If the red row belongs to $A$, it cannot increase at all.
Otherwise add the red row for the earlier rounds. Before the
current round its score is at least the old mean minus $2L$,
so the earlier mean on the enlarged set falls by at most
$2L/(i+1)$ due to the enlargement. Each size can incur a charge
only once and the initial mean is zero. This gives at most
$(1+2L)H_a$ in all. This is the [backward averaging
argument](adaptivecover.md) with an approximate choice of row.

## Three boards at the declaration

Follow the [earlier strategy](earlypeaks.md) until the
declaration. It gives

```math
      \max_i b_i\le(\sqrt{0.02}+0.04+o(1))\sqrt n,\qquad
      \sum_i |b_i|\le4T=o(n^{3/2}).
```

Assume $1\le a=|S|\le s$. Use $S$ and its complement $W$,
and divide the unplayed moves into the two induced graphs and
the crossings. For each of these three boards of odd size set
one edge aside, disregarding its contributions for now.

* On the free graph within $S$, the [exponential bound](earlypeaks.md)
  with cutoff $a$ and no removal bounds every increase of $b_i$
  by $1+\sqrt{2(a+1)\log n}=o(\sqrt n)$, ignoring a possible
  blue opening.
* On the crossings use the bipartite game with $S$ as the rows,
  $q=n-a$, $M=\sqrt a$ and $L=\sqrt{a/\log n}$. The further
  increase on any vertex of $S$ is $O(\log n+\sqrt{a\log n})=o(\sqrt n)$.
  The total absolute change on $W$ due to the
  crossings is $O(n\sqrt{a\log n})=o(n^{3/2})$.
* On the remaining graph in $W$ use [the convex penalty with
  reversed sign](earlypeaks.md#late-choice-of-a-set-of-possible-maximizers).
  This graph has $n-o(n)$ vertices and is missing only $o(n^2)$
  edges. As before a positive fraction incur an increase in
  $b_i$ of at least $0.30\sqrt n$ on this board alone.

All three even boards can be played with exact colors. With
Bob first on their union, Alice replies on the board just played
using her second-player strategy there. With Alice first she
uses the [exact spare move](criticaltime.md#a-prescribed-red-edge)
on the even union. She keeps an extra red free in a simulated
second-player game, renewing it when the simulation requests it.
The final request in the simulation takes the last spare, so
the colors agree. If the set-aside edges have odd cardinality
Alice opens with one of them. Split the remaining set-aside
edges in pairs. Whenever Bob enters a pair Alice takes its mate.
Thus the union can always use the required starting order,
opening a pair if the union fills on blue. The at most three
set-aside edges contribute bounded errors everywhere.

Every final $b_i$ on $S$ is below $0.19\sqrt n$ for large $n$.
On $W$ the initial scores and crossing adjustments have total
absolute value $o(n^{3/2})$. Hence only $o(n)$ vertices can lose
more than $0.01\sqrt n$ from these terms combined. A positive
fraction of $W$ therefore finish above $0.28\sqrt n$.
The largest blue degree must lie outside $S$, as claimed.
