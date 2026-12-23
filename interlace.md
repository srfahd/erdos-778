# The exact eventual value with interleaved rows

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Let $k$ be positive and even. There are $t$ identical rows,
each with one free link to each of $k$ labels. Alice chooses
a free link in any row, adding one to its label's score. Bob
must choose another free link in that same row and subtract
one from its label's score. Alice need not finish a row before
starting another. At completion she wants to maximize
$F=\max d+\min d$ and Bob wants to minimize it.

Allow arbitrary real initial scores $d_i$ with no condition on
their sum or parity. This extends the [zero-sum pairing question](latepairs.md)
to the comparison of the two extremes alone. The ability to
interleave rows is important.

**Theorem.** Take any nonnegative integer $M$ bounding the
absolute values of the initial scores. For
```math
                      t\ge L(M)=8kM+4k+6
```
Bob can ensure $F\le0$ if and only if the initial labels
can be paired with all pair sums nonpositive.

Thus for $t\ge L(2M+1)$ the minimax value is exactly
```math
                       c=\max_{1\le i\le k}(a_i+a_{k+1-i}),
```
where $a_1\le\cdots\le a_k$ are the initial scores in
nondecreasing order. Pairing according to these indices is
optimal for Bob. For $k=2$ both statements follow at once
since the sum of the two scores never changes. We assume
$k\ge4$ below.

## Opening several rows

If the pairing exists, answer every red move with the other
link of its pair in the same row. The partner of a final
maximum then certifies the bound. We prove necessity by
describing a red strategy.

Take $N=2M+1$. Open exactly $N$ rows at each label and
leave these $kN$ rows pending after Bob's first replies.
Let $m_{ly}$ count the rows opened at $l$ and answered at
$y$, and put $C_y=\sum_l m_{ly}$.

Alice can choose a label $y$ and take it as the second red
whenever still free. On the first $kN$ rows this gives $y$
a red incidence in every row except the $C_y$ answered at
$y$. Every label $l\ne y$ already has $N$ red incidences.
If $C_y<N-M$ for some $y$ this alone gives
```math
             d_y+d_l+2(N-C_y)>0
```
as a lower bound for each final sum on $y,l$ on these rows.
That suffices for $F>0$, since the actual maximum is at
least the score of $y$ and even if $y$ is a minimum every
other score has positive sum with it. In all extra rows start
at $y$ to preserve these inequalities.

So suppose every $C_y\ge N-M$. Since their sum is $kN$,
each is at most $N+(k-1)M$. For a given prospective $y$
define, for $l\ne y$,
```math
 b_l=\max\left(0,C_y+1-N-\left\lceil\frac{d_y+d_l}{2}\right\rceil\right).
```
All $b_l\le B=kM+1$. Alice can obtain the same strict
inequalities by getting $b_l$ extra red incidences at each
$l$, in addition to the stated $N$. She may use the $C_y$
pending rows answered at $y$, and also extra rows all
opened at $y$. Indeed each extra row adds zero or two
to the sum on $y,l$, according as $l$ is blue or red.

## Why the individual bounds suffice

Suppose there is a $y$ for which
```math
                       b_l\le C_y-m_{ly}\quad(l\ne y).
```
These are individual bounds only. They let Alice cover any
**one** remaining demand using the $C_y$ pending rows, since
in precisely $C_y-m_{ly}$ of those rows the link to $l$
is still free.

Keep these rows pending and take $y$ wherever available in
the other initial rows. Use $6B+3k$ extra rows, each opened
at $y$, to reduce the positive demands to at most one label.
This accounts for $kN+6B+3k=L(M)$ rows.

Let $r_l$ be the demand remaining from $b_l$, initially
ignoring any other gains. Give label $l$ weight
$w_l=2^{r_l}-1$. In each extra row, after taking $y$,
take the available label with largest weight at every
red move. Fix the weights for the row and update at its end,
reducing the demand by one at every red label with positive
demand. The potential
```math
                         P=\sum_{i<j,\ i,j\ne y} w_i w_j
```
falls to at most three quarters of its previous value.

Indeed consider pairs of labels excluding $y$. Inject every
blue-blue pair into a blue-red pair by keeping its earlier
blue and replacing its later blue by the red immediately
preceding that blue. This preceding red is never $y$, and
its weight was at least that of the later blue. The map
is injective since each red has only one immediate blue
successor. Thus at least half the total pair weight involves
a red label. Each such product falls by at least half,
which proves the bound.

Initially $P<k^2 2^{2B}$. Since $(3/4)^3<1/2$ and
$k^2\le2^k$ for $k\ge4$, the final integer potential is
zero. At most one demand is positive. Meet it as explained
above, finish any partially used rows, and open all remaining
rows at $y$. This proves $F>0$.

## Extracting the pairing

If no such $y$ exists, for every $y$ there is some $l\ne y$
with $b_l>C_y-m_{ly}$. Equivalently
```math
             m_{ly}\ge N+\left\lceil\frac{d_y+d_l}{2}\right\rceil
                    \ge N-M>N/2.
```
No two distinct $y$ can use the same $l$, since just $N$
rows were opened at $l$. Thus $y\mapsto l$ is a permutation,
and every $d_y+d_l\le0$ since $m_{ly}\le N$.

This already implies $a_i+a_{k+1-i}\le0$ for every $i$.
The $i$ largest scores are sent to distinct scores at most
$-a_{k+1-i}$ by the permutation. Pair the ordered extremes
to obtain the desired pairing, proving the theorem.

For the value statement, the same count shows every pairing
has maximum pair sum at least $c$. The indicated pairing
ensures $F\le c$. Conversely subtract $(c-\varepsilon)/2$
from all initial scores for any $0<\varepsilon<1$.
Their absolute values are bounded by $2M+1$ and no pairing
has all sums nonpositive. Alice can force $F>c-\varepsilon$
in the original scores. Finite minimax therefore gives the
value $c$.
