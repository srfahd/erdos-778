# Raising both maximum degrees on a larger clique

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the moves of [Erdős 778(iii)](https://www.erdosproblems.com/778).
For either player let $M$ be their own final maximum degree and $L$
their opponent's. Consider a different objective from
[limiting the loss](marginpeak.md). Now a player seeks to force
*both* maxima to be large. For an integer $t$, write $v_n(t)$ and
$w_n(t)$ for the greatest integer $s$ for which they can force
```math
                      M\ge s,\qquad L\ge s-t
```
as first and second player respectively, against unrestricted play.
Thus $t=0$ tests simultaneous equal lower bounds.

**Theorem.** For any integer function $k(n)\ge0$ with
$k(n)=o(\sqrt{n/\log n})$, on a set of orders of natural density one
all integer $t$ with $|t|\le k(n)$ satisfy
```math
       v_{n+2}(t)=w_n(t)+1,\qquad
       w_{n+2}(t)=v_n(t)+1.
```
The difference between the two values thus changes sign in this
step. The identities leave open whether the two roles have equal value.
In particular at almost every order having an odd number of edges
the first player has **no advantage** for achieving the two lower
bounds. At every order having an even number of edges the first
player is at least as well placed as the second.

## Exact transfer

More generally, let $U(M,L)$ be a nondecreasing function of both
variables with
```math
 U(M+1,L+1)=U(M,L)+1,\qquad U(0,0)=0.
```
Suppose its values on nonnegative integers lie in the multiples
of $1/h$ for some positive integer $h$. Write $v_n,w_n$ for
its guaranteed values in the two roles. The objective above uses
$U(M,L)=\min(M,L+t)-\min(0,t)$, so normalization only subtracts
a constant. Other examples include every fixed rational convex
combination of $M$ and $L$.

In the game on $n+2$ vertices, remove the endpoints of the opening
edge. Split their two edges to each survivor by replying on the mate,
and play optimally on the surviving clique on $n$ vertices in the
**opposite** role. If following a first-player strategy there, start
there immediately after the opening. The clique and the paired
crossings can be played out exactly. In particular if the clique
fills on an opponent move, open a fresh pair. Answer moves in all
other pairs by the mate, opening a new pair each time the opponent
completes the currently pending one.

At every survivor both degrees increase by precisely one. Taking
the maxima over all vertices only increases them. Hence
```math
              v_{n+2}\ge w_n+1,\qquad w_{n+2}\ge v_n+1.
```
This argument uses no passes, since a spare acquired at the expense
of the opponent could lower the utility.

## Bounding both maxima

We use a two-sided variant of the [potential bound](fraction.md#improvement-for-large-orders).
Against either role the adversary can ensure both maxima at most
```math
 \frac{n-1+H_n}{2},\qquad H_n=\sqrt{2(n-1)\log(4n+8)}.
```
Write $d$ for the current number of incidences of the adversary
minus that of the other player at a vertex and $j$ for their sum.
Use the weights
```math
 w_+=\frac{e^{\lambda d}}{(\cosh\lambda)^j},\qquad
 w_-=\frac{e^{-\lambda d}}{(\cosh\lambda)^j},\qquad
 \lambda=\sqrt{\frac{2\log(4n+8)}{n-1}} .
```
At each turn the adversary minimizes the sum of $w_+-w_-$ at the
two endpoints of the chosen edge. The change in the total weight
is this sum times $\tanh\lambda$. At the next turn the sign of
the multiplier is reversed. Since no difference $w_+-w_-$ decreased
on the adversary's move, the two changes sum to at most zero.

The initial total is $2n$. If the other player opens, the initial
differences are all zero, so that first change vanishes. A final
unanswered adversary move can at most double the total. Thus each
weight at the end is at most $4n$. Substituting $j=n-1$ and using
$\log\cosh\lambda\le\lambda^2/2$ gives $|d|\le H_n$ as claimed.

## Counting the exceptions

Set $D_n=v_n+w_n-(n-1)$. The transfer shows $D_{n+2}\ge D_n$.
If either transfer inequality is strict the increase is at least
$1/h$. On the other hand $U(M,L)\le\max(M,L)$ by monotonicity and
normalization. Thus $D_n\le H_n$. Also $D_2\ge-1$ and $D_3\ge0$
since both maxima on three vertices are at least one.
Summing separately for each parity gives at most
```math
             h(H_{N+1}+H_{N+2}+1)
```
exceptions among $2\le n\le N$. For the simultaneous thresholds take
$h=1$ and sum this estimate over $|t|\le\max_{2\le n\le N} k(n)$.
That maximum is $o(\sqrt{N/\log N})$, as needed.

Finally with an even number of moves there is an
[exact spare move strategy](criticaltime.md#a-prescribed-red-edge).
To play first with a second-player strategy, take an extra edge
and keep it free in the simulation. Renew it when requested. After
the final real move the simulated player must take that spare,
so the final colors coincide exactly. This gives $v_n\ge w_n$
on every such board. Adding two vertices reverses the parity of
the number of edges. For the odd case apply the identities from
$n-2$ to $n$ using the shifted bound $k((n-2)+2)$.
