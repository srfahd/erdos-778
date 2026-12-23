# A superlinear obstruction to withdrawing almost all vertices

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Consider Erdős 778(iii) on $K_n$. A pair is withdrawn if Bob guarantees
that the sum of its final red-minus-blue scores is nonpositive. This
is a guarantee against every continuation. It need not specify any
particular method of answering on the remaining edges. The choices
of disjoint pairs may depend on the whole history, and earlier
guarantees must persist.

**Theorem.** For any fixed $k$, no winning Bob policy can guarantee
withdrawal of all but at most $k$ vertices within $o(n^{3/2})$ moves.
The result holds for the full game, in all residue classes, and imposes
no score targets on the remaining vertices.

More generally if $k=o(\sqrt{n/\log n})$, the worst-case time to
such a withdrawal is at least
```math
\left(\frac12-o(1)\right)n^{3/2}
```
moves.
This is conditional on both a Bob win and the indicated withdrawals.
Bob could use a different kind of strategy, retain more vertices, or
make the commitment later.

Here is a finite bound. Fix $n\ge4$ and an integer threshold $L\ge1$.
Alice has a strategy so that at the end of any $r$ complete rounds on
this play, if Bob can guarantee a win and also guarantee nonpositive
sums on a fixed set of disjoint pairs leaving at most $k$ vertices
outside, then
```math
(2a+k)^2+4D\ge n,
```
where
```math
h=\lfloor 2r/L\rfloor,\quad
a=h+1+\lfloor 4r/(n-1)\rfloor,\quad
D=k\left(L+h+2\sqrt{2n\log n}\right).
```
All logarithms are natural. A commitment with Bob next still applies
after his next prescribed move, so using complete rounds costs at most
one extra move unless the entire game has ended.

## Concentrating the red edges while controlling negative scores

Write $d_v$ for the current red degree minus blue degree. Alice chooses
a free edge at a vertex with $d_v<-L$ whenever such an edge exists,
choosing the smallest score among vertices with a free incidence.
Call these moves repairs. On other turns she takes a free edge at a
default centre, keeping this same centre for subsequent default turns
until it has no free edge, when she chooses another available centre.
The chosen vertex on either kind of move is the centre of that move.
Count the number of times each vertex is the other endpoint. Whenever
possible choose this other endpoint among those whose count is strictly
below $Q=\lceil4\sqrt n\rceil$. Remaining ties are arbitrary.

Fix a prefix of $r$ complete rounds. Let $H$ be the set of vertices
whose score has been at most $-L$ at any time up to this point. These
vertices each have at least $L$ blue incidences in the prefix, so
$|H|\le h$. Include $H$ and all default centres in $U$. All but
possibly one default centre have exhausted their $n-1$ incidences
out of the $4r$ played incidences, so $|U|\le a$. Every red edge
meets $U$.

We claim every current score is at least $-L-h$. The following
backward count sharpens what one gets by charging all internal moves
of $H$ to a single low vertex.

Write $w_v=-L-d_v$ for a signed deficit. If any deficit ever becomes
positive in the prefix, choose a positive value attained immediately
after a blue move that increased it. Such values include the first
attainment of any positive maximum, even if the vertex is now exhausted.
Start with a set $T$ consisting of that vertex. Trace the rounds
backwards from this move, comparing the mean deficit on $T$ at
successive round boundaries. Every member is available immediately
before the red move of each round being traced. This is true initially,
and every vertex added below was available at the time of addition.

Let $i=|T|$ at the start of a backward step. The mean immediately after
the round exceeds its value before the round by at most
```math
\frac{1+\mathbf1_{\{\text{blue edge inside }T\}}}{i},
```
even ignoring the red move. Use this estimate and stop if all deficits
on $T$ before the round were nonpositive. Otherwise Alice repaired a
vertex of maximum available deficit in this round.

* If the repaired vertex belongs to $T$, the red move pays for the
  first $1/i$ in the estimate, so only the internal blue term is needed.
