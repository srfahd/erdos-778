# Positive total score in a game on complete rows

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In the [maximum-degree game](degree.md), write $d_i$ for red degree minus blue degree. Suppose an exterior of $k$ vertices remains, with $k$ positive and even. For each vertex outside the exterior, the $k$ edges to it form a row. A fresh row has all its edges free. Write $F(d)$ for maximum plus minimum on the exterior.

**Lemma.** Let $d$ be any integer vector of $k$ scores with positive sum. Suppose a succession of fresh rows is played out, Alice first in each, and Bob must always answer in the current row. Alice can force $F>0$ in boundedly many rows, with a bound depending only on $k$ and the largest initial absolute score. She can then maintain this and raise the maximum by one per further row.

The restriction on Bob's replies will be removed below at the price of allowing Alice the alternative of forcing many rows with positive contributions.

## A potential at every height

In each row, use the scores at the start of the row. At each of her turns Alice takes an available vertex with largest absolute score, preferring a negative score in a tie. For integers $j\ge0$ put
```math
 T_j(d)=\sum_i\big((d_i-j)_+-(-d_i-j)_+\big),\qquad (x)_+=\max(x,0).
```
Here $T_0$ is the constant positive sum. For the next vector $d'$ we have, for $j\ge1$,
```math
 T_j(d')\ \ge\ \left\lceil\frac{T_{j-1}(d)+T_{j+1}(d)}2\right\rceil.
```
Indeed, the average of the two possible new contributions of an entry $x$ equals the average of its old contributions at heights $j-1$ and $j+1$. The red choice adds to this average a weight zero for $|x|<j$, one half for $|x|=j$ and one for $|x|>j$. The blue choice subtracts the same weight. Each Alice choice has at least the weight of the following Bob choice. Sum and use integrality.

All $T_j$ become nonnegative in finite time. To see this qualitatively, a negative minimum can persist only at indices both of whose neighbors were minima at the preceding step. The set of minimizing indices is finite while the minimum is negative. Its largest index strictly decreases at every step retaining that minimum. The minimum cannot decrease, so this proves the claim.

For a numerical bound take an integer $B\ge1$ bounding the initial absolute scores. Put
```math
 L=kB(B-1)/2,\qquad
 \tau=\begin{cases}0&L=0,\\L(1+\lfloor\log_2 L\rfloor)&L>0.\end{cases}
```
The negative parts $`a_j=(-T_j)_+`$ have sum at most $L$ initially, $a_0=0$ and $`a'_j\le\lfloor(a_{j-1}+a_{j+1})/2\rfloor`$ for $j\ge1$. Their sum cannot increase. If their nonzero sum stays constant all these averages must be exact, since even before rounding their sum is at most the old sum. The rightmost nonzero entry then advances one index and halves. This can happen at most $\lfloor\log_2 L\rfloor$ times consecutively before the sum drops. Thus all $T_j$ are nonnegative by time $\tau$.

After a further $s$ rows we have $T_j>0$ for every $0\le j\le s$. This follows by induction from the fixed positive boundary $T_0$ and the ceiling in the inequality. In particular the maximum is greater than $s$.

## The negative extreme

Suppose $F\le0$ has held throughout. Then the magnitude $M=-\min_i d_i$ bounds the maximum, so the first red choice in each row is at a minimum. The quantity $M$ can increase by at most one. On an increase of one the number of copies of the new minimum is strictly smaller than the old multiplicity. Indeed only old minima can reach it and Alice has taken one. Hence there cannot be $k$ consecutive such increases. After $t$ rows,
```math
 M\le B+t-\lfloor t/k\rfloor.
```
At $t=k(B+\tau)$ this is at most $t-\tau$, contradicting the preceding strict lower bound on the maximum. This proves the lemma with that many rows. Once $F>0$, opening a row at a maximizing vertex raises the maximum by one and the minimum falls by at most one.

## Arbitrary replies and incomplete rows

**Corollary.** Suppose all remaining moves are crossings, Alice moves first and the current sum of scores on the $k$ exterior vertices is positive. Assume their absolute scores are at most $B$. Fix an integer $b\ge0$. With sufficiently many fresh rows, for a bound depending only on $k,B,b$, Alice can force $F>0$ at the end or more than $b$ rows with positive final contribution. Here a row contribution is the signed sum of its edges. There may be any number of additional partial rows.

Play the fresh rows as in the lemma. Upon obtaining $F>0$, select a maximizing vertex $z$. If its number of free crossings is even, play one more fresh row opening at $z$. If every answer has stayed in its row, then $F>0$ still holds with the same maximizer and an odd number of free edges at $z$.

In that case finish as follows. Pair all remaining free edges at each exterior endpoint, leaving one singleton at each vertex with odd free degree. Alice takes the singleton at $z$ first. Pair up the other singletons arbitrarily, with at most one edge left unpaired. Alice can secure at least one red edge per pair by answering a blue move in an untouched pair with its mate, taking any free edge at other turns. This includes the case in which Bob takes the unpaired edge. Thus $z$ gains at least one and all other scores lose at most one, proving $F>0$.

If instead Bob ever leaves the current row, including the optional last row, Alice keeps taking edges in that row until it is full. She gets strictly more than half of it. Indeed, while she plays the row each blue edge there follows one red edge there, and at least one red edge got no such response. The row is even. This gives a new permanent positive row.

Restart on fresh rows after the last reply in this attempt. There is still a positive exterior sum since every complete round on crossings preserves it. A finite bound follows directly. With $t=k(B+\tau)$ an attempt uses at most $t+1$ fresh rows of Alice's choice. Only in its last row can Bob have played elsewhere, touching at most $k$ other rows. At the restart each absolute score is at most $B+t+2k$, even allowing the extra blue replies in other rows. Use this new bound for the next attempt. Include enough fresh rows to allow $b+1$ attempts by summing $t+1+k$ at the successive bounds. This leaves an available reply even at a departure at the end of the last attempt. More than $b$ departures give the other conclusion.
