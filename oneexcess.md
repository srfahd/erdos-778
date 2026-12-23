# One blue edge ahead and one row allowed a bonus

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

Use the [outside game](reserve.md) with $k\ge2$ even exterior
vertices, after a blue move. Internal edges here join two exterior
vertices. Assume the core has exactly one more blue than red.
Write $d_i$ for the exterior scores, $F_X$ for their maximum plus
minimum, and $P$ for the sum of the **positive** row scores. Allow
Bob the weaker row condition $P\le2$ at the end. He also wants
$F_X\le0$. Use $t,h,D,H$ as in the reserve argument.

For explicit sufficient budgets put
```math
 \begin{aligned}
 a_0&=(k-1)(h+1)-1, & A&=D+h+a_0+H,\\  U&=\lceil k(A+3)/2\rceil+k, & V&=A+U+k+2,\\  R&=a_0+H+U+k+1+\lceil k(V+6)/2\rceil .
 \end{aligned}
```

**Theorem.** Assume $t\ge R+L$ with $L$ a nonnegative integer.

* If $k$ is a multiple of four, Bob cannot guarantee the two
  requirements, for any history.
* If the red edges so far form a matching, Bob can guarantee
  the two requirements exactly when the already played outside
  edges have the following form. There is one path $ax,xy,yb$,
  colored red, blue, red, with $a,b$ in the core and $x,y$
  exterior. The other $k-2$ exterior vertices are partitioned
  into fours of the two kinds from the [fixed test](exactpairs.md).
  In each four, two disjoint pair edges have the same color
  and two edges between the pairs have the other color. There
  are no other played outside edges.

