# Making the exterior irrelevant in the triangle reduction

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

For even $m\ge 6$ consider the maximum-degree game on $K_{m+6}$. The score at a vertex is its red degree minus its blue degree. Bob wins precisely when the two extreme final scores sum to at most zero.

Let $T_m$ denote the position on $m$ vertices with only a triangle $abc$ missing, initial scores two on $a,b$ and zero elsewhere, Alice to move. The rule for comparing scores is the same. In the [order-sixteen reduction](sixteen.md), $T=T_{10}$.

**Proposition.** Suppose Bob uses the openings and exterior guarantees below. Alice can expose exactly $T_m$ on the full board, preserving **both** final extreme scores for every continuation. Bob can adapt his exterior replies, subject to those guarantees. Once the exterior is exhausted his moves are unrestricted.

Consequently, for $K_{16}$ there exists a winning strategy for Bob respecting this opening and these guarantees if and only if he can win $T$. Sufficiency follows from [the other three tasks Q, S and C](sixteen.md#2-why-the-bound-follows). Necessity follows below. The equivalence is restricted to this class of strategies. A different opening or a different way of using the exterior can avoid the premise.

We can also [vary both of Bob's first two replies](exterior16.md), the partition and the mark, before requiring the exterior guarantees.

## First exterior

Play $ux/uv$ and $xa/xw$, writing red before blue. Bob chooses the fresh labels $v,w$ as in the [four-vertex reduction](transfer.md). Put the vertices $u,v$ in pair $P$ and the vertices $x,w$ in pair $Q$. Here $Q$ names a pair of vertices. The untouched clique on the other $m+2$ vertices includes $a$. All remaining edges meeting $P$ or $Q$ form the first exterior.

Against any sequence of exterior moves by Alice require Bob to guarantee the following at exhaustion.

* Each of $P,Q$ has total score at most zero.
* Each clique vertex receives at most zero from outside the clique, except that $a$ may receive up to two, including the opening.

These are the [exterior bounds](exterior.md#2-applying-the-theorem-to-a-core) with the indicated pairs and mark fixed. The original prescribed replies meet them. Bob must reply in the exterior. If he ever plays inside while Alice exhausts the exterior, the excess of exterior red moves over blue ones is positive and even, hence at least two. The sum of the bounded coordinates would be at least four, exceeding the total allowance of two.

At the start the scores on $u,v,x,w$ are $0,-1,1,-1$. A coordinate already above its bound after a blue move cannot be saved. Alice can take a remaining exterior edge of greatest incidence at that coordinate in each round. Her contribution is at least as large as Bob's in that round. This applies both to a single vertex and to a pair sum.

For each of the $m+1$ clique vertices $y$ other than $a$, Alice opens the two-edge row $uy,vy$ in whichever orientation she wants. Bob **must** take its mate. Answering away from $y$ leaves a positive exterior contribution there. Answering at $y$ from $Q$ leaves $P$ and $y$ both at zero. Alice then takes the other edge of the row and both become positive. No free edge can decrease both. The preceding argument then precludes the required guarantee. Once all these rows are gone, opening each $xy,wy$ forces the mate by the bound on $y$ alone.

Choose $m/2$ red edges at $u$ in the first set of rows and $m/2$ at $x$ in the second. The four scores are now $-1,0,0,0$. The six remaining exterior edges are

```math
ua,\ va,\ wa,\ vx,\ uw,\ vw.
```

Alice takes $ua$, then a free one of $va,wa$. By the end of Bob's second response he must have taken the third edge at $a$, or Alice can exceed the bound at $a$. Including $xa$, the mark is exactly two. Of $vx,uw,vw$ one is blue and two are still free. Alice takes one of the latter according to this rule.

| Color of $wa$ | Edge to leave blue, possibly already blue | Final scores on $u,v$ | Final scores on $x,w$ |
| --- | --- | --- | --- |
| Red | $uw$ | $-1,-1$ | $1,-1$ in some order |
| Blue | $vx$ | $1,-1$ in some order | $-1,-1$ |

There is always a free choice avoiding the specified edge. If $wa$ is blue, $ua,va$ are red. Taking one of $uw,vw$ makes their net contribution at $w$ zero. The blue $vx$ gives $x$ score minus one and leaves $u,v$ with opposite unit scores. If $wa$ is red, $va$ is blue and splitting $vx,vw$ gives the other row.

## Second exterior and comparison

On the untouched clique play $ab/ac$ and $bc/de$ as in [the one-round interruption](sixteen.md#1-the-opening). The second exterior consists of all $m$ rows $dy,ey$ to surviving vertices. Again require that Bob guarantee that $dy,ey$ contribute at most zero at each survivor $y$ against every sequence of exterior moves. This forces the mate in every row by the same incidence argument. Alice takes $m/2$ of the red edges at $d$ and the rest at $e$. Both vertices finish at minus one. The free graph and scores on the survivors now give exactly $T_m$.

All final scores are odd. The surviving score sum starts at four and finishes at four if $m$ is two modulo four, or six if $m$ is zero modulo four. Indeed there are $\binom m2-3$ moves left with Alice first. In either case the sum is positive and strictly less than $m$. Thus the maximum is at least one and the minimum at most minus one. The six exterior scores cannot change either extreme.

## A losing prefix for Bob on the actual sixteen vertices

For $m=10$ the construction uses 78 moves. Identify $a,b,c$ with 0, 1, 2 and label the other surviving vertices 3 through 9. Continue with 34/56 05/06 67/68 69/26 16. After move **87** Bob faces [position A](responses.md#2-a-and-b). All 33 remaining edges lie in the ten. Alice can now win against every continuation. This refutes the indicated policy even with complete freedom for Bob from A onwards. The [ceiling of three from A](five.md#1-why-some-blue-moves-lose) lets him limit the loss to 9–8. The construction depends on Bob's specified moves up to A.

Run `python3 -B lift16.py` for a finite check of the construction and the transition to A. The check of the six-edge ending allows even replies that may already be losing for the exterior bounds, provided the mark is protected on this play. The proof for all even $m\ge 6$ is the argument above.
