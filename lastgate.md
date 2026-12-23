# The last case with no untouched ordinary rows

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use [case III](thirdcore.md) of [Erdős 778(iii)](https://www.erdosproblems.com/778).
Suppose $m\ge11$ is three modulo four. On a core of $m$ vertices
there are a positive even number of free edges. The current core
scores sum to minus two, with the parity of the free degrees.
Bob can force a strict win there playing second. Write $G$ for
this scored graph. Call $G$ critical if he cannot force a heavy
win by playing first. The [classification](linked.md) describes
all such graphs.

Each core vertex has a row of edges to $v,p,q$. The ordinary
rows, all those except $x,y$, have each split their edges at
$p,q$ and have just the spoke to $v$ free. The edges $pv,qv$
are free and $pq$ is blue. Each special row has current
contribution one. Initially $vx,py$ are red. We consider four
positions with Alice to play, specifying the remaining moves
in the two special rows.

| Position | Scores at $v,p,q$ | At $x$ | At $y$ |
| --- | --- | --- | --- |
| $P$ | $1,1,-2$ | $px,qx$ | $vy,qy$ |
| $X$ | $1,0,-1$ | none | $vy,qy$ |
| $Y$ | $2,1,-3$ | $px,qx$ | none |
| $T$ | $2,0,-2$ | none | none |

**Theorem.** Bob wins $P$ for every such $G$.

The point is that even with a noncritical core, a reply in
the same row can leave difficulties in $X$. We classify the
possible exceptions and change the reply one move earlier.

## First exterior moves

Here and below use [the two-board interleaving rule](connected.md#combining-strategies).
If a core win is strict, keeping all row contributions at most
one leaves a nonpositive comparison on the core and some score
at most minus one. For a heavy core there is a score at most
minus three.

In `exterior` of [the verifier](lastgate.py), pair the ordinary
spokes except one. Retain the first red spoke if it is ordinary.
In each position the verifier uses [the exterior comparison](beforegate.py)
after each red exterior move except the following.

| Position | Excluded moves |
| --- | --- |
| $P$ | $qv,qx,vy$ |
| $X$ | $vy$ |
| $Y$ | $qx$ |
| $T$ | $qv$ |

For the moves tested, Bob keeps all row contributions at most one
and either all three exterior scores at most one or their sum of
extremes nonpositive. This suffices with the strict second-player
strategy on the core. The 417 cached states cover these tests.

In $T$ on red $qv$, if the core is noncritical, start there
to force a heavy win. Split the remaining edges at $v$ in pairs.
Then $v$ finishes at three, $p$ at most one and $q$ at minus one.
In $X$ on red $vy$ play $qy$, and in $Y$ on red $qx$ play $px$.
Both go to $T$ with the same core.

## What must a losing position look like?

We prove the following for **noncritical** cores.

* Bob wins $T$ and $Y$.
* Bob wins $X$ except possibly on two short lists $A,B$ of
  scored graphs with distinguished $x,y$. The lists have
  respectively two and four free core edges. Extra ordinary
  zero isolates in the core are immaterial up to parity.

Use induction on the positive even edge count. At a given
count prove the assertion for $T$ first. Thus if Alice can
win any of these positions she must start in the core by
the first exterior move tests.

**Two edges.** Both colorings are strict since Alice can
choose either opening. If both are heavy, use the core win
and the ordinary exterior splits. Split $pv,qv$, any remaining
pair in each special row, and all but one ordinary spoke.
Concede the last spoke. The outside scores have $v\le3$,
$p+q\le0$, and each row contributes at most one.

Otherwise one outcome is light and the other heavy, since
Bob can force heavy when first. Denote the red and blue
edges of the light outcome by $r,b$. Its core score vector
$c$ is minus two at one vertex $w$ and zero elsewhere.
The current core scores are $c-r+b$ using incidence vectors.
For $c-2r+2b$ to be heavy requires $w$ on $r$ but not $b$.
The function `from_two` tries adjacent and disjoint edges,
both orders, every such $w$ and every placement of $x,y$.
Direct tests described below leave only ten cases of $X$,
the list $A$.

**At least four edges.** Let $r$ be the first red and $b$
the reply of the strict strategy. The remaining core $H$
still has a strict second-player win for Bob. If Alice can
win the original position, she can win the same position
with $H$ instead. So either $H$ is critical, or the position
is $X$ and $H$ occurs on one of the two short lists.

For a listed $H$, try every extension by two distinct free
edges $r,b$ outside $H$, undoing the scores by $-r+b$. The
function `grow` keeps $x,y$ fixed throughout, allows new
zero isolates as endpoints and tests the strict second-player
condition on the larger core. All 352 passing extensions give
a winning test for Bob in $X$.

For a critical $H$, we use the following small restriction on
its extensions. The subsequent tests leave only two cases
of $X$, the list $B$. This gives the induction step.

## Extending a critical graph

The critical graph $H$ consists of $k\ge1$ columns on two
centers, with the scores in [the classification](linked.md).
Up to extra zero isolates the only ways to add $r,b$ so
that Bob still wins strictly as second player are these
necessary alternatives.

1. The two edges form a new column.
2. The red $r$ joins the centers and the blue $b$ joins
   two noncenters.

For $1\le k\le5$ run `extension_test`. Name the centers
0 and 1 and the column vertices 2 through $k+1$. Try all
edges outside the board, naming any extra vertices in order
of first use. Undo both colors and use exact minimax for
the strict comparison. The first type passes twice for each
$k$. The second passes 2, 4, 7, 11 and 16 times respectively.
Every passing extension is checked for its type.

For larger $k$, retain four columns if even and five if odd,
including every column met by $r,b$. Delete the untouched
columns in pairs. Each deletion preserves the strict
second-player condition by [the projection argument](linked.md#removing-unused-columns).
This reduces to the finite test and the result lifts since the
edges and the centers have been retained.

For the first type, the only noncritical possibility has an
odd number of columns at least three, and center scores
$(-3,1)$ up to exchange. This follows by undoing $r,b$
at the centers. For the second type the $k$ columns remain,
the centers have $(-2,-2)$ for odd $k$ and $(-3,-1)$ for
even $k$, and the noncenters score zero except for one
at each end of $b$. These are exactly the families tested
in `from_centers`.

## Direct tests and the two lists

In either family a pair of columns avoiding $x,y$ and any
exceptional edge $b$ can be left out of the combined game.
Split their two spokes at $v$ and separately their links at
each center. The omitted vertices finish with opposite scores
and contribute nothing further at retained vertices.

Remove such pairs while there are more than three columns
and a pair is available. The first family can always be
reduced to three columns since at most two are distinguished.
In the second family at most four are distinguished, so six
columns suffice. If three columns remain and all three are
undistinguished in the second family, remove two of them.

For the remaining number $u$ of undistinguished columns,
`from_centers` uses three columns in the first family. The second family tests from one
through six columns with $u\le2$, and if more than three
columns then $u\le1$. In particular a retained single
column meeting $b$ is possible only when the original board
already had just that one column. This ensures the second
short list does not stand for untested larger exceptions.

Pick the endpoints of $b$ by how many are column vertices,
then try all ordered placements of $x,y$, allowing new
isolates. In every direct test omit ordinary zero isolates
of the core in pairs by splitting their spokes. Retain one
such isolate if necessary for odd order. The strategies lift
over each kind of omitted pair by responding on the same pair.
If only pairs are left, open one and renew when Alice takes
its mate.

The [C++ reader](lastgate.cpp) tries the [matching reduction](threegate.md#reducing-to-at-most-ten-moves)
leaving at most ten, then thirteen moves. It also tries the
whole reduced board directly when there are at most fifteen
moves. Codes 0, 1, 2 represent $T,X,Y$ with Alice next.
The reader records success only after finding a strategy.
A failed search simply puts that input on a list.

| Inputs | Tests | Unsettled $X$ | Unsettled $T,Y$ |
| --- | ---: | ---: | ---: |
| Two edges | 330 | 10 | 0 |
| Extensions of critical graphs | 966 | 2 | 0 |
| Strict extensions of the twelve residual cases, only $X$ | 352 | 0 | — |

The first two rows define $A,B$ respectively. Both entries
in $B$ have four edges, with $x,y$ the endpoints of the
exceptional edge. One is a column vertex. The preceding
reduction thus represents no larger column count in $B$.
The list $A$ came directly from two edges. Extra ordinary
zero isolates may be used freely when generating extensions,
including new endpoints of either edge.

## Returning to P

Continue the strict core replies while Alice plays inside.
If the core fills, [the light and heavy argument](thirdcore.md#2-when-the-core-fills-first)
applies because $x$ is open. If the first exterior red is
$qv$, use [the ninth crossing](threegate.md).

On red $vy$ or $qx$ in a critical core use respectively the
eighth or seventh crossing of that table. Otherwise on $vy$
take $qy$, reaching $Y$. On $qx$ take $px$ to reach $X$,
except on $A,B$. For those twelve possible exceptions, code
3 instead tests the joint game **immediately after red $qx$**
with Bob next. All twelve tests pass. This proves the theorem.

~~~sh
c++ -O3 -std=c++17 lastgate.cpp -o /tmp/lastgate
python3 -B lastgate.py /tmp/lastgate
~~~
