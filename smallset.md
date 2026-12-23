# Quadratic delay before almost all vertices can be paired

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](https://www.erdosproblems.com/778) Alice and Bob alternate claiming edges on $K_n$, Alice first. Scores are red degree minus blue degree. A commitment specifies disjoint pairs covering all but at most $k$ vertices. Bob must guarantee a nonpositive final score sum on **each** specified pair against every continuation. He may use the entire history to choose the pairs and arbitrary adaptive replies afterwards. His choices need only satisfy these guarantees. We do not even require that he win the degree game.

**Theorem.** For fixed $k$, Alice can prevent a commitment for a quadratic number of moves. More precisely choose integers $1\le d<p\le n$ such that
```math
 2p+(2d-1)k<n.
```
Then Alice can prevent a commitment throughout the first $\lfloor pd/2\rfloor$ moves. This also applies if each vertex has an arbitrary nonnegative initial bonus included in its scores.

With the longer strategy below, for $2\le k=o(n)$ the number of moves needed in the worst case is at least
```math
 (1-o(1))\frac{n^2}{16k}.
```
For $k=1$ the lower bound is $(1-o(1))n^2/18$, and for $k=0$ it is $(1-o(1))n^2/8$. When $k$ and $n$ have different parity, decrease $k$ by one since the number of paired vertices is even. For odd $n$ a commitment with $k=0$ is impossible. These are lower bounds on the time for a particular type of strategy. They do not say who wins an unrestricted game.

## A necessary condition at an Alice turn

We can discard all bonuses for this proof. A strategy guaranteeing each pair sum with bonuses still guarantees it without them by simulating the original scores. Work at the end of a complete round, so the scores sum to zero. Write $P$ for a set containing both endpoints of every red move so far and suppose the current maximum red degree is at most $d$.

Every guaranteed pair has current sum at most zero. Alice could choose a free edge of greatest incidence with that pair on every turn, so her gain in each round is at least Bob's deduction. Moreover a pair with its internal edge still free must have current sum at most minus one. Alice can take that edge for a gain of two while Bob can deduct at most one on his reply. The tests apply separately to each guaranteed pair.

**Every guaranteed pair disjoint from $P$ has current sum at most minus one.** Indeed either the internal edge is free or it is blue, and in the latter case the score sum is already at most minus two. Neither vertex has any red incidence.

Let $j$ vertices be uncovered. There are at least $(n-j)/2-|P|$ pairs disjoint from $P$. More precisely if $i$ of the uncovered vertices lie in $P$, there are at least $(n-j)/2-|P|+i$ such pairs. Only these $i$ uncovered vertices can have positive score and each contributes at most $d$. Since the total deficit of the pairs must be offset by the uncovered vertices, we obtain
```math
 (n-j)/2-|P|+i\le id,\qquad
 n\le 2|P|+j+2i(d-1)\le 2|P|+(2d-1)j .
```

## Alice's strategy

Take a graph on $p$ vertices of maximum degree at most $d$ with $M=\lfloor pd/2\rfloor$ edges. For existence take $M$ edges minimizing the sum of the squares of the degrees. Two degrees differing by at least two permit moving an edge from the higher vertex to the lower one with its other endpoint unchanged, a contradiction. Hence the maximum is at most the ceiling of the average, which is at most $d$.

On each of her first $\lceil M/2\rceil$ turns Alice takes any available edge of this graph. One exists because fewer than $M$ moves have been made before each such turn. At the end of each of these rounds the necessary condition fails for every $j\le k$. There are enough moves to finish the rounds since $p<n/2$. A commitment with Bob next would still hold after his prescribed reply, so these exclusions prove the theorem.

For $k=0$ take $p=\lfloor(n-1)/2\rfloor$ and $d=p-1$. This gives the asserted bound.

## A longer strategy

Assume in addition $2d\le p-1$. Use $p$ vertices as above, but now start with a $2d$-regular graph on them, for instance the graph joining each label modulo $p$ to the next $d$ and previous $d$ labels. Play a virtual game on its $pd$ edges to obtain many actual red moves without exceeding the earlier cap $d$.

For each vertex let $\delta_v$ be its **virtual blue degree minus virtual red degree**. With $x_+=\max(x,0)$ put
```math
 \Phi=\sum_v(\delta_v)_+^2 .
```
Alice chooses a free virtual edge maximizing the sum of the two positive parts at its ends. Every virtual round increases $\Phi$ by at most four. Indeed changing $x$ by a unit $h$ increases its term by at most $2hx_++1$. The blue edge was available before the red choice, and neither of its endpoint weights could have increased during that choice. Thus the linear terms together are nonpositive. An unpaired final red cannot increase the potential.

Play a proposed virtual red edge on the real board if both real red degrees are below $d$. Record the actual blue reply in the virtual game if possible, otherwise any free virtual move. If the proposed red edge would exceed the real cap, play it only virtually, giving Blue any available virtual reply and leaving the real game at an Alice turn. Stop when the virtual board fills, allowing the last real blue answer if necessary. Every actual move within the graph before the next proposal has been occupied virtually. Thus each proposed red edge is free on the real board. The order and color in which already occupied edges appear in the simulation need not agree with the real game.

At completion $\Phi\le2pd$ and $\sum_v\delta_v$ is zero or minus two. Thus
```math
 \sum_v(-\delta_v)_+\le 2+\sum_v(\delta_v)_+\le 2+p\sqrt{2d}.
```
Charge each omitted move to one endpoint where the real cap was already reached. It had at least $d$ previous virtual reds, so with $R_v$ the final virtual red degree the number omitted is at most
```math
 \sum_v(R_v-d)_+=\tfrac12\sum_v(-\delta_v)_+.
```
Hence the necessary condition fails throughout at least $pd-p\sqrt{2d}-2$ real moves, counting a blue reply after each actual red. None of these rounds can be cut short by the end of the real board since $p<n/2$.

For $2\le k=o(n)$ take $p=\lfloor n/4\rfloor$ and $d=\lfloor n/(4k)\rfloor-1$. For $k=1$ take $p=\lfloor n/3\rfloor$ and $d=\lfloor n/6\rfloor-1$. These parameters satisfy the requirements for all sufficiently large $n$. In both ranges $d$ tends to infinity, giving the stated constants.

The argument strengthens the [earlier superlinear obstruction](adaptivecover.md) for a fixed number of uncovered vertices. Restricting **both** endpoints of every early red move allows a direct count. A strategy that only chooses a cover of the completed score vector is not subject to any earlier commitment.

## Checks

Run `python3 -B smallset.py` with assertions enabled. The [script](smallset.py) verifies the parameters and graph construction on small orders. It also checks the necessary condition by enumerating pairings in small positions and calculating the best one-pair guarantee directly from the sorted incidences of free edges. The longer strategy is checked in 54 sample games with 117 virtual red moves omitted in total. The proof does not depend on these tests.
