# Classification by comparing two boards differing by one blue edge

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [signed residual game](incidence.md) on simple graphs.
A red edge adds one at each endpoint and a blue edge subtracts
one. Initial scores sum to minus two and have the parities of
the degrees. Bob seeks a strict win, with the sum of the final
maximum and minimum at most minus two. It is heavy if also the
minimum is at most minus four.

**Theorem.** Suppose there are $2k>0$ edges, Bob can force a
strict win playing second, and Alice can prevent a heavy win
playing second. Then apart from vertices of degree zero and
score zero the graph is $K_{2,k}$. All noncenters score zero
initially. The unordered pair of initial center scores is
$(-2,0)$ for even $k$ and $(-1,-1)$ for odd $k$.

The [two-center construction](twoactive.md#the-family-and-its-application)
gives the converse. For $k\le3$ the conclusion also follows
from the [finite base cases](twoactive.md#exhaustion).
We prove the result for all $k\ge4$ by an induction with
a stronger assertion, using finite calculations on at most
fourteen moves.

## The stronger assertion

Identify an edge $e$ with its incidence vector when updating
scores. Take an edge $p$ of the first graph $G$, and let $x$
be $p$ or an edge outside $G$. On a common vertex set suppose

* on $G$ with initial scores $s$, Bob has a second-player
  strategy $\sigma$ forcing a strict win,
* on $H=G-p+x$ with initial scores $s-p+x$, Alice has a
  second-player strategy $\tau$ preventing a heavy win.

The notation for $H$ deletes $p$ and adds $x$. The required
sum and parity conditions hold on both boards. If $|G|=2k$
and $k\ge4$, we claim that $G,s$ has one of the following
forms, writing $0,1$ for the two centers after relabeling.
A column consists of the two edges from a vertex to those
centers.

1. The ordinary form consists of $k$ columns. Every noncenter
   scores zero. The two center scores are $(-2,0)$ for even
   $k$, and $(-1,-1)$ or $(-3,1)$ for odd $k$.
2. The exceptional form consists of $k-1$ columns, the central
   edge $01$ and one edge $e$ between noncenters. This edge
   can use zero, one or two of the columns. Its two endpoints
   each score one and every other noncenter scores zero.
   The center scores are $(-2,-2)$ for even $k$ and $(-3,-1)$
   for odd $k$.

Furthermore, **if $x=p$ only the ordinary form with minimum
initial score at least minus two is possible**. This implies
the theorem by taking any edge as $p=x$.

### The two moves that shorten the problem

Let Bob begin on $H$ with $x$. Alice's reply $r$ under $\tau$
belongs to $G-p$. Play this red move first on $G$ and let
$\sigma$ respond with blue $b$. The continuations are
second-player strategies with the same guarantees as before.
Their boards and scores are
```math
 E=G-r-b,\qquad d=s+r-b,\qquad
 H_0=G-p-r,\qquad s-p+r=d-p+b.
```
If $b=p$, these two boards and scores coincide, and any edge
of $E$ can serve as the new common choice. Otherwise $p$ is
in $E$ and $H_0=E-p+b$. This is precisely the hypothesis of
the stronger assertion with one fewer round.

### Removing unused columns

In a single board we may delete any two degree-two vertices
scoring zero with the same two neighbors, together with
their four edges. Both second-player guarantees pass to the
smaller game whenever they hold on the larger one.

Indeed at each neighbor pair its two deleted edges. Simulate
the second-player strategy on the entire game. When that
strategy chooses a deleted edge answer with its mate in the
simulation, repeating until the strategy moves on the smaller
board. Such a response on the smaller board always exists
because after a first-player move there the remaining number
of edges there is odd. After the smaller board fills, play
out any unused pairs. The simulated first player can open a
pair, answer any other opened pair with its mate and renew
the opening whenever the second player takes its mate.
Thus every pair is split.

The scores on the smaller board are unchanged and the two
deleted vertices finish in $[-2,2]$. If a strict win would
fail on the smaller board, its minimum is at most minus two
by the sum and parity, so its maximum is at least two.
Adjoining the two scores cannot give a strict win. Likewise
a heavy win on the smaller board stays heavy on adjoining
these scores. This proves both implications.

### Large orders

Assume the stronger assertion for smaller orders and let
$k\ge14$. In $E$ there are at least $k-2$ columns, and at
most ten of their noncenters can meet the edges $r,b,p,x$
and the possible exceptional edge $e$. Choose two untouched
ones. Each is a degree-two vertex of score zero in both $G$
and $H$. Delete them as just proved. The relation between
the two boards is preserved.

Apply the induction hypothesis with $k-2$ rounds. The
centers are the same as those of $E$, since each still has
at least $k-4$ incident edges, whereas any noncenter in
either listed form has degree at most three. Restoring
the two columns gives the required form with the same
score restrictions since the parity of $k$ is unchanged.

## Small orders

Run [the verifier](linked.py) with Python 3.10 or later and
assertions enabled. It imports the functions for six moves
from [the comparison of the last three rounds](oppose6.py)
and [the single-board test](lastsix.py).

~~~sh
python3 -B linked.py
~~~

### Starting the induction at four rounds

When $k=4$, use the two moves above to reach $E,H_0$ with six
moves each. Their strategies give a pair of histories of the
kind [enumerated here](oppose6.md). To see this even when
the graphs differ, start Bob on $H_0$ with $b$ if $b\ne p$.
The remaining board is $E-p$ with scores $d-p$, exactly the
position with an extra blue $p$ for the simulation on $E$.
If $b=p$, start instead with any edge of $H_0=E$ and use
that edge as the extra blue.

Feed the red replies to $\sigma$ and renew the extra blue
whenever needed. The last blue of the simulation consumes
the final extra. Both games have identical final scores
because the difference between $b$ and $p$ has been included
in the initial scores. A strict win that is not heavy has
a single score minus two with all others zero by sum and
parity. As in [the three-round exchange](lastcouple.md),
at least one of the last two actual blues meets this unique
negative vertex. Indeed otherwise there would be at most one
blue there in each history, at most one red there in Alice's
history, hence at most one red there in Bob's history. This
contradicts [the six-edge test](lastsix.md). This reasoning
only uses the equal terminal scores and the order of the
red moves.

The function `base_case` uses all 347 passing ordered pairs
of histories. Recover $d$ by undoing the six moves of $E$
from the common terminal scores. If the two edge sets differ,
$b$ is the first move on $H_0$ and $p$ is the unique edge of
$E$ outside $H_0$. Otherwise $b=p$ can be any edge outside
$E$. Try all possibilities for $r$ outside $E+b$, and $x=p$
or any edge outside $G=E+b+r$. Test the two initial strategies
at scores $s=d-r+b$ and $s-p+x$ respectively. Every surviving
$G$ has exactly two vertices of degree four. Check the
assertion using these as centers. The names of new vertices
are assigned in order of appearance, with the negative vertex
named first even if absent.

### The remaining finite steps

For $5\le k\le13$, the induction hypothesis lists the possible
boards $E,d$. In `kernels` label the centers by $0,1$ in
nondecreasing score order, then list the columns, putting
any that meet the exceptional edge first. Any endpoints of
that edge outside the columns follow immediately.

The function `grow` tries $p=b$ and every possible $p$ in
$E$, with $b$ any edge outside $E$. Require the second-player
guarantee on $H_0$ with scores $d-p+b$. As in the base case,
extend by $r,x$ and test both initial strategies. For these
tests one may remove pairs of degree-two columns scoring zero
separately on either board. The rule in `test` retains at
least ten edges whenever there were that many, to keep the
test informative. The conclusion is checked on the full
$G,s$, with the centers inherited from $E$. Only necessary
conditions are tested and every passing case is checked.

At every step, `choices` considers all existing labels and
up to two new labels from each of two sets, the as yet
unnamed columns and the unused vertices outside the columns.
Within either set it uses fresh labels in order. This loses
no possibilities since each set can be permuted freely
before its first use. There are fewer than 24 labels in
every test. In the induction step at most 12 columns, two
centers, two more endpoints of $e$ and six new endpoints
of $b,r,x$ suffice. At the base step the six edges of $E$
use at most twelve vertices besides the reserved name,
followed by at most six new endpoints.

The function `solve` uses exact minimax with all choices
required on the first player's turn and at least one on the
second player's turn. It omits fixed zeros when evaluating
the result. This cannot affect strictness or heaviness
since the minimum is at most minus two. The counts of
surviving extensions, including multiplicities, are

| $k$ | Ordinary, distinct | Ordinary, equal | Exceptional, distinct | Exceptional, equal |
| --- | ---: | ---: | ---: | ---: |
| 4 | 886 | 77 | 868 | 0 |
| 5, 7, 9, 11, 13 each | 34 | 3 | 36 | 0 |
| 6, 8, 10, 12 each | 53 | 7 | 44 | 0 |

Here equal means $x=p$. In this case the verifier also checks
the minimum initial score bound. Beyond the six-edge tests
the numbers of distinct minimax inputs at eight, ten, twelve
and fourteen edges are respectively 2551, 3519, 2372 and 26.
This completes the induction.
