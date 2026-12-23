# A larger constant by choosing the centres adaptively

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In the [superlinear withdrawal obstruction](adaptivecover.md) the
constant $1/2$ can be increased to **one**. In the full game on $K_n$
no winning Bob policy can, on every play, commit to nonpositive final
sums on disjoint pairs covering all but $k=o(\sqrt{n/\log n})$
vertices in fewer than
```math
(1-o(1)) n^{3/2}
```
moves. This includes the version with nonnegative integer bonuses.
We use the same terminology and prove the stronger bound by changing
Alice's play. No assertion is made for policies avoiding such commitments.

Count $r$ complete rounds, stopping at or just after commitment. It
suffices to consider $r\le n^{3/2}$ and all sufficiently large $n$.
Take integer $L$ with $\sqrt{n\log n}=o(L)$ and $L=o(n/(k+1))$.

## Changes to Alice's rule

Alice keeps one default centre at a time until its row, consisting
of all incident edges, is exhausted. An ordinary blue move is one
not touching the current centre, including when there is no current
centre with a free edge. A blue move in the current row is called a
row move. A row is opened by a default red move and the same centre
is used until exhaustion. Moves before the selection of a centre do
not belong to its row for this classification.

Keep auxiliary scores $s_v$ starting from the initial scores and
counting only ordinary blue moves and red repairs. All actual moves
still count for the game scores $d_v$.

* Following any blue row move, if the row is still free in any place,
  make another default red move in it.
* Otherwise, if some vertex with a free edge has $s_v<-L$, repair one
  of smallest such score. Use the other-endpoint rule of the earlier
  proof for repairs, counting only repairs. A repair that happens to
  meet the current centre is still a repair.
* In the remaining case continue the current row with a default red
  move, or if necessary select a new centre and open its row.

The rule for choosing centres and default moves is given below.
For each centre, every blue row move is preceded in that row by a
distinct default red move. Indeed the first default red opens the
row, and whenever a blue row move is not the last move there, a
default red immediately follows. Extra repairs meeting the centre
do not affect this statement.

## Score bounds still hold

Let $C$ be the set of all default centres so far, of size $c_0$.
Let $H$ be the set ever reaching $s_v\le-L$ and put $h'=|H|$.
Since all but possibly one default centre are exhausted,
$c_0\le1+4r/(n-1)=O(\sqrt n)$. The same backward count as before gives
```math
s_v\ge-L-h'.
```
For clarity, trace only the ordinary blue moves backwards. Group each
with the preceding interval since the last ordinary blue move, or
since the start. Only repairs can affect the auxiliary scores in
this interval before that blue move. If the set $T$ in the backward
count has a positive deficit at the beginning of the interval, Alice
repairs a vertex of maximum available deficit on its first turn,
since the preceding blue was ordinary. The first interval starts
without a deficit. Every member of $T$ is still available at the start
of the interval. Any additional repairs only lower deficits and may be
ignored in this bound. The same charges for adding a repaired vertex,
for stopping and for an ordinary blue edge internal to $T$ give a
total at most $h'$. A positive maximum can first be reached only on
an ordinary blue move, so this also handles frozen vertices.

At its own row a default centre has at least as many default reds
as blue row moves by the preceding rule. Each other row changes the
difference $d_v-s_v$ by at most one. Thus
```math
\min d_v\ge-L-h'-c_0,\qquad
\max d_v\le L+h'+c_0+2B,\qquad B=\sqrt{2n\log n},
```
where the maximum bound uses the necessary comparison for a Bob win
from the previous proof.

Every red edge touches $C\cup H$. Each vertex has been the other
endpoint of at most $P=\lceil4\sqrt n\rceil+8\sqrt n$ repairs by
the same count as before. Outside $C$, the score $d_v$ is thus at most
$x_v+P+c_0$, where $x_v$ is the initial bonus, and on $H\setminus C$
it is at most $-L+P+c_0$.

