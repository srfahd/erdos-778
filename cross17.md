# Bob has to allow a red majority in a crossing row

Fahd AfwAllah · 22 December 2026 · [AI disclosure](README.md#disclosure)

Use the [single remaining position](single17.md) for Erdős 778(iii), with the following generalization. Four exterior vertices form a completed clique. There is a red triangle on three of them, called positives, and a blue star centered at the fourth vertex $z$. Their signed scores are $1,1,1,-3$. On a core of $m$ other vertices a single red edge has been played. All edges between the two groups are still free. Bob plays next in blue. A **row** consists of the four crossing edges at one core vertex.

**Theorem.** For every $m\ge13$, if Bob guarantees at least two blue edges in every row against all continuations, Alice can win the full game strictly. In particular any winning strategy for Bob in the remaining position at order seventeen must allow some play with a red majority in a row.

This is conditional on the row guarantee alone. Bob can play anywhere, choose thresholds adaptively or use no threshold. No such restriction is part of the actual game. The theorem does not determine its winner.

## 1. Controlling the order of play

If Bob opens in the core, call all rows ordinary. Otherwise call the one row containing his first blue move special and all others ordinary. Write $b$ for the exterior endpoint of that blue move when there is a special row.

When Alice opens a fresh ordinary row Bob must immediately play in it. Otherwise she can take a second edge there and then a third even if Bob now blocks one. When she later takes the second red edge of an ordinary row, Bob must take the last edge of that row at once. Thus Alice can open all ordinary rows first and decide how to complete each after seeing all the initial blue answers. We say an exterior vertex is blocked in a row when Bob's first answer there takes its edge.

If there is a special row, Alice saves it until all ordinary rows are complete. She can take any edge of it except the one at $b$. If Bob answers there, Alice takes the remaining edge. If he plays in the core instead, Alice takes either of the other two row edges and forces him to take the last one. Either way, every row gives zero to its core vertex. At most one blue move has occurred in the core. Either player may have the next move there.

## 2. Forcing a high score with no exterior witness

A positive vertex with $r$ red incidences in the rows finishes at $1+2r-m$. The corresponding formula for $z$ is $-3+2r-m$. We force an exterior maximum at least $m-5$ with the exterior maximum plus minimum strictly positive.

When every ordinary opening was at $z$, Alice can assign her second red incidence in a row to either of two positives. We repeatedly use the following consequence of Hall's marriage theorem. To realize prescribed lower counts on the three positives, it suffices that each has that many available rows and that the sum of the counts is at most the number of ordinary rows. Indeed, any two distinct positives together are available in every row. Apply Hall to separate copies of the requested incidences.

**No special row.** Open all rows at $z$. If a positive was never blocked, take it also in every row. Its score is $m+1$ and the minimum is at least $1-m$. Otherwise each positive is available in at least two rows since both others have been blocked at least once. Give each at least two red incidences. Then $z$ finishes at $m-3$ and every positive at least $5-m$.

**Special row with $b$ positive.** Open all but one ordinary row at $z$.

* If $b$ has never been blocked, open the last ordinary row at $b$ and take $b$ in all earlier rows. In the last ordinary row at least one of the other two positives is available. Take that one and start the special row at the other. Now $b$ reaches $m-1$, each other positive is at least $3-m$, and $z$ is at least $m-7$.
* Otherwise open the last ordinary row at $z$. If some positive has never been blocked in the ordinary rows, it differs from $b$. Take it in all rows, opening the special row there. Its score is $m+1$, the other positives are at least $1-m$ and $z$ is at least $m-5$. If every positive has been blocked, give each at least two ordinary red incidences by Hall and open the special row at $z$. This gives $m-3$ at $z$ and at least $5-m$ on the positives.

**Special row with $b=z$.** Open every ordinary row at $z$. If some positive has never been blocked, take it everywhere as before. Otherwise each positive is available in at least two ordinary rows. At most one is available in only two, since that would require $m-3$ of the $m-1$ blue answers to block it. Assign three red incidences per positive by Hall, except that a positive with only two available rows receives two and is chosen first in the special row. If there is no such positive, start that row at any positive. The final score at $z$ is $m-5$ and every positive is at least $7-m$.

## 3. Actual victory in the full game

Let $u,v$ be the endpoints of the red edge already played in the core. Among the remaining free core edges allocate six distinct edges to each vertex, except that $u,v$ each need only four. Allocate each edge to at most one endpoint. This is possible by Hall. For a set of $s$ vertices with $1\le s<m$ the number of incident free edges is at least
```math
 \frac{s(2m-s-1)}2-2\ \ge\ 6s.
```
For the inequality use concavity in $s$, checking $1$ and $m-1$ at $m\ge13$. For $s=m$ there are at least $`\binom m2-2\ge6m-4`$ edges.

Alice pairs the edges allocated to each vertex. She takes the mate of any blue opening of an untouched pair. If no such reply is required she takes any free edge. This guarantees at least one red edge per pair, whichever player moves next. Hence every core vertex has red degree at least three inside the core, including the original red edge. With the rows split, every core score is at least $7-m$.

The full maximum is at least the exterior maximum, which is at least $m-5$. Every exterior score is strictly larger than the negative of that exterior maximum. Every core score is also strictly larger. Thus the full maximum plus minimum is positive, as required.

## Reproduction

The proof is independent of computation. Run `python3 -B cross17.py` for a separate [finite minimax](cross17.py) at order seventeen. It searches only the row orders of Section 1. It lets Alice postpone every second red decision in the ordinary rows until all first replies have been observed. It checks all possible blue first moves up to the choice of column. Its stronger numerical target in this case is an exterior maximum at least ten, which would require only two red incidences per core vertex.
