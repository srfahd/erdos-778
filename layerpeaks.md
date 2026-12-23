# Controlling every score on a graph with a small vertex cover

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider the single maximum game of [Erdős 778(iii)](https://www.erdosproblems.com/778)
on a simple graph. Players claim one free edge at a time in either
starting order. We bound blue degree minus red degree, starting
at zero, by a strategy for Red.

**Theorem.** On a bipartite graph with $h\ge1$ rows and $q\ge1$
columns, Red can keep every score at every time at most
```math
       (2+8\sqrt{hH_h})(1+\lfloor\log_2 q\rfloor),
       \qquad H_h=\sum_{i=1}^h\frac1i .
```
In particular on any $n$-vertex graph with a vertex cover of size
$h\ge1$ the final bound is $O(\sqrt h\,\log^{3/2}(n+1))$.

We use the [bipartite potential](crosspeaks.md) in several layers.
A column can change layer during play. The key is allowing a move
at an earlier layer to pay a row in a later one, so that availability
in the latter only decreases.

## Accounting and moves

Put $L=\sqrt{h/H_h}$ and $R=8\sqrt{hH_h}$, so $1\le L\le R$ and
$LR=8h$. Each column starts at layer zero. At each layer $j\ge0$
keep a balance $x_i$ on each row and $y_v$ on each column, initially
zero, separate from all other layers. Use
```math
 g(y)=\begin{cases}
 0&y\le0,\\  y^2/(2R)&0\le y\le R,\\  y-R/2&y\ge R .
 \end{cases}
```

If Red starts, play an arbitrary edge without recording it.
Each blue move belongs to the **current** layer $j$ of its column.
Ignore the first blue move of each layer in the balances, but
answer it by the same rule as any other. Record each later blue
move by adding one to both endpoint balances in that layer.
If the column balance now reaches or exceeds $R$, freeze it there
and promote the column to layer $j+1$, starting there at zero.

Red answers in the layer $j$ of that blue move, even after a
promotion. Every free edge $iv$ to a column currently in layer
**at most** $j$ is eligible. Among them maximize
```math
                         x_i/L+g'(y_v)
```
using balances in layer $j$. For an earlier column $y_v=0$ here.
Subtract one from the row balance in layer $j$. Subtract one
from the column balance there only if its current layer is $j$.
Thus a move at an earlier column helps its row only, and changes
no balance in the earlier layer. If no eligible edge exists, play
any free edge without recording it if the board is still live.
There can be no further blue move in this layer, since eligibility
only shrinks.

## How many layers are reached

In each layer match every recorded blue move with the previous
red response in that layer. These are disjoint red-blue rounds.
Look at the potential in this layer only,
```math
                 \sum_i x_i^2/(2L)+\sum_v g(y_v).
```
Between the two moves no other layer changes these balances.
The edge about to be played in blue was an eligible red choice.
Even for a newly promoted column its earlier price was zero and
its balance on entering is zero. Thus the linear part of the
potential change is nonpositive by the maximization rule. This
also holds if the red move used an earlier column, since the
omitted column change had zero price.

The derivatives are $1/L$-Lipschitz. After canceling any common
changes, at most four unit changes remain, so the potential
increases by at most $2/L$ per round.

Let $N_j$ be the number of columns ever reaching this layer.
There are at most $hN_j$ blue moves here, since each column has
at most $h$ edges. Each promotion costs at least $R/2$ in a
frozen term. Evaluate just after the last recorded blue move of
the layer, before any unmatched final red move. Thus
```math
               N_{j+1}\le\frac{4hN_j}{LR}=\frac{N_j}{2}.
```
The same inequality holds trivially if there is no recorded blue.
Since $N_0=q$, at most $1+\lfloor\log_2 q\rfloor$ layers are used.

## Individual bounds

The column balance in any one layer never exceeds $R+1$. The row
chosen by Red is within $L$ of the largest balance of any row
with an eligible edge because $0\le g'\le1$. The
[backward averaging argument](crosspeaks.md) gives
$x_i\le(1+L)H_h$ after every recorded blue move in this layer.

For completeness trace backwards from the last increase of the
row in question with a set initially consisting just of that row.
Every member has an eligible edge at the start of each earlier
round since eligibility only shrinks. For a set of size $a$, if
the red row is in the set the mean cannot increase in that round.
Otherwise the mean increases by at most $1/a$, and adding the red
row for the earlier rounds decreases the starting mean by at most
$L/(a+1)$. Each size is charged at most once and the initial
balances are zero. This proves the claimed bound.

Unmatched red moves cannot increase a balance. Each ignored blue
move costs at most one at each vertex. The ignored red incidences
can only help. Summing over the layers gives the theorem on a
bipartite graph.

For a vertex cover apply the bipartite result to the crossings
and the [ordinary potential bound](singlepeak.md) to the graph
inside the cover, answering within each board. A spare move or
an unmatched last turn causes no problem by the
[interleaving rule](adaptive.md#1-a-stronger-game) for the final
one-sided bound.