* If the repaired vertex is outside $T$, charge the full estimate
  and add that vertex to $T$ for the earlier rounds. Before the round
  its deficit was at least the mean on $T$, so enlarging the set does
  not decrease the earlier mean.

The backward procedure must stop since all initial deficits are
negative. All added vertices belong to $H$. If its final size is
$t\le h$, the charges for adding vertices and for stopping total
$\sum_{i=1}^{t}1/i$. Each internal blue edge can be charged only
once. Number the vertices by order of addition in this backward
procedure. An edge whose later endpoint has number $j$ costs at
most $1/j$ and there are at most $j-1$ such edges. Thus the original
deficit was at most
```math
\sum_{i=1}^{t}\frac1i+\sum_{j=2}^{t}\frac{j-1}{j}=t\le |H|\le h.
```
Since only blue moves can increase a deficit, this proves the claim.

## A necessary score bound for winning positions

The following exponential estimate uses the same greedy method as
[the exterior estimate](sparsemirror.md). From a position with Alice
next she can ensure that every score drops by less than
$B=\sqrt{2n\log n}$ over the rest of play. For a vertex with $f_v$
free incidences and current drop $z_v$ since starting this continuation,
put $\lambda=B/n$ and
```math
W_v=\exp(\lambda(z_v-B))(\cosh\lambda)^{f_v}.
```
Initially $\sum W_v<1$ by $f_v<n$ and
$\log\cosh\lambda\le\lambda^2/2$. Alice takes an edge maximizing
the sum of weights of its endpoints. This decreases the total by
that sum times $\tanh\lambda$. No weight increases, so Bob can restore
at most this much. The final total below one gives $z_v<B$ everywhere.

Consequently any position with Bob able to win must satisfy
$\max d_v+\min d_v<2B$ at the end of a complete round. Otherwise this
continuation gives a strictly positive final comparison. Together with
the preceding minimum bound, every current score is at most
$L+h+2B$, and the sum over at most $k$ uncovered vertices
is at most $D$.

## Counting the pairs away from the red centres

At this position a guaranteed pair already has nonpositive score sum.
If its internal edge is free the sum is at most minus one. Indeed
Alice can choose remaining edges in order of greatest incidence with
the pair. No blue move can undo more than the immediately preceding
red gain. Taking a free internal edge gains two while the next blue
edge can cost at most one. These necessary conditions hold separately
for every guaranteed pair.

Let $J$ consist of all uncovered vertices and both members of every
guaranteed pair meeting $U$. Write $j=|J|\le 2a+k$ and let $K$ be
its complement. Write $d_J,d_K$ for the current score sums there.
The total is zero and $K$ consists entirely of guaranteed pairs, so
```math
0\le d_J=-d_K\le D.
```
At most $d_J$ pairs in $K$ have their internal edge free, by the
preceding necessary condition. Every other internal pair edge in $K$
is blue since every red edge meets $U\subseteq J$.

Let $b_J,b_K$ count blue minus red edges wholly within the respective
sets. The cut contributes equally to their score sums, giving
$b_K=b_J+d_J$. Thus
```math
\binom j2+D\ge b_K\ge (n-j)/2-D.
```
Rearranging gives $j^2+4D\ge n$, as required.

## Keeping scores small away from default centres

Assume $r\le n^{3/2}$. Every vertex has served as the other endpoint
of at most
```math
P=Q+8\sqrt n
```
red moves. Indeed, after its first $Q$ uses it can be chosen only
when every available neighbour of the centre has already been used
at least $Q$ times. There are at most $r/Q\le n/4$ such neighbours.
Thus at that time the centre has at least $n-1-n/4\ge n/2$ occupied
incidences. At most $8r/n\le 8\sqrt n$ distinct vertices can reach
this number among the $4r$ occupied incidences. Each can be joined to
the vertex under consideration at most once.

Let $C$ be the set of default centres and $c=|C|$. Every vertex outside
$C$ has score at most $P$. Indeed a repair at that vertex never brings
it above $-L$. Moreover every vertex in $H\setminus C$ has score at most
$-L+P$ by considering only moves since its first visit to a score at
most $-L$.

