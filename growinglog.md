# Uniformity for growing group sizes

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

The [multiple-of-four proof](fixedblocks.md) holds with the same
parameters for growing $b$, uniformly in every feasible choice.
Indeed $b2^Th\le n$ and $h\ge n^{3/4}$ imply
$T\le(\log_2 n)/4$ and $b=O((\log n)^{1/3})$. With these bounds
$H\ge h-1$ makes $cH/3-4r/3$ exceed $b+2\lceil\sqrt n\rceil$
for large $n$. The only other size-dependent error comes at the end.
The total loss from the ordinary rectangles at a column is at most
```math
 \frac{\log n}{\lambda}
 +\frac nb\left(\frac{b^2\lambda}{2}
                    +\frac{b-2}{2\sqrt n}\right)
 =O(b\sqrt{n\log n}),
```
since there are at most $n/b$ rectangles. Together with $bT+b$
and the loss from the remaining game on $Q$ this is $o(n^{3/4})$
uniformly. The same three finite tests on sixteen moves suffice.

## Mixtures

Let $s=s(n)\ge8$ bound the group sizes. For each multiple $b$ of
four from four to $s$ use the following factor $C_b$.
For four take $C_4=1$ by [the protected columns](topcolumns.md).
For eight take $C_8=512$ by [linear separation](thirdmargin.md).
For larger sizes take
```math
 C_b=2^{\min(T(b),D(b)+1)},
```
using the proof above or [the retirement method](broadgroups.md),
where $D(b)$ denotes its bound for the number of contests with $g=b$.
The latter method is also uniform. In its feasible range
$D(b)\le\log_2 n$ and $b=O(\log n)$. The loss $bD(b)$ from preliminary contests
is then $O((\log n)^2)$, its unmarked scores have buffer
$2H/3-O(b)$ and the active rectangles have just four rows.
All subsequent estimates hold uniformly if the number of prepared groups
is at least $B+2n^{3/4}$.
Write
```math
             A=\sum_{4\mid b,\ 4\le b\le s} b C_b .
```
Assume $A=o(n^{1/4})$ and $A(k+s)=o(n)$. Then with up to $k$
uncovered vertices and groups of any sizes from one to $s$, Alice
can prevent a commitment for at least
```math
            (1-o(1))\frac{n^2}{4sA(k+s-1)}
```
moves of both colors. In particular for $s=o(\log n/\log\log n)$
and $k\le n^{1-\eta}$ with fixed $\eta>0$ this is at least
$n^{2-o(1)}/(k+1)$, since $D(b)=O(b\log b)$ and $A=n^{o(1)}$.

Use [the longer opening](smallset.md#a-longer-strategy) with
red support of size at most $p$ and red degrees at most $d$. Test a
commitment after a whole round, allowing Bob one extra reply when
necessary. Let $B$ be the greatest individual deficit. The groups
all have nonnegative deficits, summing to the combined score of
the uncovered vertices, at most $kd$.
Write $N_{\mathrm{touched}}$ for the number of groups with at least one incident move. As in [the count for groups of four](topcolumns.md#scores-at-commitment),
```math
  B\le(k+s-1)d,\qquad
  N_{\mathrm{touched}}\le p+(k+s-1)d-B+1 .
```
Indeed at most $p$ groups touch red. Those touched but missing red
use at least one unit of deficit each. If a grouped vertex has
deficit $B$, count its group separately and reserve at least
$B-(s-1)d$ of the total deficit there. If that vertex is uncovered
the groups together have deficit at most $kd-B$.

By [parity](mixedseven.md#proof) all untouched groups have sizes
divisible by four except possibly one odd group. The number of
untouched groups of each size $b$ divisible by four must be less
than $C_b\lceil B+2n^{3/4}\rceil$, since otherwise the attack on
that one size suffices. Since $A\ge s$, counting vertices gives
```math
\begin{aligned}
 n &\le k+2s+sp+s(k+s-1)d-sB+A(B+2n^{3/4}+1)\\    &\le k+2s+sp+A(k+s-1)d+A(2n^{3/4}+1).
\end{aligned}
```
Set $N=\lfloor n-k-2s-A(2n^{3/4}+1)-1\rfloor$,
$p=\lfloor N/(2s)\rfloor$ and $d=\lfloor N/(2A(k+s-1))\rfloor$.
These violate the necessary inequality and have $N\sim n$,
$p<n/2$, $2d\le p-1$ and $d\to\infty$. The opening guarantees
at least $pd-p\sqrt{2d}-2$ moves, as required.
