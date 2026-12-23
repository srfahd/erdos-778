# Withdrawing groups of vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [withdrawal setting](adaptivecover.md) on $K_n$ with no initial bonuses. A commitment
now specifies disjoint nonempty groups of vertices, each to have
nonpositive final score sum, leaving at most
$k=o(\sqrt{n/\log n})$ vertices outside. Require Bob to guarantee his
win in the degree comparison as well. This permits, for example,
changing the matching within each specified group during subsequent
play. We give two obstructions with different Alice strategies.

## Odd groups require a quadratic number of moves

Alice can ensure the following. If Bob commits and $g$ of the groups
have odd size, then the number of moves made by commitment is at least
```math
g^2/2-o(n^2).
```
There is no bound required on the group sizes. Moreover when $n$ is
even, along this play only $o(n)$ odd groups can be committed at any
time, including at the end of the game.

Alice uses the [exponential potential](adaptivecover.md) from the start
with $B=\sqrt{2n\log n}$. The current score at every complete round
is greater than $-B$, since the potential remains below one and the
factor from remaining incidences is at least one. The same holds at
the end of the game. At any complete round where Bob can still
guarantee his win, the current maximum is less than $3B$ by the
necessary score bound in that proof. At a terminal win for Bob the
maximum is less than $B$.

Consider the commitment, allowing one extra blue move if needed to
reach a complete round. Each group's current sum must be nonpositive.
Indeed Alice can always preserve the current sum on any one group
by taking an edge of largest remaining incidence there on each turn.
Thus the number of groups with strictly negative current sum is at most
$3kB=o(n)$, using integrality, nonnegative total score and the bound on
the uncovered vertices.

For any group with current sum zero, the number of free edges internal
to the group is even. Otherwise Alice can take internal edges as long
as possible, gaining two on each. Even if Bob also takes internal edges
whenever possible, the last such red move in a maximal alternating
run has no possible two-unit blue reply. More generally, if any reply
fails to cancel a two-unit gain, Alice can preserve the resulting strict
increase by continuing greedily. The same argument applies to the union
of any two zero-sum groups because Bob's guarantees also cover its sum.

It follows by subtraction that between any two odd groups of current
sum zero the number of free edges is even. Initially it was odd, so at
least one such edge has been played. Taking one edge for each distinct
pair of such groups proves the lower bound. If commitment occurs at
the last red move itself, the edge count bound holds directly.

When $n$ is even, every final vertex score is odd. An odd group must then
finish at most at minus one. Continuing Alice's potential rule to the
end, the final sum outside the groups is at most $kB$, so at most $kB$
odd groups are possible.

## Bounded groups with odd internal edge counts

Fix an integer $b\ge2$ and now require every group to have size at most
$b$. Alice has a strategy under which, if $g$ groups have size two or
three modulo four, commitment requires at least
```math
\frac{n\sqrt{2g}}{b-1}-o(n^{3/2})
```
moves. This recovers the [bound for pairs](coverconstant.md) when
$b=2$ and all groups are pairs.

Use the same strategy and notation as in the bound for pairs. It
suffices to consider $r\le n^{3/2}$ complete rounds at or just after
commitment since $g\le n/2$. We describe the changes to the proof.

Any guaranteed group has nonpositive current score sum. If that sum
is zero the number of free internal edges is even by the argument
above. Let $J$ consist of all uncovered vertices and the groups
meeting $C\cup H$ in the earlier notation. Let $q$ count groups
meeting $H$ and disjoint from $C$. Each such group has current sum
at most $-L+b(P+c_0)$. Thus
```math
q(L-b(P+c_0))\le k(L+h'+c_0+2B),\qquad
h'\le bc_0+bq+k .
```
As $b$ is fixed, this gives $h'=O(\sqrt n)$ and $q=o(\sqrt n)$.
Hence $|J|\le bc_0+o(\sqrt n)$, and the total deficit of the groups
is $o(n)$. In the complement of $J$ no played edge is red. All but
$o(n)$ of the $g$ specified groups lie entirely there with current sum
zero. Each originally had an odd number of internal edges, and therefore
already has a blue edge. Consequently $b_J\ge g-o(n)$ by the same
cut calculation.

For the $c$ completed centres $Z$, put $a=|J\setminus Z|$. The row
potential and contact estimates are unchanged, with the replacement
$a\le (b-1)c+o(\sqrt n)$. The final estimate for the cut becomes
```math
\begin{aligned}
g-o(n)&\le b_J\\ &\le \binom a2+c(r-cn/2)/n+o(n)\\ &\le \tfrac12 b(b-2)c^2+cr/n+o(n)\\ &\le 2(b-1)^2r^2/n^2+o(n),
\end{aligned}
```
where $c\le 2r/n+O(1)$. This proves the claimed bound in moves.

The restriction on group sizes in this argument reflects a genuine
distinction. If all vertices are grouped in parts of size divisible
by four, every set of edges inside one group or between two groups
has even size. Pairing within each such set guarantees exact zero
group sums from the start, without necessarily winning the comparison
on individual vertices.