In each impossibility case Alice forces $P>2$ or both $F_X>0$
and an exterior maximum greater than $L$. Hence the obstruction
extends to the full degree game under the conditions of
[the global comparison](reserve.md#consequence-for-the-full-degree-game)
with $L=\lceil m/2\rceil+k$ and $q+\binom{k}{2}+2\le m/4$.
Indeed the total row score is now at most two and this is the
only change in the count of core moves.

## Preliminary observations

As in the reserve argument work on the outside board with Alice
first. Every conclusion of the form just stated is monotone in
all scores, so any core move by Bob can be simulated as an outside
blue, renewing when needed and filling any remaining real outside
edges at the end. Conversely a strategy on the outside board can
be [interleaved](adaptive.md#1-a-stronger-game) with other play.

If $P>2$ at an Alice turn she can play in unfinished positive
rows until these are all closed. Each red move there increases
$P$ by one, and each reply decreases it by at most one. Thus
we may always assume $P\le2$ at an Alice turn. If **one** row is
positive, Alice can instead insist on finishing that row. Its
score cannot decrease over a round. Since its final score is
even it closes at two or the limit fails. Once it closes at two,
every other row must stay nonpositive at Alice turns. In particular
any red in a fresh row must receive a reply in it, and likewise
in any row played so far in full red-blue rounds inside the row.

At every Alice turn let $I$ be the red excess on internal edges
and $S$ the sum of exterior scores. The red excess outside is one,
so the sum of the row scores is $1-I$ and $S=1+I$. Thus $I\ge-1$
and $S\ge0$. If Alice plays an internal edge, $I$ cannot decrease
over that round.

## Positive exterior sum

Suppose no internal edge remains free, $S>0$, all absolute exterior
scores are at most $A$, and at least $R-a_0-H+L$ fresh rows remain.
We prove the strict alternative in this position, with Alice next.
The sum $S$ remains fixed over full rounds.

If some row is already positive, Alice can close it as above.
Otherwise make a short trial. As in the
[positive sum proof](reserve.md#a-positive-sum-with-unfinished-rows),
let $e_i$ be the parity of the number of free links at $i$ in
nonfresh rows. All $d_i-e_i$ have the same parity. Choose $p$ of
that parity among $A+1,A+2$. Open $(p-d_i+e_i)/2$ fresh rows at
$i$ for every $i$. There are at most $\lceil k(A+3)/2\rceil$
such rows in all. If Bob ever departs from the row Alice played
in during the trial, stop the trial and close that positive row.

If the openings went through, some label $y$ received fewer
than $(p+d_y+e_y)/2$ first blue replies, by summation using
$S>0$. Take every available link to $y$ in these rows and
finish them. Thus for every $i\ne y$, the new sum at $y,i$
is at least $2-e_y+e_i\ge1$. Continue the trial for at most
$k-2$ rows, opening at $y$. Whenever at least two of these
sums are less than three, take one of their other endpoints
next, since Bob blocked at most one. That sum rises by two,
and none decreases. Finish these rows. There is now at most
one sum less than three unless Bob departed during the trial.

If Alice closed a positive row either initially or at a departure,
the trial and closure have taken at most $U+k+1$ fresh rows.
Indeed at most $U$ rows were designated for the trial, with at
most one departure and at most $k$ replies while closing the row.

The absolute scores are at most $V$, counting these rows and
allowing one more if the positive row was initially nonfresh.
Every exterior label has at most one incidence per row. We have
$\lceil k(V+6)/2\rceil+L$ fresh rows left, so use the positive
sum proof in the reserve argument on the still playable rows.
The closed row is included in $d$ and has no free links. This
proves the alternative in the closure case.

Otherwise, with the successful trial finished, open **only at
$y$** in every remaining fresh row where possible. Do not finish
these rows yet. Each round leaves all sums on $y,i$ nondecreasing.
At most two blue replies can now be at $y$. In fact each opening
adds one to the positive row total before the reply, and any row
which was positive already has its link to $y$ occupied. Thus
each blue move at $y$ increases $P$ by one over the round and
no round decreases it. Stop opening rows when none of the fresh
ones remains untouched, including any spoiled by a blue reply.

Let $v$ be the number of fresh rows just before these openings.
During this step at most two of those rows can be spoiled by
blue moves at $y$, **but blue moves elsewhere can also spoil
rows**. Each blue reply spoiling an untouched row increases $P$
by one over its round. Thus at least $v-2$ rows were opened by
Alice. The score at $y$ therefore reaches at least
```math
                 -A-U+v-4.
```

Finish by pairing the remaining links separately at each exterior
label, except for at most one singleton per label. If $y$ has
a singleton take it first. Otherwise, if there is an exceptional
$i$ with sum below three at $y,i$ and it has a singleton, take
that singleton first. Play for at least one red per pair, answering
every blue that opens a pair with its mate. Any remaining singletons
can be charged blue.

The exceptional sum cannot decrease and any other sum loses
at most two. The score at $y$ does not decrease. Since
$v\ge k+1+\lceil k(V+6)/2\rceil+L$, it exceeds $L$. This proves
the strict alternative.

It follows that any **initial** $S>0$ suffices for Alice.
First exhaust the internal edges. At most $H$ replies touched
fresh rows, and the absolute scores are at most $D+h+H$.
Also if $k$ is a multiple of four and $S=0$, then $I=-1$
while the total number of internal edges is even. Exhausting
the internal edges again gives $S>0$, by parity. This proves
the first assertion.

## Sum zero with a red matching

Now suppose the reds form a matching and $S=0$. Thus $I=-1$.
Every row has nonnegative score since their sum is two and
$P\le2$. Exactly two rows $a,b$ have score one. Each consists
so far of one red, say $ax,by$. Every other nonfresh row has
one edge of each color.

Have Alice close row $a$, choosing its first link as specified
below. No reply may be internal, which would decrease $I$ below
minus one. Nor may a reply produce a negative row. Bob must use
one blue in $b$ and all his other replies in $a$, since $a$ has
an odd number of links left. The remaining rows all score zero
and $a$ has closed at two.

**Necessary pairing at this point.** To avoid the strict alternative,
Bob needs a pairing of the exterior vertices such that

1. each pair currently has sum zero,
2. the edge of each pair is already colored, and
3. the numbers of free edges between pairs, and between each
   remaining row and each pair, are even.

To justify this use the argument of
[choosing pairs late](latepairs.md#forcing-all-the-pairs)
on just $a_0=(k-1)(h+1)-1$ fresh rows, all other nonfresh
rows and the internal edges, holding the surplus rows in reserve.

If Bob responds to any internal move by a crossing, exhaust
the internal edges. Then $S>0$, at most $H$ reserved rows were
touched, and the absolute scores are at most
$D+h+a_0+H=A$. So the positive sum argument applies. Otherwise
all internal moves split evenly and all rows other than the
completed $a$ are kept at zero at Alice turns. In particular
the remaining board on which the late choice is tested has
even size. At its end $S=0$. If exterior scores are asymmetric,
the remaining whole rows suffice for Alice by
[interleaving](columnmix.md), with common parity because only
whole rows remain. At most $k(A+6)/2$ reserved rows are needed
for $F_X>0$ and at least $L$ further rows can be opened at the
maximum to push it above $L$.

Consequently Bob must reach symmetry on the smaller board.
The late choice proof applies unchanged with the closed row
contributions included. Explicitly, the free board is even,
the other row scores are zero, and exterior scores sum to zero.
Thus any forced pair must have zero current sum by weighting
its incidences, and any red in a remaining fresh row must
receive a reply in it. These are precisely the hypotheses for
forcing all the pairs there, with at most $h$ other free
incidences at each vertex. Once every pair is forced, its
initial sum was zero by the restoration argument there.
Weighting the remaining pairs and rows by distinct powers of
three as in the [fixed test](exactpairs.md#proof) gives the
even multiplicities. This argument uses even **free** size,
without requiring balance of the previously colored outside
edges. Restoring whole reserved rows leaves all three conditions
unchanged.

## Identifying the outside path

Assume such a pairing. Each row other than $a$ contributes zero
at every pair. Indeed each nonfresh one now has a red and a
blue, and these must meet partners by the even multiplicities.
Thus the internal score sum on each pair must be canceled
by row $a$, so it belongs to $`\{-2,0,2\}`$.

An internal sum of two requires an isolated red edge in the
graph of colored internal edges. In fact if the pair edge is
blue, there are at most two other internal red incidences, and
if it is red, there are none. **If any such isolated red edge
exists initially**, Alice takes her first link in row $a$ to
one of its ends. The link is available by the matching. The
pairing has to use that isolated edge, yet $a$ can no longer
give it minus two. This rules out that case.

Otherwise every internal sum is zero or minus two. Since
$2I=-2$ exactly one pair has sum minus two. Each pair containing
$x$ or $y$ has negative internal sum, since the incident red of
that endpoint was a crossing, its pair edge is blue, and there
can be at most one other internal red incidence there. Thus
$x,y$ are partners. The internal sum at this pair is minus two,
so the blue $xy$ has no other colored internal edges at its ends.
No other originally occupied crossing can meet either endpoint,
since it would require a red crossing from the same row to the
other endpoint, impossible by the original matching. This gives
the stated path.

The other pairs all have internal sum zero. They can have no
originally colored crossings. To see this, contract the pairs
and include individual rows other than $a,b$ as vertices.
At a pair, the total number of red incidences is at most two,
and the signed total is zero. At most four incidences are
colored of which two are accounted for by the pair edge itself.
At an individual row at most two incidences are colored.
All links have even multiplicity, so in the underlying simple
graph each vertex has degree at most one. Every pair needs a
neighbor since its edge alone has signed contribution two or
minus two. A row neighbor would contribute zero and cannot
cancel this. Hence each component containing a pair consists
of two pairs with two crossings, the pair edges of one color
and both crossings of the other. This gives exactly the
claimed structure.

## Sufficiency and a six-vertex application

Use the displayed pairs. Split $ay$ with $bx$, giving two in
one of rows $a,b$ and zero in the other, while adding zero to
the sum at $x,y$. Split every other free link within its type,
including internal crossings. Thus every pair keeps sum zero.

If the core has a strategy for a strict blue win before adding
the row scores, this is a full win. Indeed increasing just one
coordinate by two increases the sum of maximum and minimum
by at most two, by the [two-coordinate formula](starinterrupt.md#signed-symmetry-and-terminal-exchanges).
In particular with only a single played blue edge in the core,
a strict first-player win on that order suffices by symmetry.

For example, the following legal history in red/blue notation
removes six vertices with exactly this property:
~~~text
01/23 45/14 67/05 89/78
~~~
Use exterior vertices $0,1,4,5,7,8$. The four form an alternating
cycle with pairs $01,45$ and the path is $6,7,8,9$. The core
blue edge is $23$. This example makes no claim that Bob can
force this history.
