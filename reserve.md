# Comparing just the two exterior extremes

Fahd AfwAllah · 23 December 2026 · [AI disclosure](README.md#disclosure)

In [Erdős 778(iii)](degree.md) suppose a core is specified after
a blue move. There are $k=2r\ge2$ other vertices, called exterior
vertices. We call an edge outside if it is not wholly in the core.
Internal edges in this note are the ones between two exterior
vertices. A row is the set of $k$ links from a single core vertex
to the exterior. It is fresh if all those links are free.

Use red minus blue for scores. Denote by $F_X$ the sum of maximum
and minimum on the exterior vertices alone. Bob wants

* every row to finish with score at most zero, and
* $F_X\le0$.

There is no requirement on the total score on the exterior vertices,
on the way Bob answers a red move, or on pairs of vertices.

**Theorem.** Suppose the core contains $b\ge0$ more blue edges
than red edges. Let $t$ count fresh rows. Let $h$ be the maximum
at any exterior vertex of the number of free incident edges outside
the fresh rows. Let $D$ be the largest absolute current score of
an exterior vertex. Write $H$ for the number of free internal edges. Put
```math
  a=(k-1)(h+1)-1,\qquad M=D+h+a+H,\qquad
  R=a+H+k(M+6)/2 .
```
If $t\ge R$, Bob can meet both requirements **if and only if**
$b=0$ and some pairing of the exterior vertices passes the
[fixed test](exactpairs.md). More precisely, for any integer
$L\ge0$, if $t\ge R+L$ and the criterion fails, Alice can force
a positive row or both $F_X>0$ and an exterior maximum greater
than $L$.

The reverse implication follows immediately by splitting the
fixed pairs of edges from the test. Each pair of vertices then
has sum zero. We prove the stronger forward implication below.

## A positive sum with unfinished rows

First suppose that all internal edges have been colored, Alice
is next, and only crossings are being played. Write $d_i$ for
the scores on the exterior vertices. Suppose $|d_i|\le M$ and
$S=\sum_i d_i>0$. Assume at least $k(M+6)/2+L$ fresh rows
remain. Alice can force the stated alternative. In this part she
may have to deal with scores of **different parities**.

Whenever a row is positive on her turn she can play it out for
a positive final row. Indeed each of her moves there receives at
most one reply. In particular every move in a row of score zero
must receive a reply in the same row. This applies throughout
any play using just the fresh rows.

For each $i$ let $e_i$ be the parity, zero or one, of the number
of free links there in the other rows. The integers $d_i-e_i$
all have the same parity, since both the final scores and the
numbers of fresh links have common parity. Choose $P$ of that
parity in $[M+1,M+2]$. As in the
[interleaved column argument](columnmix.md), open
```math
                   N_i=(P-d_i+e_i)/2
```
fresh rows at $i$ before playing further in any of them. The
number $u$ opened is at most $k(M+3)/2$. For some $y$ the
number $C_y$ of first blue replies at $y$ satisfies
```math
                   2C_y<P+d_y+e_y ,
```
since the sum of the left sides is $2u=kP-S+\sum e_i$ while
the right sides sum to $kP+S+\sum e_i$.

Take the link to $y$ in every opened row where it is still
available. Finish those rows and use every remaining fresh row
with $y$ first. Write $v$ for the total number of fresh rows
used. For each $i\ne y$, before playing the other rows the two
scores are at least
```math
          d_y+v-2C_y,\qquad d_i-v+2N_i .
```

Pair the remaining links separately at each exterior endpoint,
leaving $e_i$ singletons at $i$. If $e_y=1$, take that singleton
first. Pair up remaining singletons arbitrarily, leaving at most
one loose link. Alice always answers a blue move opening an
intact pair with its mate, otherwise moving freely. She gets at
least one link of every pair. Thus $y$ gains at least $e_y$ and
each other $i$ loses at most $e_i$. The final score at $y$
exceeds $v-P\ge L$. Its sum with any other score is at least
```math
             d_y-2C_y+P+e_y>0 .
```
This gives $F_X>0$ as required.

## Keeping rows in reserve

First let Alice play outside until all outside edges are used,
with Bob confined to the same board. After each full round the
excess of red over blue outside is $b$. Write $I$ for the excess
of red over blue on internal edges. Then
```math
     \sum_{\text{rows}} \text{row score}=b-I,\qquad
                  \sum_i d_i=b+I .
```
No row may be positive on an Alice turn. Thus $I\ge b$.

Suppose $b+I>0$ initially. Alice takes internal edges until they
are gone. In every round $I$ stays constant or increases. Each
reply outside the internal edges can spoil at most one fresh row.
There are at most $H$ such replies, so every red internal move
gets a reply and at least $k(M+6)/2+L$ fresh rows remain.
All exterior scores have absolute value at most $D+h+H\le M$.
The positive sum argument applies.

It remains to consider $b=I=0$ with all row scores zero. Set
aside all but $a$ of the fresh rows. On the board of the other
outside edges Alice can force failure of the
[adaptive pairing requirements](latepairs.md) if the fixed test
fails. Indeed discarding entire fresh rows does not affect that
test, since their contributions at present are zero and they
supply two edges per pair at each such survivor. One may discard
the corresponding core vertices for this argument, taking the
smaller core completely unplayed. Only the outside moves matter
in the necessity proof there, and the colored outside edges
are balanced. The number of fresh rows on the reduced board
is exactly the threshold $a$ in that proof.

Run this strategy. Bob has to answer every row move in its own
row. As long as he answers internal moves internally, we keep
$b=I=0$ and all rows at zero. At his first departure after an
internal move, $I$ becomes one. Finish the internal edges as
before, including a blue response to the last red one whenever
necessary. In all, at most $H$ reserved rows could have been
touched by these departures. All scores are bounded in absolute
value by $D+h+a+H=M$ since at most $h+a+H$ new incidences
are possible at any one vertex. Apply the positive sum argument.

If there is no such departure then all internal edges split
evenly, which is impossible if their free count is odd. The
reduced board otherwise ends at an Alice turn with exterior sum
zero. Since the adaptive pairing requirements failed, the exterior
scores cannot be symmetric about zero. They now have common
parity as only whole rows remain. Use at most $k(M+6)/2$ reserved
rows to obtain $F_X>0$ by [interleaving](columnmix.md). The
maximum is positive. Opening each remaining row at that maximum
preserves the strict comparison and raises the maximum by one.
At least $L$ such rows are available.

Finally remove the restriction on Bob. During the outside play
simulate a blue move on any free outside edge whenever he moves
in the core or takes an outside edge already blue in the simulation.
If a positive row is secured early, finish the simulation arbitrarily,
keeping that row closed. Stop simulating when the simulated board fills. Every red choice
is legal in reality and every actual blue outside edge so far
is simulated blue. Alice finishes the real outside board first.
All real outside scores and row contributions are at least the
simulated ones, as each simulated red edge is real red. The
alternative is monotone, so it holds in the actual game. This
proves the theorem.

## Consequence for the full degree game

Let $m$ be the size of the core and $q$ its initial number of
red edges. Suppose
```math
     m\ge60,\qquad q+\binom{k}{2}\le m/4,\qquad
                   t\ge R+\lceil m/2\rceil+k .
```
If the criterion fails, Alice wins the full game against every
strategy guaranteeing the row bounds. Thus even a strategy which
only needs to win the **global** comparison must pass the same
necessary test if it promises the row bounds. Sufficiency for
the global comparison also needs a continuation winning on the
core, as in [the fixed test](exactpairs.md).

Use $L=\lceil m/2\rceil+k$. When outside play ends, let Bob
make his move if it is his turn. At the resulting Alice turn
his total number of core moves is at most $q+\binom{k}{2}$,
since his excess in the core is the excess of red outside,
and every row has nonpositive score. There are core moves left
by the size bounds.

For completeness, use the [degree potential](fourfast.md#winning-the-full-game-under-the-stated-policy)
on the remaining core. Give a core vertex with $u$ blue and
$v$ red core edges the weight $(3/2)^u(1/2)^v$. Alice takes
a free edge with maximum total endpoint weight. Her decrease
in total weight is at least the increase on the reply, since
she only decreases individual weights. At the outset, discarding
red edges gives total weight at most $m+2((3/2)^{m/4}-1)$.
Indeed blue edge number $j$ increases total weight by at most
$(3/2)^{j-1}$. Since $m\le(3/2)^{m/4}$ for $m\ge60$, at the
end each vertex satisfies
```math
       (3/4)^{m-1}3^{u-v}\le9(3/2)^{m/2}
                                <(3/4)^{m-1}3^{m/2}.
```
The last inequality is $(9/8)^{m/2}>27/4$. Thus $u-v<m/2$.
Even counting the $k$ links in its row, every core vertex has
score greater than $-L$. The strict exterior comparison and
the exterior maximum greater than $L$ now give a strict win
on the entire board.
