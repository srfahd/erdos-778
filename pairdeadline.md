# A superlinear obstruction for every order

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [exact vector lemma](vectorpairs.md). The following version
covers all residues and allows even the exceptional vertices to be
chosen only at commitment time.

Write $n=m+j$ where $4\mid m$, $m\ge4$ and $0\le j\le3$. Alice
opens in red on the full clique, Bob follows in blue, and the final
signed score of a vertex is its red degree minus blue degree. A
commitment specifies $m/2$ disjoint pairs, together with a target on
each of the remaining $j$ vertices called singletons. Bob must guarantee
nonpositive score sum on each pair and an upper bound on each singleton
given by its target. The lists of singleton targets are as follows.

| $j$ | Targets |
|---|---|
| 0 | none |
| 1 | $0$ |
| 2 | $1,1$ |
| 3 | $2,2,-2$ |

These bounds imply a Bob win. All bounds must be attained with equality
because the total score is $2\epsilon$ where $\epsilon=0$ for $j=0,1$
and $\epsilon=1$ for $j=2,3$. Thus a positive paired score has its
negative as a partner. With two singletons every paired score is odd,
so some paired score is at most $-1$. With three singletons the last
one covers the others.

## Earliest possible commitments

The minimum number of moves already made in any possible position
admitting a commitment is as follows. The starting red move is counted
and there is no assumption Bob can force the position.

| $j$ | Bob next | Alice next |
|---|---|---|
| 0,1,2 | $m-1$ | $m$ |
| 3 | $m+3$ | $m+4$ |

In the endpoint-count vector of the parts, Bob adds the vector of a
move and Alice subtracts it. By the lemma, the chosen prefix must extend
to a partial coloring with the required signed totals and even remaining
multiplicities of every value. With Bob next one can use at most
$1+\epsilon$ extra edges. With Alice next one can use at most
$\epsilon$. Indeed when no odd multiplicities remain, the required
residual sum is zero. With one odd value take it with the sign of
the next mover. With two odd values the order of the two signs is
prescribed by the residual target, with Bob first.

At this extended prefix every internal pair edge has been taken, and
so has every edge between singletons. If $c$ edges between singletons
and paired vertices have been taken, at least $(m-c)/2$ further edges
between different pairs must have been taken. Each internal pair edge
needs two other incidences of its part to cancel it. The length of
the extended prefix is therefore at least
```math
m+\binom j2+c/2.
```
For $j=3$ we have $c\ge4$. In fact the red-minus-blue signed vector
of the triangle alone is a permutation of $(2,2,2)$, $(-2,-2,-2)$,
$(2,0,0)$ or $(-2,0,0)$. Each has distance at least four in the sum
of absolute differences from $(2,2,-2)$. This proves the lower bounds.

To attain the lengths of the extended prefixes for $j=0,1,2$, group
the paired vertices into fours. With pairs $ab,cd$ in each group use
red $ab,cd$ and blue $ac,bd$. If $j=2$ give the singleton edge to Alice.
For $j=3$ let $x,y,z$ have respective targets $2,2,-2$. Use red $xy$,
blue $xz,yz$, and replace one group of four by red $xa,xb,yc,yd$
and blue $ab,cd$. This has the required signed counts, and all
remaining multiplicities are even. For each of these constructions
order the edges alternately from red. At the full extended prefix
Alice is next if the length is even and Bob if odd, but in the latter
case the original board has odd size and the remaining number of
edges is even. To implement the claimed minima for $j=0,1$ omit the
last blue if Bob is to move. For $j=2,3$ omit the last red if Alice
is to move, or the last blue and red if Bob is to move. The vector
lemma guarantees the required completion in every case.

## Lower bound against active resistance

Set
```math
s=\max\left(1,\left\lceil
\frac{\sqrt{n-4-2\epsilon}-j}{2}\right\rceil\right).
```
No policy can guarantee such a commitment on all plays before
```math
(s-1)n-\binom{s}{2}+1=\tfrac12 n^{3/2}+O(n)
```
moves of the full game. For $n=4$ the expression under the square
root is zero.

Alice selects one vertex and always takes a free edge at it until
none remains. Then she chooses another vertex with a free incidence
and repeats. Let $U$ be the set of vertices she has used as centres
by commitment time. All previously taken red edges meet $U$.
Extend the prefix as above. At most one extra red edge has been
added.

Let $J$ consist of all singletons and the $a$ pairs meeting $U$, and
let $K$ consist of the remaining pairs. If $b_J,b_K$ count blue minus
red edges entirely within the respective sets, the signed sums of
their endpoint counts give $b_K=b_J+\epsilon$, since the cut term
is the same for both. In $K$ at least the $m/2-a$ internal pair
edges have been taken, with at most one red edge anywhere in $K$.
Thus
```math
\binom{2a+j}{2}+\epsilon\ge b_K\ge m/2-a-2.
```
Rearranging gives $(2a+j)^2\ge n-4-2\epsilon$. Therefore
$|U|\ge s$, also using that Alice has already played by the
earliest possible commitment. To use the $s$-th distinct centre
she must have seen all $(s-1)n-\binom{s}{2}$ edges at the previous
centres taken already. Her next move proves the bound.
