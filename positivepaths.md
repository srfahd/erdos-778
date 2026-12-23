# Short paths between positive scores

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](incidence.md) with both strategy hypotheses. All slacks $t_i=s_i+2$ on the active vertices are positive and the maximum deficiency is at most eight.

**Theorem.** All scores are at most two. In the graph induced by vertices of positive score, distinct vertices of score two are at distance at least four.

## Choosing the last attack

As in [the upper score test](upperhall.md), Alice tries to finish with at least four at some vertex $v$ and a floor of minus four elsewhere. This contradicts strictness. We prove that she can do this if after $j\le2$ complete rounds, on her turn, some vertex $v$ satisfies these conditions.

* No blue move has touched $v$.
* If $a$ red moves have touched $v$, then $t_v+a\ge5$.
* If $j=2$ then $a\ge1$.

Here $t$ and $d$ refer to the **initial** board. There remains an edge at $v$ because [nonnegative demands](hallactive.md) give $l_v\ge t_v$ and $a\le2$. Alice will take one such edge, then use a Hall assignment. The desired incidence targets before crediting any moves are $b_v+3$ and $\max(0,b_i-1)$ elsewhere. At $v$ the target is still positive before her next move.

On a set $X$ of $m>0$ other vertices with positive targets remaining, the present deficiency for these targets is at most
```math
 d(X)-2m+j\le\min\left(8,\binom m2-m\right)-2m+2\le0.
```
Indeed the final bound follows from simplicity up to size four and from eight thereafter. This estimate allows one increase per blue move and ignores any benefit from red.

For $X$ as above or empty let $Q(X)$ be the current deficiency for the targets on $`X\cup\{v\}`$ minus one. Taking an edge at $v$ gives precisely this upper bound, improved by a further two if the other endpoint is in $X$. Write $N$ for the current free neighbors of $v$. Then
```math
\begin{aligned}
 Q(X)&\le d(X)-2m+|N\cap X|+5-t_v-a+j\\
 &\le \binom m2-2m+2,\\
 Q(X)&\le d(X\cup\{v\})+5-2m-a+j\le14-2m.
\end{aligned}
```
For the first line add $v$ to the present set, using the current free edges. For the last line use the original set, crediting at least one per red move at $v$. Also $Q(\varnothing)=5-t_v-a\le0$, and $Q(X)>0$ requires $X$ to meet $N$ by the estimate without $v$. The bounds show that a positive value is at most two and requires $m=5$ or $6$.

## Hitting all positive sets

The function $Q$ is supermodular, being an induced edge count plus a linear function and a constant on the current board. If its maximum is nonpositive take any edge at $v$. If the maximum is one, its maximizers have a smallest member by intersection. Take an edge at $v$ into that member.

Otherwise let $C$ be the smallest maximizer with $Q(C)=2$. For every $X$ with $Q(X)>0$, supermodularity gives $Q(X\cap C)\ge Q(X)$. If $|C|=5$, $C$ itself is contained in every positive set. Again take an edge into it.

Suppose $|C|=6$. Equality in the last bound on $Q$ forces $j=2$, $a=1$, and no red move meeting $C$. Indeed each red move meeting $C$ would either give an additional decrease away from $v$ or give a decrease of three instead of one at $v$. Put $h=|N\cap C|$. The first bound implies $d(C)+h\ge12$, hence $h\ge4$ and $d(C)\ge6$. Using the initial internal degrees,
```math
 \sum_{x\in C}(\deg_C(x)-t_x)=2d(C)+\sum_{x\in C}t_x\ge18.
```
Each term is at most four, so some $x\in C\cap N$ has $\deg_C(x)-t_x\ge3$. Otherwise the sum would be at most $2h+4(6-h)\le16$.

Removing this $x$ from $C$ decreases $Q$ by at least two. Indeed the original deficiency on $`C\cup\{v\}`$ decreases by $\deg_C(x)+1-t_x$, offset by two from lowering the targets outside $v$. No red contribution changes and the number of blue moves meeting the set can only decrease. Thus $`Q(C\setminus\{x\})\le0`$. Every positive set contains $x$, since its intersection with $C$ is positive and has size at least five. Take $vx$.

In every case the chosen red move restores Hall. Alice can now meet all the targets, proving the claim about a last attack.

## Using a path

A score at least three gives the attack immediately. On an edge between scores of two, play that edge. Bob's reply misses at least one endpoint, and the attack applies after one round.

Take a shortest path between any two vertices of score two in the positive graph. If it has length two, open from one endpoint to the middle. If Bob misses that endpoint attack there. Otherwise his reply misses both the middle and the other endpoint, since the endpoints are nonadjacent. Take the second path edge. At least one of its ends has now avoided both blue replies and satisfies the attack conditions.

Finally on a shortest path of length three take the middle edge first. There are no chords, so Bob's reply misses both ends of at least one of the two outer edges. Take that edge and again use the attack at whichever end is missed by the second reply. This proves the theorem.
