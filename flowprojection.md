# A smaller error for the projected comparison

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [projection](peakprojection.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778).
The position has $t$ claimed edges and either color next. Write
$d_i$ for red minus blue degree so far, $M=\max_i|d_i|$ and
$D_n=2a_n-(n-1)$ for the [single maximum value](singlepeak.md).
Put $A=\sqrt{t+1}$. Each color has at most $A^2/2$ claimed edges.

**Theorem.** Take any nonempty set $P$ of $p$ vertices containing
all vertices of absolute score at least $M-3A-2p-1$. Assume
$n\ge p+A+2$. If
```math
                     M>D_n+A+2p+3,
```
the original position and the game projected onto $P$ have the
same winner. The winner can guarantee a witness in $P$.

The projected game keeps the current scores in $P$, the turn,
the free edges in $P$ and one additional move at each retained
vertex with an odd number of free edges to the complement. That
move affects its single vertex. At the end compare the extreme
scores only in $P$, giving ties to Bob.

In particular, for every fixed $\varepsilon>0$, if $t\to\infty$
with $t=o(n)$, the theorem applies for all sufficiently large $n$
whenever
```math
                  M>D_n+(1+\varepsilon)\sqrt t.
```
Indeed choose all vertices with absolute score at least $M-4A-2$.
There are at most $2t/(M-4A-2)=O(t/D_n)=o(A)$ of them by the
[lower bound](walkpeaks.md) on $D_n$. Thus $2p\le A$ eventually
and all the hypotheses hold.

## Controlling the crossings

Determine the winner on $P$ before making any other choices.
Use the orientation of scores in which that winner is positive.
Realize the extra moves by free edges, and split all remaining free
crossings from $P$ at their ends in $P$. The simulated winner
obtains a score of at least $M-p$ in $P$ since each score there
changes by at most $p$ and some absolute score starts at $M$.

On the complement let $G$ be the graph of the opponent's previously
claimed edges. Write $K$ for their number. As in the
[star refinement](sharpenstar.md), choose $S$ minimizing
```math
         A|S|-2\sum_{j\in S}\deg_G(j)+e_G(S).
```
Call the $h$ vertices of $S$ exceptional and the other $m=n-p-h$
vertices ordinary. Let $R$ count edges of $G$ touching $S$.
At an ordinary vertex $i$ let $q_i,\beta_i$ be the numbers of
its edges of $G$ to the ordinary and exceptional sets respectively.
Deleting and adding a vertex in the minimization give
```math
     hA\le 2R\le 2K\le A^2,\qquad 2q_i+\beta_i\le A.
```
In particular $h\le A$ and $m\ge2$.

At each ordinary vertex reserve
```math
             r_i=\max(0,2q_i-2\lceil(A-h)/2\rceil)
```
edges to exceptional vertices outside $G$, so $h+2q_i-r_i\le A+2$.
We claim that no exceptional vertex need receive more than
$\lceil2A\rceil$ reservations.

If $h=A$ then $K=R$ and all $q_i$ vanish. Otherwise for $r_i>0$,
```math
   r_i\le 2q_i-(A-h)\le h-\beta_i,\qquad
   \frac{r_i}{h-\beta_i}\le\frac{2q_i}{A-h}.
```
For the ratio, use $2q_i\le A-\beta_i$ to get
$r_i/(h-\beta_i)\le 2q_i/(A-\beta_i)$ and use $\beta_i\le h$.
Distribute each positive request equally over the $h-\beta_i$
available edges. Each exceptional vertex receives at most
```math
        \frac{4(K-R)}{A-h}\le 2A.
```
By integrality of maximum flow this suffices. Use arcs of
capacity $r_i$ from a source to the ordinary vertices, unit
arcs along the available edges, and arcs of capacity $\lceil2A\rceil$
from the exceptional vertices to a sink.

## Finishing all three parts

At each ordinary vertex pair its reservations. A previously
acquired edge of the winner already secures its pair. At each
exceptional vertex pair its still free unreserved edges to ordinary
vertices with a possible leftover. The free edges inside $S$ are
unrestricted. In the ordinary clique use the
[cap with previous moves](starrace.md). These tasks use disjoint
edges, so the [same interleaving](peakprojection.md) applies.
The estimates are on the simulated completion and can only improve
in favor of the winner on the real board.

Each exceptional vertex changes in either direction by at most
$p+(h-1)+1+\lceil2A\rceil\le p+3A+1$ from the edges to $P$, its
exceptional neighbors, a leftover and the reservations. Its absolute
score started below $M-3A-2p-1$, so finishes below $M-p$.
At each ordinary vertex the opposing excess is at most
```math
       D_m+2q_i+h-r_i+p\le D_n+A+p+3<M-p,
```
using $D_m\le D_n+1$. Thus the projected winner also wins the
full comparison.
