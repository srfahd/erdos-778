# Exact minimax for filled columns

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the repeated [column game](columnheat.md), still with an even
number $k$ of labels and common parity but now allowing an arbitrary
sum $S=\sum_i d_i$. For **any** specified number of columns the
following determines whether Alice can force $F=\max d+\min d>0$.
Both players have optimal strategies for this yes-or-no objective
that use the same order within each column. Take the available
label of largest absolute score, favoring a **negative** one on
ties, using scores at the start of that column.

This also gives the exact minimax value of $F$. For any integral
threshold $c$, ask whether $F>c$ by subtracting $\lfloor c/2\rfloor$
from every initial score and using the stated rule on the shifted
scores. This uses the even final parity of $F$. The choice of
priority may therefore depend on the target.

## Two arrays

For positive $j$ of the common parity write
```math
 K^\pm_j=\sum_{\pm d_i\ge j}\left(1+\frac{\pm d_i-j}2\right).
```
Use two arrays on indices of that parity,
```math
 H_j=K^+_j-K^-_j\quad(j\ge2),\qquad
 J_j=K^+_{j+2}-K^-_j\quad(j\ge1).
```
Switch parity at each step. For both arrays iterate the same rule
as in the [sign test](columnheat.md),
```math
      z'_{j+1}=\left\lceil\frac{z_j+z_{j+2}}2\right\rceil
```
for the given indices, resetting $H_2=S/2$ at even parity and
$J_1=(S-k)/2$ at odd parity. These two boundary identities follow
immediately by summation, since there are no zeros at odd parity.

After the specified number of steps Alice can force $F>0$ if
and only if either of the following holds on the iterated arrays.

1. For some index $j\ge2$ of $H$, one has $H_j>0$ and $J_i\ge0$
   for every index $i\ge j$.
2. $S>0$ and every entry of $J$ is nonnegative.

To see this first test the actual arrays of any terminal scores.
If $F>0$ take $j=\max d$. This works in the first test unless
$j=1$, in which case every score equals one and the second test
works. Conversely, if $F\le0$, either test would require a
positive maximum. Then $B=-\min d\ge\max d$ is a positive index
with $J_B<0$. In the first test necessarily $j\le\max d$,
so this refutes both alternatives.

Next consider a real column. As in the sign test the new $H$
satisfies
```math
     2H'_{j+1}=H_j+H_{j+2}+U_j,
```
where $U_j$ is red count minus blue count on labels with
$|d_i|\ge j$. The new $J$ satisfies the analogous identity
```math
     2J'_{j+1}=J_j+J_{j+2}+V_j,
```
where $V_j$ counts red minus blue on labels with $d_i\ge j+2$
or $d_i\le-j$. This follows by applying the same calculation
separately to the positive and negative tails. Both sets are
prefixes in the specified order. Thus Alice following that order
makes both errors nonnegative and Bob following it makes both
errors at most one. Integrality yields lower and upper bounds by
the rounded update. Since that update and the two terminal tests
are monotone in all their entries, either player can enforce the
corresponding verdict. This proves the assertion.

## Example and checks

The six labels $(-8,-2,-2,0,6,6)$ start blue in the sign test.
Their non-boundary $H$ entries at even indices $4,6,8$ are
$1,0,-1$. At odd indices $3,5,7,9$ one step later these are
$1,1,0,0$. Alice can therefore turn the sign red in one column.
The minimax values of $F$ after one, two and three columns are
respectively $0,0,2$.

Run `python3 -B columncheck.py` for a finite independent check.
The [script](columncheck.py) uses ordinary minimax on all
nondecreasing common-parity lists in $[-r,r]$ for each horizon
from one to $t$. It compares against the two-array test at zero
and at the two consecutive even thresholds bracketing the exact
value. It checks the sign separately on the zero-sum subfamily
and checks its stopping bounds. The final column counts zero-sum
lists changing from initially not red to eventually red in that
test, counting each list just once.

| $k$ | $r$ | $t$ | comparisons | zero sum | changes |
|---:|---:|---:|---:|---:|---:|
| 2 | 8 | 6 | 486 | 54 | 0 |
| 4 | 6 | 5 | 1,680 | 150 | 0 |
| 6 | 8 | 3 | 14,157 | 735 | 2 |
| 8 | 4 | 3 | 1,980 | 138 | 0 |