## Consequence for the deadline

Take $k=o(\sqrt{n/\log n})$. Choose integers $L$ so that
```math
\sqrt{n\log n}=o(L),\qquad L=o(n/(k+1)).
```
For instance take the ceiling of the geometric mean of the two outer
quantities. At the first complete round at or after commitment it
suffices to consider $r\le n^{3/2}$, since longer play already gives
the bound. Thus $c=O(\sqrt n)$ by saturation of previous centres.

Put $h'=|H|$. The proved bounds on the minimum and maximum give the
sharper upper bound
```math
D'=k(L+h'+2B)
```
on the uncovered score sum and hence on the total deficit of the
guaranteed pairs. Let $q$ count pairs meeting $H$ but disjoint from
$C$. Each contributes at least $L-2P$ to this deficit. Also $H$
lies among the uncovered vertices, the at most $c$ pairs meeting
$C$ and the $q$ further pairs. Thus
```math
q(L-2P)\le k(L+h'+2B),\qquad
h'\le 2c+2q+k.
```
Since $P,B=o(L)$ and $k=o(L)$ these inequalities give
$h'\le O(\sqrt n)+o(1)h'$, so $h'=O(\sqrt n)$. Returning to the
first inequality gives $q=o(\sqrt n)$ and $D'=o(n)$.

The same cut estimate with $D'$ now yields
```math
(1-o(1))\sqrt n\le j\le 2c+2q+k=2c+o(\sqrt n).
```
Hence Alice has used at least $(1/2-o(1))\sqrt n$ distinct default
centres. Every edge at the first $c-1$ of them has been played, giving
at least
```math
(c-1)n-\binom c2-1\ge (1/2-o(1))n^{3/2}
```
moves by commitment, allowing one extra move to finish the round.

## Nonnegative initial scores

The same estimates hold on the complete board with arbitrary
nonnegative integer initial scores $x_v$ included in the comparison and in
every pair sum, provided Alice still moves first. This includes the
[marked game](adaptive.md) with a bonus of two at one vertex.

Use the current scores including the bonuses when applying the rule.
A vertex in $H$ still has at least $L$ blue incidences. All initial
deficits are negative and the count of occupied incidences is unchanged. In the cut count let $x_J$ denote the
sum of bonuses in $J$. Then
```math
0\le -d_K\le d_J\le D,
\qquad b_K=b_J+d_J-x_J\le b_J+D.
```
The first inequality chain uses the nonnegative total score, and the
identity uses the cancellation of cut edges in $d_J-d_K$. The number of
remaining free internal edges of pairs in $K$ is still at most $d_J$,
so the same finite bound follows.

For the asymptotic argument every vertex outside $C$ now has score
at most $x_v+P$. The bound $-L+P$ on $H\setminus C$ is unchanged.
Let $X$ be the sum of all bonuses. Thus the $q$ pairs contribute at
least $q(L-2P)-X$ to the total deficit. The deficit itself is at most
$D'-X$ by the total score identity, so $q(L-2P)\le D'$ as before.
This proves the same asymptotic result.

## Small independent checks

Run `python3 -B adaptivecover.py` with assertions enabled. At orders
four and five it enumerates all choices in the rule and all replies
up to the last complete round. It checks the minimum and covering
estimates and tries all disjoint pair families satisfying the two
necessary current-score tests. The other-endpoint limit exceeds the degree at both orders.
The program checks the cut calculation
with the actual value of $d_J$. A state key includes the sets of red
and blue moves, the current default centre, the set of default centres
and the threshold history before adding the present scores. These tests
do not establish the asymptotic estimate, which follows from the proof.

| Order | Threshold | States | Pair families tested | States calling for repair |
|---|---|---|---|---|
| 4 | 1 | 497 | 2717 | 84 |
| 4 | 2 | 269 | 1397 | 0 |
| 5 | 1 | 54756 | 611751 | 8700 |
| 5 | 2 | 26576 | 287711 | 2540 |
