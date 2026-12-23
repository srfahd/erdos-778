# Maximizing a degree while limiting the loss

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the degree game](degree.md) of [Erdős 778(iii)](https://www.erdosproblems.com/778).
For either player let $M$ be their own final maximum degree and $L$
their opponent's. Fix an integer $d\ge1$. Write $a_n(d)$ and $b_n(d)$
for the greatest integer $s$ for which the player can guarantee
**both**
```math
                 M\ge s,\qquad L\le M+d
```
on $K_n$, moving first and second respectively. These guarantees
exist by [the one-point bound](steal.md) for a player moving second
and the spare move argument for a player moving first. In particular
this objective at $d=1$ allows a loss by only one. At $d\ge n-1$
it reduces to [the single objective](singlepeak.md).

**Theorem.** For every $d\ge1$ and $N\ge4$,
```math
 \sum_{n=4}^N\big(a_n(d)-b_n(d)\big)
 \le \sum_{n=4}^N\big(a_n(d)-a_{n-2}(d)-1\big)
 \le \frac{C_{N-1}+C_N-3}{2},
 \qquad C_m=\sqrt{2(m-1)\log(m+2)}.
```
Every summand is nonnegative. Consequently, if
$k(n)=o(\sqrt{n/\log n})$, then on a set of orders of natural
density one,
```math
             b_n(d)=a_n(d)=a_{n-2}(d)+1
             \qquad (1\le d\le k(n))
```
simultaneously for all such integer $d$.

## Proof

The [spare move argument](adaptive.md#1-a-stronger-game) shows
$a_n(d)\ge b_n(d)$, since changing an opponent's edge to one's own
only helps both inequalities. The transfer needs a further detail
beyond the [single-objective proof](singlepeak.md#transfer).

On $K_{n+2}$, remove both endpoints $x,y$ of the opening red edge.
Bob starts in blue on the $n$ remaining vertices and uses the
first-player strategy for $a_n(d)$. For each survivor $v$ he splits
$xv,yv$, answering a red choice with its mate. If the core runs out
after red and any pairs remain, he can split them playing first.
Open one pair in blue and answer every red move in another pair
with its mate, opening a new pair each time red completes the
pending one. If the core runs out after blue, continue the usual
second-player split rule.

On the core vertices the two maxima each increase by exactly one.
If $x$ has $j$ red crossings, the final red degrees on $x,y$ are
$j+1,n-j+1$, while their blue degrees are $n-j,j$. Thus on these
two vertices alone the red maximum is exactly the blue maximum plus
one. Since $d\ge1$, the loss bound holds on both parts separately,
hence on their union. This proves
```math
 b_{n+2}(d)\ge a_n(d)+1.
```

Now $a_2(d)=1$, $a_3(d)=2$ and $2a_n(d)-(n-1)\le C_n$ by
[the potential bound](singlepeak.md#counting-the-exceptional-orders),
since dropping the loss bound can only help. The displayed sum follows
by telescoping on each parity. For simultaneous equality, sum the
exception count over $d$ up to the largest $k(n)$ with $n\le N$.
That largest value is still $o(\sqrt{N/\log N})$, giving $o(N)$
exceptions.

## Two different victories of one strategy

At any order of coincidence for $d=1$ write $t=a_n(1)=b_n(1)$.
Fix any strictly winning Alice strategy if one exists, and let
$R,B$ be the final maximum degrees of Alice and Bob respectively.
There are two plays of the very same strategy with
```math
          B<R\le t,\qquad R=B+1\ge t+1,
```
respectively. For the first play Bob prevents Alice from attaining
the joint objective with $s=t+1$, using finite determinacy. Since
she wins, the loss bound automatically holds for her. Hence $R\le t$.
For the second Bob plays his strategy for $b_n(1)$, guaranteeing
$B\ge t$ and $R\le B+1$.

The transfer above does not give the result with $d=0$. Even
equality of the two guaranteed peaks at $d=1$ leaves open a strict
Alice win in the comparison.
