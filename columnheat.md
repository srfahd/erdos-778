# Repeated even columns and the sign of the scores

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Take $k$ labels, where $k$ is positive and even. Give them integer
scores $d_i$ of a common parity and sum zero. In each column there
is one move at every label. Alice starts, taking a move and adding
one to its score, and Bob takes a move and subtracts one. Alternate
until the column is full before starting another. This is the game
of fresh rows on an even exterior if Bob must answer in the same
row. Use $F=\max d+\min d$ as in [the degree game](degree.md).

Say the sign is **red** if the list of scores in decreasing order
is lexicographically greater than the decreasing list of their
negatives. Define blue and equality likewise. In particular $F>0$
implies red. Red can also occur with $F=0$.

**Theorem.** A deterministic iteration decides whether Alice can
force red at each specified horizon. If she can at some horizon,
she can force $F>0$ for every sufficiently long game. Otherwise
Bob can keep $F\le0$ at the end of every column. In both conclusions
the strategy of each successful player is to take a remaining label
of largest absolute score, using the scores at the start of the
column. Alice breaks ties in favor of a negative score. Bob may
break ties arbitrarily.

## Iteration

For $j\ge2$ of the common parity put
```math
 H_j=\sum_{|d_i|\ge j}\operatorname{sgn}(d_i)
                    \left(1+\frac{|d_i|-j}{2}\right).
```
Start with $h=H$ and for each column switch parity by setting
```math
 h'_{j+1}=\left\lceil \frac{h_j+h_{j+2}}2\right\rceil
```
on the same indices $j$. When the new parity is even set $h'_2=0$.
Only finitely many entries are nonzero. Read the sign from the
largest nonzero index, with all zeros giving equality. Alice can
force red exactly when the iteration reads red.

Indeed, the sign of the scores is the sign of the excess of
positive over negative scores at the highest absolute value
where this count differs. At this index $H$ is that same excess
and all higher entries vanish. A difference only at magnitude one
is impossible by the zero total. When scores are even we have
$H_2=\sum_i d_i/2=0$.

For a real column write $U_j$ for red count minus blue count on
the labels with old absolute score at least $j$. Directly, the
new vector satisfies
```math
 2H'_{j+1}=H_j+H_{j+2}+U_j .
```
Each label in the set contributes one more for red or one less
for blue than the sum of its two old contributions. Those outside
give zero throughout. Greedy Alice guarantees $U_j\ge0$ for every
$j$. Greedy Bob guarantees $U_j\le1$ for every $j$ since he can
answer there unless Alice just took the last member. Thus $H'$
is respectively at least or at most the rounded iteration on $H$.
This iteration is monotone in each coordinate, so after any number
of columns Alice can guarantee $H\ge h$ and Bob can guarantee
$H\le h$ with their respective strategies. This proves the
finite-horizon assertion about the sign.

## A stopping bound

Let $v_j=\max(0,-h_j)$ and set $E=\sum_j v_j^2$. If some $v_j$
is positive, then $E$ drops by at least one. Indeed
```math
  (v'_{j+1})^2 \le \left(\frac{v_j+v_{j+2}}2\right)^2
                  \le \frac{v_j^2+v_{j+2}^2}{2}.
```
The second inequality is strict at the last positive $v_j$.
Sum and use integrality. Thus in at most the initial $E$ columns
all entries are nonnegative. At that point the vector is either
zero forever or red.

A second bound is $(1+\lfloor\log_2\max_j v_j\rfloor)\sum_j v_j$
using the initial values when $E>0$. The sum cannot increase and
decreases strictly if any $v_j$ is odd. This follows by rounding
down $(v_j+v_{j+2})/2$, using the last odd $v_j$. During a run
without decrease, the last positive $v_j$ moves one index to the
right and halves at each step. The maximum never grows, so the
indicated block length forces a decrease unless the sum is already
zero.

## From red to positive comparison

Whenever $h$ reads red at index $j$, the next vector reads red
at $j+1$. The actual vector under greedy Alice therefore also
stays red. Its own last nonzero index $a$ increases by at least
one per column, by applying the same one-step argument to $H$.
Define
```math
 L=\sum_{d_i\le-a}\left(1+\frac{-d_i-a}{2}\right).
```
No label can increase its contribution in the next column, and
any contributing label taken by Alice loses at least one.
If $L>0$, there is a negative score at the largest absolute value,
because all magnitudes above $a$ are balanced. Hence Alice's first
move in this column achieves a decrease. If $L=0$, the positive
score at $a$ exceeds every negative magnitude. Thus $F>0$ then
and after every later column.

For a uniform bound, if the initial maximum absolute score is $M$
and the iteration reads red at step $t$, at that point every
absolute score is at most $M+t$. At most
$k\lfloor(M+t+1)/2\rfloor$ further columns suffice for $F>0$.
This establishes the claimed dichotomy without identifying the
earliest strict $F$ horizon.
