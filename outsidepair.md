# The price of splitting exterior edges

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](incidence.md) with both strategy hypotheses. Let $K$ be the smallest maximizer among the positive demands at deficiency two, consisting of two trees as in [the two-tree reduction](twotrees.md), including singleton trees. Write $O=V\setminus K$ on the active vertices and $m=e(O)$.

**Theorem.** We have
```math
 m=2\left(n-r+\sum_{i\in O}b_i\right)\ge6.
```
In particular if all positive demands belong to the trees then $n\ge r+3$.

There is also a test entirely on the $m$ exterior moves. Keep just the vertices $i$ incident with these moves and set
```math
 s'_i=s_i+\deg_K(i).
```
On this game Alice playing **second** must be able to guarantee both maximum at least four and maximum plus minimum at least zero. In particular on this game Bob playing **first** cannot guarantee a ceiling of two by any strategy, including a Hall assignment after any opening.

## Counting in a light outcome

Put $k=|K|$. Then $e(K)=k-2$. In a light outcome write $p$ for the number of blue edges within $K$, $q$ for the number of red edges within $O$, and $\delta=1$ if the unique negative vertex lies in $O$, zero otherwise. Counting the red incidences in $O$ gives
```math
 r-(k-2-p)+q=\sum_{i\in O}(b_i+1)-\delta.
```
Also $I(K)=2\sum_K b_i-2$ and $\sum_V b_i=2r+1-n$, proving the formula for $m=2r-I(K)$. Hence
```math
 p+q+\delta=m/2-2.
```
In particular $m\ge4$. Each exterior edge can be red in some light outcome by [the prescribed-edge argument](twoactive.md#reducing-to-a-finite-list), so $m\ge6$.

## An asymmetric projection test

The following stronger test allows leaving two or four exterior moves in the main game. Choose an even subset $S$ of the exterior moves. Call its complement on the full board $R$. Compare two plays on $S$, called I and II.

* In I let Alice follow a fixed second-player strategy on $S$.
* In II let Bob follow a fixed **first**-player strategy on $S$ if $m-|S|\le2$, or a fixed **second**-player strategy if $m-|S|=4$.

Complete both plays by the **same** coloring on $R$ with equal color counts. It is impossible to have strategies as above such that in every such comparison
```math
 \text{heavy in I}\quad\Longrightarrow\quad\text{heavy in II}.
```
Here heavy means strict with minimum at most minus four on the whole board.

Indeed project Bob's strict second-player strategy onto $R$, using strategy I to supply the red moves in $S$. Whenever the strict strategy takes a blue move in $S$, feed it the response from I and continue until it plays in $R$. Both boards are even. When $R$ fills, complete $S$ using the same two strategies. Every play on $R$ against this projected strategy therefore extends to a strict outcome in I. When $m-|S|\le2$ this outcome must be heavy, since $q\ge |S|/2>m/2-2$ rules out light outcomes.

In this case Bob can play first overall using II on $S$ and the projected second-player strategy on $R$. This gives the same coloring of $R$ in the two plays. More explicitly, use [interleaving](connected.md#combining-strategies) and the spare move rule for extra turns. Since both sets are even the result on each is an exact play of its prescribed strategy. Thus II is heavy, impossible.

For $m-|S|=4$, project Alice's second-player strategy preventing a heavy outcome onto $R$ using II to supply the blue moves in $S$. Let this projected red strategy start on $R$, prescribing an exterior red move there and using the [exact spare rule](criticaltime.md#a-prescribed-red-edge). Oppose it by the projected strict strategy. On $R$ this is an exact play of both projected strategies with the chosen red move. Thus I is strict and II is not heavy. But $q\ge |S|/2+1>m/2-2$ forces I to be heavy. This proves the test.

## Applying the test

At vertices affected by $S$, suppose I keeps final scores at least minus two even with all other incident moves blue. Suppose II keeps those scores at most two even with all other moves red. This suffices for the implication. A heavy minimum in I survives outside the affected vertices and covers every affected maximum in II. The ceiling condition may be weakened to **either** this ceiling **or** a strict comparison on the affected vertices under the same all-red allowance. Indeed in the latter case the actual scores on those vertices can only decrease, and their own minimum covers any maximum there.

For $S$ the full exterior, I is automatic by [deficiency subtraction](twotrees.md#separating-the-parts), assigning pairs for all the original red demands in $O$ on exterior moves alone. The weakened condition for II therefore cannot hold, and determinacy gives the asserted second-player strategy for Alice with scores $s'_i$.

A further useful option is to treat some affected vertices as unchanged. At each such vertex require only that the number of incident reds in II be at most that in I. The implication still holds since the minimum in I can occur there but can only decrease. For instance one may split all the moves of $S$ at such a vertex with even degree in $S$. The two strategies need not use the same pairs. On the other affected vertices the sufficient pairing demands are $b_i$ red incidences in I and $\max(0,b_i+s_i)$ blue incidences in II, with the latter credited for an opening in II when available.

