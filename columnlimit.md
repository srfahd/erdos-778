# A limit on linking all the spokes of two copies

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider [Erdős 778(iii)](https://www.erdosproblems.com/778) with the same first red edge $xy$ on two copies of $K_{m+2}$. The other $m$ vertices are the leaves. Try using the scheduling idea of [the ten-move proof](tenmoves.md#3-scheduling-two-complete-plays) with **all** remaining edges at the centers as local moves. Each leaf gives a column of four local moves, one at each center of each copy. In this auxiliary game Blue and Red alternate on the union of the columns, starting with Blue. Either color may choose either copy at every turn.

**Proposition.** For every $m\ge4$, Red can prevent Blue from splitting each column two and two, or force a split pattern admitting a completion to two strict wins for Alice. In that completion the exterior edges between leaves have opposite colors in the two copies, except for one double blue exactly when the exterior edge count is odd. The final color counts are those of legal full games on both copies.

This is an obstruction to a comparison based only on the split columns, exterior cancellation and the final move counts. It does not assert that Red can realize this choice of copies in two actual games or force those exterior colors in turn order.

## A local strategy

Name the copy of the first blue move I and its center $y$. Leave its column for last. In each other column first play red at $x$ in I. Blue must respond in the column. Otherwise Red can take a second spot there with two still free, and then a third after Blue moves. This prevents a two-two split.

At least one spot in copy II in this column is still free. Play red there. Blue must close the column or Red can again take a third spot. Finally play red at $x$ in copy I in the initial column. The remaining two spots in copy II split.

Thus every column splits separately in each copy. In I the center scores, red degree minus blue degree, are $1+m,1-m$. This is already a strict win regardless of all exterior colors. In II the centers have scores $1+d,1-d$ in some order, where $0\le d\le m$ and $d$ has the parity of $m$. Every leaf has zero contribution from its two spokes in either copy.

In terms of signed column counts, let $L$ count both reds in I minus both in II. Let $P$ count two reds at $x$ minus two at $y$, and $Q$ count the choice $x$ in I and $y$ in II minus its reverse. Then $L=0$ and $P+Q=m$.

## Completing the exterior

Put $M=\binom m2$. Each copy has used $m+1$ red moves including the opening edge, so needs
```math
 \left\lceil\frac{M+2m+1}{2}\right\rceil-(m+1)=\left\lfloor\frac M2\right\rfloor
```
red exterior edges. With no repeated red, exactly one double blue is therefore necessary when $M$ is odd, and none when $M$ is even.

Choose the red exterior graph of II as follows, numbering the leaves modulo $m$. An offset $j$ includes every edge joining $i$ to $i+j$. Use ordinary integer labels from zero to $m-1$ for individual extra edges.

* For even $m$, put $k=m/2-1$. Start with the $k$-regular graph of offsets $2$ through $1+\lfloor k/2\rfloor$, adding the antipodal offset $m/2$ if $k$ is odd. Delete the edge from $1$ to $m-1$ and add both edges from zero to its endpoints. The deleted edge was present by offset two, including the antipodal case at four. Add $\lfloor m/4\rfloor-1$ disjoint consecutive edges $(1,2),(3,4),\ldots$. The result has $mk/2+\lfloor m/4\rfloor=\lfloor M/2\rfloor$ edges. One leaf scores three and all others score one or minus one. For $d=0$ the extrema are three and minus one. For $d\ge2$ they are the center scores.
* For $m=4t+1$, use offsets $1$ through $t$. All leaves score zero. The graph has $mt=M/2$ edges. As $d\ge1$, the centers are the extrema.
* For $m=4t+3$, we have $t\ge1$. Use offsets $3$ through $t+2$. Add the three edges from zero to $1,2,m-1$, and $2t-2$ disjoint consecutive edges $(3,4),(5,6),\ldots$. This gives $mt+2t+1=\lfloor M/2\rfloor$ edges. One leaf scores four, all others zero or minus two. For $d=1$ the extrema are four and minus two. For $d\ge3$ they are the center scores.

In every case the maximum plus minimum in II is two. Give I the opposite exterior colors, except that when $M$ is odd one edge blue in II must stay blue in I. This can even be any prescribed edge, by relabeling the exterior graph of II before assigning the colors. Its leaf scores are unaffected as a multiset since all its spoke contributions cancel. Thus the two strict wins have the required counts and cancellation.

## Check

Run `python3 -B columnlimit.py`. The [test](columnlimit.py) constructs both exterior colorings for four through one hundred leaves and checks every possible number of red spokes at $x$ in II. It verifies 5,141 choices of the size and this count. The proof is independent of the test.
