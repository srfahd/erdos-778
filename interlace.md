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
                      t\ge L(M)=6kM+k+4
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
the other initial rows. Open $4B$ extra rows at $y$, leaving
them pending. This uses $kN+4B=L(M)$ rows in total.
All but at most one label $l\ne y$ have at least $2B$ free
links in the extra rows, since only $4B$ replies have been
made. For each such label form $B$ disjoint pairs of its
free links. Finish just these extra rows, taking a mate
whenever Bob opens an intact pair and moving freely
otherwise. This works even though a pair spans two rows,
since every row has even free size on every red turn.

Thus Alice gets at least $B$ extra red incidences at all
but one label other than $y$. Meet the remaining demand
as explained above, finish any partially used rows, and
open all remaining rows at $y$. This proves $F>0$.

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
