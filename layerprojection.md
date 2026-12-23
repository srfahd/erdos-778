# Cube-root errors at every order

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [projection](peakprojection.md) for [Erdős 778(iii)](https://www.erdosproblems.com/778)
on $K_n$, $n\ge4$. In any position with $t$ claimed edges and either
color next put
```math
  M=\max_i |d_i|,\quad E=(t+1)^{1/3}\log(n+1),\quad
  P=\{i: |d_i|\ge D_n\},\quad p=|P|.
```
Here $d_i$ is current red degree minus blue degree and $D_n=2a_n-(n-1)$
uses the [first-player single maximum value](singlepeak.md).

**Theorem.** There is an absolute constant $C$ such that both
assertions hold at every order.

* If $M>D_n+2p+CE$, the full game has the same winner as the game
  projected onto $P$. The winner can force a witness in $P$.
* If $M<D_n-3s-CE$, neither player can name $s$ vertices or fewer
  and guarantee a witness on that list.

The projection retains the scores in $P$, all free edges there,
one extra single move at each retained vertex with an odd number
of free crossings, and the current player to move. The test on the
projected final scores is the usual comparison with ties going to Bob.
A witness has degree in the winner's color beating every opposing
degree, with equality allowed for Bob.

Since $p\le 2t/D_n$, the upper error is $O(E+t/D_n)$. For instance,
when $t=O(\sqrt n)$ this is $O(n^{1/6}\log n)$, since $D_n$ is
at least of order $\sqrt n$ by the [degree guarantee](walkpeaks.md). For
$(\log n)^6=o(t)$ and $t=o(n)$ the upper error is $o(\sqrt t)$.
The lower error is also $o(\sqrt t)$ in this range if $s=o(\sqrt t)$.

## Changing the graph

For a simple graph $G$, let $L(G)$ be the largest final maximum
of own degree minus opposing degree a player can guarantee by
moving first. Isolated vertices can always be included, since a
first player has nonnegative maximum by the degree sum. A graph
with no edges has value zero.

For two edge-disjoint graphs on the same vertices,
```math
                     |L(G\cup F)-L(G)|\le L(F).
```
Indeed in the union either player can play optimally in that
player's role in $G$ and ensure that the opponent's excess in $F$
is at most $L(F)$ everywhere, by playing second there. The first
player uses this with the strategy guaranteeing $L(G)$, and the
second with the strategy capping the opponent at $L(G)$. These
give the two inequalities. The ordinary
[interleaving rule](adaptive.md#1-a-stronger-game) suffices for
these one-sided objectives, including when $G$ is empty.

In particular, writing $D_1=0$,
```math
       |D_n-D_{n-h}|
            = O(\sqrt h\,\log^{3/2}(n+1)) \qquad(0\le h<n).
```
Indeed $L(K_n)=D_n$ and the remaining edges after removing a
clique of order $n-h$ have a [vertex cover](layerpeaks.md) of
size $h$.

Two useful consequences are as follows.

* On a graph with a vertex cover of size at most $2t/E$, the
  second player can cap the first player's excess everywhere by
  $O(E)$, since $\sqrt{2t/E}\log^{3/2}(n+1)=O(E)$.
* If a graph on $m\le n$ vertices is missing at most $t$ edges
  from its clique, the second player can cap the first player's
  excess everywhere by $D_m+O(E)$. Indeed apply the union inequality
  to the missing edges, with the
  [time bound](movingpeaks.md#either-player-can-delay-a-declaration)
  $O(1+t^{1/4}\sqrt{\log(n+1)})$ on their single maximum. This
  instance measures only future play, starting at zero.


## Protecting the projection

Suppose $M>D_n+2p+CE$ for a sufficiently large absolute $C$.
The set $P$ contains a vertex of absolute score $M$. As in
[the original projection](peakprojection.md), implement each
extra move by one free crossing and split the remaining free
crossings in pairs at their ends in $P$. The projected winner
secures an excess of at least $M-p$ in $P$ since each score there
changes by at most $p$ in the simulation.

Outside $P$ set aside the vertices whose current absolute score
exceeds $E$. There are at most $2t/E$ of them. On the board of
free edges outside $P$ touching this set, the projected winner
caps the opposing increase by $O(E)$ by the first consequence.
At each vertex set aside, the final opposing excess is thus at
most $D_n+p+O(E)$, including all links to $P$.

On the free graph on the $m$ other vertices outside $P$ use the
second consequence, omitting this step if there are none. Each
of these vertices starts at absolute score at most $E$. Including
all links to $P$ and the contribution of the preceding board,
the opposing excess is at most
$D_m+p+O(E)\le D_n+p+O(E)$ by the
[one- and two-vertex inequalities](singlepeak.md).
All three strategies are compatible by interleaving. The two
outside bounds are strictly smaller than $M-p$ for large enough
$C$. This proves the first assertion.

## Excluding a proposed list

Take a proposed list of size $l\le s$. Let $u=\lfloor E\rfloor$.
Remove the list and also all vertices outside the list whose old
degree in the proposing player's color exceeds $u$. This removes
$h\le 2t/E$ additional vertices. Write $m=n-l-h$.

Suppose first $m\ge2$. The highest possible list excess can be
capped at $M+l$ by splitting all free crossings at their listed
endpoint. In the remaining clique the opponent plays for $b_m$,
splitting the free crossings to the $h$ additional removed vertices
at their remaining endpoints. All links to the list are charged
against the opponent there. This is the
[all-orders transfer](lowprojection.md#transfer-at-every-order).
It gives an opposing excess at least $D_m-2u-l-3$ somewhere.

By the change-of-graph bound, $D_m\ge D_{n-l}-O(E)$ and
$D_{n-l}\ge D_n-l$ by successive one-vertex transfers. Therefore
the proposed list fails whenever $M<D_n-3s-CE$ for sufficiently
large $C$.

If $m\le1$ and $l<n$, the whole clique of order $n-l$ has a
vertex cover of size $h$. Then $D_n\le D_{n-l}+l\le l+O(E)$,
inconsistent with the hypothesis. If $l=n$ use $D_n\le n-1$.
This completes the proof.
