# Localizing the two extreme degrees to the endpoints of one red edge

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

[Cambie and Provoost, Proposition 1](https://arxiv.org/abs/2505.03497) give the one-point upper bound for the Star game on every graph. Here we locate the extremal vertices using the equality case of a one-edge simulation.

**Theorem.** In [Erdős 778(iii)](https://www.erdosproblems.com/778) on $K_n$, $n\ge3$, Bob can guarantee the following. If Alice wins, her maximum red degree exceeds the maximum blue degree by exactly one. A **unique** vertex attains the maximum red degree. It is an endpoint of Alice's first edge, and the other endpoint attains the maximum blue degree.

More generally Bob may select either of the first two red edges after seeing both. The same guarantee then holds for the selected edge. The choice can depend on the three moves already made. If Alice has a winning strategy on $K_n$, Bob may also prescribe any legal first reply. This last assertion is conditional. The bound by itself does not decide which orders admit a strict win for Alice.

## Playing one move behind

If Bob wins the ordinary game, use his winning strategy. Otherwise Alice has a strict winning strategy. Interchange the colors to give Bob a strict winning strategy as first player in a simulated game. By symmetry of the clique its first edge can be any prescribed edge.

Answer Alice's first move by any free edge $b$. After Alice's second move choose one of the two red edges $e$ to omit. Begin the simulation with blue $b$ followed by the other red edge. It is now Bob's turn in both games, unless the real board is already full.

The free simulated edges are exactly the free real edges and one additional edge $h$, initially $e$. On a blue turn follow the simulated strategy. If it asks for $h$, take any free real edge instead and make that edge the new $h$. Feed each subsequent real red move to the simulation. It is always legal there. The rule preserves the invariant, and the simulated red set is always the real red set minus $e$ until the real board fills.

When the real board fills, the simulation has exactly one move left. Write $R$ for the final real red set and $R^*$ for the final simulated red set. Put $N=\binom n2$.

* If $N$ is odd, Alice made the last real move. Blue plays $h$ in the simulation. Thus $`R^*=R\setminus\{e\}`$, even if $h=e$.
* If $N$ is even, Bob made the last real move. Red plays $h$ in the simulation. Thus $`R^*=(R\setminus\{e\})\cup\{h\}`$. This includes the case $h=e$, when the final colorings coincide.

## Equality at both extremes

For the real and simulated boards write $d$ and $s$ respectively for red degree minus blue degree. Use $F(t)=\max t+\min t$. On a full board this equals twice the difference between the maximum red and maximum blue degrees. The simulated strict win gives $F(s)\le-2$. Denote the endpoint indicator of an edge $a$ by $\mathbf 1_a$. The exact comparison is

```math
d=s+2\mathbf 1_e-2\mathbf 1_{2\mid N}\mathbf 1_h.
```

The scalar indicator is one for even $N$ and zero otherwise. Every coordinate increases by at most two. Hence both the maximum and the minimum increase by at most two. If Alice wins in real play, $F(d)\ge2$, forcing $F(s)=-2$, $F(d)=2$ and equality in **both** increases.

Every real maximizer must therefore be a simulated maximizer whose score rose by two. Likewise every simulated minimizer must be a real minimizer whose score rose by two. The simulated scores are nonconstant, since their sum is zero for even $N$ and minus two for odd $N$, whereas a constant vector with $F(s)=-2$ would sum to $-n$. The two nonempty sets are consequently disjoint. Only the two endpoints of $e$ can have increased by two. Each set consists of one endpoint, proving the theorem. For even $N$ this also forces the final $h$ to be disjoint from $e$.

## Other regular graphs

The conclusion for the **first** red edge extends to every finite simple regular graph with at least three vertices and at least one edge. Use $N$ for its number of edges. If Alice can win, omit her first move and start the simulation immediately. If the simulated first blue edge is the omitted edge, Bob simply uses the replacement rule on that very move. The regular degree replaces $n-1$ in the full-board comparison. The same proof gives the location, uniqueness of the red maximum and margin. If there are at least three edges and the graph is edge-transitive, the choice between the first two red edges and the conditional prescription of Bob's first reply also work, by the same symmetry argument as on the clique.

## Every winning strategy must allow both endpoints

On any of the regular graphs above, if Alice has a winning strategy $S$ opening with $e=xy$, there are **two plays of that very strategy** in which she wins by one with the same value of her maximum degree. In one play $x$ is her unique maximizer and $y$ attains the blue maximum. In the other their roles are reversed. In one of these two plays Bob's first reply can be specified arbitrarily in advance.

Indeed play $S$ in red and use the same strategy with colors reversed in the simulation. This time let the simulated blue opening be $e$ itself. Bob takes his prescribed real reply $b$ and leaves $h=b$ free in the simulation. The same invariant holds from here on. The real red set is the simulated red set together with $e$, and the simulation has the single extra free edge $h$. Both copies of $S$ win, so equality holds throughout the comparison above.

The two red-first plays have signed degree vectors $d$ and $-s$. Their unique maxima are at opposite endpoints of $e$, and their maximum scores are equal since $-\min s=\max s+2=\max d$. Their vectors sum to $2\mathbf 1_e$ for odd $N$, and to $2\mathbf 1_e-2\mathbf 1_h$ for even $N$ with $h$ disjoint from $e$. In particular no winning strategy can commit to one endpoint of the opening edge as a vertex of maximum red degree in every play.

## Finite illustration

Run `python3 -B steal.py` for the [checks](steal.py). Up to order five the script fixes the three initial labels in the first simulation or the two in the second, then tests all later simulated moves and replacements. It separately checks 188,986 final comparisons through order seven with the omitted red edge fixed. In 8,840 comparisons a strict simulated blue win and a strict real red win coexist. These are counts of colorings and possible final extra edges, without any strategic claim that Alice can force them.
