# Why two pending special moves do not suffice

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In the [even-pair matching strategy](gapmatcheven.md) one
could try to fix the first two pairs immediately. After
$x_i A_i$ in red and $x_i y_i$ in blue, split all remaining
links to $x_i,y_i$ by their other endpoint, except for
$A_i y_i$. The pair sum is then safe even if this exception
is red. On the surviving board there is a bonus one at $A_i$
and one free special move there. Playing that move changes
the score at $A_i$ only. The same projection arises after
two such withdrawals on disjoint triples.

**Proposition.** Let $r\ge1$ and $m\ge 2r+6$. On $K_{m+2r+1}$
give two distinct vertices $A,B$ an initial bonus of one each
and one free special move each. Alice plays first in red, Bob
second in blue. Each ordinary move scores at both endpoints
and each special move only at its marked vertex, with signs
$+1,-1$ respectively. Alice can prevent the following plan.

* After a blue move choose a core of $m$ vertices with exactly
  one ordinary blue edge and no ordinary red edge in it.
* Partition the exterior into $r$ pairs and a singleton $v$.
  With Alice next on the free outside moves, guarantee
  nonpositive final sums on the pairs, score at most three at
  $v$ and adjustment at most one at each core vertex. Include
  marks and special moves in those scores or adjustments.
  Special moves count as outside even at a core vertex.

For the transfer by nine the remaining parameter is $r=2$.
The obstruction concerns the projected plan fixing both
withdrawn pairs. It allows arbitrary later decisions within
that plan.

## Alice's moves

Take an ordinary red edge $01$ avoiding both marks.

* If the first blue is an ordinary edge touching a mark,
  name that mark $A$. Take $At$ with $t$ fresh.
* Otherwise avoid the marks. If the first blue is an ordinary
  edge disjoint from $01$, name it $23$ and take $24$ with
  $4$ fresh. In the other cases take two fresh vertices.

Continue a matching avoiding the two marks, taking fresh
vertices on moves three through $r+1$. Here fresh avoids both
marks and all previously touched vertices. This is possible
since the board has at least $4r+7$ vertices.

In the branch starting $01$ followed by $At$ the red moves
are still a matching on the projected board. Before the
two withdrawals this branch repeats a single red endpoint,
namely $A$. Alice plays no special moves.

Continue to $2r+2$ red edges to preclude any core. If no
matching extension avoiding the marks is possible after
$s\le2r+1$ rounds, all unmarked vertices missed by the
matching form a blue clique. Any permitted core must contain
at least $m-s-2\ge3$ of these vertices, impossible even later.

## Equality of the score bounds

Suppose Bob can commit. Ignore the unique core blue edge
in computing scores. A row is the set of crossings to a
given core vertex, including its bonus and special move
if marked. Write $d_i$ for the current sum on exterior
pair $i$, and $d_v$ for the singleton score. Every bound
must already hold on Alice's turn, since Alice can preserve
any one sum by maximizing incidences there on every turn.

At the proposed commitment every exterior score is at
most one. Indeed each unmarked vertex has at most one red
incidence. Only $A$ can have a red incidence among the
marks and then it also has a blue incidence, counted if
$A$ is exterior.

Among unmarked rows with one red and no blue let $a_i$
count those meeting pair $i$ and $z$ count those meeting
$v$. Set $a=\sum a_i$. We have $d_i\le-a_i$ since Alice
can take the other crossing to this pair in each such row,
forcing every reply in that row. Also $z\le1$.

The total of the exterior and row scores is four plus the
number of blue special moves. Indeed the bonuses supply
two, omitting the core opening supplies two, and each
special blue costs just one instead of two. If $c$ marks
are in the core, the total is at most
```math
                 -a+d_v+a+z+c\le 4,
```
since all other unmarked rows are nonpositive. Thus both
marks are in the core, no special move has been played,
$d_v=z=1$, all pairs satisfy $d_i=-a_i$, both marked rows
have score one and every other unmarked row is balanced.
In particular $v$ has one red to an unmarked row, no other
red and no blue. It follows already that a commitment after
just one round is impossible. Indeed the first blue would
be the core opening, leaving all pair interiors free if the
first red were the crossing to $v$.

Alice can now play at $v$ in each of the two marked rows
and each of the $a$ unmarked rows counted on the pairs.
All these links are free. The replies stay in the respective
rows and cannot meet $v$. Thus $1+2+a\le3$, giving $a=0$.
All the pairs have sum zero.

