# Locating the extreme degrees on irregular graphs

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Consider the maximum-degree game of [Erdős 778(iii)](https://www.erdosproblems.com/778) on a finite simple graph $G$ with at least one edge. Alice opens in red, the players alternate taking one free edge each, and Bob wins ties. Write $\Delta$ for the maximum degree of $G$. The [one-edge simulation](steal.md) gives the following refinement of the [one-point bound of Cambie and Provoost, Proposition 1](https://arxiv.org/abs/2505.03497).

**Theorem.** Bob can ensure that if Alice wins, she wins by exactly one. Let $e$ be the first red edge. If $\Delta$ is even or some vertex of degree $\Delta$ lies outside $e$, then in such a win Alice's maximum degree is attained at a unique vertex, one endpoint of $e$. The other endpoint attains Bob's maximum degree.

In particular the location and uniqueness conclusions hold for every opening if at least three vertices have maximum degree, or if two nonadjacent vertices have maximum degree.

## Comparing the degrees directly

If Bob wins the game, use his winning strategy. Otherwise simulate a strict first-player win in blue, omitting the real red opening $e$. The simulation starts on all of $G$. At each blue turn, if the requested edge is already occupied in real play, Bob takes any free edge instead. Each real red move after $e$ is fed to the simulation. The simulation always has one extra free edge, initially $e$, replaced by Bob's spare whenever the simulated strategy takes the current extra edge.

When the real board fills, the simulation has just one edge $h$ left. For an odd number of edges the simulated blue player takes it. For an even number the simulated red player takes it. Thus the real red set is obtained from the simulated red set by adding $e$ in the odd case, or by deleting $h$ and adding $e$ in the even case. This includes $h=e$.

Let $R,B$ be the real maximum red and blue degrees, and $R^\ast,B^\ast$ the simulated ones. The simulated first player wins strictly, so $R^\ast+1\le B^\ast$. A vertex gains at most one red incidence and loses at most one blue incidence when passing from the simulation to the real board. If Alice wins, then

```math
B+1\le R\le R^\ast+1\le B^\ast\le B+1.
```

All inequalities are equalities. Every real red maximizer gained one red incidence and was a simulated red maximizer. Every simulated blue maximizer lost one blue incidence and is a real blue maximizer. Thus both of these nonempty sets lie among the endpoints of $e$.

Suppose they share a vertex $v$. It attains both real maxima, so
```math
\deg_G(v)=R+B=2R-1.
```
Every vertex has degree at most $R+B$, hence $\Delta=2R-1$. Moreover every vertex of degree $\Delta$ attains both real maxima, so all such vertices lie in $e$. This requires the exception in the theorem, though the exception alone need not force an overlap. In fact the intersection is exactly the set of vertices of degree $2R-1$. Otherwise the two sets are disjoint, and each consists of a different endpoint of $e$.

## Two plays of the same strategy

Suppose a winning strategy $S$ of Alice opens with $e=xy$ and the exception above does not apply. Play $S$ on both boards, exchanging the colors in the simulation. The simulated first blue edge is $e$, so Bob's first real reply can be any prescribed free edge. Both copies of $S$ win. By the disjointness just proved, the two plays of $S$ have unique red maximizers at opposite endpoints of $e$. Their maximum red degrees agree because $R=B^\ast$. In each play the other endpoint attains the blue maximum.

This also restricts winning openings. In the nonexceptional case every vertex has degree at most $2R-2$, as equality at $2R-1$ would force an overlap. Both endpoints must have degree at least $R$, hence at least $\lceil\Delta/2\rceil+1$. If there are evenly many edges, $h$ must be disjoint from $e$. Its endpoints have real red degree at most $R-2$ because the simulated red degree there is one higher and at most $R-1$. Their real blue degrees are at most $R-1$, so both have total degree at most $2R-3$.

## Why the exceptions matter

Both examples work for every integer $k\ge1$.

* On the star $K_{1,2k+1}$ Alice always wins by $k+1$ to $k$. The center is her unique maximizer in every play, so the two plays with opposite maximizers need not exist.
* Join $x$ and $y$ and give each of them $2k$ private leaves. Alice opens with $xy$. At each center she partitions the private edges into pairs and responds to every blue choice with its mate. Each center finishes with red degree $k+1$ and blue degree $k$. Thus Alice forces a win with **two** red maximizers, and Bob cannot guarantee uniqueness.

## Check on small graphs

Run `python3 -B irregular.py` with assertions enabled. The [script](irregular.py) checks 6,274 instances through order five where real red and simulated blue each win strictly. It considers all possible final extra edges in the comparison. The counts concern colorings, irrespective of how either player might play.
