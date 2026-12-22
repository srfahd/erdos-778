# A sublinear bound on the number of protected rows

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [red triangle and blue star position](cross17.md) on $m+4$ vertices, one red core edge taken, Bob next. A row is the four edges from one core vertex to the four exterior vertices. Call a row protected by a particular Bob strategy if the strategy guarantees at least two blue edges there against every legal continuation.

**Theorem.** For $m\ge13$ let $t$ be any nonnegative even integer with
```math
  t\le \frac{m(m-13)}{2m+8}.
```
If Bob protects $m-t$ specified rows, Alice can win strictly. Hence any winning Bob strategy in this position has at least $t+1$ different rows on which a red majority is possible. The plays realizing those majorities need not coincide. The largest admissible even $t$ is $m/2-O(1)$.

For $m=13$ the [stronger finite result](nine17.md) allows four rows to remain unrestricted. The following argument requires no computer verification.

## Proof

Write $s=m-t$. We have $m\ge 2t+13$ and $s\ge13$. Alice uses [Sections 1 and 2 of the all-row proof](cross17.md#1-controlling-the-order-of-play) on the $s$ protected rows. An opening blue move outside these rows counts as an opening in the remaining game. Only a protected row can be special. All forced responses still apply. The $s$ rows end up split two and two. The exterior maximum is at least $s-5$ and the sum of the exterior extremes is positive. Alice now moves if one new blue edge has already been taken outside the protected rows. Otherwise Bob moves next.

Pair the $t$ remaining crossing edges at each exterior vertex among themselves. Use Alice's second-player strategy on the remaining moves, ignoring the original red edge and counting any blue move already made outside the protected rows as the first move. She responds in the same part in which Bob just played. Extra red moves can be handled by the [interleaving rule with colors reversed](adaptive.md#1-a-stronger-game). In particular she can guarantee that none of the four exterior scores drops.

Inside the core, allocate $t+6$ distinct edges to each protected vertex and $t+10$ to each unprotected vertex. Use only incident edges and allocate each edge at most once. Use the complete graph in the simulation. We show Hall's condition. A set of $k$ vertices requires no more than
```math
 (t+6)k+4\min(k,t)
```
edges. The number of incident edges is $k(2m-k-1)/2$. The difference between the supply and this upper bound on demand is concave on each of $[0,t]$ and $[t,m]$. It suffices to check their endpoints. At zero it vanishes. At $t>0$ the inequality is $2m\ge3t+21$, which follows from $m\ge2t+13$. At $m$ the desired inequality is exactly the assumed bound on $t$.

Alice pairs the edges allocated to each vertex. She therefore gets at least $(t+6)/2$ red core edges at each protected vertex and $(t+10)/2$ at each unprotected one. Including a crossing contribution of zero in the first case and at least minus four in the second, she has a signed score of at least $7-s$ at every core vertex.

These scores strictly exceed the negative of the exterior maximum at the end of the protected rows. Every exterior score also strictly exceeds that negative and none has decreased. Alice wins, proving the theorem.

## Improvement for large orders

The Hall argument gives explicit bounds even on small boards. A potential argument gives a stronger asymptotic conclusion. Write
```math
 R_m=\sqrt{2(m-1)\log(m+2)}.
```

**Theorem.** For $m\ge13$, if $13\le s\le m$, $s\equiv m\pmod2$ and $s>9+R_m$, Bob loses with any strategy protecting $s$ rows. Thus on all sufficiently large boards, any winning strategy in this position can protect at most $10+R_m$ rows. In all but $O(\sqrt{m\log m})$ rows there must be a possible red majority. As before each row can have its own witnessing play.

Use the same play on the protected rows and the same pairs on the remaining crossing edges. On the core Alice instead uses this strategy for the player moving second, with Bob first. For a core vertex $v$ give it weight
```math
 w(v)=\frac{\exp(-\lambda d(v))}{(\cosh\lambda)^{j(v)}},
 \qquad
 \lambda=\sqrt{\frac{2\log(m+2)}{m-1}},
```
where $d$ is the signed score from simulated core moves alone and $j$ counts the played edges there incident with $v$. Initially all weights are one. A blue incidence multiplies a weight by $1+\tanh\lambda$ and a red one by $1-\tanh\lambda$.

Alice takes a free core edge maximizing the sum of endpoint weights at each simulated red turn there. The drop in total weight pays for the next blue increase. Indeed each endpoint weight can only decrease in Alice's move, and every edge available to Bob was among Alice's options. The initial blue increase is less than two. Thus the final total weight is less than $m+2$. Each vertex has $j=m-1$ on the completed simulation. Using $\log\cosh\lambda\le\lambda^2/2$, obtained by integrating $\tanh x\le x$ for $x\ge0$, we get
```math
 -d(v)<\frac{\log(m+2)}{\lambda}+\frac{(m-1)\lambda}{2}=R_m.
```
The possible loss of four from crossing edges still gives full core scores greater than $-R_m-4>5-s$. This offsets the exterior maximum in Alice's favor exactly as before. If the number of protected rows has the wrong parity, discard one protected row from the list. This gives the stated upper bound.

Both theorems concern a specified family of positions reached after seven moves. They impose no restriction on the earlier choices available to Bob.
