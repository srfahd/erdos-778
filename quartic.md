# Large scores of both signs in the same play

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [degree game](walkpeaks.md) on any simple graph with $N$
vertices, $m$ edges and maximum degree at most $D$, with $D\ge1$.
At each vertex write $d$ for the degree in the specified player's
color minus the degree in the other color. Fix either player.

**Theorem.** On a $D$-regular graph with $N\ge2048$, this player
has a single strategy, going first or second, that simultaneously
forces all four counts below.

| Bound on final $d$ | Number of vertices satisfying it |
| --- | --- |
| $d\ge\sqrt D/10$ | at least $N/64$ |
| $d\le-\sqrt D/10$ | at least $N/64$ |
| $d\ge\sqrt D/20$ | at least $N/40$ |
| $d\le-\sqrt D/20$ | at least $N/40$ |

For example, in [Erdős 778(iii)](https://www.erdosproblems.com/778)
on a sufficiently large clique, Alice can require at least $N/40$
pairs if Bob is to cover all scores above three with disjoint pairs
of nonpositive sum, even if he may choose the pairs at the very
end. A pair cannot contain two such vertices. The same conclusion
holds for any ceiling $o(\sqrt N)$ and even with individual upper
bounds on the pair sums uniformly $o(\sqrt N)$. It gives a
restriction on the number of pairs, leaving the comparison between
the most extreme scores open.

## A finite bound

As in the [variance argument](walkpeaks.md#a-potential-for-any-convex-terminal-penalty),
ignore any initial move by the opponent and any final unanswered
move of the specified player. Score the complete rounds alone.
For either sign at most two vertices can be worse in the real
game for the desired inequality. At each vertex count $j$ played
incidences in these rounds and use
```math
       V(d,j)=(1+j/D)d^2-d^4/(6D).
```

At each turn choose the edge maximizing the total increase in
$V$. Equivalently compare integers after multiplying by $6D$.
As before, compare this first increase with that of taking
the opponent's reply edge instead. For each endpoint of that
reply the corresponding net contribution to the lower bound is
```math
 \begin{aligned}
 V(d+1,j+1)+V(d-1,j+1)-2V(d,j)
   &= 2+(2j+5/3)/D &&\text{if unshared},\\  V(d,j+2)-V(d,j)&=2d^2/D &&\text{if shared}.
 \end{aligned}
```
There is at least one unshared endpoint, so the final sum is
at least $m-2$. In the counted rounds the signed scores sum
to zero. Hence for $x_i=d_i/\sqrt D$ or for $x_i=-d_i/\sqrt D$,
```math
 \frac1N\sum_i F(x_i)\ge\frac{m-2}{ND},\qquad
 F(x)=2x^2-x^4/6+8x/3.
```
Indeed $j\le D$ and the added linear term sums to zero.
For $y\ge0$,
```math
              F(-y)=-y(y-2)^2(y+4)/6\le0 .
```
On the positive axis $F$ increases to its maximum
$6+4\sqrt3<13$ at $1+\sqrt3$, then decreases, by differentiation.

For $0<t<1$ the fraction of vertices of **either** sign reaching
$t\sqrt D$ in absolute value with that sign is therefore at least
```math
       \frac{(m-2)/(ND)-F(t)}{13-F(t)}-\frac2N .
```
For $m=ND/2$ use $F(1/10)<0.287$ and $F(1/20)<0.139$.
Substitution of $N\ge2048,\ D\ge1$ gives the four stated counts.
The bounds also hold asymptotically on cliques with $o(N^2)$
edges deleted by taking $D=N-1$, since both limiting inequalities
have strict slack.
