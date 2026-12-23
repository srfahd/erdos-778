# Two compulsory sweeps at a score of minus four

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the incidence game](incidence.md) under both strategy
hypotheses and with maximum deficiency two. Suppose a vertex $v$
has score minus four. Write $2a$ for its degree, $O$ for the
other active vertices, and $l_i^O$ for degrees in $O$. Call
edges at $v$ spokes, and edges in $O$ exterior edges. Put
```math
 p=|\{i\in N(v):b_i>0\}|,\qquad
 \Delta_i=l_i^O-2b_i=s_i+2-\mathbf1_{i\sim v}.
```
Suppose every vertex of $O$ with $b_i>0$ has $\Delta_i\ge2$.

**Theorem.** If the following exterior test holds, then
```math
             n\le r+2,\qquad p\le a,\qquad
             p=0\text{ if }n=r+2.
```
The test is that, after deleting **any single exterior edge**,
Bob playing second on the remaining exterior edges can get at least
```math
                 P_i=\max(0,b_i+s_i-1)
```
blue incidences at each $i\in O$.

In particular the test always holds if there is at most one vertex
of score two, or if there are two and neither is adjacent to $v$.
No minimal-counterexample assumption is used.

## The star and the two strategies

By [the light outcome bounds](twoactive.md#reducing-to-a-finite-list)
we have $a\ge2$. Also $n\ge r$ by the deficiency of the full
set. The singleton at $v$ has deficiency two, so all original red
demands in $O$ can be paired on the exterior alone by deficiency
subtraction. There is at least one exterior edge. Otherwise all
other vertices would have degree one and score minus one by
the light outcome bounds, contrary to the initial sum.

Take Alice's second-player strategy preventing a heavy win.
As long as Bob opens and continues on spokes she must answer
on spokes. Otherwise, after her first exterior move Bob takes
another spoke, always available by parity. He now has two extra
blue spokes and pairs the remaining spokes, keeping $v$ at most
minus six. Use the exterior test with Alice's edge deleted.
It bounds every score in $O$ by four since $l_i=2b_i+s_i+2$
and the other edges can all be charged red there. Ordinary
[interleaving](connected.md#combining-strategies) suffices.
This would be a heavy win.

Now take Bob's strict second-player strategy. Suppose Alice
opens and continues on spokes and Bob first departs on round
$j$, with $1\le j\le a$. Alice takes another spoke. Let $c$
count the spokes already taken in red to vertices of positive
original demand in $O$, including this additional spoke. Write
$g=n-r$. We show this departure is impossible whenever
```math
             g+c\ge3\qquad\text{or}\qquad g=0,\ c=2.
```

Pair the remaining $2(a-j)$ spokes at $v$ to meet its residual
demand $a-j$. With all pairs split, $v$ will finish at minus
two. Count red credits for the $c$ vertices in $O$, all distinct.
There are $r-a-g-c$ remaining red demands there since the original
demands totaled $r+1-g$ and $b_v=a+1$. The blue exterior move
raised maximum exterior deficiency to at most one, with all
slacks still positive on the remaining demands. By [the one-unit
lemma](almosthall.md) or Hall, accounting for all spokes,
Alice can satisfy all demands in total by at most
```math
            j+1+(a-j)+(r-a-g-c)=r+1-g-c
```
red moves, saving at least one more in the case of one unit of
deficiency. Thus [timing](hallactive.md#pairs-and-the-time-when-heavy-outcomes-become-impossible)
only leaves $g=0,c=2$ with Hall among the cases to exclude.

## Three unassigned moves

Here $n=r\ge8$ by [finite classification](twoactive.md).
After Alice's additional spoke there are $2(r-j)-1$ moves left,
Bob to play, and a disjoint list assignment for $r-j-2$
units of residual demand. Thus three moves are unassigned, all
exterior since every remaining spoke is on the list at $v$.

Apply [the clearing argument](nopending.md#clearing-the-eligible-edges).
It uses only the assignment and timing. Indeed an opportunity
to combine two list credits in one red move would allow Alice
to finish by red move $r-2$. Therefore all edges between list
heads become blue in the split play, and Alice can take either
of two unassigned red choices after Bob takes the first of the
three. All outcomes are light and $v$ already supplies the
negative score. Consequently every other head must receive an
extra red from the sole unassigned red edge, which can meet
at most one such head.

There is at least one exterior head since
$r-a-2\ge(r-3)/2>0$. Thus there is exactly one, say $w$.
In the original exterior graph it needs at least $2(r-a-2)$
edges for its list plus both choices of an unassigned red.
This is
```math
                   2r-2a-2\ge r-1
```
neighbors. But $O$ has only $r-1$ vertices, impossible.

## Contradiction by exact opposition

Suppose one of the proposed bounds fails. Start Alice with a
spoke, choosing it at a vertex of positive demand in $O$ if
possible. Use the [exact spare rule](criticaltime.md#a-prescribed-red-edge)
for her second-player strategy after this extra move. Whenever
it asks for the spare, replace it with any available spoke if
one exists.

Play against Bob's strict strategy. If he has stayed on the
star up to the present, Alice's simulation has seen only spokes.
Hence she also continues on spokes while they last. If $g\ge3$,
or $g=2$ and $p>0$, any first departure by Bob is impossible by
the preceding test. Otherwise our assumed failure requires $p>a$.
If Bob tried to depart on round $j$, Alice could achieve $c\ge2$.
She already has her prescribed credit. If that is her only one
then among the $p-1$ remaining relevant spokes at most $j-1$
are blue, leaving a free one since $p>a\ge j$. Again the test
forbids Bob's departure. Here Alice's hypothetical extra spoke
after a departure need not follow her strategy. The argument
restricts Bob's possible moves against **all** red continuations.

The two strategies therefore exhaust the star with one move of
each color in every round. The score at $v$ is permanently
minus four. Continue the opposition on the remaining moves,
renewing the spare on those edges when necessary. The final
coloring is exact since the full board has even size. Bob's
strategy gives strictness, which is now heavy, contrary to
Alice's strategy. This proves the claimed bounds.

## Verifying the exterior test with few high vertices

All initial scores are at most two by [the upper bound](upperhall.md).
Before deleting the prescribed exterior edge, raising the blue
requirements from $b_i$ to $P_i$ increases only those of score
two, by one unit each. The new slacks at positive blue demand are
```math
                 4-s_i-\mathbf1_{i\sim v}.
```
Deleting one edge can raise the maximum by at most one more.

With at most one vertex of score two, maximum deficiency is
therefore at most three. There is either one zero and at most
one one, or positive slacks with at most three ones. Apply
[the local result](fourlocal.md) or [the pseudoforest
result](thirdboard.md) exchanging colors.

With two vertices of score two both nonadjacent to $v$ all
slacks are at least two before deletion. Thus we need the
following general local fact.

**Five units.** With positive slacks, at most two vertices of
slack one, and those vertices nonadjacent, maximum deficiency
at most five permits meeting all demands as second player.

Only a connected minimal board of deficiency five needs work,
using [the independent case](fourthboard.md) for lower maximum
deficiency. As usual let Alice seek red incidences, Bob opening.
Answer a single internally at the same vertex. This leaves
maximum at most four, with the ones independent.

For an internal blue move leaving the board connected use
[a good edge](fourlocal.md#earlier-bounds), reducing maximum
deficiency from six to at most four. If no zero appeared there
are at most four ones. If they are independent use the previous
result. If there is an edge between them, choose it if good,
or leave its block otherwise. At most two ones persist in the
smallest maximizing set, enough by [the four-unit lemma](fourlocal.md).
If a zero appeared there is only one, with at most two ones.
If the ones are adjacent use that same edge or block rule,
leaving at most one zero and no ones. Otherwise select the
zero, leaving independent ones since the old zero is nonadjacent
both to the other original one and to the other blue endpoint.

Finally if the blue move was a bridge, the two sides are
minimal at their own positive deficiencies totaling six.
In a split one plus five initiate the larger side selecting
its zero if present. This leaves maximum at most three with
positive slacks and at most three ones, and the smaller side
must be cyclic since there is at most one zero. For two plus
four initiate the larger side in the same way, leaving maximum
at most two and positive slacks. The smaller side has positive
slacks or one zero with at most one one, sufficient at two.
For three plus three initiate a side with a zero if present
and either side otherwise. The other side has positive slacks
and at most three ones. The initiated side has maximum at most
one with at most one zero. This proves the fact, and hence the
exterior test under the stated assumptions.
