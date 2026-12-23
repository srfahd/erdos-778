# A degree excess of fourth-root order at any prescribed time

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the early degree comparison](movingpeaks.md) in
[Erdős 778(iii)](https://www.erdosproblems.com/778).
Alice starts on $K_n$. Write $b_i$ for blue minus red degree.

**Theorem.** For any positive integer $T$ with
$2T\le\binom n2$, Bob can ensure

```math
                  \max_i b_i\ge T^{1/4}/16
```

immediately after his $T$-th move. His strategy may depend on $T$.
Thus the [upper estimate](movingpeaks.md#a-bound-independent-of-the-order)
is sharp up to a factor of order $\sqrt{\log(4+T)}$. These are
bounds on a single maximum. They do not compare the two maxima.

## Proof

Take the least $r$ with $\binom r2\ge 2T$. Choose any $r$
vertices. Bob simulates the [quartic strategy](quartic.md)
as second player on their clique. For each of Alice's first $T$
moves, feed that edge to the simulation if it is in the clique
and still free there. Otherwise feed any free edge of the
simulation as red. Then play the blue answer there in reality.
This is legal because every actual red edge inside has been
accounted for in the simulated red set, while the two blue sets
coincide throughout. Each round has two moves available by
choice of $r$.

## The quartic estimate at a prescribed time

In the simulation ignore the first red and the last blue.
This leaves $T-1$ complete rounds with blue starting. For each
vertex of the chosen set write $d_i$ for the resulting simulated
blue minus red degree, $j_i$ for the number of counted incidences
there and $D=r-1$. The [quartic proof](quartic.md#a-finite-bound)
gives

```math
      2(T-1)\le\sum_i\left((1+j_i/D)d_i^2-\frac{d_i^4}{6D}\right)
                 \le \frac83\sqrt D\sum_i |d_i|.
```

Indeed each completed round gains at least two, even with
unplayed edges. For the upper bound use $j_i\le D$ and
$2x-x^3/6\le8/3$ for $x=|d_i|/\sqrt D\ge0$, with equality
in the latter at two. Since $\sum_i d_i=0$, the sum of positive
parts is at least $3(T-1)/(8\sqrt D)$.

Let $k$ count Alice's moves through time $T$ that were not inside
the clique. On the chosen set in reality we have

```math
      \sum_i b_i^+\ge \sum_i b_i\ge k,\qquad
      \sum_i b_i^+\ge \sum_i d_i^+-k-2 .
```

Every blue move supplied two incidences and each outside
red move cost at most one. For the second inequality restore
the omitted red move at a cost of at most two. Restoring the
blue move and discarding extra simulated red edges can only
help. The actual outside red moves can cost at most $k$ in total.

Averaging and dividing by $r$ gives

```math
      \max_i b_i\ge\frac{3(T-1)}{16r\sqrt{r-1}}-\frac1r.
```

For $T\ge4096$ we have
$2\sqrt T<r\le2\sqrt T+2\le(65/32)\sqrt T$ and
$\sqrt{r-1}\le(10/7)T^{1/4}$. The bound divided by
$T^{1/4}$ is therefore at least

```math
     \frac3{16}\frac{4095}{4096}\frac{32}{65}\frac7{10}
                         -\frac1{1024}>\frac1{16}.
```

## Small times

For $1\le T<4096$ a maximum of at least one suffices. The
scores sum to zero after each blue turn, so it suffices to
avoid the zero vector. If there are two or more legal choices
on the last blue turn, at most one yields that vector. If
$2T=\binom n2$, then $T\ge2$ and Bob gets a turn with three
edges left. If any coloring of these with two blues and one
red would give zero, take that intended red edge in blue.
Each possible completion exchanges two different edges in
that coloring and changes the scores. Otherwise any move
works. This proves the theorem.
