# Three final rounds at a vertex of small red demand

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [the residual signed game](incidence.md) with at least six
free edges. Fix a strict second-player strategy for Bob. In
a light play of this strategy let $w$ be the vertex ending at
minus two.

**Theorem.** Suppose during the last three rounds at most
one red edge meets $w$. Exactly three of the six moves meet
$w$, including at least two blue moves. In these six edges
one of the following occurs.

* The six are a $K_{2,3}$ with $w$ on the side of size two.
* Five of them form a diamond, a $K_4$ missing one edge,
  with $w$ of degree three in it.

If no red edge in these rounds meets $w$, only the first
case occurs. Each round consists of a red edge at the other
center and a blue edge at $w$ through the same vertex on
the side of size three.

The restriction on red moves holds in particular whenever
$b_w\le1$, since $w$ received exactly $b_w$ red incidences
in the entire play. The theorem concerns the prescribed
strategy. It need not hold for arbitrary balanced colorings
with a light score vector.

**Consequence.** Under both residual strategy hypotheses
every degree-two vertex has initial score zero. Indeed
its score is zero or minus two by the
[light bounds](twoactive.md#reducing-to-a-finite-list).
In the latter case start Bob with one of its edges as his
blue spare as in [the leaf proof](noleaves.md). This gives
a light play of his fixed strategy with that edge blue,
so this vertex must be the one ending at minus two. It has
$b_w=1$ yet only two incident edges, a contradiction.

## Exhaustion

Run the [checker](lastsix.py) with assertions enabled and
no input.

~~~sh
python3 -B lastsix.py
~~~

Name $w$ by 0. Read the six edges in order, naming the
other vertices consecutively from one on first appearance.
When two new names occur at the same step, assign them
in either order. The generator uses the smaller endpoint
first, allowing at most the next new name there, and at
most the first name still unused at the second endpoint.
It forbids repeated edges. This includes every possible
history, allowing redundant labels.

For each history with at most one red incidence at 0,
recover the scores before these rounds by undoing the
indicated edges from the prescribed final vector. Every
vertex absent from the six edges except 0 stays at zero throughout the last three
rounds, so omitting those absent from the six edges and
different from 0 cannot conceal a failure of strictness.

After zero, two and four moves of the proposed history Bob
must still have a strict second-player win on the remaining
board. The recursion checks this necessary condition by
testing all choices at each red turn and seeking one
suitable response at every blue turn. The two masks are
complete color sets on the six moves. The cache is local
to one history. Among histories with $j$ red and $k$ blue
incidences at 0, the counts in order $k=0,1,2,3$ are

| $j$ | Tested | Passing |
| --- | --- | --- |
| 0 | 45427, 50201, 16755, 1548 | 0, 0, 0, 2 |
| 1 | 46690, 46024, 12487, 784 | 0, 0, 30, 0 |

For each passing history the program checks for another
vertex sharing all three neighbors of 0, or a neighbor
of 0 sharing the other two. These give the claimed two
graphs. The first test passed twice at $j=0$ and five
times at $j=1$, the second covered the remaining 25 cases.
When $j=0$ the program also checks the common endpoint of
the red edges and the shared endpoint in every round.
