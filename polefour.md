# Two marked vertices joined by a free edge

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the signed game of [Erdős 778(iii)](degree.md) on any
nonempty simple graph $G$ of free edges with integer initial
scores $s$. Take distinct vertices $x,y$ with $xy$ free.
Write $P$ for the incidence vector of $xy$ and $F$ for
maximum plus minimum. Call the following two properties
simultaneous if both hold.

* Starting with $s$, Bob playing second forces $F\le-2$.
* Starting with $s+2P$, Alice playing second forces $F\ge2$.

Thus on a board with uniform final parity we test whether
a strict second-player win for Bob can coexist with a failure
even to tie playing first when the two bonuses are included.
This is one possible subproblem in a transfer allowing two
[positive rows](four.md#2-exactly-two-bonuses). No assertion
that these are the only bonuses a transfer might require is
needed here.

**Theorem.** For up to four free edges the properties are
simultaneous precisely in the following case, up to exchanging
the names of the poles $x,y$ and relabeling the other vertices.
There are four edges and
```math
     E(G)=\{xy,uv,xu,yv\},\qquad
     (s+P)_{x,y,u,v}=(-M,M,M-1,1-M)
```
for an integer $M\ge1$. All other vertices are isolated with
scores in $[1-M,M-1]$. The assertion requires neither a
particular initial sum nor a parity hypothesis.

## Common outcomes

If the edge count is odd add a single move affecting no scores.
Both second-player guarantees survive. If the opponent takes
the null move, use the [extra move argument](adaptive.md#1-a-stronger-game)
on the real edges. Each objective improves when changing an
opponent edge to one's own color.

Write $w$ for the final vector using initial scores $s+P$,
so in the two tests the final vectors are $w-P,w+P$.
Say a coloring is common if it passes both tests. Then
```math
      w_x=-w_y,\qquad
      |w_i|\le |w_x|-1\quad (i\ne x,y).
```
Indeed adding two at $x,y$ must increase both extrema by two.
If $w-P$ is nonconstant its minimum is attained only at a pole
and its maximum is attained at a pole. The two are distinct
and sum to minus two, giving the displayed relations. If
$w-P$ is constant there can only be two vertices and both
scores are minus one. The relations hold then as well.

With two moves both possible colorings must be common since
the first player may start anywhere. But exchanging the colors
changes the sum on $x,y$, as $xy$ is the only move with both
incidences there. This rules out one or two original edges.

With four moves, identify each coloring by its two red
moves. This gives six pairs on the four moves. The pairs
failing the first test form a matching. Indeed after any
first red the blue response leaves two successful choices of
a second red out of the three. Likewise the complementary
pairs to those failing the second test form a matching, by
using the opening blue instead. Complementation preserves
matchings on four points.

Each matching fits into a single class of two complementary
pairs. Thus one such class must pass both tests in both
orientations. In this class $w_x+w_y=0$ twice so
$(s+P)_x+(s+P)_y=0$. Each of its red pairs has the same
number of incidences at these poles. Write $a=xy$ and call
its partner $b$. The other two moves $c,d$ must touch one
pole each and $b$ neither. This is the only balanced class.
Consequently the remaining two classes each fail one test
and pass the other, throughout. Choose the names $c,d$ so
$ac,bd$ pass the first test and $ad,bc$ the second, writing
two letters for a red pair.

## Forcing the cycle

At $ab$ name the poles so $w_x=-M,w_y=M$. There is a
nonpole, so $M\ge1$. Let $i$ be the nonpole on $c$.

* Going to $ac$ subtracts twice $b$ and adds twice $c$.
  If $c$ met $y$, in $w-P$ after the change the maximum
  would be at least $M+1$ and the minimum at least $-M-1$.
  This contradicts the first test. Thus $c=xi$.
* Going from $ab$ to $bc$ decreases $w_y$ by two and
  increases $w_i$ by two. In the new $w+P$ the minimum
  is at most $1-M$ from $x$, so its maximum must be
  at least $M+1$. Only $i$ can do this. It had $w_i=M-1$
  at $ab$.

At $cd$ put $N=|w_x|$ and call the nonpole on $d$ vertex
$j$. Going to $ac$ raises the pole missed by $d$ by two and
decreases $w_j$ by two. Raising the higher pole would again
contradict the first test, so $d$ meets the higher pole at
$cd$. The maximum in the new $w-P$ is at least $N-1$ and
the raised lower pole scores $1-N$. The required minimum
at most $-N-1$ must therefore come from $j$. Hence
$w_j=1-N$ at $cd$.

If both $c,d$ met $x$, the score $w_x$ would increase from
$-M$ to $N$ in passing from $ab$ to $cd$, a change of two.
Thus $M=N=1$ and all nonpoles score zero at $ab$. Going
from $ab$ to $bd$ now decreases $w_y$ by two and increases
$w_j$ by two. In the new $w-P$ both poles score minus two
and $j$ scores two, contradicting the first test.

Thus $d=yj$ and $N=M$. At $ab$ the nonpole $i$ is at its
upper bound $M-1$. Going to $cd$ adds two at $i$ from $c$,
so $b$ must meet $i$ and $j\ne i$. At $cd$ the nonpole $j$
is at its lower bound $1-M$. Going back to $ab$ subtracts
two there from $d$, so $b$ also meets $j$. This gives
$b=ij$, excluding a null move. At $ab$ the increments from
all four edges cancel. Taking $u=i,v=j$ gives the necessary
scores.

Conversely, both $ab$ and $cd$ are common for these
scores. The pairs $ac,bd$ give in $w-P$ respective
maximum bounds $M-1,M+1$ and minimum bounds $-M-1,-M-3$,
all upper bounds. The pairs $ad,bc$ pass the second test
by reversing colors and exchanging $x,y$ and also $u,v$.
The isolates stay within the same bounds even after sign
reversal. In each test the only possible failures therefore
form a matching. This suffices for the relevant second
player, who can remove the only failing partner of the
opening move if any. This proves the theorem.
