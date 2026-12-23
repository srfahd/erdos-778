# A single strategy for the fourth-root lower bound

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the moves of [Erdős 778(iii)](https://www.erdosproblems.com/778)
on $K_n$. Alice opens in red. Write $b_i$ for the current blue
degree minus the current red degree at vertex $i$.

**Theorem.** For every $n$ Bob has one strategy that guarantees
```math
                  \max_i b_i\ge t^{1/4}/1000
```
immediately after **every** blue move $t$. There is no prescribed
horizon. This is a uniform version of [the lower bound for a
specified time](clocklower.md). It concerns a single maximum and
does not decide which color has larger maximum degree.

## Maintaining a nonzero vector

Bob can always keep the vector nonzero after his moves. Whenever
he has at least two options, at most one leaves the zero vector.
If the game ends in blue, take care on his turn with three edges
remaining. If some completion would give zero, take the edge that
is red in this completion. Either ending exchanges two distinct
edges and so is nonzero. This move itself leaves a nonzero vector
as well. Indeed if the old red edge is $e$ and the two old blue
edges are $f,g$, the new vector just after taking $e$ is
$2\mathbf1_e-\mathbf1_f-\mathbf1_g$, which cannot vanish. If no
zero completion exists, just avoid zero on the current move.

After every blue move the scores sum to zero. A nonzero vector
therefore gives a positive maximum. This proves the theorem when
$n<224$. Now suppose $n\ge224$.

## Growing the set of vertices

Use successive disjoint groups of sizes
```math
                 r=16,32,64,\ldots
```
up to the last group keeping the total size at most $n/2$.
All blue moves during a stage will be within that stage's group.
The vertices of a new group will be chosen when its stage starts.
For a set $U$ write $P(U)=\sum_{i\in U} b_i^+$, the sum of positive
parts. We establish the invariant
```math
                 P(U)\ge r^{3/2}/80
```
at the end of each stage, where $U$ is the union of groups used
so far, including this group of size $r$.

For the first group take any sixteen vertices and play 59 rounds.
At every blue turn at least three edges in the group are free.
Choose one avoiding the zero vector. Positive entries can occur
only in this group, so $P(U)\ge1\ge16^{3/2}/80$ at the end of
the stage. The required maximum bound also holds during it.

For a later stage let $U_0$ be the old union and $P=P(U_0)$
just before the stage. Outside $U_0$ every score is nonpositive
and the sum of the deficits there is at most $P$. Select $r$
unused vertices $V$ of smallest total deficit $D$. Since at
least $2r$ vertices were unused, $D\le P/2$.

Put $U=U_0\cup V$. At every complete round during this stage
we have
```math
                     P(U)\ge P-D\ge P/2 .
```
Indeed if red has used $k$ incidences at $U_0$ in this stage,
then $P(U_0)\ge P-k$. The ordinary signed sum on $V$ is at
least $k-D$, since every blue move supplied two incidences in
$V$ and red used at least $k$ incidences outside $V$. Adding
the two bounds proves the claim without any restriction on red.

## Restoring the invariant

Let $m$ count the edges free inside $V$ at the start of the
stage. Play $T=\lfloor m/2\rfloor$ rounds. There are always
enough legal blue choices there. If $D\ge r^{3/2}/80$, play
arbitrarily inside $V$. The previous bound gives $P(U)\ge
P-D\ge D$, as required.

Otherwise all edges already taken inside $V$ are red, and their
number is at most $D/2<r^2/800$ since $r\ge32$. Consequently
```math
      m\ge0.48r^2,\qquad 2T-2\ge0.47r^2 .
```
On the initially free graph inside $V$ use the
[quartic strategy](quartic.md) as second player, simulating a
red move on any available edge whenever the actual red move is
not available there. As in [the prescribed-time proof](clocklower.md),
every real red move inside the group in this stage belongs to the
simulated red set, while all blue moves are identical.

For clarity, count only the $T-1$ complete blue-red rounds from
the first blue through the last red. Put $d_i$ for the simulated
balances on just these rounds and $j_i$ for the number of counted
incidences at $i$. Use $r-1$ as the degree bound. Then
```math
  2T-2\le
  \sum_{i\in V}\left((1+j_i/(r-1))d_i^2-d_i^4/(6(r-1))\right)
  \le \frac83\sqrt{r-1}\sum_{i\in V}|d_i| .
```
The first inequality is the round gain of two. The second uses
$2y-y^3/6\le8/3$ for $y\ge0$. Since $\sum_i d_i=0$, the positive
sum on those rounds is at least $3(2T-2)/(16\sqrt{r-1})$. The
omitted initial red can lower it by at most two and the final
blue cannot lower it.

Let $k'$ count the actual red moves of this stage outside the
group, including moves with one end in it. For the real increments
on $V$ starting from zero, the positive sum is at least $k'$ by
the ordinary signed sum there. It is also at least the simulated
positive sum minus $k'$, because the missing red incidences inside
$V$ only help. Averaging, and then restoring the original deficits
of $V$, gives
```math
 \begin{aligned}
 P(U)&\ge \frac{3(2T-2)}{32\sqrt{r-1}}-1-D\\      &\ge r^{3/2}/40-D\ \ge r^{3/2}/80 .
 \end{aligned}
```
Here $3(0.47)/32-32^{-3/2}>1/40$. This proves the invariant.

## Reading off the maximum

During a stage of size $r\ge32$ the elapsed number of blue moves
is at most $\sum_{j\ge0}(r/2^j)^2/4=r^2/3$. The earlier invariant,
the bound $P(U)\ge P/2$ and $|U|<2r$ give
```math
          \max_i b_i\ge \frac{(r/2)^{3/2}}{320r}
          \ \ge\ t^{1/4}/1000 .
```

Write $R$ for the final group size. Then $R\ge64$ and $n<8R$
by maximality. At the end of that stage fix the set of vertices
with positive scores. From then on Bob always takes a free edge
meeting this fixed set in as many endpoints as possible. Every blue
move pays for the **following** red move, so the signed sum on this
set never falls by more than two from its value at the end of the
last stage. Thus the sum is at least $R^{3/2}/80-2\ge R^{3/2}/160$.
The set has fewer than $2R$ vertices and $t^{1/4}<2\sqrt R$ since
$t<n^2/4$. The same lower bound follows to the end of play.

## Illustrations

Run `python3 -B allclock.py`. The [examples](allclock.py) play four
games on 224 vertices, checking every blue turn. They include an
initially occupied edge in a later group and a group starting with
large total deficit. The proof is independent of the examples.
