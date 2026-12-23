# Reducing the error in the comparison at one vertex

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [star opening](starrace.md) in [Erdős 778(iii)](https://www.erdosproblems.com/778).
Alice has played only at $x$, Bob has made as many moves as Alice
and $k$ of his moves miss $x$. Alice moves next. Write $d_i$ for red
degree minus blue degree. Thus $d_x=k$. As before $D_n=2a_n-(n-1)$
uses the [first-player single maximum](singlepeak.md).

**Theorem.** Suppose no claimed $xi$ has $d_x+d_i\le0$. If
```math
                  k>D_n+\sqrt{2k}+7,
```
Alice can make the red degree at $x$ beat every blue degree.

For the proof, select a leaf $y$ with largest number $l_y$ of
incident blue edges missing $x$. The sharper sufficient condition
is $k\ge14$ and $k>D_n+\sqrt{2(k-l_y)}+7$. The displayed condition
implies $k\ge14$ since $D_n\ge1$ by the single maximum transfers.

## A test allowing previous moves of both colors

First drop the star hypothesis. Assume only that Alice moves next,
write $p=d_x\ge2$ and choose $y\ne x$ with $d_x+d_y\ge0$, requiring
strict inequality if $xy$ is claimed. Partition the other vertices
into $h$ exceptional vertices $S$ and $m=n-h-2\ge2$ ordinary vertices.
Let $q_i$ be the old blue degree within the ordinary clique at $i$.
For each exceptional vertex $j$ let $w_j$ be the number of old blue
edges from $j$ to ordinary vertices.

Reserve some **nonblue** edges between the two sets, with an even
number $r_i$ at each ordinary vertex and at most
```math
                        c_j=p-w_j-h-4
```
at each exceptional vertex. Require $c_j\ge0$ throughout. A sufficient
condition for a strict red victory at $x$ is
```math
                   p>D_m+3+h+\max_i(2q_i-r_i).
```
This only involves residual degrees, the partition and the reservations.

Indeed protect $x,y$ as in [the star comparison](starrace.md).
Take $xy$ first if free, splitting the remaining edges at each vertex
in pairs. Pair the leftovers if both vertices have one. A sole leftover
can be conceded after taking $xy$, or taken first if $xy$ was claimed.
The final sum at $x,y$ is positive and $x$ finishes at least at $p-1$.

Pair the reservations at each ordinary vertex, counting an old red
as already securing its pair. The cost of the $h$ crossings there is
at most $h-r_i$. Use the [cap with previous moves](starrace.md) on the
ordinary clique. Including the two edges to $x,y$ the final score at $i$
is at least $-D_m-2q_i-h+r_i-2$.

At exceptional vertex $j$, let $b_j$ be its number of reservations.
Pair its still free unreserved edges to ordinary vertices, conceding
one if necessary. Charge every reservation against Alice at this end.
The final score at $j$ is at least
```math
                -w_j-b_j-1-2-(h-1)\ \ge\ 2-p.
```
The terms after the first two pay for a leftover, the edges to $x,y$
and the other exceptional vertices. All these tasks can be interleaved
by the [spare move rule](adaptive.md#1-a-stronger-game), proving the test.


## Selecting the exceptional set

Return to the star opening and the choice of $y$ above. We have
$d_x+d_y\ge0$ if $xy$ is free and the required strict inequality
otherwise. The graph $G$ of blue edges avoiding $x,y$ has
$K=k-l_y$ edges. Put $A=\sqrt{2K}$ and $H=\lfloor A\rfloor$.
Choose $S$ minimizing
```math
        A|S|-2\sum_{j\in S}\deg_G(j)+e_G(S),
```
where the last term counts edges inside $S$. Writing $d_S(i)$ for
the number of neighbors in $S$ in this graph, a deletion or addition
gives
```math
 2\deg_G(i)-d_S(i)\begin{cases}
           \ge A & i\in S,\\            \le A & i\notin S.
        \end{cases}
```
If $K=0$, choose $S$ empty. Otherwise summing over $S$ gives
$hA\le 2R$, where $R$ counts edges of $G$ touching $S$.
In particular $h\le A$. There are at least two ordinary vertices
since $n\ge k+1$ and $k\ge14$.
For each ordinary $i$, putting $\beta_i=d_S(i)$ gives
```math
                   2q_i+\beta_i\le H .
```

At any exceptional $j$ we have $w_j\le l_j\le l_y$ and
$l_j+l_y\le k+1$, since two stars share at most one edge. Thus
$z=k-w_j\ge\lceil(k-1)/2\rceil\ge7$, and $h\le\sqrt{2K}\le\sqrt{2z}$.
Consequently $c_j=z-h-4\ge0$ by integrality. Also $c_j\ge K-h-4$.

## Making the reservations

Set
```math
      L=2\left\lfloor\frac{H+3-h}{2}\right\rfloor,\qquad
      r_i=\max(0,2q_i-L).
```
Then $h+2q_i-r_i\le H+3$, sufficient for the test since
$D_m\le D_n+1$. If $h\le3$ there is nothing to reserve.
Otherwise a positive request $r_i$ is at most $h-\beta_i-2$,
since $L\ge H+2-h$. The number of available nonblue crossings
is $h-\beta_i$.

Process the ordinary vertices in any order, avoiding exceptional
vertices whose capacities have already been filled. At most one
such vertex needs to be avoided while requests remain. Indeed
$2q_i\le A$ and $L\ge A-h$ give $r_i\le 2q_i h/A$. Hence the
total number of reservations satisfies
```math
  \sum_i r_i\le\frac{4h}{A}(K-R)\le2h(A-h)\le2(K-h-4).
```
For the last inequality the difference is
$(A-h)^2+h^2-2h-8\ge0$ for $h\ge4$. Each capacity is at least
$K-h-4$, proving the claim. This supplies all the reservations
and completes the proof.
