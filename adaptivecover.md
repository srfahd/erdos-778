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
\left(\frac{1}{6\sqrt3}-o(1)\right)\frac{n^{3/2}}{\max(1,k)}
```
moves. For $k=0$ the constant improves to $1/2$.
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
Choices within these rules are arbitrary.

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
\sum_{i=1}^{t}\frac1i+\sum_{j=2}^{t}\frac{j-1}{j}=t\le h.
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

## Consequence for the deadline

Suppose first $1\le k=o(\sqrt{n/\log n})$. Use
$L=\lceil n/(6k)\rceil$. Consider the first complete round at
or after commitment along the specified play. It suffices to consider
$r\le n^{3/2}/k$, since longer play already gives the result. Thus
```math
h=O(\sqrt n),\qquad
a=O(\sqrt n),\qquad D\le n/6+o(n).
```
The cut estimate $j^2+4D\ge n$ gives
$j\ge (1/\sqrt3-o(1))\sqrt n$.

In fact every vertex in $U$ except possibly one already has at least
$L$ blue incidences. This is true on $H$ by definition. Every exhausted
default centre has at least
$(n-1-L-h-2B)/2$ blue incidences by the bound on the maximum score,
which is at least $L$ for large $n$ since $L\le n/6+1$.
Counting blue edges with both endpoints in $U$ twice gives
```math
(|U|-1)L\le r+\binom{|U|}{2}=r+O(n).
```
Consequently
```math
j\le 2|U|+k\le 12kr/n+o(\sqrt n).
```
Together these give
$r\ge (1/(12\sqrt3)-o(1))n^{3/2}/k$ rounds, proving the bound
on moves.

For $k=0$ take $L=n$. No repair ever occurs. Since $j^2\ge n$, Alice
must have used at least $\sqrt n/2$ distinct default centres. Every
edge incident to the first $t=\lceil\sqrt n/2\rceil-1$ of these
was played by commitment time, up to a possible single extra move to
finish a round. This gives
$tn-\binom{t+1}{2}-1\ge (1/2-o(1))n^{3/2}$ moves.

## Nonnegative initial scores

The same estimates hold on the complete board with arbitrary
nonnegative initial scores $x_v$ included in the comparison and in
every pair sum, provided Alice still moves first. This includes the
[marked game](adaptive.md) with a bonus of two at one vertex.

Use the current scores including the bonuses when applying the rule.
A vertex in $H$ still has at least $L$ blue incidences. All initial
deficits are negative, and the bound on blue incidences of an exhausted
default centre only improves. In the cut count let $x_J$ denote the
sum of bonuses in $J$. Then
```math
0\le -d_K\le d_J\le D,
\qquad b_K=b_J+d_J-x_J\le b_J+D.
```
The first inequality chain uses the nonnegative total score, and the
identity uses the cancellation of cut edges in $d_J-d_K$. The number of
remaining free internal edges of pairs in $K$ is still at most $d_J$,
so the same finite and asymptotic bounds follow.

## Small independent checks

Run `python3 -B adaptivecover.py` with assertions enabled. At orders
four and five it enumerates all choices in the rule and all replies
up to the last complete round. It checks the minimum and covering
estimates and tries all disjoint pair families satisfying the two
necessary current-score tests. The program checks the cut calculation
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
