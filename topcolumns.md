# Protecting the heaviest columns

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [commitments to groups of four](rectangles.md) in [Erdős 778(iii)](https://www.erdosproblems.com/778). Bob declares disjoint groups of four, leaving at most $k$ vertices outside. He promises both a win on the individual scores and nonpositive final score sum on each group against every continuation. Alice moves first in red. Each red edge adds one to the scores of its endpoints and each blue edge subtracts one.

**Theorem.** For $0\le k=o(n)$ Alice can prevent a commitment for at least
```math
    (1-o(1))\frac{n^2}{64(k+3)}
```
moves, counting both colors. The statement also holds with nonnegative initial bonuses, which can be discarded by monotonicity. In particular the denominator is $192$ for $k=0$ and $256$ for $k=1$.

## Scores at commitment

Use the [longer opening](smallset.md#a-longer-strategy) with all red edges inside a set of $p$ vertices and all red degrees at most $d$. Consider a commitment during that opening, completing Bob's reply if needed. At this Alice turn the total score is zero. No promised group can have positive sum, since Alice could always preserve a positive sum by taking an edge with as many endpoints as possible in that group.

Write $B$ for the largest individual deficit, the negative of the lowest current score. Write $h$ for the number of promised groups untouched by any move. The remaining set $Q$ contains $q=n-4h$ vertices. Then
```math
    q+4B\le 4p+4(k+3)d+k+4.
```
Indeed at most $p$ groups touch red, and every touched group missing red has deficit at least one. The total deficit of the groups is the score sum of the uncovered vertices, at most $kd$. If a vertex of score $-B$ is in a group, that group has deficit at least $B-3d$. There are at most $kd-B+3d$ other touched groups missing red. If the vertex is uncovered, the groups have total deficit at most $kd-B$. Counting four vertices per touched group gives the bound.

For all sufficiently large $n$ it suffices to have
```math
                 h\ge B+n^{3/4}.
```
We prove this next. All error estimates are uniform for $0\le q,h\le n$.

## The groups and the rectangles

Use [the position with untouched groups](rectangles.md#a-position-with-many-untouched-groups) through the end of the internal blocks. This part uses only $h\ge3$. The designated vertex in a group $L$ reaches at least $1+2H$, with $2H\ge h$, and every grouped vertex reaches at least $1-2H$. Outside $L$, mark the two lowest in each group as measured before internal play. The unmarked vertices now have at least $-2H/3-3$.

If $q=0$ the comparison is strict already. Otherwise each group has only its rectangle of links to $Q$ left. Bob must continue to reply in the same rectangle, since the current group sums are zero and a positive sum would violate his guarantee. Put $\epsilon=q\bmod 2$. Play $L$ as in [the link strategy](rectangles.md#playing-the-links), increasing the designated score by at least $\epsilon$ and losing at most $\epsilon$ at other vertices of $L$. This costs at most four points at each vertex of $Q$.

In each other rectangle choose positive weights $w_i$ on the $q$ columns, fixed for that rectangle. Put $m=q-\epsilon$ and
```math
    \ell=\min\{m,2\lceil\sqrt n\rceil\}.
```
Order the columns by nonincreasing weight. Reserve the last column if $q$ is odd, splitting its entries in two vertical pairs. On the first $m$ columns use the [two-list strategy](rectangles.md#playing-the-links) in the two marked rows. Change the pairings on the unmarked rows as follows.

* In the first $\ell$ columns pair the two unmarked entries vertically.
* In each unmarked row pair consecutive entries in columns $\ell+1,\ldots,m$.

Both lists have even length and the horizontal pairs exhaust the indicated tail. The same play works with these pairs. While the first marked list is active each blue move in a move pair gets its mate, and after the first list ends Alice can split all remaining pairs, including the sorted pairs of the second list. If the lists were empty she splits all pairs directly.

Thus each marked row loses at most $\epsilon$. Each unmarked row loses at most $\ell+\epsilon$, so finishes at least at
```math
   -2H/3-3-\ell-\epsilon\ge 1-2H-\epsilon
```
since $2H\ge h\ge n^{3/4}$ for sufficiently large $n$.

## Weighted bound in the columns

Write $a_i$ for the score change in a column in one such rectangle. Each $|a_i|\le4$. The marked rows give nonnegative weighted change on their two lists. Vertical pairs cancel. The worst loss on the horizontal pairs in one row is at most
```math
  (w_{\ell+1}-w_{\ell+2})+\cdots+(w_{m-1}-w_m)
       \le w_{\ell+1}
       \le \frac{\sum_i w_i}{\ell+1}
```
when $\ell<m$, and zero otherwise. Therefore
```math
    \sum_i w_i a_i\ge-\frac{1}{\sqrt n}\sum_i w_i.
```

Starting at $z_i=0$, accumulate the changes in these rectangles, excluding $L$. Set $w_i=\exp(-\lambda z_i)$ at the start of each rectangle, with $\lambda=\sqrt{(\log n)/n}$. Convexity on $[-4,4]$ gives
```math
\begin{aligned}
 \sum_i w_i e^{-\lambda a_i}
   &\le \sum_i w_i\left(\cosh(4\lambda)-\tfrac14 a_i\sinh(4\lambda)\right)\\ &\le \exp(8\lambda^2+\lambda/\sqrt n)\sum_i w_i.
\end{aligned}
```
Here $\log\cosh t\le t^2/2$ and $\tanh t\le t$ for $t\ge0$. Since at most $n$ rectangles occur, each $z_i$ finishes at least at
```math
    -\frac{\log q}{\lambda}-8n\lambda-\sqrt n
       \ge -9\sqrt{n\log n}-\sqrt n.
```

Only free edges inside $Q$ remain, with Alice next if there are any. Use the [minimum score potential](adaptivecover.md) afresh. With $t_i$ the number of new incidences and $y_i$ the new blue degree less the new red degree, start each weight at one and use
```math
             \frac{e^{\lambda y_i}}{(\cosh\lambda)^{t_i}}.
```
Alice takes an edge of maximum current weight sum. Red multiplies its endpoint weights by $1-\tanh\lambda$, blue by $1+\tanh\lambda$. No weight rises on the red move, so the total never increases over a round or an unpaired final red. Since $t_i\le n$, we obtain
```math
 y_i\le(\log q)/\lambda+n\lambda/2\le\tfrac32\sqrt{n\log n}.
```

Including the prior deficit and the possible loss of four from $L$, each vertex of $Q$ finishes at least at
```math
  -B-4-\tfrac{21}{2}\sqrt{n\log n}-\sqrt n\ge1-h\ge1-2H
```
for sufficiently large $n$. Thus the minimum is at least $1-2H-\epsilon$ and the maximum at least $1+2H+\epsilon$. This proves sufficiency.

## Parameters

Take
```math
  N=\lfloor n-k-4-4n^{3/4}\rfloor,\qquad
  p=\lfloor N/8\rfloor,\qquad
  d=\left\lfloor\frac{N}{8(k+3)}\right\rfloor .
```
Then $4p+4(k+3)d\le N$, hence $q+4B\le n-4n^{3/4}$ and $h\ge B+n^{3/4}$. Since $k=o(n)$, we have $N\sim n$, $d\to\infty$ and $2d\le p-1$ for sufficiently large $n$. Also $p<n/2$. The [opening bound](smallset.md#a-longer-strategy) gives at least $pd-p\sqrt{2d}-2$ moves. This yields the stated estimate. The two summands in the budget for $N$ are asymptotically equal, maximizing the product for that budget.
