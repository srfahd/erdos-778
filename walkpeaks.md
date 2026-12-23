# Forcing a linear number of large degrees

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In the degree game each player claims one unused edge at a time,
until all edges are taken. At a vertex let $d$ be a specified
player's degree minus the opponent's. We study what that player
can force, moving first or second. This concerns individual degrees
in [Erdős 778(iii)](https://www.erdosproblems.com/778). The order
of the two largest degrees is a separate question.

**Theorem.** On every finite simple $D$-regular graph with $N$
vertices, for all sufficiently large $D$, the specified player
can force at least $N/1000$ vertices with degree at least
```math
                       D/2+3\sqrt D/20 .
```
More generally, for each fixed $0<t<t_\star$ this player can force a
positive fraction of the vertices to have $d\ge t\sqrt D$.
Here $t_\star$ is about $0.31591$, specified exactly below. The
fraction depends only on $t$.

The proof develops the variance argument of
[József Beck, *Combinatorial Games*, Section 16](https://doi.org/10.1017/CBO9780511735202.008).
Theorems 16.2 and 16.3 there give one vertex of degree at least
$D/2+\sqrt D/15$ for Maker. The first proof adds an exponential
penalty to the variance to select a sign. We use a convex function
of the final score averaged over a random walk on the unplayed
incidences. A chord and a cutoff in that function allow us to
count vertices. No independence of the actual moves is assumed.

## A potential for any convex terminal penalty

Take any convex function $H$ on the real line with at most
quadratic growth. Let $S_k$ be the sum of $k$ independent fair
signs, including $S_0=0$. At each vertex with $j$ played incidences
use the potential
```math
    V(d,j)=d^2-D\,\mathbb E H\left((d+S_{D-j})/\sqrt D\right).
```

Ignore a possible initial move of the opponent and a possible
unanswered final move of the specified player. Keep both $d$ and
$j$ initially zero for this calculation. Count only the intervening
complete rounds, in which the specified player moves first.
At most two vertices can have a smaller final score than the one
computed in this way.

In each round choose a free edge maximizing the increase of the
sum of $V$ over all vertices. At an endpoint this increase is
$G(d,j)=V(d+1,j+1)-V(d,j)$. Two facts are useful.
```math
 \begin{aligned}
 V(d+1,j+1)+V(d-1,j+1)-2V(d,j)&=2,\\  V(d,j+2)-V(d,j)&\ge0.
 \end{aligned}
```
The first follows by conditioning on the next sign. The second
follows by averaging two additional mean-zero signs inside $H$
and using convexity. Use the formulas only where the indices exist.

Compare the chosen edge with the edge used for the reply, which
was also available at the start of the round. The sum of $G$ on
the chosen edge is at least the sum on the reply edge. To estimate
the full round from below add the actual changes on the reply to
this latter sum. An unshared endpoint then contributes exactly two
by the first identity. A shared endpoint contributes at least zero
by the second, since the actual reply there starts from $(d+1,j+1)$.
There is at least one unshared endpoint by simplicity. Hence the
increase is at least two in each complete round.

At the end put $x_i=d_i/\sqrt D$. Jensen's inequality gives
$V(d_i,j_i)\le D(x_i^2-H(x_i))$ even where $j_i<D$. Since there
are $ND/2$ moves in all,
```math
 \frac1N\sum_i(x_i^2-H(x_i))
 \ \ge\ \frac12-\frac{2}{ND}-\mathbb E H(S_D/\sqrt D).
```
If $Z$ is standard normal, the last expectation tends to
$\mathbb E H(Z)$ by the central limit theorem. The fourth moments
of $S_D/\sqrt D$ are $3-2/D$, giving uniform integrability for
quadratic growth. The estimate is uniform over the graphs.

In particular it suffices to find a convex $H$ such that
```math
 \mathbb E H(Z)<1/2,\qquad
 x^2-H(x)\le 0\quad(x\le t),\qquad x^2-H(x)\le K\quad(x\in\mathbb R)
```
for some fixed $K>0$. The fraction exceeding $t$ in normalized
score is then at least $(1/2-\mathbb E H(Z))/K-o(1)$, even after
the possible loss of two vertices since $N>D$.

## The chord and the cutoff

For $q,t>0$ join the points of the parabola at $-q,t$ by the
line $L(x)=(t-q)x+qt$. Let $H$ equal the parabola to the left
of $-q$, the line from there to $b>t$, and $x^2-K$ beyond $b$,
where $K=b^2-L(b)=(b+q)(b-t)$. This continuous function is convex
by the one-sided slopes. Its difference from the parabola has the
two required bounds, since $x^2-L(x)=(x+q)(x-t)$.

Write $\phi,\Phi$ for the standard normal density and distribution
function and $Q=1-\Phi$. Integrating the three pieces gives
```math
 \mathbb E H(Z)=qt+Q(q)+t(\phi(q)-qQ(q))
            +Q(b)+(b+q-t)(\phi(b)-bQ(b)).
```
Indeed the correction to the line on the left has mean
$\mathbb E[(Z-q)(Z+t)\mathbf1_{Z>q}]$ by symmetry. On the right
the correction factors as $(Z-b)(Z+b+q-t)$.

Take $t=3/10,\ q=1,\ b=3$, giving $K=10.8$. Use
$Q(1)<0.16,\ \phi(1)<0.243,\ \phi(3)<0.0045$.
For example $0.398<1/\sqrt{2\pi}<0.4$ and integrating
$1-x^2/2+x^4/8-x^6/48$ on $[0,1]$ gives the tail bound at one.
The exponential bounds follow by summing the positive series for
$e^{1/2}$ and $e^{9/2}$ through powers four and ten respectively.
Integration by parts gives
```math
 \frac{b}{b^2+1}\phi(b)\le Q(b)\le\frac{\phi(b)}b
```
by writing $Q(b)=\phi(b)/b-\int_b^\infty \phi(x)/x^2 dx$.
Consequently
```math
 \mathbb E H(Z)
 <0.3+0.7(0.16)+0.3(0.243)+0.0045(1/3+3.7/10)
 <0.489.
```
Since $0.011/10.8>1/1000$, this proves the explicit claim.

## Nearly regular graphs

It suffices for the maximum degree to be at most $D$ and the
average degree to be $D-o(D)$ as $D$ tends to infinity. In the
bound on the sum, replace $1/2$ by the number of edges divided
by $ND$. All remaining estimates hold, since the finite-round
argument only needs $j_i\le D$. In particular this covers $K_N$
with any $o(N^2)$ edges missing. With initial scores bounded below
by $-o(\sqrt D)$, choose an intermediate threshold strictly between
$t$ and $t_\star$ to retain the positive-fraction conclusion for $t$.

## Threshold for this method

When $b$ tends to infinity the expectation tends to
```math
      E(q,t)=Q(q)+t\big(\phi(q)+q\Phi(q)\big).
```
Define $q_\star>0$ by
```math
 Q(q_\star)+\phi(q_\star)\left(q_\star+\frac{\phi(q_\star)}{\Phi(q_\star)}\right)=1/2,
 \qquad t_\star=\frac{\phi(q_\star)}{\Phi(q_\star)}.
```
For $t(q)=\phi(q)/\Phi(q)$, the left side is $E(q,t(q))$.
It decreases strictly from $1/2+1/\pi$ to zero because
$\partial_q E(q,t(q))=0$ (partial derivative with $t$ held
fixed), $\partial_t E>0$ and $t'(q)<0$. Thus the definitions
are unambiguous. For any $0<t<t_\star$ we have $E(q_\star,t)<1/2$.
A sufficiently large fixed cutoff $b$ proves the general claim.

In fact no convex terminal penalty satisfying the displayed
sufficient conditions can handle $t\ge t_\star$. On $Z\le-q_\star$
the expectation of $H$ restricted to this event is at least the
corresponding second moment. On the other event the conditional
mean of $Z$ is exactly $t_\star$. Thus by Jensen's inequality
```math
  \mathbb E H(Z)\ge Q(q_\star)+q_\star\phi(q_\star)+\Phi(q_\star)t_\star^2=1/2 .
```
This only limits the specified potential argument. It gives no
upper bound on the actual maximum degree that can be forced.

## Checks

The calculation is analytic. See `python3 -B walkpeaks.py`
for an independent numerical check of the normal integral,
the threshold and the two finite-difference identities in small
degrees. The displayed decimal for $t_\star$ is illustrative.
