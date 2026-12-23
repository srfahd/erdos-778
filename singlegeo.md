# A geodesic in a nearly tight exterior set

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Assume [the single-vertex conditions](singlepair.md) in the
residual game. Use [the same marks](singledistance.md).
Thus each unlinked vertex of score two is marked, as is each
linked vertex of score one and positive demand.

**Theorem.** There are at least four unlinked vertices of score
two.

## A propagation lemma

Let $A\subseteq O$ satisfy
```math
                  \delta=\sum_{i\in A}\Delta_i-e(A)\le1.
```
There is no shortest path in the induced graph on $A$ joining
two marks, at least one of them unlinked, with every internal
vertex unlinked and of score one. Here shortest means shortest
between those ends among **all** paths in that graph, without
any restriction on the internal vertices.

Suppose such a path exists. Use a permitted sweep starting
with the spoke to the linked end if there is one. By
[the compulsory replies](singlepair.md#the-interrupted-simulation)
the exterior game starts with Alice and the score at $v$ fixed
at minus four. The path has scores two at the ends and one
inside. Label it $x_0,\ldots,x_t$.

Alice plays successive edges $x_jx_{j+1}$ in order. We show
Bob must reply at $x_j$. Thus he cannot hit the rest of the
path because it has no chords and the edge just crossed is
taken. At each step $x_j$ reaches score three on Alice's move.
On the final step both ends of the edge reach three, so one
must be missed.

## The attack after a missed reply

Suppose all previous replies had the required form, and after
$x_jx_{j+1}$ the blue edge $h$ misses $y=x_j$, or on the last
step misses $y=x_{j+1}$. In either case $y$ has score three.
Use [the last attack](singledistance.md#four-cuts), seeking four
at $y$ and a floor of minus four. Let $X$ be a nonempty set
of other vertices still requiring red incidences for the floor.
Write $d'(X)$ for the current deficiency for the floor and
$Q(X)=d'(X)+\deg_X^{\rm free}(y)$. It suffices to show
$Q(X)\le0$ for every such set. Then taking any edge at $y$,
possible by parity, restores Hall.

Write $U=X\cap A$, $Z=X\setminus A$. Split $U$ into components
$C$ in the original exterior graph induced by $U$. Let $B_C$
count earlier blue replies, before $h$, going from a path
vertex $x_i\notin U$, $i<j$, to $C$. Let $k_C$ count free
edges from $y$ to $C$. Then
```math
 Q(X)\le1+\sum_C
 \left(e(C)-\sum_{i\in C}(\Delta_i+2)+B_C+k_C\right)
 +e(Z)+e(Z,A)-\sum_{i\in Z}(\Delta_i+2).
```
Indeed the initial deficiency on the exterior for the floor
is at most $e(X)-\sum_{i\in X}(\Delta_i+2)$. Allow one for
$h$. An earlier blue reply at $x_i\in U$ is paid for by
the red $x_ix_{i+1}$, since that red reduces the deficiency
by at least one.

Edges from $Z$ to $U$, earlier blue replies at path vertices
outside $U$ meeting $Z$, and current free edges from $y$ to
$Z$ form disjoint contributions to $e(Z,A)$. These exhaust
the possible increases.

If $Z$ is nonempty its term is at most
$\delta-2|Z|\le-1$, by the original deficiency bound on
$`A\cup Z\cup\{v\}`$.

For $C$ of size $m$ the indices of blue replies counted by
$B_C$ are distinct. Their span is at most $m+1$, since two
path vertices with neighbors in $C$ have distance at most
$m+1$ through $C$, and the path is geodesic. Thus $B_C\le m+2$.
If $k_C>0$, every vertex of $C$ is within distance $m-k_C+1$
of $y$ through $C$. Each counted index is therefore at
distance at most $m-k_C+2$ along the path from $y$. They all
precede $y$, giving in both cases
```math
                         B_C+k_C\le m+2 .
```
The original bound on $`C\cup\{v\}`$ gives
$e(C)\le\sum_{i\in C}\Delta_i$. Consequently for $m\ge3$
the term of $C$ is at most $2-m\le-1$. For $m=1,2$ it is
at most $\binom m2-4m+m+2\le-1$ using $\Delta_i\ge2$.
The sum thus proves $Q(X)\le0$, as desired.

## The exterior test

Use the [exterior test](singlepressure.md), asking Bob playing
second after deletion of any single exterior edge to obtain
$P_i=\max(0,b_i+s_i-1)$ blue moves at $i\in O$. Omit any
linked vertex of score two from the test. This relaxation
is valid. Indeed [the sweep lemma](singledistance.md) shows
such a vertex has demand zero and its spoke must be the very
first blue answer to a permitted opening. In the
[opposition of strategies](singlepair.md#the-interrupted-simulation)
this answer is already blue in both games before the first
possible red departure on an exterior edge. Thus its score
is bounded above by four in game II.

The relaxed test must fail after deleting some $h$.
Otherwise at the red departure in II take a further blue
spoke and split the remaining spokes. Play the successful
test as second player on the exterior without $h$. This
forces all exterior scores at most four, with $v$ at most
minus six, contradicting Alice's guarantee in II.

Restrict to the vertices with positive demands in this failed
test. Before deleting $h$ their test slacks are
$4-s_i-\mathbf1_{i\sim v}\ge2$. After deletion at most
two have slack one and they are nonadjacent. Therefore by
[the five-unit lemma](singlepressure.md#verifying-the-exterior-test-with-few-high-vertices),
some connected minimal board $A$ has test deficiency at least
six. Indeed one can separate the components of a smallest
maximizing set and pair the remainder, so failure must occur
in at least one such component.

Every vertex there has score zero, one or two by the slack
condition and [the upper bound](upperhall.md). Write $c$
for the number with score two, all unlinked, and $z$ for
the number with score zero. Comparing the test with the
original demands gives
```math
                  6\le 1-\delta+2c-2z,
        \qquad\delta=\sum_{i\in A}\Delta_i-e(A)\ge0.
```
Here $e(A)$ counts the original edges, and deleting $h$
can raise the deficiency by at most one.

If $c\le3$ we need exactly three, no zeros and $\delta\le1$.
Start at one vertex of score two and take a shortest path
in the original graph on $A$ to any other mark there.
This exists by connectivity. Every linked vertex of score
one in $A$ has positive original demand since its test
demand is positive. Thus the path has only unlinked vertices
of score one inside. This contradicts the propagation lemma,
proving the theorem.