## The contradiction

Every pair interior is occupied, since otherwise taking it
gains two against at most one on the reply. Every unmarked
balanced row containing a red and a blue must meet only one
pair. Indeed if it meets pairs $i,j$ then Alice exhausts
their crossings, forcing all replies between those pairs.
She takes the remaining link to $i$ in the row. The reply
must touch $i$ and can meet neither $j$ nor the row. Now
taking the remaining link to $j$ makes both a reply in the
row and a reply at $j$ necessary, which is impossible.

In each marked row the numbers of ordinary red and blue
crossings coincide and are at most one. If both occur,
they too must touch the same pair. Otherwise taking the
remaining link at one of their pairs already forces an
impossible reply at that pair in the same row.

Consequently the internal signed sum of each pair is zero.
An interior red already uses both red incidences, and an
interior blue requires two compensating internal red
incidences. Thus every paired vertex has an internal red
edge. This immediately rules out the branch with $At$.
Since $A$ is in the core, $t$ must be exterior. It cannot
be $v$ because the only red at $v$ goes to an unmarked
row, and cannot be paired because it is already used by
the matching.

Otherwise commitment must be after exactly $r+1$ rounds,
with $r$ internal reds and the red at $v$. No other
ordinary crossing has been played, and every blue other
than the core opening joins endpoints of internal reds.
The first blue has an endpoint outside the first $r+1$
reds by the choice of the second red and subsequent fresh
vertices. It is the core opening. If it meets $01$, that
red must be the crossing to $v$. If it is $23$, then $24$
is that crossing. Hence exactly one of the first two reds
is internal. The second blue cannot join two endpoints of
internal reds, since no later red uses either of its
vertices and the sole earlier internal red is already
occupied. This proves the proposition.

## One mark or at least three

The same argument also rules out the projected plan in
the following two ranges.

* One marked vertex with one special move, $r\ge3$ odd
  and $m\ge 2r+5$.
* Any $p\ge3$ distinct marked vertices with one special
  move each, $r\ge1$ and $m\ge 2r+p+4$.

For the first range use the four opening rules of the
[matching obstruction](gapmatching.md) with $h=r$. Exclude
the marked vertex when choosing a fresh vertex for red.
The rules using previously named vertices take precedence.
In particular the marked vertex can be used in a red edge
only after it was touched by a blue. A special blue can
be followed by arbitrary matching moves avoiding the mark,
since commitment will already be impossible. For the second
range Alice simply avoids all marks in her matching. In
either range extend through $2r+2$ red moves if possible.
As before, early exhaustion would force at least three
vertices of a blue clique into the core. For one mark the
extra vertex in the size condition over the matching
obstruction allows all the prescribed fresh choices.

As in the two-mark proof, every exterior score is at most
one at commitment. With $p$ marks the total of the exterior
and row scores is $2+p$ plus the number of blue special
moves. The bound from unmarked rows is again
```math
                 -a+d_v+a+z+c\le 2+p,
```
where $c$ counts core marks. Thus all marks are in the core,
no special was played, $d_v=z=1$, every marked row scores
one and $d_i=-a_i$. Playing to $v$ from the marked rows and
the $a$ unmarked rows gives $1+p+a\le3$, excluding the
second range.

With one mark $a\le1$. Close the $a$ unmarked rows as in
the matching obstruction, so that all pair sums become
zero. All pair interiors were occupied and all crossing
counts between pairs were even. The ordinary row sum,
excluding the mark, was $a+1$, since the marked row was
balanced on its ordinary links. Thus the number of played
internal edges has parity $a$, as in the matching obstruction.
It also has parity $r$, forcing $a=1$.

The initially balanced unmarked rows respect the pairs
by the same two-move argument. If the marked row has any
played crossings, it has one red and one blue. These must
also hit the same pair. After closing the row counted in
$a$, Alice could otherwise take a remaining link at one
of their pairs, forcing a reply simultaneously in the
marked row and at that pair. The special move cannot
meet the latter requirement.

We now have exactly the ordinary colored patterns in the
matching obstruction. Its classification used only the
matching, the pair sums, the even crossing counts and
the placement of the played links, all established above.
The [four-round test](gapmatching.py) excludes every such
ordinary history. Marked status only restricts the choice
of fresh red vertices and cannot add a passing history.
Together with the [even case](markedodd.md#keeping-the-special-move-playable), this rules
out the one-mark plan for every $r\ge2$ in the stated
large-order ranges.
