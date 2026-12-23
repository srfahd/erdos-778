# Pressure at a singleton

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the notation and hypotheses of [the score-two link test](pressure.md), except that $`T_1=\{x\}`$ is a singleton. Keep $|T_2|\ge2$. The conclusion is unchanged. For every vertex $v\in O$ of initial score two adjacent to $x$, a strict second-player strategy must answer $vx$ with $vz$ for some $z\in P$ belonging to a tight set avoiding $v$.

## The forced response

Here $t_x=-1$ and $b_x\ge2$ by $U_x=(l_x+s_x)/2=b_x-2\ge0$. Every other slack is nonnegative. The proof that the blue move must meet $v$ still applies. In the Hall test on a set $X$ of $m$ other still demanded vertices, we need $d(X)\le m-1$. This holds for $m\ge3$, and also for $m=2$ since no such set can contain the smallest maximizer $K$ on $Y$. For $m=1$ the only exception is $`\{x\}`$, where we have an extra unit to subtract from the upper bound on the new deficiency because the opening red has already met $x$.

Suppose Bob's reply $vz$ violates the conclusion. As in that proof, Alice has a red edge $uw$ of $T_2$ giving a Hall assignment. The arguments through (2) there apply without change. In particular $a+\eta\le1$ and there are two heads $C$ accounting for all assigned reds after the two initial reds and, if $a+\eta=0$, a wait ending in an offered edge $f$. After that point **every red meets $C$** in the splitting strategy, and the sole final score of minus two lies in $C$. Indeed the single unassigned red must supply the only extra within $C$.

## Equality in the capacity bound

Set $`J=\{x,u,w\}`$. By (2) of [the link test](pressure.md#capacity-on-the-original-graph),
```math
  2p+2k-6\ \le\
  \sum_{i\in C}\left(\deg_A(i)-t_i-2\mathbf1_{i\in J}\right)
   \ \le\ 2p+2\min(2,k-3)-2\eta.
```
In fact a vertex of $P$ contributes at most $p-\eta$, since its slack covers the links to $K$. A vertex of $K$ contributes at most $p+2-\eta$ before subtracting two on $J$. There are just $k-3$ vertices of $K$ outside $J$.

Thus $3\le k\le5$, $\eta=0$, equality holds throughout and $K\setminus J\subseteq C$. Each head in $C$ is adjacent to every other vertex in $O$. Indeed equality in the first capacity estimate gives all neighbors outside $A$, and the individual upper bounds require all possible neighbors in $A\cap O$. For a head of $P$ equality also gives $t_i=\deg_K(i)$.

### If $a=0$

Equality in (1) of the link test forces $f$ to avoid $C$, since both its demand credits must count outside $C$. At the start of the wait the set of heads therefore consists of $C$ and the endpoints of $f$, the latter having demand one each. **Both heads of $C$ still demand at least two** at the start of the wait. Indeed for a head in $K$ we have $b_i=(n-k+1)/2$ before the opening, and for one in $P$ we have $b_i=(n-k-1)/2$. Here $n=r\ge8$. For $k\le4$ a head in $K$ has received at most one credit, and one in $P$ has received none. For $k=5$ both heads are in $K\setminus J$, with no credit.

Both endpoints of $f$ must receive one further red incidence after $f$, since no extra was supplied there during the wait and neither is the final defect. Thus each has a link to $C$ still free just after $f$. But at the opportunity when Alice chose $f$ she could instead choose one of those links. Indeed all ends of either free link still had their full lists before the triggering blue move. If that move was assigned, choose the link at its head, an endpoint of $f$. Otherwise either link works. This alternative opportunity exhausts only one of the original four heads, contradicting the same count of extras that gave $|C|\le2$.

### If $a=1$

Now $x\in C$ since $b_x\ge2$. This rules out $k=5$. For $k=4$ the other head must be the one vertex of $T_2$ outside $`\{u,w\}`$. The leaf of $T_2$ on the red edge $uw$ has met exactly its demand, but it has no link to either head. This contradicts the required extra red at that leaf.

For $k=3$ the other head must belong to $T_2$. Otherwise both ends of $uw$ have $b_i=1$ and $U_i=0$. A light outcome with $uw$ blue, possible by [the prescribed blue opening](twoactive.md), would have two negative coordinates. Thus one end is a head and the other needs an extra red, with neither a free link to that head nor a link to $x$. This again contradicts the splitting outcome.
