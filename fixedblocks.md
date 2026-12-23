# Crossings for every fixed multiple of four

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Fix $b=2r$ divisible by four, $r\ge4$. Use the [signed game and group
convention](rectangles.md). At an Alice turn suppose there are
$2^T h$ untouched groups of size $b$, each promised to finish with
nonpositive sum, where
```math
              T=5(r+2)(r-2)^2.
```
Write $B$ for the greatest individual deficit, or zero if none.

**Theorem.** For sufficiently large $n$, if $h\ge B+n^{3/4}$, Alice
can win against the promises. The only finite check required is the same
four-by-four crossing test as for [groups of eight](fouractive.md).

## Preparation and play

Each red move inside a group or between groups forces a reply in the
same block as long as all these groups have sum zero at the start of
each round. Otherwise a group acquires positive sum which Alice could
preserve by always taking an edge of maximum incidence with it.

Use the [initial leader tournament](fouractive.md#initial-leaders)
separately on $2^T$ groups per winner. This works unchanged. After
the initial red move at both leaders, at least one is missed by the
blue reply. Take a second edge at that leader. Split the remaining
edges in each row of its group except for a single in the nonleader
row touched by blue. These rows have $b-2$, $b-1$ and otherwise $b$
remaining edges. Bob is next, so all pairs can be split and the single
is blue. Thus the winning leader gains two ordinary points and exactly
one other vertex loses two, all others in that group unchanged.

Play the complete crossings between the $h$ winners, in any order.
In each group use scores in units of two, sorted as
$x_1\le\cdots\le x_{2r}=p$, and write $m_i=p+x_i$. The sum of the
scores is zero. Retain the leader and the lowest three vertices.
Pair the omitted vertices in that group by ranks
```math
                (i,2r+3-i),\quad i=4,\ldots,r+1.
```
Split the two edges from each retained vertex to each opposite pair.
Split each two-by-two block between omitted pairs into two pairs of
moves. This keeps every omitted pair's sum unchanged and adds zero at
each retained vertex from these splits.

Use the same [four-by-four test](fouractive.cpp) on the retained
vertices, starting there and interleaving the splits as in the
[reduced attack](fouractive.md). Call the group safe if the three
smallest margins dominate $(0,2,2)$ or $(1,1,2)$. Provided the groups
are safe, the test makes each original leader's gain $t$ nonnegative,
the two gains total at least one and the three low retained margins
relative to that original leader stay safe after sorting. All scores
change by at most $r$ in absolute value. Thus if $m_4\ge r+2$ at the
start, every omitted margin stays at least two. Changing to a new
leader of maximum score only improves the margins and the former
leader itself has large margin. In particular safety is preserved.

## Separation by discrete convexity

Write $L=m_1+m_2+m_3$ and, for $3\le j\le r+1$, put
```math
 F_j=L/2+\sum_{i=4}^j(x_i+x_{2r+3-i}),\qquad
 a_j=\frac{(j-3)^2}{2(r-2)^2}.
```
Along with safety and $p\ge T$, maintain $F_j\ge a_jp$ for all $j$.
After the tournament $p=T$, all other scores are nonpositive and
their sum is $-T$. In particular the second smallest margin is at
least $T/2$, so the group is safe. Every $F_j$ is at least
$F_{r+1}=2p-L/2\ge p/2$. This last inequality always holds since
the bottom three have nonpositive sum.

The invariants allow the next crossing. Indeed
```math
 5m_4/2\ge F_4\ge \frac p{2(r-2)^2},\qquad
 m_4\ge \frac p{5(r-2)^2}\ge r+2.
```
Use primes for the quantities after sorting at the end of the crossing.
We know $p'=p+\delta$ with $\delta\ge t\ge0$, and safety persists.
If the new inequalities fail, choose $j$ minimizing $`F'_j-a_jp'`$.
The endpoints are nonnegative by safety and the formula for $`F_{r+1}`$,
so $4\le j\le r$. Hence
```math
 x'_{j+1}-x'_j
 \ge F'_{j+1}-2F'_j+F'_{j-1}
 \ge \frac{p'}{(r-2)^2}>2r .
```
The first inequality holds because the other term of the second
difference is $`x'_{2r+2-j}-x'_{2r+3-j}\le0`$. Thus the lowest $j$
vertices are the same before and after the crossing.

Let $D_i$ be the new score of the vertex originally of rank $i$ and
put $u=\sum_{i=1}^3(D_i-x'_i)\ge0$. Since the retained four kept
their total,
```math
 L'=L+3\delta-t-u,\qquad
 \sum_{i=4}^j x'_i=\sum_{i=4}^j D_i+u .
```
The highest $j-3$ scores apart from the new leader have sum at least
that of the corresponding old vertices after play, less $\delta-t$.
Indeed if the new leader is among them, replace that vertex by the
original leader scoring $p+t$. Each omitted pair kept its sum, so
```math
 F'_j-F_j\ge(3\delta-t-u)/2+u-(\delta-t)
            =(\delta+t+u)/2\ge a_j\delta .
```
This contradicts failure at $j$, proving the invariants.

Write $c=1/(5(r-2)^2)$. Also maintain $L\ge cp-2r$, true after
the tournament since $L\ge2p$ then. If $L'<cp'-2r$, then
$m'_4-m'_3\ge cp'-L'>2r$. Now the bottom three have not changed as a
set, giving $L'=L+3\delta-t\ge L+2\delta$, a contradiction.

## Finishing

Revert to ordinary scores. Let $H$ be the greatest among the $h$
winning groups after the crossings. By summing the gains of their
maxima over all crossings and averaging,
```math
                 H\ge 2T+h-1.
```
In each such group the lowest two ordinary margins over $-H$ dominate
$(0,4)$ or $(2,2)$. Every other vertex has margin at least
```math
 H+2x_3=H-2p+2m_3\ge cH/3-4r/3
```
since $m_3\ge L/3$ and $H\ge2p$.

Complete every internal block of a winning group. Put its leader at
label 0, the two lowest vertices at 1 and 2, and one other at 3. On
these four ensure red degrees at least $(2,2,0,0)$ in the first
profile and $(2,1,1,0)$ in the second. Open 01 and split 02 with
03. In the first case also split 12 with 13, in the second split 12
with 23. Concede the leftover move. Indeed all edges from each of
the four to the remaining $b-4$ can be split within their rows,
and the edges among the $b-4$ can be paired too since their number is
even. After 01 Bob is next on one single and these pairs, so this
prescription works. Therefore the selected leader of a group attaining
$H$ reaches at least $H+1$, both lows in each group stay at least at
$1-H$, and all other vertices lose at most $b-1$ internally.

Write $Q$ for the other $n-bh$ vertices and $\epsilon=|Q|\bmod 2$.
Each winning group is missing exactly $bT$ complete columns from its
rectangle to $Q$, from the tournament. Every vertex of $Q$ has lost at
most $bT$ in that stage. Play the remaining rectangles. Bob must reply
in the same rectangle since these are the only edges left incident to
its group. At the selected group use [the leader play](rectangles.md#playing-the-links)
with $b/2$ vertical pairs in the reserved column if needed. The chosen
vertex reaches at least $H+1+\epsilon$ while all other rows lose at most
$\epsilon$.

In every other group use [the two marked lists](rectangles.md#playing-the-links)
on the two original lows, reserving one column in vertical pairs if
$\epsilon=1$. The marked rows lose at most $\epsilon$ each. Pair the
$b-2$ other rows in twos. For each such pair use the
[protected columns](topcolumns.md#the-groups-and-the-rectangles) with
$\ell$ the smaller of $2\lceil\sqrt n\rceil$ and the even number of
available nonreserved columns. Split vertically in the first $\ell$
heaviest available columns and horizontally by consecutive pairs
thereafter, leaving the lightest available column reserved if needed.
Each unmarked row loses at most $\ell+\epsilon$, which is absorbed by
its linear margin for sufficiently large $n$. Thus the minimum in the
winning groups is at least $1-H-\epsilon$.

If $Q$ is nonempty, use the [weighted bound](topcolumns.md#weighted-bound-in-the-columns).
For positive weights $w_i$ the contribution $z_i$ of each such
rectangle satisfies
```math
 |z_i|\le b,\qquad \sum_i w_i z_i\ge
            -\frac{b-2}{2\sqrt n}\sum_i w_i .
```
Indeed the marked lists have nonnegative weighted sum and the worst
horizontal loss per row telescopes to at most the $(\ell+1)$-st
available weight when that tail is nonempty. On a missing column the
contribution is zero. With $\lambda=\sqrt{(\log n)/n}$ use weights
starting at one and multiply by $e^{-\lambda z_i}$ after each ordinary
rectangle. Convexity on $[-b,b]$ gives a total weight factor at most
$\exp(b^2\lambda^2/2+(b-2)\lambda/(2\sqrt n))$ per rectangle. Over
at most $n$ rectangles each vertex loses at most
$O_b(\sqrt{n\log n})$. The residual play within $Q$ costs at most
another $O(\sqrt{n\log n})$ by the same cited proof.
Including original deficits, the tournament and the selected rectangle,
all scores on $Q$ finish at least at
```math
       -B-bT-b-O_b(\sqrt{n\log n})\ge1-H
```
for sufficiently large $n$. This proves the theorem.