Use the cut of the preceding proof. Let $J$ consist of all uncovered
vertices and every pair touching $C\cup H$, and let $K$ be the remaining
pairs. Write $q$ for the number of pairs meeting $H$ but disjoint from
$C$ and $D=k(L+h'+c_0+2B)$. As in that proof the sum of all initial
bonuses cancels in bounding the deficit of these $q$ pairs, giving
```math
q(L-2P-2c_0)\le D,\qquad h'\le 2c_0+2q+k.
```
Hence $h'=O(\sqrt n)$, $q=o(\sqrt n)$ and $D=o(n)$. This also
bounds the total of all bonuses by $D$ because the covered pairs have
nonpositive current sums. We obtain
```math
|J|\le 2c_0+o(\sqrt n),\qquad b_J\ge n/2-o(n),
```
where $b_J$ counts blue minus red edges fully in $J$. Indeed all but
at most $D$ internal pair edges of $K$ are blue, there are no reds
within $K$, and $b_K\le b_J+D$.

## Choosing the default rows

We describe a deterministic choice rule that controls the number
of red contacts with completed rows, even when some edges were
colored before opening the row. At each new row let the outsiders
be the vertices not yet used as default centres. There are at least
```math
p=n-10n^{3/4}
```
eligible outsiders, where eligibility requires a free incident edge
and at most $n^{3/4}$ blue incidences so far. Indeed at most
$2r/n^{3/4}\le2n^{3/4}$ vertices exceed the blue bound, and at most
$4r/(n-1)$ are exhausted, including all earlier centres.

Start weights $W_v=1$ on every vertex and use $\lambda=n^{-1/4}$.
At the start of row $i$ let $b_{v,i}$ be the number of edges from
outsider $v$ to other outsiders already blue. Set
```math
w_v=W_v\exp(-\lambda b_{v,i}/p).
```
Choose an eligible centre $u$ minimizing
```math
\sum_{v\ne u} w_v\left(\cosh\lambda+
   \mathbf1_{\{uv\text{ already blue}\}}\sinh\lambda\right),
```
summing only over outsiders. Every default move in this row takes
the available edge $uv$ of largest $w_v$, using these frozen weights.
At completion discard $u$ and update each other outsider's weight
to $w_v e^{\lambda}$ for a blue $uv$, or $w_v e^{-\lambda}$ for red.
All edges to earlier centres were occupied before opening the row.

The updated sum is at most the displayed expression. On the edges
free when opening the row, the blue weight is at most the red weight.
Pair each blue row move with the preceding guaranteed default red,
which chose an edge of at least that weight since the blue choice
was then available. Any extra repairs are red. Already red edges only
improve the estimate.

The expression minimized is at most $\cosh\lambda\sum_v W_v$.
Indeed average over the eligible centres. An outsider's indicator
has average at most $b_{v,i}/p$ if counted as zero for the candidate
$v$ itself. Including its weight in this latter case can only raise
the average. For $z\ge0$ use
```math
e^{-\lambda z}(\cosh\lambda+z\sinh\lambda)\le\cosh\lambda,
```
by $\tanh\lambda\le\lambda$.
Thus after $i$ completed rows, any remaining outsider has
```math
i-2R_v(i)\le
 \sum_{t=1}^i b_{v,t}/p + (\log n)/\lambda+i\lambda/2,
```
where $R_v(i)$ counts red edges from $v$ to those centres.
This follows by taking logarithms of the weight bound and using
$\log\cosh\lambda\le\lambda^2/2$. The last two terms are
$o(\sqrt n)$ uniformly since $i=O(\sqrt n)$.

## Counting the red edges in the cut

At commitment, allowing the completion of just the current round,
let $Z$ be the set of completed centres and $c=|Z|$. Then
$c_0-c\le1$. Each chosen centre had at most $n^{3/4}$ blue edges at
its selection, so $b_{v,t}\le n^{3/4}$ also for all its earlier
outsider stages. The estimate just proved applied before selecting
each centre shows that the number of red edges internal to $Z$ is at
least
```math
c(c-1)/4-o(n).
```

Let $A=J\setminus Z$ and $a=|A|\le c+o(\sqrt n)$. Each completed centre
has blue degree $n/2+o(n)$ by the score bounds and the bound on the
bonuses. Thus the number of blue edges outside $Z$ is
```math
E=r-cn/2+o(n^{3/2}),
```
allowing $O(n)$ for double counting inside $Z$. At each earlier outsider
stage $t$, we have
```math
\sum_{v\in A} b_{v,t}\le E+\binom a2+ac.
```
Indeed blue edges outside $Z$ are counted at most once except those
internal to $A$. At most $ac$ further edges can join $A$ to vertices
later used in $Z$. Summing the contact estimate for $i=c$ over $A$
therefore gives at least
```math
ac/2-cE/(2n)-o(n)
```
red edges between $A$ and $Z$, since $p/n\to1$ and $E=O(n^{3/2})$.

There are at most $\binom{a+c}{2}$ played edges internal to $J$.
Subtracting twice these two lower bounds for red edges gives
```math
b_J\le \binom a2+cE/n+o(n)\le cr/n+o(n).
```
We already have $b_J\ge n/2-o(n)$. Also $2r\ge cn-O(n)$ since the
$c$ centres are exhausted. Combining yields
```math
n/2-o(n)\le cr/n\le 2r^2/n^2+o(n),
```
so at least $(1-o(1))n^{3/2}$ moves are required, as claimed.

## Small exact checks

Run `python3 -B coverconstant.py` with assertions enabled. The script
checks the backward deficit bound, the matching of row moves and
the two potential inequalities on 24 sample histories. For these
small examples set $p=\lfloor n/3\rfloor$ and stop before selecting
a row with fewer than $p$ eligible choices. Set
$\exp(\lambda/p)=1+1/(5p)$ so that weights and both inequalities
are checked in rational arithmetic. The one-row estimate holds for
any positive $\lambda$ and any positive lower bound $p$ on the number
of eligible choices. The proof of the asymptotic estimate uses the
parameters given earlier.

The sample run had 106 completed rows, 718 blue row moves and 1913
repairs, 87 of which touched the current centre. The chosen centres
had 34 previously blue edges to outsiders in total at selection.
The samples are illustrative and are not used in the proof.
