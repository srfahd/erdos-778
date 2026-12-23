# The column obstruction persists with actual leaf colorings

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the two-copy column game of [the fixed-centre obstruction](obstruction.md).
Each copy starts with its prescribed red edge inside its $k$ centres.
Then the remaining centre edges across both copies are filled alternately,
Blue first. The $m$ columns consist of the $2k$ edges from the two copies
of one leaf to their respective centres, Red first. A sign is $+1$ for
red and $-1$ for blue.

**Proposition.** Fix $k\ge2$. For all sufficiently large $m$ with
$n=k+m\equiv2,3\pmod4$, Red can play the columns so that, for every
Blue response, the two remaining copies of $K_m$ can be colored with
opposite signs edge by edge and both complete boards have the following
properties.

* There is exactly one more red edge than blue.
* The maximum red degree is strictly greater than the maximum blue degree.

These conclusions concern final colorings. They do not impose an order on
claims of the leaf edges or impose local alternation within each copy of
the joined game. The proposition rules out proving a contradiction from
the final score constraints alone even if one uses the actual existence
of opposite colorings and the edge counts in each copy. It makes no claim
of winning the original game.

## Keeping the terminal scores within a fixed bound

Call a centre $p$ in copy $A$ a strong witness if $p+m_A\ge2$ and
$p+m_B\ge4$, using the notation and score convention of the column
obstruction. Allow the same definition with $A,B$ exchanged. A strong
witness remains one if Red always takes it first.

The proof of the obstruction gives either a strong witness or a state
with labels $p\in A$, $y,q\in B$ satisfying $p=y>q$, $p+q=y+q=2$,
every score at least $q$, and $q$ the unique minimum within $B$. In
this latter state Red takes $p$ first and can maintain the conditions
with both $p,y$ rising by one per column until a strong witness $p$
appears. Indeed the only Blue reply preventing Red from taking $q$
second is to take $q$ first, leaving Red free to take $y$.

Put $L=5k+20$. In either case, after at most $L$ more columns Red
can maintain one of the following outcomes indefinitely.

1. Copy $A$ has a strong witness $p\ge L$, up to exchanging copies.
2. Both copies have maximum centre score at least $L$ and
   $F_A,F_B\ge2$.

Here we keep the specific strategy of the preceding paragraph in the
second case. The large scores start positive, since a strong witness
has $2p\ge2$, and the exceptional state has $p=y>q$ with $p+q=2$.

For a prescribed large $m$, first use the bounded waiting rule of the
obstruction on all $2k$ labels, starting from the finitely many possible
interiors. The resulting vectors lie in a fixed finite set independent
of the waiting time. There is thus a common finite time $T$ to force
the preceding outcomes from any of them, including the $L$ extra
columns. Wait exactly $m-T$ columns and then use that forcing strategy.
All terminal centre scores have absolute value at most a constant $D$
depending only on $k$.

## Completing the leaf edges

Write $c_j$ for the sum of signs on the $k$ edges of column $j$ in
copy $A$. The corresponding sum in copy $B$ is $-c_j$. In particular
$|c_j|\le k$. Write $u$ for the sum on the centre edges of $A$.
The sum on its leaf edges must be
```math
\delta=1-u-\sum_j c_j .
```
This integer is congruent to $\binom m2$ modulo two since
$\binom n2$ is odd. Also $2u+\sum_j c_j$ is the sum of the terminal
centre scores in $A$, so $\delta$ is bounded independently of $m$.
Making all leaf signs opposite then gives the correct count in $B$
as well, since the total sign sum across the two boards is two.

For any fixed bound on $|d|$ and all sufficiently large $r$, whenever
$d\equiv\binom r2\pmod2$ we can color $K_r$ with sign sum $d$ and
absolute signed degrees at most three. Choose $(\binom r2+d)/2$ red
edges minimizing the sum of squared red degrees. A difference of at
least two in red degrees permits moving a red edge from the higher
vertex to the lower one, keeping its other endpoint, and strictly
decreasing that sum. Such an endpoint exists by comparing the two
neighbour sets outside the two vertices. Hence signed degrees differ
by at most two and have average $2d/r$, proving the bound.

In outcome 2 use this fact with $r=m$, $d=\delta$. All leaf scores in
either copy have absolute value at most $k+3$. Neither maximum is then
affected and every leaf in each copy has score at least two minus its
copy's centre maximum. Both maxima plus their corresponding minima
are at least two.

In outcome 1 choose any leaf $j$ and give it score $2-p$ in $A$.
This requires sign sum $s=2-p-c_j$ on its $m-1$ edges to other leaves.
It is bounded independently of $m$ and has parity $m-1$, since $p$
has parity $n-1$ and $c_j$ has parity $k$. Color these edges as required.
Apply the previous fact to the remaining $K_{m-1}$ with sign sum
$\delta-s$, which has the correct parity. The other leaf scores in
both copies have absolute value at most $k+4$. In $A$ every score is
at least $2-p$ and the maximum is at least $p$. In $B$ the special
leaf has score $p-2$ while every score is at least $4-p$ by the strong
witness condition and the bound on the other leaves. Again both maxima
plus their corresponding minima are at least two. This is equivalent
to strict victory for red on each board.
