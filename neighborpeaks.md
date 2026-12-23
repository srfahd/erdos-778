# Two consecutive winning degrees after a triangle

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [Erdős 778(iii)](https://www.erdosproblems.com/778), with
Alice playing red first. Give each vertex signed score equal
to red degree minus blue degree. Suppose Alice has a strictly
winning strategy. Consider a history of that strategy just after
a red move, with a nonempty free graph $G$ and score vector $c$.

**Proposition.** Suppose some automorphism $p$ of $G$ satisfies
```math
                 c+p(c)=4\mathbf1_x
```
for a single vertex $x$, where $p(c)_{p(i)}=c_i$.
Then there are two continuations of the same strategy with this
same prefix, both winning by exactly one, with **consecutive**
maximum red degrees. One of the plays may be required to use any
prescribed next blue edge. In particular no single threshold and
even no single parity of Alice's winning maximum can be fixed here.

This applies if one vertex scores two and all others zero, taking
$p$ to be the identity. In particular it applies for every $n\ge4$
after a three-move triangle $xy,yz,xz$. The [earlier comparison
for that prefix](sameprefix.md#the-triangle-exception) located
possible maximizers. Here we compare the attainable values.

## Coupling

Run two copies A and B of the continuation. In B relabel by $p$,
so the free graphs agree and both copies await blue. Start with
the prescribed blue edge in A, calling it the spare. Read the red
moves according to the given strategy. After a red move in A play
that edge in blue in B. After a red move in B play it in blue in A,
unless it was the spare. In that case take any remaining edge in A as
the new spare. When A is due to play red, its free set is the free
set in B minus the spare. The same relation holds when B is due
to play red.

After A fills there is just the final spare left in B once
any red move in A has been answered. It is red in B for even
$|E(G)|$, blue for odd. Every other edge of $G$ receives opposite
colors. Thus the respective final scores $u,v$ satisfy
```math
                  u+v\le 4\mathbf1_x
```
coordinatewise, with equality everywhere if $|E(G)|$ is even.

## Extremes

Write $M_u,m_u$ for the largest and smallest scores, and similarly
for $v$. Both sums of extremes are at least two by strict victory
and parity. Suppose some maximizer in A misses $x$. Then
```math
  m_v\le-M_u,\qquad M_v\ge2+M_u,\qquad
  m_u\le 4-M_v\le2-M_u .
```
The third inequality uses the comparison at a maximizer in B.
Equality follows throughout. In particular B has unique maximizer
$x$. The largest red degrees are $(n-1+M_u)/2$ and $(n-1+M_v)/2$.
This proves the assertion, with the same argument if a maximizer
in B misses $x$.

It remains to exclude both maxima at $x$. Each maximum is at least
two, since otherwise all scores in that play would be at least one,
whereas they sum to zero or two. Here $n\ge3$ since a nonempty
graph remains after a move. So both maxima must equal two, both
minima are nonnegative and both vectors equal $2\mathbf1_x$.
The whole game therefore has an odd number of edges, leaving
a positive even number in $G$.

In either play let $g,h$ be the final blue and red edges, in order.
Bob could instead have taken $h$, leaving $g$ forced in red.
The resulting vector is
```math
           2\mathbf1_x+2\mathbf1_g-2\mathbf1_h,
```
using endpoint indicators for edges.
If both edges meet $x$ or both miss $x$, the new maximum is at
most two and the new minimum at most minus two. This would give
Bob a win. Thus exactly one meets $x$. If $g$ meets $x$ and $h$
misses it, the exchange gives maximum four and minimum minus two,
another strict victory by one. In the reverse orientation it is
possible that the exchange simply relocates the two, when the
edges meet.

The last red edge of A is the last blue edge of B. Hence one of
the copies has the orientation with $g$ meeting $x$ and $h$ missing
it. Exchange the last moves in that copy, keeping the other play.
This gives the two required maxima. It also preserves the prescribed
first blue move of A unless the exchange is in A and $|E(G)|=2$.
But with only two edges the original vectors before those edges
would be $2\mathbf1_x+\mathbf1_g-\mathbf1_h$ and
$2\mathbf1_x+\mathbf1_h-\mathbf1_g$, with $g$ meeting $x$ and
$h$ missing it. The first has a three and the second has no entry
above one. They cannot be relabelings of the same $c$.
This completes the proof.
