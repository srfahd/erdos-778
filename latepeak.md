# How long Alice must leave the winning degree open

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [single-objective guarantees](singlepeak.md) $a_n,b_n$ and
the original comparison from [Erdős 778(iii)](https://www.erdosproblems.com/778).
Alice starts and needs $R>B$, where $R,B$ are the respective
final maximum degrees. A declaration by Alice gives an integer $s$
and commits her to both $B<s$ and $R\ge s$ for every continuation.
She may adapt both the time and the threshold to Bob's play.

**Theorem.** Fix $r\ge1$. Suppose $n\ge 2r+2$ and
```math
                 a_n=a_{n-2r}+r .
```
Whatever Alice's strategy, Bob can prevent her from making a valid
declaration up to and including **her $r$-th move**. In fact fix
any winning strategy for Alice if one exists. After a single common
history through that move, this same strategy admits two completions
satisfying respectively
```math
          B<R\le a_n,\qquad  a_n\le B<R.
```
The common history can be taken from any play against a strategy
capping Alice's final maximum at $a_n$.

If $a_n=a_{n-2r+1}+r-1$ instead, the conclusion holds through Alice's
**$(2r-1)$-st move**.

## A switch available to Bob

Consider any position with Bob to move. Choose $q$ vertices to omit,
leaving at least two vertices. Suppose there are no red edges within
the remaining set $V$ and that at each $v$ in $V$ the current red
degree minus the current blue degree **to the omitted set** is at
most $q\bmod2$. Then Bob can obtain
```math
                     B\ge a_{n-q}+\lfloor q/2\rfloor .
```

Start a first-player game on $V$, keeping any previously blue edges
available in the simulation. For each survivor with $i$ red and $j$
blue edges to the omitted set, pair the remaining edges to that set
at this survivor, leaving at most one singleton. Its final blue
degree across the cut is at least
```math
  j+\lfloor(q-i-j)/2\rfloor
   = \lfloor(q+j-i)/2\rfloor\ge\lfloor q/2\rfloor .
```
The [spare move rule](adaptive.md#1-a-stronger-game) applies.
Bob responds within each part, passing on singletons and on moves
internal to the omitted set. Existing blue edges in the simulation
give additional opportunities for spare moves. All simulated blue
edges on $V$ are blue in reality. In particular a vertex attaining
the simulated guarantee also receives the stated crossing bound.

## Two continuations

By determinacy Bob can play to keep $R\le a_n$. Stop just after the
$r$-th red move. At most $2r$ vertices have been touched by red.
Omit all these vertices, padding the omitted set to $q=2r$.
The switch gives $B\ge a_n$. Continuing the initial policy instead
gives $R\le a_n$. The first continuation rules out any declaration
with $s\le a_n$ and the second rules out every larger declaration.
The same reasoning applies to each earlier prefix.

For the other assertion use $q=2r-1$ and stop after that many red
moves. Omit every vertex of red degree at least two, and one endpoint
of every isolated red edge. These choices cost at most one vertex
per red edge. Indeed, after deleting the isolated edges, twice the
number of high-degree vertices is at most the remaining degree sum.
Pad to $q$ as needed. The survivors are independent in red and each
has red degree at most one. Apply the odd version of the switch.

## Number of exceptions

For $N\ge2r+2$, among $4\le n\le N$ the first conclusion can fail
at no more than
```math
       2r-2+\frac r2(C_{N-1}+C_N-3),
       \qquad C_m=\sqrt{2(m-1)\log(m+2)}
```
orders. Indeed for $n\ge2r+2$ the equality required there can fail
only if $a_j>a_{j-2}+1$ at one of $j=n,n-2,\ldots,n-2r+2$.
Each such jump excludes at most $r$ orders, so use the
[single-objective count](singlepeak.md#counting-the-exceptional-orders).

In particular for **any** integer function
$r(n)=o(\sqrt{n/\log n})$ with $r(n)\ge1$, the delay through Alice's
$r(n)$-th move holds on a set of natural density one. Apply the
bound with the maximum of $r(n)$ up to $N$, which has the same
little-oh property since $\sqrt{n/\log n}$ is eventually increasing.
The statement leaves open whether Alice ever wins adaptively at
an order above three.
