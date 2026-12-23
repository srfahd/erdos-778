# The two guaranteed maximum degrees agree at almost every order

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the moves of [Erdős 778(iii)](https://www.erdosproblems.com/778).
For a separate objective let $a_n$ be the greatest maximum degree a
player can guarantee for their own color when moving first on $K_n$,
against unrestricted play. Let $b_n$ be the corresponding guarantee
when moving second. The opponent now tries to minimize this single
maximum. In the original question each player compares two maxima.

**Theorem.** For $n\ge2$,
```math
 a_n\le b_{n+1}\le a_{n+1}\le a_n+1,
 \qquad b_{n+2}\ge a_n+1.
```
In particular $a_n-b_n$ is zero or one. Put
$C_n=\sqrt{2(n-1)\log(n+2)}$. Among $4\le n\le N$ the number
of orders where $a_n\ne b_n$ is at most
```math
 \frac{C_{N-1}+C_N-3}{2}.
```
The same bound holds for the potentially larger set of orders
where $a_n\ne a_{n-2}+1$. Away from these latter orders
```math
 a_n=b_n=a_{n-2}+1.
```
Thus the guaranteed peaks agree on a set of density one. This
conclusion concerns the single objective.

## Consequence for the comparison

At any order write $R,B$ for the final maximum degrees of Alice
and Bob respectively. Fix **any** strictly winning Alice strategy
if one exists. There is a play of this strategy with $R\le a_n$,
since Bob can enforce that bound by finite determinacy. There is
also a play with $B\ge b_n$ by definition of his guarantee.
When $a_n=b_n=t$ these plays necessarily satisfy, respectively,
```math
 B<R\le t,\qquad t\le B<R.
```
In particular no fixed integer $s$ can certify all its wins by
$B<s\le R$. In the range up to $N$, at most $O(\sqrt{N\log N})$
orders can admit a strict win with such a fixed threshold. The two
plays need not be the same and this does not exclude adaptive wins.

## Transfer

The [spare move argument](adaptive.md#1-a-stronger-game) gives
$b_n\le a_n$. Indeed play any edge as an extra move, keeping it
available in the simulation. On a request for an already acquired
edge play another spare instead. Actual acquisitions include all
those counted in the simulation, completing it hypothetically if
necessary. The same rule allows independent replies in separate
edge sets, including passes when a set runs out or a singleton is
conceded.

On $n+1$ vertices the second player omits one endpoint of the
opening to leave a fresh $K_n$, starts there and plays for $a_n$.
Edges outside the clique can be handled in pairs with a possible
singleton. This proves $b_{n+1}\ge a_n$.

For the reverse bound on $a_{n+1}$, the second player fixes a
vertex beforehand. On the other $n$ vertices play second to keep
the first player's maximum at most $a_n$. Split the $n$ spokes
at the designated vertex into pairs, conceding one if necessary.
This vertex gives the first player at most $\lceil n/2\rceil$,
and at every other vertex the bound increases by at most one.
Since $a_n\ge\lceil(n-1)/2\rceil$ by averaging, the desired
bound follows.

On $n+2$ vertices the second player omits **both** endpoints of
the opening and starts on the remaining $K_n$. Split the two
edges from each surviving vertex to those omitted. Every core
vertex receives at least one further incidence of the second
player's color, proving $b_{n+2}\ge a_n+1$. The first player's
degrees at the two omitted vertices are unrestricted in this
argument.

## Counting the exceptional orders

Write $D_n=2a_n-(n-1)$. For clarity we recall the
[exponential potential bound](fraction.md) on $D_n$.
After the opening the second player always takes an edge maximizing
the sum of its endpoint weights among free edges. At each vertex
use
```math
 w=\frac{\exp(\lambda d)}{(\cosh\lambda)^j},\qquad
 \lambda=\sqrt{\frac{2\log(n+2)}{n-1}},
```
where $j$ counts all played incidences and $d$ counts the first
player's incidences minus the second player's. Each factor is
$1+\tanh\lambda$ on a first-player move and $1-\tanh\lambda$ on
a second-player move. The opening increases the total weight by
less than two. Every subsequent increase is at most the preceding
decrease, since all weights are nonincreasing during a second-player
move. Thus every final weight is below $n+2$. Substituting
$j=n-1$ and using $\log\cosh\lambda\le\lambda^2/2$ gives
$d\le C_n$ everywhere. In particular $D_n\le C_n$.

The transfer gives
```math
 0\le a_n-b_n\le a_n-a_{n-2}-1
 =\tfrac12(D_n-D_{n-2})\le1\qquad(n\ge4).
```
The middle expression is an integer. Summing from four through
$N$ telescopes separately on each parity. Since $D_2=1$ and
$D_3=2$, this proves the stated bounds. At orders two and three
the first player gains one over the second directly.

Equivalently the successive increments of $a_n$ are zeros and
ones with no two consecutive zeros. A strict advantage on the
single objective for the first player requires two consecutive
ones ending at that order, apart from the two small orders.
