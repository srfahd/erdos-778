# Why conceding the special move blocks iteration

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [marked game](adaptive.md) on $m+2h+1$ vertices with
Alice moving first in red. Give one vertex $x$ an initial bonus of
two in red-minus-blue score. This is the situation obtained by
conceding [the special move](gapfive.md#opening) before beginning
the rest of the game.

**Proposition.** Let $h\ge1$ and $m\ge2h+4$. Alice can prevent
the following plan.

* At some point just after a blue move, choose a core of $m$
  vertices with one blue edge and no red edge in it.
* Partition the exterior into $h$ pairs and one vertex $v$.
  Starting with Alice on the free exterior edges, guarantee both
  a nonpositive final sum on every pair and a signed adjustment
  at most one at each core vertex. The adjustment includes the
  mark if present and all incidents to exterior vertices. Each
  pair sum also includes the mark if present.

There is **no bound at all** on the final score at $v$. The
plan allows the partition and the time of commitment to depend
on the entire history so far. The proof does not use a hypothesis
on who wins the ordinary game on the core.

## Opening

Alice plays a matching, avoiding $x$ through her first $2h+1$
moves. At $s\le2h$ red moves so far, if there is no further
available matching edge avoiding $x$, the vertices missed by
the matching other than $x$ form a blue clique. Any possible
core would have to contain at least $m-s-1\ge3$ of these vertices,
which is impossible even later. Indeed each red edge can have at
most one end in that core.

After $2h+1$ red moves take any further matching edge, now allowing
$x$. This prevents any future commitment since the exterior must
meet every red edge. If no such move exists the same argument
applies with $m-(2h+1)\ge3$ vertices from a blue clique.

## Counting the scores

Consider a proposed commitment during this opening. Omit the
unique core blue edge when computing current scores. Their sum,
including the mark, is four. Call the crossings from one core
vertex its row. At the start of the independent exterior game
each row adjustment is already at most one. Alice can keep taking
edges in a row and preserve its current contribution. The same
reasoning applies to each pair bound by choosing a remaining move
meeting the pair in as many endpoints as possible.

Let $a_i$ be the number of rows containing exactly one red edge
and no blue edge, with the red edge meeting exterior pair $i$.
As in the [unmarked odd-gap argument](gapodd.md#forced-replies),
the current score of pair $i$ is at most $-a_i$. Indeed such rows
are at their bound of one. Alice can take their other edge at
this pair successively. Every blue reply must stay in the row
just played, where no remaining edge meets that pair. The pair
sum therefore increases by $a_i$ and cannot then exceed zero.

Put $a=\sum_i a_i$. Each ordinary row has score at most zero
except for the rows just counted and at most one more of the
same kind meeting $v$, since red is a matching. If $x$ is in
the core its exceptional row contributes at most one.

* For $x$ in a pair, the rows contribute at most $a+1$ and
  $v$ contributes at most one.
* For $x=v$, the rows contribute at most $a$ since red avoids
  $v$, and $v$ contributes at most two.
* For $x$ in the core, the rows contribute at most $a+2$ and
  $v$ contributes at most one.

Adding the pair contributions, at most $-a$ in all three cases,
gives at most three. This contradicts the total of four.

In particular, first using the marked reduction by two or four
vertices and then committing to this independent exterior strategy
cannot iterate the transfer by five. The proof leaves open the use
of a pending playable special move or a strategy depending on later
core play.

## Keeping the special move playable

There is a further restriction even without the concession. Replace
the mark of two by a mark of one and one free special move $T$,
which adds one in red or subtracts one in blue at $x$ only. Alice
again moves first. Count $T$ as an exterior move, even if $x$
belongs to the core. Keep the same commitment rule and require
also a final ceiling **three** at $v$.

**Proposition.** If $h\ge2$ is even and $m\ge2h+4$, Alice prevents
this plan. Thus after the initial two-vertex withdrawal of the
[five-vertex transfer](gapfive.md#opening), its independent
continuation cannot be extended directly to gaps $7,11,15,\ldots$
in this range.

Use the same matching avoiding $x$ and $T$ through red move
$2h+1$, with the convention for early exhaustion above. In the
first $h+1$ red moves follow the [odd-gap opening](gapodd.md#opening).
Name the opening $01$. If the reply is disjoint and ordinary, name
it $23$ with $2\ne x$ and take $24$ with $4$ fresh. Otherwise take
two fresh vertices. On red moves three through $h+1$ always take
two fresh vertices. Here fresh excludes $x$ and all earlier
endpoints. There is room since $m+2h+1\ge4h+5$.

Again omit the one blue core edge from all counts. If Bob has
used $T$ the score sum is four, since the mark and $T$ cancel
but Bob spent one fewer ordinary move. If $T$ is free the sum
is three. The preceding counting bounds still apply. Thus $T$
must be free, $x$ must belong to the core and every inequality in
the third case must be tight. In particular

* the row of $x$ has score one and no played crossing,
* $v$ has one red crossing, no other occupied edges, and its
  crossing is the only one played in its row,
* each pair $i$ has score $-a_i$, and
* every remaining row apart from the $a+1$ red-only rows and
  the row of $x$ is either untouched or has one edge of each color.

Alice can take $xv$ and the crossing to $v$ in each of the $a$
red-only rows from pairs. After each of these moves Bob must reply
in its row, possibly using $T$ in the row of $x$. None of these
replies meets $v$. Thus $1+1+a\le3$, giving $a\le1$.

### One red-only row from a pair

Suppose $a=1$. Alice can bring all pair scores to zero by play
confined to this row. Take the other crossing to the pair already
touched. Bob must reply in the row. Each time he takes a crossing
to another pair, answer with the second crossing to that pair.
At some point he must take the crossing to $v$, leaving all pair
scores zero.

Thus each pair's internal edge was already occupied at commitment.
Otherwise Alice can take it and Bob cannot offset both incidences.
Also between any two pairs the number of unplayed edges is even.
Indeed a red move between them forces a reply hitting both pairs,
so Alice could exhaust these crossings to demonstrate the necessity
of even parity. No such edges were changed in the row just played.
No occupied internal exterior edge meets $v$. Hence the number of
occupied internal exterior edges has the parity of $h$.

However, writing $s$ for the number of red moves at commitment,
$\ell$ for the number of internal exterior reds and $k$ for the
number of blue crossings, the ordinary crossing sum is
$s-\ell-k=2$. The occupied internal exterior edge count is
$s-1-k+\ell=1+2\ell$. This contradicts even $h$.

### No red-only row from a pair

Here all pairs are already at zero. As in the
[one-unit argument](gapodd.md#one-unit), in each row with two
played crossings they must meet the same pair. Otherwise let
$i,j$ be the two pairs. Alice first exhausts the free crossings
between them, forcing replies of the same type. Then take the
remaining crossing in the row to $i$. Bob must touch $i$ and cannot
touch $j$ or this row with that reply. The remaining crossing to
$j$ in this row now requires Bob to answer both in the row and
at $j$, which is impossible.

Thus the crossings contribute zero on each pair. The occupied
internal edge of each pair either is red or is blue and needs
two compensating internal red incidences. Since red is a matching,
all paired vertices must be used by internal red edges. Hence
there are $h$ internal red edges, no crossing from a pair can be
red and the only other red is the crossing at $v$. The only blue
move not internal to the paired vertices is the core opening.

By construction the first blue has an endpoint outside the first
$h+1$ red edges. It must therefore be that opening. If it meets
$01$, the latter must be the crossing at $v$. Otherwise $24$ must
be this crossing. The second blue must join endpoints of internal
red edges. At its turn there is only one possible such red edge
among the first two, and no later red edge can touch the second
blue by freshness. This would require playing on an occupied edge,
the final contradiction.

## The only possible commitment with the special move

Use the opening above for any $h\ge1$. Suppose the commitment
is possible. Then $h$ is odd and it occurs **after either
$h+1$ or $h+2$ rounds**. There must be a distinguished pair with its
internal edge blue and one red crossing to the core. There is
another red crossing at $v$. The other $h-1$ pairs are grouped
two at a time. In each such block the two internal pair edges
are occupied in the same color and two edges between the pairs
are occupied in the other color. There may also be one row with a red and a blue crossing
ending at the distinguished pair. Apart from this optional row
and the one opening in the core there are no other occupied edges.

To prove this, the case $a=0$ was ruled out independently of
parity, so use $a=1$. The attack in the red-only row from a
pair brings all pair sums to zero without changing either the
occupied internal exterior edges or the neutral rows. As in the
one-unit argument above, every neutral row with two occupied
crossings must have them in the same pair. In particular every
such row contributes zero to every pair.

Call the distinguished pair $P$. Its internal edge must be blue
since one member has a red crossing. On any pair the net
contribution from edges between pairs must therefore be

* zero for $P$,
* two for any other pair whose internal edge is blue,
* minus two for any pair whose internal edge is red.

The contribution between any two pairs is even. A pair of the
second type must have two red edges to other pairs and no blue
edges to them, since red is a matching. Thus both red edges go
to the same pair. Each endpoint pair uses both members on these
red edges, so the other pair is also of the second type. This
forms a block with no further occupied edges meeting either
pair.

No red edge between pairs can meet a pair of the third type.
The second-type blocks are already exhausted, so $P$ cannot
have any further occupied edge to another pair either. The
third-type pairs must each have two blue edges to a single
other third-type pair by parity. This gives the remaining
blocks.

The matching now uses every member of each block. Hence none
can support a neutral row with two occupied crossings. The only possible destination for such a
row is the distinguished pair, with at most one red incidence
still available. Thus there is at most one such row. Counting
the red edges gives $h-1$ in the blocks, two in red-only rows
and at most one in a neutral row, as claimed.
